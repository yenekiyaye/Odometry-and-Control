import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
import math

class VelocityPublisher(Node):

    def __init__(self):
        super().__init__('velocity_publisher_node')
        # 1. Create a Publisher for Twist messages on the /robot_cmd_vel topic
        self.publisher_ = self.create_publisher(Twist, 'robot_cmd_vel', 10)

        # 2. Create a Timer that calls the timer_callback function every 0.5 seconds (2 Hz)
        timer_period = 0.5  # seconds
        self.timer = self.create_timer(timer_period, self.timer_callback)

        self.i = 0 # Counter for tracking time

    def timer_callback(self):
        # Create a Twist message
        msg = Twist()

        # Make the robot drive forward (linear x) while turning slightly (angular z)
        msg.linear.x = 0.5  # Constant forward speed of 0.5 m/s

        # Introduce a time-varying angular velocity using sine function for a curved path
        # The angle will oscillate between -0.5 and 0.5 radians/second
        msg.angular.z = 0.5 * math.sin(self.i * 0.1) 

        # Publish the message
        self.publisher_.publish(msg)

        self.get_logger().info('Publishing Cmd: Linear=%.2f, Angular=%.2f' % (msg.linear.x, msg.angular.z))
        self.i += 1


def main(args=None):
    rclpy.init(args=args)
    velocity_publisher = VelocityPublisher()
    rclpy.spin(velocity_publisher)
    velocity_publisher.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
