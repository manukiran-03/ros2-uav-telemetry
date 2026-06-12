# UAV Telemetry Monitor - ROS2 (Jazzy) C++

A ROS2 C++ multi-node UAV telemetry system simulating real-time GPS and IMU data fusion.

## Nodes

| Node | Topic | Message Type | Rate |
|------|-------|-------------|------|
| gps_publisher | /uav/gps | sensor_msgs/NavSatFix | 2 Hz |
| imu_publisher | /uav/imu | sensor_msgs/Imu | 10 Hz |
| telemetry_monitor | subscribes to both | - | event-driven |

## What it demonstrates

- ROS2 publisher/subscriber pattern in C++
- Real sensor message types used in production drone stacks
- Quaternion to Euler angle conversion (roll/pitch/yaw)
- Simulated GPS flight path over Bengaluru (lat/lon/alt)
- Multi-node data fusion and real-time telemetry dashboard

## Build and Run

    cd ~/uav_ws && colcon build
    source ~/uav_ws/install/setup.bash
    ros2 run uav_telemetry gps_publisher
    ros2 run uav_telemetry imu_publisher
    ros2 run uav_telemetry telemetry_monitor

## Author

Manu Kiran - DGCA Certified Remote Pilot | AI/ML Engineer
