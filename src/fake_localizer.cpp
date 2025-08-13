#include "fake_localizer/fake_localizer.hpp"

FakeLocalizer::FakeLocalizer() : Node("fake_localizer") {
    gz_node_ = std::make_unique<gz::transport::Node>();

    if (!gz_node_->Subscribe("/world/default/dynamic_pose/info", &FakeLocalizer::gzPoseCallback, this)) {
        RCLCPP_ERROR(this->get_logger(), "Failed to subscribe to gazebo gt pose topic");
    }
    vision_pose_pub_ = this->create_publisher<geometry_msgs::msg::PoseStamped>(
        "/mavros/vision_pose/pose", rclcpp::SensorDataQoS());
}

FakeLocalizer::~FakeLocalizer() {}

void FakeLocalizer::gzPoseCallback(const gz::msgs::Pose_V& msg) {
    for (int i = 0; i < msg.pose_size(); ++i) {
        const auto& p = msg.pose(i);

        if (p.name() == "x500_0") {
            drone_pose_.header.stamp = this->now();
            drone_pose_.header.frame_id = "odom";
            RCLCPP_INFO(this->get_logger(), "Received pose for x500_0");

            drone_pose_.pose.position.x = p.position().x();
            drone_pose_.pose.position.y = p.position().y();
            drone_pose_.pose.position.z = p.position().z();

            drone_pose_.pose.orientation.x = p.orientation().x();
            drone_pose_.pose.orientation.y = p.orientation().y();
            drone_pose_.pose.orientation.z = p.orientation().z();
            drone_pose_.pose.orientation.w = p.orientation().w();

            vision_pose_pub_->publish(drone_pose_);
            break; 
        }
    }
}