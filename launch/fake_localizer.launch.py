from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='px4_fake_localizer',
            executable='px4_fake_localizer_node',
            name='px4_fake_localizer',
            output='screen',
        )
    ])