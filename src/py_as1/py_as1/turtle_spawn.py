#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from turtlesim.srv import Spawn

class SimpleSpawner(Node):
    def __init__(self):
        super().__init__('simple_spawner')
        self.spawn_client = self.create_client(Spawn, '/spawn')

        # Wait for the spawn service to be available
        attempts = 0
        while not self.spawn_client.wait_for_service(timeout_sec=1.0) and attempts < 10:
            attempts += 1
            self.get_logger().info("Waiting for /spawn service...")

        if attempts == 10:
            self.get_logger().error("Failed to find /spawn service after 10 attempts.")
            return  # Exit early if the service is not available

        # Request to spawn turtle
        req = Spawn.Request()
        req.x = 7.0
        req.y = 7.0
        req.theta = 0.0
        req.name = "turtle2"  # You could modify this to avoid conflicts (e.g., generate a unique name)

        future = self.spawn_client.call_async(req)
        future.add_done_callback(self.spawn_callback)

    def spawn_callback(self, future):
        try:
            response = future.result()
            if response:
                self.get_logger().info(f"Successfully spawned turtle: {response.name}")
            else:
                self.get_logger().error("Spawn failed: No response received.")
        except Exception as e:
            self.get_logger().error(f"Error during spawn: {e}")

def main(args=None):
    rclpy.init(args=args)
    node = SimpleSpawner()
    if node.spawn_client.wait_for_service(timeout_sec=1.0):  # Ensure service is still available before spinning
        rclpy.spin(node)
    else:
        node.get_logger().error("Service /spawn not available. Exiting...")
    node.destroy_node()
    rclpy.shutdown()

if __name__ == "__main__":
    main()
