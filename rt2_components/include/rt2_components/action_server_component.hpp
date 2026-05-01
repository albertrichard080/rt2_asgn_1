#ifndef RT2_COMPONENTS__ACTION_SERVER_COMPONENT_HPP_
#define RT2_COMPONENTS__ACTION_SERVER_COMPONENT_HPP_

#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rt2_interfaces/action/move_to_pose.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "tf2_ros/transform_listener.h"
#include "tf2_ros/buffer.h"

namespace rt2_components
{

class ActionServerComponent : public rclcpp::Node
{
public:
  using MoveToPose = rt2_interfaces::action::MoveToPose;
  using GoalHandleMoveToPose = rclcpp_action::ServerGoalHandle<MoveToPose>;

  explicit ActionServerComponent(const rclcpp::NodeOptions & options);

private:
  rclcpp_action::Server<MoveToPose>::SharedPtr action_server_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_pub_;

  std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
  std::shared_ptr<tf2_ros::TransformListener> tf_listener_;

  rclcpp_action::GoalResponse handle_goal(
    const rclcpp_action::GoalUUID & uuid,
    std::shared_ptr<const MoveToPose::Goal> goal);

  rclcpp_action::CancelResponse handle_cancel(
    const std::shared_ptr<GoalHandleMoveToPose> goal_handle);

  void handle_accepted(const std::shared_ptr<GoalHandleMoveToPose> goal_handle);

  void execute(const std::shared_ptr<GoalHandleMoveToPose> goal_handle);
};

}  // namespace rt2_components

#endif  // RT2_COMPONENTS__ACTION_SERVER_COMPONENT_HPP_
