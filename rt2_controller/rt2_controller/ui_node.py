import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Pose2D

class UINode(Node):
    def __init__(self):
        super().__init__('ui_node')
        self.publisher = self.create_publisher(Pose2D, '/user_goal', 10)

    def run(self):
        while True:
            x = float(input("Enter x: "))
            y = float(input("Enter y: "))
            theta = float(input("Enter theta: "))

            msg = Pose2D()
            msg.x = x
            msg.y = y
            msg.theta = theta

            self.publisher.publish(msg)

def main():
    rclpy.init()
    node = UINode()
    node.run()
