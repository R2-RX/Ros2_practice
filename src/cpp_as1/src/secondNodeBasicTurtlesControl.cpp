#include <memory>
#include <iostream>
#include <cmath>
#include <csignal>
#include <cstdlib>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "std_msgs/msg/float32.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim/msg/pose.hpp"

class Manager : public rclcpp::Node
{
public:
    Manager() : Node("manager_node") {

        //------- subscriber ----------
        subscription_T1_ = this->create_subscription<turtlesim::msg::Pose>("/turtle1/pose", 
            10, std::bind(&Manager::pose_callback_T1, this, std::placeholders::_1));

        subscription_T2_ = this->create_subscription<turtlesim::msg::Pose>("/turtle2/pose", 
            10, std::bind(&Manager::pose_callback_T2, this, std::placeholders::_1));
        //------------------------------

        //------- publishers -------
        publisher_T1_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        publisher_T2_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle2/cmd_vel", 10);
        publisher_Distance_ = this->create_publisher<std_msgs::msg::Float32>("/Distance", 10);
        //------------------------------

        signal(SIGINT, signalHandler);
    }

private:
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscription_T1_;
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscription_T2_;
    //-----------------------------------------------------------------------
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_T1_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_T2_;
    rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr publisher_Distance_;

    turtlesim::msg::Pose T1_pose_;
    turtlesim::msg::Pose T2_pose_;

    geometry_msgs::msg::Twist msg1;
    geometry_msgs::msg::Twist msg2;

    void pose_callback_T1(const turtlesim::msg::Pose::SharedPtr msg) {
        T1_pose_ = *msg;
        check_collision();
    }

    void pose_callback_T2(const turtlesim::msg::Pose::SharedPtr msg) {
        T2_pose_ = *msg;
        check_collision();
    }

    double calculate_distance(const turtlesim::msg::Pose &pose1, const turtlesim::msg::Pose &pose2) {
        double dx = pose2.x - pose1.x;
        double dy = pose2.y - pose1.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    void vel_callback_T1() {
        msg1.linear.x = 1.0;
        msg1.linear.y = 1.0;
        publisher_T1_->publish(msg1);
    }

    void vel_callback_T2() {
        msg2.linear.x = -1.0;
        msg2.linear.y = -1.0;
        publisher_T2_->publish(msg2);
    }

    void stop_turtles() {
        msg1.linear.x = 0.0;
        msg1.linear.y = 0.0;
        msg2.linear.x = 0.0;
        msg2.linear.y = 0.0;
        publisher_T1_->publish(msg1);
        publisher_T2_->publish(msg2);
        RCLCPP_INFO(this->get_logger(), "Turtles stopped due to collision or boundary.");
    }

    void check_collision() {
        double distance = calculate_distance(T1_pose_, T2_pose_);
        std_msgs::msg::Float32 distance_msg;
        distance_msg.data = distance;

        publisher_Distance_->publish(distance_msg);

        if (distance < 2.0) {
            stop_turtles();
            vel_callback_T1();
            vel_callback_T2();
        }
    }

    void T1_hit_wall() {
        if (T1_pose_.x <= 1.0 || T1_pose_.x >= 10 || T1_pose_.y <= 1.0 || T1_pose_.y >= 10) {
            stop_turtles();
        }
    }

    void T2_hit_wall() {
        if (T2_pose_.x <= 1.0 || T2_pose_.x >= 10 || T2_pose_.y <= 1.0 || T2_pose_.y >= 10) {
            stop_turtles();
        }
    }

    void check_boundaries() {
        T1_hit_wall();
        T2_hit_wall();
    }

    static void signalHandler(int signum) {
        std::cout << "\nCaught signal " << signum << ", Ctrl+C pressed!" << std::endl;
        exit(0);
    }
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Manager>());
    rclcpp::shutdown();
    return 0;
}
