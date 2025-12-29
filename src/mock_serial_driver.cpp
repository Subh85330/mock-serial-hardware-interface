#include "mock_serial_driver.hpp"

bool MockSerialDriver::connect()
{
  // current_position_ = 0.0;
  // target_position_ = 0.0;
  return true;
}

void MockSerialDriver::disconnect() {}

void MockSerialDriver::writeCommand(int id, double cmd)
{
  std::lock_guard<std::mutex> lock(mutex_);
  target_position_[id] = cmd;
  current_position_[id] = cmd;

}

void MockSerialDriver::processPacket()
{
  // Simulate actuator behavior

}

double MockSerialDriver::readPosition(int id)
{
  std::lock_guard<std::mutex> lock(mutex_);
  return current_position_[id];
}