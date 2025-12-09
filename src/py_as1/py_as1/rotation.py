import rclpy
from rclpy.node import Node
from std_msgs.msg import Bool
from geometry_msgs.msg import Twist

class Rotation(Node):
    def __init__(self):
        super().__init__('rotation')
        self.subscription = self.create_subscription(Bool,'Bool_rotation',
            self.state_callback,
            10)

        self.publisher_T1 = self.create_publisher(Twist, '/turtle1/cmd_vel', 10)
        self.publisher_T2 = self.create_publisher(Twist, '/turtle2/cmd_vel', 10)

        self.msg1 = Twist()
        self.msg2 = Twist()

    def rotate_T1_T2(self):
        self.msg1.angular.z = 1.0
        self.msg2.angular.z = 1.0
        self.publisher_T1.publish(self.msg1)
        self.publisher_T2.publish(self.msg2)

        self.get_logger().info('Rotation started: T1 and T2 are rotating.')

    def no_rotation(self):
        self.msg1.angular.z = 0.0
        self.msg2.angular.z = 0.0
        self.publisher_T1.publish(self.msg1)
        self.publisher_T2.publish(self.msg2)

        self.get_logger().info('Rotation stopped: T1 and T2 are not rotating.')

    def state_callback(self, msg):
        if not msg.data:
            self.no_rotation()
        else:
            self.rotate_T1_T2()

def main(args=None):
    rclpy.init(args=args)
    node = Rotation()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == '__main__':
    main()
