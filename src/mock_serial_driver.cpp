#include "mock_serial_driver.hpp"

bool MockSerialDriver::connect()
{
  current_position_ = 0.0;
  target_position_ = 0.0;
  return true;
}

void MockSerialDriver::disconnect() {}

void MockSerialDriver::writeCommand(double position_cmd)
{
  std::lock_guard<std::mutex> lock(mutex_);

  // Mock packet: [0xAA][CMD][float bytes][0x55]
  tx_buffer_.clear();
  tx_buffer_.push_back(0xAA);
  tx_buffer_.push_back(0x01); // position command

  auto bytes = reinterpret_cast<uint8_t*>(&position_cmd);
  for (size_t i = 0; i < sizeof(double); ++i)
    tx_buffer_.push_back(bytes[i]);

  tx_buffer_.push_back(0x55);

  processPacket();
}

void MockSerialDriver::processPacket()
{
  // Simulate actuator behavior
  target_position_ = *reinterpret_cast<double*>(&tx_buffer_[2]);

  // Simple physics: instant move (or add lag if you want)
  current_position_ = target_position_;

  // Create feedback packet
  rx_buffer_.clear();
  rx_buffer_.push_back(0xAA);
  rx_buffer_.push_back(0x02); // feedback
  auto bytes = reinterpret_cast<uint8_t*>(&current_position_);
  for (size_t i = 0; i < sizeof(double); ++i)
    rx_buffer_.push_back(bytes[i]);
  rx_buffer_.push_back(0x55);
}

double MockSerialDriver::readPosition()
{
  std::lock_guard<std::mutex> lock(mutex_);
  return current_position_;
}
