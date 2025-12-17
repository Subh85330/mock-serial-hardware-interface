from launch import LaunchDescription
from launch_ros.actions import Node
from launch.substitutions import Command, PathJoinSubstitution
from launch_ros.substitutions import FindPackageShare

def generate_launch_description():

    robot_description = Command([
        'xacro ',
        PathJoinSubstitution([
            FindPackageShare('mock_serial_hardware'),
            'urdf',
            'single_joint.urdf.xacro'
        ])
    ])

    ros2_control_node = Node(
        package='controller_manager',
        executable='ros2_control_node',
        parameters=[
            {'robot_description': robot_description},
            PathJoinSubstitution([
                FindPackageShare('mock_serial_hardware'),
                'config',
                'controllers.yaml'
            ])
        ],
        output='screen'
    )

    robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        parameters=[{'robot_description': robot_description}],
        output='screen'
    )

    rviz = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        output='screen'
    )

    rviz = Node(
        package='rviz2',
        executable='rviz2',
        arguments=[
            '-d',
            PathJoinSubstitution([
                FindPackageShare('mock_serial_hardware'),
                'rviz',
                'robot.rviz'
            ])
        ],
        output='screen'
    )


    return LaunchDescription([
        ros2_control_node,
        robot_state_publisher,
        rviz
    ])





















# from launch import LaunchDescription
# from launch_ros.actions import Node
# from launch.substitutions import Command, PathJoinSubstitution
# from launch_ros.substitutions import FindPackageShare

# def generate_launch_description():

#     robot_description = Command([
#         'xacro ',
#         PathJoinSubstitution([
#             FindPackageShare('mock_serial_hardware'),
#             'urdf',
#             'single_joint.urdf.xacro'
#         ])
#     ])

#     return LaunchDescription([
#         Node(
#             package='controller_manager',
#             executable='ros2_control_node',
#             parameters=[
#                 {'robot_description': robot_description},
#                 PathJoinSubstitution([
#                     FindPackageShare('mock_serial_hardware'),
#                     'config',
#                     'controllers.yaml'
#                 ])
#             ],
#             output='screen'
#         )
#     ])
