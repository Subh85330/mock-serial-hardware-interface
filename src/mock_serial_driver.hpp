#pragma once
#include <vector>
#include <mutex>

class MockSerialDriver
{
public:
  bool connect();
  void disconnect();

  // Simulated serial write
  void writeCommand(int id, double position_cmd);

  // Simulated serial read
  double readPosition(int id);

private:
  std::mutex mutex_;
  double current_position_[2] = {0.0, 0.0};
  double target_position_[2] = {0.0,0.0};

  // Simulated byte buffers
  std::vector<uint8_t> tx_buffer_;
  std::vector<uint8_t> rx_buffer_;

  void processPacket();
};
