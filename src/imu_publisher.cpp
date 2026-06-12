#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <chrono>
#include <cmath>

using namespace std::chrono_literals;

class IMUPublisher : public rclcpp::Node
{
public:
  IMUPublisher() : Node("imu_publisher"), time_(0.0)
  {
    publisher_ = this->create_publisher<sensor_msgs::msg::Imu>("uav/imu", 10);
    timer_ = this->create_wall_timer(100ms, std::bind(&IMUPublisher::publish_imu, this));
    RCLCPP_INFO(this->get_logger(), "IMU Publisher started");
  }

private:
  void publish_imu()
  {
    auto msg = sensor_msgs::msg::Imu();
    msg.header.stamp = this->now();
    msg.header.frame_id = "imu_link";

    // Simulate roll/pitch/yaw as quaternion (small oscillations)
    double roll  = 0.05 * std::sin(time_);
    double pitch = 0.03 * std::cos(time_);
    double yaw   = time_ * 0.1;

    // Convert Euler to quaternion
    msg.orientation.x = std::sin(roll/2) * std::cos(pitch/2) * std::cos(yaw/2)
                       - std::cos(roll/2) * std::sin(pitch/2) * std::sin(yaw/2);
    msg.orientation.y = std::cos(roll/2) * std::sin(pitch/2) * std::cos(yaw/2)
                       + std::sin(roll/2) * std::cos(pitch/2) * std::sin(yaw/2);
    msg.orientation.z = std::cos(roll/2) * std::cos(pitch/2) * std::sin(yaw/2)
                       - std::sin(roll/2) * std::sin(pitch/2) * std::cos(yaw/2);
    msg.orientation.w = std::cos(roll/2) * std::cos(pitch/2) * std::cos(yaw/2)
                       + std::sin(roll/2) * std::sin(pitch/2) * std::sin(yaw/2);

    // Simulated angular velocity (rad/s)
    msg.angular_velocity.x = 0.01 * std::sin(time_);
    msg.angular_velocity.y = 0.01 * std::cos(time_);
    msg.angular_velocity.z = 0.1;

    // Simulated linear acceleration (m/s^2)
    msg.linear_acceleration.x = 0.1 * std::sin(time_);
    msg.linear_acceleration.y = 0.1 * std::cos(time_);
    msg.linear_acceleration.z = 9.81;

    publisher_->publish(msg);
    RCLCPP_INFO(this->get_logger(), "IMU -> Roll: %.3f  Pitch: %.3f  Yaw: %.3f",
      roll, pitch, yaw);

    time_ += 0.1;
  }

  rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  double time_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<IMUPublisher>());
  rclcpp::shutdown();
  return 0;
}
