<div align="center">

<img src="assets/thesis_banner.jpg" alt="THESISxLAB — Astro-BOT Autonomous Mobile Robot Navigation" width="100%" />

</div>

<table>
  <tr>
    <td width="33%" align="center">
      <img src="assets/astrobot_hardware.jpg" alt="Astro-BOT Embedded Electronics and Sensor Stack" width="100%" /><br/>
      <sub><b>Hardware &amp; Avionics</b> · Arduino DUE · Encoders · IMU</sub>
    </td>
    <td width="33%" align="center">
      <img src="assets/gazebo_drl.jpg" alt="Gazebo Deep Reinforcement Learning Simulation" width="100%" /><br/>
      <sub><b>Deep RL (Gazebo)</b> · Velodyne LiDAR · TD3 / A3C</sub>
    </td>
    <td width="33%" align="center">
      <img src="assets/rviz_slam_nav.jpg" alt="RViz GMapping SLAM and Costmap Navigation" width="100%" /><br/>
      <sub><b>SLAM &amp; Navigation</b> · GMapping · AMCL · DWA</sub>
    </td>
  </tr>
</table>

---

## Overview

End-to-end autonomous mobile robot platform built on an **NVIDIA Jetson Xavier NX (8 GB)** and **Arduino DUE** with **RPLiDAR S1**, wheel encoders, and an IMU — combining **GMapping SLAM**, **AMCL localization**, **DWA planning**, and **Deep Reinforcement Learning (TD3 / A3C)** in Gazebo simulation and indoor/outdoor real-world trials.

- **Supervisor:** Khim Saokun
- **Team:** Eang Sokheang, Leavchum Socheata, Reun Keary

---

## Repository Structure

```text
THESISxLAB/
├── ROS_NAV/                  # ROS Noetic SLAM (GMapping), AMCL & DWA Navigation
│   ├── astrobot_ws/src/      # Robot URDF/meshes, bringup, controller, slam, navigation & maps
│   ├── outdoor_config/       # Outdoor-tuned costmaps, DWA params, launch & controller overrides
│   └── COMMANDS.txt          # Quick ROS launch commands
├── DRL_NAV/                  # Deep Reinforcement Learning Navigation (ROS Noetic + PyTorch)
│   ├── astrobot_ai/src/      # Gazebo simulation & Velodyne sensor environment
│   ├── rl_agent/             # PyTorch RL training, replay buffer, evaluation scripts & weights
│   └── Command/              # Training & simulation run notes
└── FIRMWARE/                 # Embedded Microcontroller Firmware (Arduino DUE / ROS Serial)
    ├── ASTROBOT_DUE/         # Mecanum inverse kinematics, encoder, IMU & motor control
    ├── ROS_ARDUINO/          # ROS serial PID & differential inverse kinematics
    ├── TWO_WHEEL_ROS/        # 2-wheel ROS serial driver
    ├── KINEMATIC_CTRL/       # Hardware kinematic motor controller
    └── SERIAL_UTILS/         # Embedded serial string-parsing utilities
```

---

## Quick Start (ROS Noetic / Ubuntu 20.04)

```bash
# 1. Build SLAM & Navigation workspace
cd ROS_NAV/astrobot_ws
catkin_make
source devel/setup.bash
roslaunch astrobot_navigation astrobot_navigation.launch

# 2. Run Deep RL Gazebo Simulation & Training
cd DRL_NAV/astrobot_ai
catkin_make_isolated
source devel_isolated/setup.bash
python3 ../rl_agent/train_velodyne_td3.py
```

---

## License

Released under the [MIT License](LICENSE). Third-party ROS packages (`slam_gmapping`, `openslam_gmapping`, `rplidar_ros`, `velodyne_simulator`, `teleop_twist_keyboard_cpp`) retain their respective upstream licenses.
