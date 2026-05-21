# FR5 Robot Controller

法奥 FR5 机械臂吸取放置控制器，通过 ROS2 Service 接口驱动机械臂完成方块搬运任务。

## 数据传输流程

```
相机检测 → 像素 (u,v)
              │
   /move_to_pixel 服务
              │
    homography_utils.pixel_to_robot(u, v, H)
              │
    基座标 (x, y) + plane_z_mm
              │
    MoveCart → 机械臂直线运动
```

## 服务接口

| 服务 | 类型 | 说明 |
|------|------|------|
| `/move_to_pose` | `fr5_interfaces/srv/MoveToPose` | 基座标移动 (x,y,z mm, rpy deg) |
| `/move_to_pixel` | `fr5_interfaces/srv/MoveToPose` | 像素坐标移动 (u,v → x,y) |
| `/pump` | `std_srvs/srv/SetBool` | 气泵控制 (true=ON, false=OFF) |

### MoveToPose 字段说明

| 字段 | 默认 | 说明 |
|------|------|------|
| x | — | 基座标 X (mm) 或 像素 u |
| y | — | 基座标 Y (mm) 或 像素 v |
| z | 118.5 | 高度 (mm) |
| roll | -999 | 姿态 roll (deg)，-999=保持当前 |
| pitch | -999 | 姿态 pitch (deg) |
| yaw | -999 | 姿态 yaw (deg) |

> `-999` 是哨兵值，表示保持该轴的当前值不变。直接传具体角度会明确控制姿态并做 normalize 防绕远路。

## 关键高度

| 用途 | z (mm) |
|------|--------|
| 空中运输 (安全) | 128.5 |
| 标定平面 | 118.5 |
| 吸取/放置 (最低) | 106.5 |

## 工作位置

### 方块位置 & 放置目标

| 编号 | 像素 (u,v) | 基座标 (x,y) mm |
|------|-----------|-----------------|
| Block 1 | (398, 284) | (144.9, -460.0) |
| Block 2 | (327, 196) | (31.0, -389.3) |
| Block 3 | (251, 251) | (-101.0, -478.9) |
| Block 4 | (316, 332) | (1.8, -500.6) |
| 中心 (放置) | (323, 266) | (9.6, -427.3) |

### Home 初始位置

基座标: `x=417.3, y=-91.9, z=128.1` mm
姿态: `roll=180.0, pitch=0.0, yaw=-74.6` deg (末端垂直台面)

偏右侧高处，不遮挡相机。

## 吸取放置流程

```
1. 回到 Home 位置 (显式姿态)
2. 移动到目标方块安全高度 (128.5mm, 保持姿态)
3. 下降到吸取高度 (106.5mm)
4. 气泵 ON (自动停留 2s 吸稳)
5. 抬回安全高度 (128.5mm)
6. 移动到放置目标 (128.5mm)
7. 下降到放置高度 (106.5mm)
8. 气泵 OFF
9. 抬回安全高度 (128.5mm)
10. 全部完成 → 回 Home
```

## 操作命令

### 启动节点

```bash
source /opt/ros/humble/setup.bash
source /home/pym/fr5_ws/install/local_setup.bash
ros2 launch fr5_robot_controller bringup.launch.py
```

### 基座标移动 (保持姿态)

```bash
ros2 service call /move_to_pose fr5_interfaces/srv/MoveToPose \
  "{x: 20.5, y: -498.2, z: 128.5, roll: -999.0}"
```

### 像素坐标移动

```bash
ros2 service call /move_to_pixel fr5_interfaces/srv/MoveToPose \
  "{x: 398.0, y: 284.0, z: 128.5, roll: -999.0}"
```

### 高度调整 (x,y 不动)

```bash
ros2 service call /move_to_pose fr5_interfaces/srv/MoveToPose \
  "{x: -999.0, y: -999.0, z: 106.5, roll: -999.0}"
```

### 气泵控制

```bash
ros2 service call /pump std_srvs/srv/SetBool "{data: true}"   # 吸取
ros2 service call /pump std_srvs/srv/SetBool "{data: false}"  # 释放
```

### 回 Home

```bash
ros2 service call /move_to_pose fr5_interfaces/srv/MoveToPose \
  "{x: 417.3, y: -91.9, z: 128.1, roll: 180.0, pitch: 0.0, yaw: -74.6}"
```

### 一键执行完整流程 (4 方块)

```bash
ros2 service call /move_to_pose fr5_interfaces/srv/MoveToPose \
  "{x: 417.3, y: -91.9, z: 128.1, roll: 180.0, pitch: 0.0, yaw: -74.6}"

for block in "398 284" "327 196" "251 251" "316 332"; do
  u=$(echo $block | cut -d' ' -f1); v=$(echo $block | cut -d' ' -f2)
  ros2 service call /move_to_pixel fr5_interfaces/srv/MoveToPose "{x: $u.0, y: $v.0, z: 128.5, roll: -999.0}"
  ros2 service call /move_to_pose fr5_interfaces/srv/MoveToPose "{x: -999.0, y: -999.0, z: 106.5, roll: -999.0}"
  ros2 service call /pump std_srvs/srv/SetBool "{data: true}"
  ros2 service call /move_to_pose fr5_interfaces/srv/MoveToPose "{x: -999.0, y: -999.0, z: 128.5, roll: -999.0}"
  ros2 service call /move_to_pixel fr5_interfaces/srv/MoveToPose "{x: 323.0, y: 266.0, z: 128.5, roll: -999.0}"
  ros2 service call /move_to_pose fr5_interfaces/srv/MoveToPose "{x: -999.0, y: -999.0, z: 106.5, roll: -999.0}"
  ros2 service call /pump std_srvs/srv/SetBool "{data: false}"
  ros2 service call /move_to_pose fr5_interfaces/srv/MoveToPose "{x: -999.0, y: -999.0, z: 128.5, roll: -999.0}"
done

ros2 service call /move_to_pose fr5_interfaces/srv/MoveToPose \
  "{x: 417.3, y: -91.9, z: 128.1, roll: 180.0, pitch: 0.0, yaw: -74.6}"
```

## 标定数据

位置: `config/calibration.yaml`

| 参数 | 值 |
|------|-----|
| plane_z_mm | 118.5 |
| H_p2r (单应性矩阵) | 3×3 像素→基座标 |
| H_r2p | 3×3 基座标→像素 |
| reference_rpy_deg | [-90.08, -4.06, 78.48] |
