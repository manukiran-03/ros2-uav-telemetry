#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/nav_sat_fix.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <cmath>

class TelemetryMonitor : public rclcpp::Node
{
public:
  TelemetryMonitor() : Node("telemetry_monitor")
  {
    gps_sub_ = this->create_subscription<sensor_msgs::msg::NavSatFix>(
      "uav/gps", 10,
      std::bind(&TelemetryMonitor::gps_callback, this, std::placeholders::_1));

    imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
      "uav/imu", 10,
      std::bind(&TelemetryMonitor::imu_callback, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "Telemetry Monitor started — awaiting data...");
  }

private:
  void gps_callback(const sensor_msgs::msg::NavSatFix::SharedPtr msg)
  {
    lat_ = msg->latitude;
    lon_ = msg->longitude;
    alt_ = msg->altitude;
    gps_received_ = true;
    print_telemetry();
  }

  void imu_callback(const sensor_msgs::msg::Imu::SharedPtr msg)
  {
    // Extract roll/pitch/yaw from quaternion
    double x = msg->orientation.x;
    double y = msg->orientation.y;
    double z = msg->orientation.z;
    double w = msg->orientation.w;

    roll_  = std::atan2(2*(w*x + y*z), 1 - 2*(x*x + y*y)) * 180.0 / M_PI;
    pitch_ = std::asin(2*(w*y - z*x))                      * 180.0 / M_PI;
    yaw_   = std::atan2(2*(w*z + x*y), 1 - 2*(y*y + z*z)) * 180.0 / M_PI;
    imu_received_ = true;
  }

  void print_telemetry()
  {
    if (!gps_received_ || !imu_received_) return;

    RCLCPP_INFO(this->get_logger(),
      "\n========== UAV TELEMETRY ==========\n"
      "  GPS  | Lat: %.6f  Lon: %.6f  Alt: %.1f m\n"
      "  IMU  | Roll: %.2f°  Pitch: %.2f°  Yaw: %.2f°\n"
      "===================================",
      lat_, lon_, alt_, roll_, pitch_, yaw_);
  }

  rclcpp::Subscription<sensor_msgs::msg::NavSatFix>::SharedPtr gps_sub_;
  rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;

  double lat_ = 0, lon_ = 0, alt_ = 0;
  double roll_ = 0, pitch_ = 0, yaw_ = 0;
  bool gps_received_ = false, imu_received_ = false;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TelemetryMonitor>());
  rclcpp::shutdown();
  return 0;
}
