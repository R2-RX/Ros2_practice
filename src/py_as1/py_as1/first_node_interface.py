import rclpy
from rclpy.node import Node
from std_msgs.msg import Bool
from geometry_msgs.msg import Twist
import time
import signal

class Interface(Node):
    def __init__(self):
        super().__init__('first_node_interface')

        self.publish_duration = 1
        self.start_time = time.time()
        
        self.publisher_bool = self.create_publisher(Bool, '/Bool_rotation', 10)
        self.publisher_T1 = self.create_publisher(Twist, '/turtle1/cmd_vel', 10)
        self.publisher_T2 = self.create_publisher(Twist, '/turtle2/cmd_vel', 10)
        
        self.timer = self.create_timer(0.1, self.timer_callback)
        
        signal.signal(signal.SIGINT, self.signal_handler)

        self.input_message = ""
        self.rotate_state = Bool()
        self.speed = 0
        self.input_received = False
        self.msg1 = Twist()
        self.msg2 = Twist()

    def signal_handler(self, signum, frame):
        print(f"\nCaught signal {signum}, Ctrl+C pressed!")
        rclpy.shutdown()
        exit(0)

    def rotation_off(self):
        self.rotate_state.data = False
        self.publisher_bool.publish(self.rotate_state)

    def rotation_on(self):
        self.rotate_state.data = True
        self.publisher_bool.publish(self.rotate_state)

    def reset(self):
        self.speed = 0
        self.input_message = ""
        self.input_received = False

    def get_user_input(self):
        self.input_message = input("Please choose your turtle by typing T1 or T2 (or 'exit' to stop): ").strip().upper()

        if self.input_message == "exit":
            rclpy.shutdown()
            exit(0)

        if self.input_message not in ["T1", "T2"]:
            print("Invalid input! Please choose T1 or T2.\n")
            return

        try:
            speed_str = input("Enter a number up to 30 to choose the speed for your turtle (or 'exit' to stop): ").strip()
            if speed_str == "exit":
                rclpy.shutdown()
                exit(0)
            self.speed = float(speed_str)
        except ValueError:
            print("Invalid speed input! Please enter a valid number between 0 and 30.\n")
            return

        self.input_received = True
        self.start_time = time.time()

    def timer_callback(self):
        if not self.input_received:
            self.get_user_input()

        elapsed_time = time.time() - self.start_time

        if elapsed_time < self.publish_duration:
            self.rotation_off()

            if self.input_message == "T1":
                self.msg1.linear.x = float(self.speed)
                self.msg1.linear.y = float(self.speed)
                self.publisher_T1.publish(self.msg1)
                self.get_logger().info(f"Publishing to turtle: '{self.input_message}' with speed of '{self.speed}'")

            if self.input_message == "T2":
                self.msg2.linear.x = float(self.speed)
                self.msg2.linear.y = float(self.speed)
                self.publisher_T2.publish(self.msg2)
                self.get_logger().info(f"Publishing to turtle: '{self.input_message}' with speed of '{self.speed}'")
        else:
            print("Publishing completed for 1 second...\n")
            self.reset()
            self.rotation_on()

def main(args=None):
    rclpy.init(args=args)
    node = Interface()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == '__main__':
    main()
