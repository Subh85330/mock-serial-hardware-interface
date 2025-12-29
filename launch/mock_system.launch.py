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
            'two_joint.urdf.xacro'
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

    # Auto-spawn joint_state_broadcaster
    joint_state_broadcaster_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster'],
        output='screen'
    )

    # Auto-spawn joint position controller
    joint_position_controller_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_position_controller'],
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
                'RR_joint_robot.rviz'
            ])
        ],
        output='screen'
    )

    return LaunchDescription([
        ros2_control_node,
        robot_state_publisher,
        joint_state_broadcaster_spawner,
        joint_position_controller_spawner,
        rviz
    ])
