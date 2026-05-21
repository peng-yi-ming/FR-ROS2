from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription, TimerAction
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import PathJoinSubstitution
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    move_to_pose_node = Node(
        package='fr5_robot_controller',
        executable='move_to_pose_server',
        name='move_to_pose_server',
        output='screen',
    )

    return LaunchDescription([
        move_to_pose_node,
    ])
