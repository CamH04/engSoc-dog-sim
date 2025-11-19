#include <chrono>
#include <vector>
#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64_multi_array.hpp"

using namespace std::chrono_literals;

class WalkingGaitController : public rclcpp::Node{
public:
    WalkingGaitController() : Node("walking_gait_controller"){
        publisher_ = this->create_publisher<std_msgs::msg::Float64MultiArray>(
            "/effort_controllers/commands", 10);
        timer_ = this->create_wall_timer(
            10ms, std::bind(&WalkingGaitController::update, this));
        start_time_ = now();
    }

private:
    rclcpp::Time start_time_;
    rclcpp::Publisher<std_msgs::msg::Float64MultiArray>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;

    // Leg joint order
    // 0: FL hip
    // 1: FL knee
    // 2: FR hip
    // 3: FR knee
    // 4: BL hip
    // 5: BL knee
    // 6: BR hip
    // 7: BR knee

    void update(){
        double t = (now() - start_time_).seconds();

        double phase = 2.0 * M_PI * 0.5 * t;  // 0.5 hz walk freq
        double swing = 0.5 * std::sin(phase);
        double stance = -0.5 * std::sin(phase);

        std_msgs::msg::Float64MultiArray msg;
        msg.data.resize(8);

        double swing_A = swing;
        double swing_B = -swing;

        msg.data[0] = 0.15 * swing_A;  // FL hip
        msg.data[2] = 0.15 * swing_B;  // FR hip
        msg.data[4] = 0.15 * swing_B;  // BL hip
        msg.data[6] = 0.15 * swing_A;  // BR hip

        msg.data[1] = -1.5 * swing_A;  // FL knee
        msg.data[3] = -1.5 * swing_B;  // FR knee
        msg.data[5] = -1.5 * swing_B;  // BL knee
        msg.data[7] = -1.5 * swing_A;  // BR knee

        publisher_->publish(msg);
    }
};

int main(int argc, char **argv){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<WalkingGaitController>());
    rclcpp::shutdown();
    return 0;
}

