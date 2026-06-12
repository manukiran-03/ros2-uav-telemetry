cmake_minimum_required(VERSION 3.8)
project(uav_telemetry)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)

# GPS Publisher
add_executable(gps_publisher src/gps_publisher.cpp)
ament_target_dependencies(gps_publisher rclcpp std_msgs sensor_msgs)

# IMU Publisher
add_executable(imu_publisher src/imu_publisher.cpp)
ament_target_dependencies(imu_publisher rclcpp std_msgs sensor_msgs)

# Telemetry Monitor
add_executable(telemetry_monitor src/telemetry_monitor.cpp)
ament_target_dependencies(telemetry_monitor rclcpp std_msgs sensor_msgs geometry_msgs)

install(TARGETS
  gps_publisher
  imu_publisher
  telemetry_monitor
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
