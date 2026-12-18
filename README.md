<div align="center">

<img src="assets/thesis_banner.jpg" alt="THESISxLAB — Astro-BOT Autonomous Mobile Robot Navigation" width="100%" />

</div>

<table>
  <tr>
    <td width="50%" align="center">
      <img src="assets/astrobot_hardware.jpg" alt="Astro-BOT Embedded Electronics and Sensor Stack" width="100%" /><br/>
      <sub><b>Hardware &amp; Avionics</b> · Arduino DUE · Encoders · IMU</sub>
    </td>
    <td width="50%" align="center">
      <img src="assets/rviz_slam_nav.jpg" alt="RViz GMapping SLAM and Costmap Navigation" width="100%" /><br/>
      <sub><b>SLAM &amp; Navigation</b> · GMapping · AMCL · DWA</sub>
    </td>
  </tr>
</table>

---

## Overview

End-to-end autonomous mobile robot platform built on an **NVIDIA Jetson Xavier NX (8 GB)** and **Arduino DUE** with **RPLiDAR S1**, wheel encoders, and an IMU — combining **GMapping SLAM**, **AMCL localization**, and **DWA navigation** in indoor and outdoor real-world trials.

- **Supervisor:** Khim Saokun
- **Team:** Eang Sokheang, Leavchum Socheata, Reun Keary

---

## Repository Structure

```text
THESISxLAB/
├── ROS_NAV/                              # ROS Noetic SLAM (GMapping), AMCL & DWA Navigation
│   ├── astrobot_ws/src/                  # Robot URDF/meshes, bringup, controller, slam, navigation & maps
│   ├── outdoor_config/                   # Outdoor-tuned costmaps, DWA params, launch & controller overrides
│   └── COMMANDS.txt                      # Quick ROS launch commands
└── FIRMWARE/                             # Embedded Microcontroller Firmware (Arduino DUE / ROS Serial)
    └── ROS_ARDUINO/
        ├── 2_wheels_arduino_ros/         # ROS serial differential PID motor controller (115200 baud)
        └── InversKinematic_arduino_ros/  # ROS serial 4-wheel inverse kinematics controller (115200 baud)
```

---

## Quick Start (ROS Noetic / Ubuntu 20.04)

```bash
# 1. Build SLAM & Navigation workspace
cd ROS_NAV/astrobot_ws
catkin_make
source devel/setup.bash

# 2. Bring up robot hardware (URDF, rosserial Arduino DUE, controller, RPLiDAR S1)
roslaunch astrobot_bringup robot_bringup.launch

# 3. Run GMapping SLAM (mapping) or AMCL + DWA navigation
roslaunch astrobot_slam astrobot_slam.launch
roslaunch astrobot_navigation astrobot_navigation.launch
```

---

## License

Released under the [MIT License](LICENSE). Third-party ROS packages (`slam_gmapping`, `openslam_gmapping`, `rplidar_ros`, `teleop_twist_keyboard_cpp`) retain their respective upstream licenses.
