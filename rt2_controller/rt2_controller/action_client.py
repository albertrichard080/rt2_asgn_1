import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient
from geometry_msgs.msg import Pose2D
from rt2_interfaces.action import MoveToPose

class MoveClient(Node):
    def __init__(self):
        super().__init__('move_client')

        self.client = ActionClient(self, MoveToPose, 'move_to_pose')

        self.subscription = self.create_subscription(
            Pose2D,
            '/user_goal',
            self.goal_callback,
            10
        )

    def goal_callback(self, msg):
        goal_msg = MoveToPose.Goal()
        goal_msg.x = msg.x
        goal_msg.y = msg.y
        goal_msg.theta = msg.theta

        self.client.wait_for_server()
        self.client.send_goal_async(goal_msg)

def main():
    rclpy.init()
    node = MoveClient()
    rclpy.spin(node)
