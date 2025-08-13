#pragma once

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>

#include <gz/transport/Node.hh>
#include <gz/msgs/pose_v.pb.h>

class FakeLocalizer : public rclcpp::Node {
public:
    FakeLocalizer();
    ~FakeLocalizer();

private:
    void gzPoseCallback(const gz::msgs::Pose_V& msg);

    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr vision_pose_pub_;

    std::unique_ptr<gz::transport::Node> gz_node_;

    geometry_msgs::msg::PoseStamped drone_pose_;
};