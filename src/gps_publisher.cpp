#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/nav_sat_fix.hpp>
#include <chrono>
#include <cmath>

using namespace std::chrono_literals;

class GPSPublisher : public rclcpp::Node
{
public:
  GPSPublisher() : Node("gps_publisher"), time_(0.0)
  {
    publisher_ = this->create_publisher<sensor_msgs::msg::NavSatFix>("uav/gps", 10);
    timer_ = this->create_wall_timer(500ms, std::bind(&GPSPublisher::publish_gps, this));
    RCLCPP_INFO(this->get_logger(), "GPS Publisher started");
  }

private:
  void publish_gps()
  {
    auto msg = sensor_msgs::msg::NavSatFix();
    msg.header.stamp = this->now();
    msg.header.frame_id = "gps_link";

    // Simulate UAV flying a circular path over Bengaluru
    msg.latitude  = 12.9716 + 0.001 * std::sin(time_);
    msg.longitude = 77.5946 + 0.001 * std::cos(time_);
    msg.altitude  = 100.0 + 10.0 * std::sin(time_ * 0.5);

    msg.status.status = sensor_msgs::msg::NavSatStatus::STATUS_FIX;
    msg.position_covariance_type =
      sensor_msgs::msg::NavSatFix::COVARIANCE_TYPE_UNKNOWN;

    publisher_->publish(msg);
    RCLCPP_INFO(this->get_logger(), "GPS -> Lat: %.6f  Lon: %.6f  Alt: %.1fm",
      msg.latitude, msg.longitude, msg.altitude);

    time_ += 0.1;
  }

  rclcpp::Publisher<sensor_msgs::msg::NavSatFix>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  double time_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<GPSPublisher>());
  rclcpp::shutdown();
  return 0;
}
