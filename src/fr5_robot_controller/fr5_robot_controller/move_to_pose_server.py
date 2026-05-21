#!/usr/bin/env python3

import math
import os
import sys
import time

import serial
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import JointState
from std_srvs.srv import SetBool
from fr5_interfaces.srv import MoveToPose

# FAIR robot SDK
_FAIRINO_PATH = '/home/pym/fr_ws/fr3_gemini_planar_calibration-main'
if _FAIRINO_PATH not in sys.path:
    sys.path.insert(0, _FAIRINO_PATH)
from fairino import Robot

from fr5_robot_controller.homography_utils import load_calibration, pixel_to_robot


ROBOT_IP = '192.168.58.2'
TOOL_ID = 1
USER_ID = 0
VELOCITY = 60
ACCELERATION = 50

# Error codes
ERR_SUCCESS = 0
ERR_MANUAL_MODE = 14


class MoveToPoseServer(Node):

    def __init__(self):
        super().__init__('move_to_pose_server')

        self.joint_names = ['j1', 'j2', 'j3', 'j4', 'j5', 'j6']
        self.current_joints = None

        calib_path = os.path.join(
            os.path.dirname(os.path.dirname(__file__)),
            'config', 'calibration.yaml'
        )
        if not os.path.exists(calib_path):
            calib_path = os.path.join(
                os.environ.get('COLCON_PREFIX_PATH', '').split(':')[0],
                'share', 'fr5_robot_controller', 'config', 'calibration.yaml'
            )
        self.calib = load_calibration(calib_path)
        self.get_logger().info(
            f'标定加载完成: plane_z={self.calib["plane_z_mm"]:.1f}mm'
        )

        # 气泵串口
        self._pump_serial = serial.Serial('/dev/ttyUSB0', 9600, timeout=1.0)
        self.get_logger().info('气泵串口已连接 /dev/ttyUSB0')

        self.get_logger().info(f'连接机器人 {ROBOT_IP} ...')
        self._robot = Robot.RPC(ROBOT_IP)
        self.get_logger().info('机器人已连接')

        # 初始化：清除故障、设置速度
        self._robot.ResetAllError()
        self._robot.SetSpeed(VELOCITY)
        pkg = self._robot.robot_state_pkg
        try:
            mode_val = pkg.robot_mode.value
        except Exception:
            mode_val = -1
        if mode_val != 0:
            self.get_logger().warn(f'机器人模式异常 (mode={mode_val})，请确认钥匙开关在 AUTO')
        else:
            self.get_logger().info('机器人 AUTO 模式，已就绪')

        self.create_subscription(
            JointState, '/joint_states', self._joint_callback, 10
        )

        timeout_t = 5.0
        start_t = time.time()
        while self.current_joints is None and (time.time() - start_t) < timeout_t:
            rclpy.spin_once(self, timeout_sec=0.1)

        if self.current_joints:
            self.get_logger().info(
                f'当前位置: {[round(j, 3) for j in self.current_joints]}'
            )
        else:
            self.get_logger().warn('无法获取当前关节位置')

        self.pose_srv = self.create_service(
            MoveToPose, '/move_to_pose', self._move_to_pose_callback
        )
        self.pixel_srv = self.create_service(
            MoveToPose, '/move_to_pixel', self._move_to_pixel_callback
        )
        self.pump_srv = self.create_service(
            SetBool, '/pump', self._pump_callback
        )
        self.get_logger().info('服务已就绪: /move_to_pose, /move_to_pixel, /pump')

    def _joint_callback(self, msg):
        positions = []
        for name in self.joint_names:
            if name in msg.name:
                positions.append(msg.position[msg.name.index(name)])
        if len(positions) == 6:
            self.current_joints = positions

    def _pump_callback(self, request, response):
        cmd = b'ON\r\n' if request.data else b'OFF\r\n'
        self._pump_serial.write(cmd)
        self.get_logger().info(f'气泵: {cmd.decode().strip()}')
        if request.data:
            time.sleep(1.0)
            self.get_logger().info('气泵吸取停留 1s')
        response.success = True
        response.message = f'气泵 {cmd.decode().strip()}'
        return response

    @staticmethod
    def _normalize_angle(target, current):
        """把 target 调整到与 current 差值最小的等效角度"""
        diff = target - current
        while diff > 180:
            diff -= 360
        while diff < -180:
            diff += 360
        return current + diff

    def move_to_pose(self, x, y, z, roll, pitch, yaw, keep_orientation=False):
        """Move robot to Cartesian pose via SDK MoveCart.

        Args:
            keep_orientation: True=保持当前姿态(不做normalize),
                              False=用户指定姿态(做normalize防绕远路)
        """
        safety = self._robot.GetSafetyCode()
        if safety != 0:
            self.get_logger().warn(f'SafetyCode={safety}, trying ResetAllError...')
            self._robot.ResetAllError()
            safety = self._robot.GetSafetyCode()
            if safety != 0:
                return False, f'机器人安全状态码 {safety}，无法清除'

        # 只读一次当前TCP位姿
        raw = self._robot.robot.GetActualTCPPose(1)
        cur = list(raw[1:7])

        if keep_orientation:
            # 纯平移模式：直接使用传入的姿态值（就是当前姿态原始值）
            # 不做任何normalize，避免引入任何姿态差异
            pass
        else:
            # 用户指定了姿态：normalize避免绕远路（如 170 -> -170）
            roll = self._normalize_angle(roll, cur[3])
            pitch = self._normalize_angle(pitch, cur[4])
            yaw = self._normalize_angle(yaw, cur[5])

        self.get_logger().info(f'当前TCP: {[round(v,1) for v in cur]}')
        self.get_logger().info(
            f'目标TCP: [{x:.1f}, {y:.1f}, {z:.1f}, {roll:.2f}, {pitch:.2f}, {yaw:.2f}] '
            f'[keep={keep_orientation}]'
        )
        dist = math.sqrt((cur[0]-x)**2 + (cur[1]-y)**2 + (cur[2]-z)**2)
        self.get_logger().info(f'目标距当前点: {dist:.1f} mm')

        result = self._robot.MoveCart(
            [float(x), float(y), float(z),
             float(roll), float(pitch), float(yaw)],
            tool=TOOL_ID, user=USER_ID, vel=VELOCITY, acc=ACCELERATION,
        )
        if isinstance(result, int):
            if result == 0:
                return True, '移动完成'
            if result == ERR_MANUAL_MODE:
                return False, '机器人处于手动模式(AUTO钥匙未开)或存在未清除的故障'
            return False, f'MoveCart 返回错误码 {result} (目标不可达或姿态奇异)'
        return False, f'MoveCart 返回异常: {result}'

    SENTINEL = -999.0

    def _get_target_rpy(self, request):
        """Return (roll, pitch, yaw, keep_orientation).

        SENTINEL: read current TCP RPY once, return raw values, keep=True.
        Explicit: return user values, keep=False (normalize needed).
        """
        if request.roll != self.SENTINEL:
            return request.roll, request.pitch, request.yaw, False
        raw = self._robot.robot.GetActualTCPPose(1)
        return raw[4], raw[5], raw[6], True

    def _move_to_pose_callback(self, request, response):
        if request.x == self.SENTINEL or request.y == self.SENTINEL:
            raw = self._robot.robot.GetActualTCPPose(1)
            cur = list(raw[1:7])
            x = cur[0] if request.x == self.SENTINEL else request.x
            y = cur[1] if request.y == self.SENTINEL else request.y
        else:
            x, y = request.x, request.y
        z = request.z if request.z != self.SENTINEL else self.calib['plane_z_mm']
        roll, pitch, yaw, keep = self._get_target_rpy(request)

        ok, msg = self.move_to_pose(
            x, y, z,
            roll, pitch, yaw,
            keep_orientation=keep,
        )
        response.success = ok
        response.message = msg
        return response

    def _move_to_pixel_callback(self, request, response):
        rx, ry = pixel_to_robot(request.x, request.y, self.calib['H_p2r'])

        z = request.z if request.z != self.SENTINEL else self.calib['plane_z_mm']
        roll, pitch, yaw, keep = self._get_target_rpy(request)

        self.get_logger().info(
            f'像素→基座标: uv=({request.x:.1f}, {request.y:.1f}) '
            f'→ xy=({rx:.1f}, {ry:.1f}) mm, z={z:.1f} mm, '
            f'rpy=({roll:.1f}, {pitch:.1f}, {yaw:.1f}) deg, keep={keep}'
        )

        ok, msg = self.move_to_pose(
            rx, ry, z,
            roll, pitch, yaw,
            keep_orientation=keep,
        )
        if not ok:
            msg = (
                f'{msg} (pixel {request.x:.0f},{request.y:.0f} '
                f'→ robot {rx:.1f},{ry:.1f})'
            )
        response.success = ok
        response.message = msg
        return response


def main(args=None):
    rclpy.init(args=args)
    node = MoveToPoseServer()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
