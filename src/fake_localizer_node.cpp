#include "fake_localizer/fake_localizer.hpp"

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<FakeLocalizer>());
    rclcpp::shutdown();
    return 0;
}