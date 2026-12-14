#pragma once
#include <atomic>
#include <cstdint>

namespace Splitscreen {

// One-way SPSC byte pipe. Instance A's TX thread is the only producer and
// instance B's RX thread is the only consumer, so a full frame of link-cable
// traffic can sit here while the two CPUs take turns.
class SpscByteRing
{
public:
  static constexpr uint32_t CAPACITY = 256;

  bool Push(uint8_t byte);
  bool Pop(uint8_t* byte);
  bool Pending() const;
  void Clear();

private:
  // Head and tail on separate lines so the two sides do not bounce one cache line.
  alignas(64) std::atomic<uint32_t> m_head{0};
  alignas(64) std::atomic<uint32_t> m_tail{0};
  uint8_t m_data[CAPACITY] = {};
};

// Two rings: [0] is instance 0 -> instance 1, [1] is instance 1 -> instance 0.
class SioBridge
{
public:
  // `from` is 0 or 1. Returns false if that direction's ring is full.
  bool Transmit(int from, uint8_t byte);
  bool Receive(int side, uint8_t* byte);
  bool Pending(int side) const;
  void Clear();

private:
  SpscByteRing m_forward[2];
};

SioBridge& Bridge();

} // namespace Splitscreen
