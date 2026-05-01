import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer
from geometry_msgs.msg import Twist
from nav_msgs.msg import Odometry
from rt2_interfaces.action import MoveToPose
import math

class MoveServer(Node):
    def __init__(self):
        super().__init__('move_server')

        self.server = ActionServer(
            self,
            MoveToPose,
            'move_to_pose',
            self.execute_callback
        )

        self.cmd_pub = self.create_publisher(Twist, '/cmd_vel', 10)
        self.odom_sub = self.create_subscription(
            Odometry,
            '/odom',
            self.odom_callback,
            10
        )

        self.current_x = 0.0
        self.current_y = 0.0

    def odom_callback(self, msg):
        self.current_x = msg.pose.pose.position.x
        self.current_y = msg.pose.pose.position.y

    async def execute_callback(self, goal_handle):
        goal = goal_handle.request
        target_x = goal.x
        target_y = goal.y

        self.get_logger().info(f"Moving to {target_x}, {target_y}")

        while True:
            dx = target_x - self.current_x
            dy = target_y - self.current_y
            distance = math.sqrt(dx*dx + dy*dy)

            if distance < 0.1:
                break

            cmd = Twist()
            cmd.linear.x = 0.5 * distance
            cmd.angular.z = 0.0

            self.cmd_pub.publish(cmd)
            rclpy.spin_once(self, timeout_sec=0.1)

        self.cmd_pub.publish(Twist())

        goal_handle.succeed()

        result = MoveToPose.Result()
        result.success = True
        return result

def main():
    rclpy.init()
    node = MoveServer()
    rclpy.spin(node)
