import numpy as np


def load_calibration(path):
    """从 YAML 文件加载标定数据，返回包含 homography 矩阵和平面高度的 dict。"""
    import yaml

    with open(path, 'r') as f:
        data = yaml.safe_load(f)

    data['H_p2r'] = np.array(data['homography_pixel_to_robot'])
    data['H_r2p'] = np.array(data['homography_robot_to_pixel'])
    return data


def pixel_to_robot(u, v, H):
    """像素坐标 (u, v) → 机器人坐标 (x, y)，返回 (x, y) 单位 mm。"""
    p = np.array([u, v, 1.0])
    r = H @ p
    return float(r[0] / r[2]), float(r[1] / r[2])


def robot_to_pixel(x, y, H):
    """机器人坐标 (x, y) mm → 像素坐标 (u, v)，返回 (u, v)。"""
    p = np.array([x, y, 1.0])
    r = H @ p
    return float(r[0] / r[2]), float(r[1] / r[2])


def camera_angle_to_yaw(camera_angle_deg, H_p2r, base_yaw_deg):
    """将相机检测到的方块角度转换为机械臂 yaw 角。

    Args:
        camera_angle_deg: 相机检测的方块角度 (deg)，图像平面内
        H_p2r: 3×3 像素→机器人 单应性矩阵
        base_yaw_deg: 相机角度=0° 时对应的机器人 yaw (需标定确认)

    Returns:
        机械臂 yaw 角 (deg)

    原理: 单应性矩阵的 2×2 仿射部分编码了相机平面到机器人平面的旋转。
    由于 Y 轴翻转 (H[1,1] < 0)，映射近似为 yaw = base_yaw - cam_angle。
    """
    theta = np.radians(camera_angle_deg)

    # 图像中的单位方向向量 [cos(θ), sin(θ)]^T
    du = np.cos(theta)
    dv = np.sin(theta)

    # 通过单应性仿射部分映射到机器人平面
    a11, a12 = H_p2r[0, 0], H_p2r[0, 1]
    a21, a22 = H_p2r[1, 0], H_p2r[1, 1]

    dx = a11 * du + a12 * dv
    dy = a21 * du + a22 * dv

    robot_angle = np.degrees(np.arctan2(dy, dx))

    # 减去 cam=0° 时的偏移，加上 base_yaw
    zero_offset = np.degrees(np.arctan2(a21, a11))
    yaw = base_yaw_deg + robot_angle - zero_offset

    return float(yaw)
