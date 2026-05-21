# 机器人 base_link 坐标系下的目标位姿
float64 x          # mm，或像素 u (用于 /move_to_pixel)
float64 y          # mm，或像素 v
float64 z          # mm，默认使用标定平面高度
float64 roll       # deg，默认 180 (夹爪垂直向下)
float64 pitch      # deg，默认 0
float64 yaw        # deg，默认 0
float64 duration   # 运动时间 秒，默认 2.0
