# Mock Serial ros2_control Hardware Interface

This package implements a **custom `ros2_control` hardware interface** for a
**single-joint robot** that communicates with a **mock serial motor driver**.
The system integrates with standard ROS 2 controllers and can be visualized in RViz2.

<p align="center">
  <img src="assets/images/mock_driver.gif" width="80%">
</p>

---

## Prerequisites

### Operating System
- Ubuntu 22.04 (ROS 2 Humble)

### Required ROS Packages

```bash
sudo apt update
sudo apt install \
  ros-humble-ros2-control \
  ros-humble-ros2-controllers \
  ros-humble-controller-manager \
  ros-humble-joint-state-broadcaster \
  ros-humble-joint-trajectory-controller \
  ros-humble-xacro \
  ros-humble-rviz2
```


## Workspace Setup
Create a ROS 2 workspace if you don’t already have one:
```bash
mkdir -p ~/ros_ws2/src
cd ~/ros_ws2/src
```
Clone or copy this package into the src directory:
```bash
cd ~/ros_ws2/src
git clone https://github.com/Subh85330/mock-serial-hardware-interface.git
```
## Build Instructions
Source your ROS 2 environment:
```bash
source /opt/ros/humble/setup.bash
```
Build the package:
```bash
cd ~/ros_ws2
colcon build --packages-select mock_serial_hardware
```
Source the workspace:
```bash
source install/setup.bash
```

## Launching the System
Launch the ros2_control system, robot_state_publisher, and RViz:
```bash
ros2 launch mock_serial_hardware mock_system.launch.py
```
You should see:  
  ros2_control_node running  
  Hardware interface initialized and activated  
  Configured and activated joint_state_broadcaster  
  Configured and activated joint_position_controller  
  RViz window opened  
<p align="center">
  <img src="assets/images/ros2_launch_cmd.png" width="80%" height="80%">
</p>

<p align="center">
  <img src="assets/images/rviz2.png" width="80%" height="80%">
</p>

## Sending a Command
Move the joint using a trajectory command:
```bash
ros2 topic pub /joint_position_controller/joint_trajectory \
trajectory_msgs/msg/JointTrajectory "
joint_names: ['joint1']
points:
- positions: [1.0]
  time_from_start: {sec: 2}
"
```
## RViz2 Visualization Setting already saved and automatically launches with the launch file
Set Fixed Frame to base  
Added RobotModel and set description robot_description  
Added TF  
