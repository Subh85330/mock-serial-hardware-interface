#include "mock_hardware_interface.hpp"
#include "pluginlib/class_list_macros.hpp"

namespace mock_serial_hardware
{

    hardware_interface::CallbackReturn
    MockHardwareInterface::on_init(const hardware_interface::HardwareInfo &info)
    {
        if (SystemInterface::on_init(info) != CallbackReturn::SUCCESS)
            return CallbackReturn::ERROR;

        // hw_position_ = 0.0;
        // hw_command_ = 0.0;
        return CallbackReturn::SUCCESS;
    }

    hardware_interface::CallbackReturn
    MockHardwareInterface::on_configure(const rclcpp_lifecycle::State &)
    {
        if (!driver_.connect())
            return CallbackReturn::ERROR;

        return CallbackReturn::SUCCESS;
    }

    hardware_interface::CallbackReturn
    MockHardwareInterface::on_activate(const rclcpp_lifecycle::State &)
    {
        return CallbackReturn::SUCCESS;
    }

    hardware_interface::CallbackReturn
    MockHardwareInterface::on_deactivate(const rclcpp_lifecycle::State &)
    {
        driver_.disconnect();
        return CallbackReturn::SUCCESS;
    }

    std::vector<hardware_interface::StateInterface>
    MockHardwareInterface::export_state_interfaces()
    {
        std::vector<hardware_interface::StateInterface> state_interfaces;
        for (size_t i = 0; i < 2; i++)
        {
            state_interfaces.emplace_back(
                info_.joints[i].name,
                "position",
                &hw_position_[i]);
        }
        return state_interfaces;
    }

    std::vector<hardware_interface::CommandInterface>
    MockHardwareInterface::export_command_interfaces()
    {
        std::vector<hardware_interface::CommandInterface> command_interfaces;
        for (size_t i = 0; i < 2; i++)
        {
            command_interfaces.emplace_back(
                info_.joints[i].name,
                "position",
                &hw_command_[i]);
        }
        return command_interfaces;
    }

    hardware_interface::return_type
    MockHardwareInterface::read(const rclcpp::Time &, const rclcpp::Duration &)
    {
        for(int i=0; i<2; i++) hw_position_[i] = driver_.readPosition(i);
        return hardware_interface::return_type::OK;
    }

    hardware_interface::return_type
    MockHardwareInterface::write(const rclcpp::Time &, const rclcpp::Duration &)
    {
        for(int i=0; i<2; i++) driver_.writeCommand(i, hw_command_[i]);
        return hardware_interface::return_type::OK;
    }

}

PLUGINLIB_EXPORT_CLASS(
    mock_serial_hardware::MockHardwareInterface,
    hardware_interface::SystemInterface)
