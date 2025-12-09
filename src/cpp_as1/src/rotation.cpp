#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "geometry_msgs/msg/twist.hpp"

class rotation : public rclcpp::Node
{
public:
    rotation() : Node("rotation") {
        //------- subscriber -------
        subscription_ = this->create_subscription<std_msgs::msg::Bool>("Bool_rotation", 
            10, std::bind(&rotation::state_callback, this, std::placeholders::_1));
        //------------------------------

        //------- publishers -------
        publisher_T1_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        publisher_T2_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle2/cmd_vel", 10);
        //------------------------------
    }

private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_T1_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_T2_;
    rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr subscription_;
    
    geometry_msgs::msg::Twist msg11;
    geometry_msgs::msg::Twist msg22;

    void rotate_T1_T2() {
        msg11.angular.z = 1.0;  
        msg22.angular.z = 1.0;
        publisher_T1_->publish(msg11);
        publisher_T2_->publish(msg22);
        
        RCLCPP_INFO(this->get_logger(), "Rotation started: T1 and T2 are rotating.");
    }

    void no_rotation() {
        msg11.angular.z = 0.0; 
        msg22.angular.z = 0.0;
        publisher_T1_->publish(msg11);
        publisher_T2_->publish(msg22);
    
        RCLCPP_INFO(this->get_logger(), "Rotation stopped: T1 and T2 are not rotating.");
    }

    void state_callback(const std_msgs::msg::Bool::SharedPtr msg) {
        if (!msg->data) {
            no_rotation();  
        } else {
            rotate_T1_T2(); 
        }
    }
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<rotation>());
    rclcpp::shutdown();
    return 0;
}
