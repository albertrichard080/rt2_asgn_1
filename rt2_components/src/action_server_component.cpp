#include "rt2_components/action_server_component.hpp"

#include <cmath>
#include <thread>

#include "rclcpp_components/register_node_macro.hpp"
#include "tf2/utils.h"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"

namespace rt2_components
{

ActionServerComponent::ActionServerComponent(const rclcpp::NodeOptions & options)
: Node("action_server_component", options)
{
  this->action_server_ = rclcpp_action::create_server<MoveToPose>(
    this,
    "move_to_pose",
    std::bind(&ActionServerComponent::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
    std::bind(&ActionServerComponent::handle_cancel, this, std::placeholders::_1),
    std::bind(&ActionServerComponent::handle_accepted, this, std::placeholders::_1));

  this->cmd_vel_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

  this->tf_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
  this->tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

  RCLCPP_INFO(this->get_logger(), "Action Server Component initialized");
}

rclcpp_action::GoalResponse ActionServerComponent::handle_goal(
  const rclcpp_action::GoalUUID & uuid,
  std::shared_ptr<const MoveToPose::Goal> goal)
{
  RCLCPP_INFO(this->get_logger(), "Received goal request with target x: %.2f, y: %.2f, theta: %.2f",
    goal->x, goal->y, goal->theta);
  (void)uuid;
  return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

rclcpp_action::CancelResponse ActionServerComponent::handle_cancel(
  const std::shared_ptr<GoalHandleMoveToPose> goal_handle)
{
  RCLCPP_INFO(this->get_logger(), "Received request to cancel goal");
  (void)goal_handle;
  return rclcpp_action::CancelResponse::ACCEPT;
}

void ActionServerComponent::handle_accepted(const std::shared_ptr<GoalHandleMoveToPose> goal_handle)
{
  std::thread{std::bind(&ActionServerComponent::execute, this, std::placeholders::_1), goal_handle}.detach();
}

void ActionServerComponent::execute(const std::shared_ptr<GoalHandleMoveToPose> goal_handle)
{
  RCLCPP_INFO(this->get_logger(), "Executing goal");
  const auto goal = goal_handle->get_goal();
  auto feedback = std::make_shared<MoveToPose::Feedback>();
  auto result = std::make_shared<MoveToPose::Result>();

  rclcpp::Rate loop_rate(10);

  while (rclcpp::ok()) {
    if (goal_handle->is_canceling()) {
      goal_handle->canceled(result);
      cmd_vel_pub_->publish(geometry_msgs::msg::Twist());
      RCLCPP_INFO(this->get_logger(), "Goal canceled");
      return;
    }

    geometry_msgs::msg::TransformStamped transform;
    try {
      transform = tf_buffer_->lookupTransform("odom", "base_footprint", tf2::TimePointZero);
    } catch (tf2::TransformException & ex) {
      RCLCPP_WARN(this->get_logger(), "Could not transform odom to base_footprint: %s", ex.what());
      loop_rate.sleep();
      continue;
    }

    double current_x = transform.transform.translation.x;
    double current_y = transform.transform.translation.y;
    double current_theta = tf2::getYaw(transform.transform.rotation);

    feedback->current_x = current_x;
    feedback->current_y = current_y;
    goal_handle->publish_feedback(feedback);

    double dx = goal->x - current_x;
    double dy = goal->y - current_y;
    double distance = std::sqrt(dx * dx + dy * dy);
    double angle_to_goal = std::atan2(dy, dx);

    geometry_msgs::msg::Twist cmd_vel;

    if (distance > 0.1) {
      double angle_error = angle_to_goal - current_theta;
      while (angle_error > M_PI) angle_error -= 2 * M_PI;
      while (angle_error < -M_PI) angle_error += 2 * M_PI;

      if (std::abs(angle_error) > 0.2) {
        cmd_vel.angular.z = 0.5 * angle_error;
        cmd_vel.linear.x = 0.0;
      } else {
        cmd_vel.linear.x = std::min(0.5 * distance, 0.5);
        cmd_vel.angular.z = 0.5 * angle_error;
      }
    } else {
      double yaw_error = goal->theta - current_theta;
      while (yaw_error > M_PI) yaw_error -= 2 * M_PI;
      while (yaw_error < -M_PI) yaw_error += 2 * M_PI;

      if (std::abs(yaw_error) > 0.05) {
        cmd_vel.angular.z = 0.5 * yaw_error;
        cmd_vel.linear.x = 0.0;
      } else {
        cmd_vel_pub_->publish(geometry_msgs::msg::Twist());
        result->success = true;
        goal_handle->succeed(result);
        RCLCPP_INFO(this->get_logger(), "Goal succeeded");
        return;
      }
    }

    cmd_vel_pub_->publish(cmd_vel);
    loop_rate.sleep();
  }
}

}  // namespace rt2_components

RCLCPP_COMPONENTS_REGISTER_NODE(rt2_components::ActionServerComponent)
