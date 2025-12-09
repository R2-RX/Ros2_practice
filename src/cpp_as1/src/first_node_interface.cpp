#include <chrono>
#include <memory>
#include <iostream>
#include <csignal>
#include <cstdlib>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_msgs/msg/int32.hpp" 
#include "std_msgs/msg/bool.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

class Interface : public rclcpp::Node
{
public:
    Interface()
    : Node("first_node_interface"),
      publish_duration_(1),  // for 1 second
      start_time_(std::chrono::steady_clock::now())  
    {
        //------- publishers -------
        publisher_Bool_ = this->create_publisher<std_msgs::msg::Bool>("/Bool_rotation", 10);
        publisher_T1_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        publisher_T2_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle2/cmd_vel", 10);

        //------------------------------
        timer_ = this->create_wall_timer(10ms, std::bind(&Interface::timer_callback, this));
        signal(SIGINT, signalHandler);
    }

private:

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_T1_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_T2_;
    rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr publisher_Bool_;
    rclcpp::TimerBase::SharedPtr timer_;

    std::string input_message_;
    std_msgs::msg::Bool rotate_state_ ;
    int speed_= 0;
    std::chrono::steady_clock::time_point start_time_; 
    int publish_duration_;  
    bool input_received_ = false;
    geometry_msgs::msg::Twist msg1;
    geometry_msgs::msg::Twist msg2;

    static void signalHandler(int signum) {
        std::cout << "\nCaught signal " << signum << ", Ctrl+C pressed!" << std::endl;
        exit(0);
    }

    void rotation_off() {
        rotate_state_.data = false;
        publisher_Bool_->publish(rotate_state_); 
    }

    void rotation_on() {
        rotate_state_.data = true;  
        publisher_Bool_->publish(rotate_state_); 
    }

    void reset() {
    speed_ = 0;
    input_message_ = " ";
    input_received_ = false;
    }

    void get_user_input() {
        std::cout << "Please choose your turtle by typing T1 or T2 (or 'exit' to stop): ";
        std::getline(std::cin, input_message_);
        std::transform(input_message_.begin(), input_message_.end(), input_message_.begin(), ::toupper);

        if (input_message_ == "exit") {
            rclcpp::shutdown();
            exit(0);
        }
        if (input_message_ != "T1" && input_message_ != "T2") {
            std::cout << "Invalid input! Please choose T1 or T2.\n";
            return;
        }

        std::cout << "Enter a number up to 30 to choose the speed for your turtle (or 'exit' to stop): ";
        std::string speed_str;
        std::getline(std::cin, speed_str);

        if (speed_str == "exit") {
            rclcpp::shutdown();
            exit(0);
        } 

        try {
            speed_ = std::stoi(speed_str);
        } catch (const std::invalid_argument& e) {
            std::cout << "Invalid speed input! Please enter a valid number between 0 and 30.\n";
            return;
        }
        input_received_ = true;
        start_time_ = std::chrono::steady_clock::now();
    }

    void timer_callback() {
        if (!input_received_) {
            get_user_input();
        }

        std::chrono::steady_clock::time_point current_time = std::chrono::steady_clock::now();
        std::chrono::seconds elapsed_time = std::chrono::duration_cast<std::chrono::seconds>(current_time - start_time_);

        if (elapsed_time.count() < publish_duration_) {

            rotation_off();
            
            if (input_message_ == "T1") {
                msg1.linear.x = speed_;
                msg1.linear.y = speed_;
                publisher_T1_->publish(msg1);
                RCLCPP_INFO(this->get_logger(), "Publishing to turtle: '%s' with speed of '%d'", input_message_.c_str(), speed_);
            }

            if (input_message_ == "T2") {
                msg2.linear.x = speed_;
                msg2.linear.y = speed_;
                publisher_T2_->publish(msg2);
                RCLCPP_INFO(this->get_logger(), "Publishing to turtle: '%s' with speed of '%d'", input_message_.c_str(), speed_);
            }            
        } else {
            std::cout << "Publishing completed for 1 second...\n";
            reset();
            rotation_on();
        }
    }
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Interface>());
    rclcpp::shutdown();
    return 0;
}
