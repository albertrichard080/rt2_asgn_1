#include "rt2_components/action_client_component.hpp"

#include "rclcpp_components/register_node_macro.hpp"

namespace rt2_components
{

ActionClientComponent::ActionClientComponent(const rclcpp::NodeOptions & options)
: Node("action_client_component", options)
{
  this->action_client_ = rclcpp_action::create_client<MoveToPose>(this, "move_to_pose");

  this->goal_sub_ = this->create_subscription<geometry_msgs::msg::Pose2D>(
    "/user_goal", 10, std::bind(&ActionClientComponent::goal_callback, this, std::placeholders::_1));

  RCLCPP_INFO(this->get_logger(), "Action Client Component initialized");
}

void ActionClientComponent::goal_callback(const geometry_msgs::msg::Pose2D::SharedPtr msg)
{
  if (!this->action_client_->wait_for_action_server(std::chrono::seconds(5))) {
    RCLCPP_ERROR(this->get_logger(), "Action server not available after waiting");
    return;
  }

  auto goal_msg = MoveToPose::Goal();
  goal_msg.x = msg->x;
  goal_msg.y = msg->y;
  goal_msg.theta = msg->theta;

  RCLCPP_INFO(this->get_logger(), "Sending goal: x=%.2f, y=%.2f, theta=%.2f", goal_msg.x, goal_msg.y, goal_msg.theta);

  auto send_goal_options = rclcpp_action::Client<MoveToPose>::SendGoalOptions();
  send_goal_options.goal_response_callback =
    std::bind(&ActionClientComponent::goal_response_callback, this, std::placeholders::_1);
  send_goal_options.feedback_callback =
    std::bind(&ActionClientComponent::feedback_callback, this, std::placeholders::_1, std::placeholders::_2);
  send_goal_options.result_callback =
    std::bind(&ActionClientComponent::result_callback, this, std::placeholders::_1);

  this->action_client_->async_send_goal(goal_msg, send_goal_options);
}

void ActionClientComponent::goal_response_callback(const GoalHandleMoveToPose::SharedPtr & goal_handle)
{
  if (!goal_handle) {
    RCLCPP_ERROR(this->get_logger(), "Goal was rejected by server");
  } else {
    RCLCPP_INFO(this->get_logger(), "Goal accepted by server, waiting for result");
  }
}

void ActionClientComponent::feedback_callback(
  GoalHandleMoveToPose::SharedPtr,
  const std::shared_ptr<const MoveToPose::Feedback> feedback)
{
  RCLCPP_INFO(this->get_logger(), "Feedback: Current pose x=%.2f, y=%.2f", feedback->current_x, feedback->current_y);
}

void ActionClientComponent::result_callback(const GoalHandleMoveToPose::WrappedResult & result)
{
  switch (result.code) {
    case rclcpp_action::ResultCode::SUCCEEDED:
      RCLCPP_INFO(this->get_logger(), "Goal succeeded");
      break;
    case rclcpp_action::ResultCode::ABORTED:
      RCLCPP_ERROR(this->get_logger(), "Goal was aborted");
      return;
    case rclcpp_action::ResultCode::CANCELED:
      RCLCPP_ERROR(this->get_logger(), "Goal was canceled");
      return;
    default:
      RCLCPP_ERROR(this->get_logger(), "Unknown result code");
      return;
  }
}

}  // namespace rt2_components

RCLCPP_COMPONENTS_REGISTER_NODE(rt2_components::ActionClientComponent)
