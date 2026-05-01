#ifndef RT2_COMPONENTS__ACTION_CLIENT_COMPONENT_HPP_
#define RT2_COMPONENTS__ACTION_CLIENT_COMPONENT_HPP_

#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rt2_interfaces/action/move_to_pose.hpp"
#include "geometry_msgs/msg/pose2_d.hpp"

namespace rt2_components
{

class ActionClientComponent : public rclcpp::Node
{
public:
  using MoveToPose = rt2_interfaces::action::MoveToPose;
  using GoalHandleMoveToPose = rclcpp_action::ClientGoalHandle<MoveToPose>;

  explicit ActionClientComponent(const rclcpp::NodeOptions & options);

private:
  rclcpp_action::Client<MoveToPose>::SharedPtr action_client_;
  rclcpp::Subscription<geometry_msgs::msg::Pose2D>::SharedPtr goal_sub_;

  void goal_callback(const geometry_msgs::msg::Pose2D::SharedPtr msg);

  void goal_response_callback(const GoalHandleMoveToPose::SharedPtr & goal_handle);

  void feedback_callback(
    GoalHandleMoveToPose::SharedPtr,
    const std::shared_ptr<const MoveToPose::Feedback> feedback);

  void result_callback(const GoalHandleMoveToPose::WrappedResult & result);
};

}  // namespace rt2_components

#endif  // RT2_COMPONENTS__ACTION_CLIENT_COMPONENT_HPP_
