from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='fake_localizer',
            executable='fake_localizer_node',
            name='fake_localizer',
            output='screen',
        )
    ])