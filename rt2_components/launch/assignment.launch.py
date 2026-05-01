import os

from ament_index_python.packages import get_package_share_directory

from launch import LaunchDescription
from launch_ros.actions import Node
from launch_ros.actions import ComposableNodeContainer
from launch_ros.descriptions import ComposableNode


from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration

def generate_launch_description():
    use_sim_time = LaunchConfiguration('use_sim_time', default='true')

    container = ComposableNodeContainer(
        name='rt2_container',
        namespace='',
        package='rclcpp_components',
        executable='component_container',
        composable_node_descriptions=[
            ComposableNode(
                package='rt2_components',
                plugin='rt2_components::ActionServerComponent',
                name='action_server',
                parameters=[{'use_sim_time': use_sim_time}]),
            ComposableNode(
                package='rt2_components',
                plugin='rt2_components::ActionClientComponent',
                name='action_client',
                parameters=[{'use_sim_time': use_sim_time}])
        ],
        output='screen',
    )

    # Bridge for TF if not already bridged
    tf_bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        arguments=['/tf@tf2_msgs/msg/TFMessage[gz.msgs.Pose_V'],
        output='screen',
        parameters=[{'use_sim_time': use_sim_time}]
    )

    return LaunchDescription([
        DeclareLaunchArgument(
            'use_sim_time',
            default_value='true',
            description='Use simulation (Gazebo) clock if true'),
        container,
        tf_bridge
    ])
