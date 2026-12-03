// kinova_vision as a composable node (ros_kortex_vision::VisionComponent): the same Vision node,
// its blocking capture loop on its own thread; the container's executor spins the node.
#include <ros_kortex_vision/vision.h>

#include <rclcpp_components/register_node_macro.hpp>

#include <thread>

namespace ros_kortex_vision
{
class VisionComponent
{
public:
  explicit VisionComponent(const rclcpp::NodeOptions& options) : vision_(std::make_shared<Vision>(options))
  {
    thread_ = std::thread([this] {
      try
      {
        vision_->run(false);
      }
      catch (const std::exception& e)
      {
        RCLCPP_FATAL(rclcpp::get_logger("kinova_vision"), "%s", e.what());
      }
    });
  }

  ~VisionComponent()
  {
    vision_->quit();
    if (thread_.joinable())
    {
      thread_.join();
    }
  }

  rclcpp::node_interfaces::NodeBaseInterface::SharedPtr get_node_base_interface()
  {
    return vision_->getNodeBaseInterface();
  }

private:
  std::shared_ptr<Vision> vision_;
  std::thread thread_;
};
}  // namespace ros_kortex_vision

RCLCPP_COMPONENTS_REGISTER_NODE(ros_kortex_vision::VisionComponent)
