import rclpy
from rclpy.node import Node
from rclpy.parameter import Parameter
from turtlesim.msg import Pose
from geometry_msgs.msg import Twist
from std_msgs.msg import Float32
import math
import signal
import sys

class Manager(Node):
    def __init__(self):
        super().__init__('manager_node')
    
        # --------- Subscribers ----------
        self.subscription_T1_ = self.create_subscription(
            Pose, '/turtle1/pose', self.pose_callback_T1, 10)
        self.subscription_T2_ = self.create_subscription(
            Pose, '/turtle2/pose', self.pose_callback_T2, 10)

        # --------- Publishers -----------
        self.publisher_T1_ = self.create_publisher(Twist, '/turtle1/cmd_vel', 10)
        self.publisher_T2_ = self.create_publisher(Twist, '/turtle2/cmd_vel', 10)
        self.publisher_Distance_ = self.create_publisher(Float32, '/Distance', 10)

        self.T1_pose_ = Pose()
        self.T2_pose_ = Pose()

        signal.signal(signal.SIGINT, self.signalHandler)

    def pose_callback_T1(self, msg):
        self.T1_pose_ = msg
        self.check_collision()

    def pose_callback_T2(self, msg):
        self.T2_pose_ = msg
        self.check_collision()

    def calculate_distance(self, pose1, pose2):
        dx = pose2.x - pose1.x
        dy = pose2.y - pose1.y
        return math.sqrt(dx * dx + dy * dy)

    def vel_callback_T1(self):
        msg1 = Twist()
        msg1.linear.x = 1.0
        msg1.linear.y = 1.0
        self.publisher_T1_.publish(msg1)

    def vel_callback_T2(self):
        msg2 = Twist()
        msg2.linear.x = -1.0
        msg2.linear.y = -1.0
        self.publisher_T2_.publish(msg2)

    def stop_turtles(self):
        msg1 = Twist()
        msg2 = Twist()
        self.publisher_T1_.publish(msg1)
        self.publisher_T2_.publish(msg2)
        self.get_logger().info("Turtles stopped due to collision or boundary.")

    def check_collision(self):
        distance = self.calculate_distance(self.T1_pose_, self.T2_pose_)
        
        distance_msg = Float32()
        distance_msg.data = distance
        self.publisher_Distance_.publish(distance_msg)

        if distance < 1.0:
            self.stop_turtles()
            self.vel_callback_T1()
            self.vel_callback_T2()

    def T1_hit_wall(self):
        if (self.T1_pose_.x <= 0.0 or self.T1_pose_.x >= self.world_width_ or
            self.T1_pose_.y <= 0.0 or self.T1_pose_.y >= self.world_height_):
            self.stop_turtles()
            self.vel_callback_T1()
            self.vel_callback_T2()

    def T2_hit_wall(self):
        if (self.T2_pose_.x <= 0.0 or self.T2_pose_.x >= self.world_width_ or
            self.T2_pose_.y <= 0.0 or self.T2_pose_.y >= self.world_height_):
            self.stop_turtles()
            self.vel_callback_T1()
            self.vel_callback_T2()

    def check_boundaries(self):
        self.T1_hit_wall()
        self.T2_hit_wall()

    def signalHandler(self, signum, frame):
        self.get_logger().info(f"Caught signal {signum}, Ctrl+C pressed!")
        self.stop_turtles() 
        sys.exit(0)

def main(args=None):
    rclpy.init(args=args)
    node = Manager()

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass

    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
