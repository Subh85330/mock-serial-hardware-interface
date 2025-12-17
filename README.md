# Mock Serial ros2_control Hardware Interface

This package implements a **custom `ros2_control` hardware interface** for a
**single-joint robot** that communicates with a **mock serial motor driver**.
It is intended for development, testing, and interview-style demonstrations
when physical hardware is not available.

The system integrates with standard ROS 2 controllers and can be visualized in RViz.

---

## Features

- Custom `hardware_interface::SystemInterface`
- Mock serial motor driver implemented in C++
- Byte-level command/feedback simulation
- Compatible with standard ROS 2 controllers
- Supports RViz visualization
- Designed for ROS 2 Humble and Jazzy

---

## Prerequisites

### Operating System
- Ubuntu 22.04 (ROS 2 Humble)
- Ubuntu 24.04 (ROS 2 Jazzy)

### ROS 2 Installation
Install ROS 2 following the official instructions:

- Humble: https://docs.ros.org/en/humble/Installation.html  
- Jazzy: https://docs.ros.org/en/jazzy/Installation.html  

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
