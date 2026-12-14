#include "sio_bridge.h"

namespace Splitscreen {

bool SpscByteRing::Push(uint8_t byte)
{
  const uint32_t tail = m_tail.load(std::memory_order_relaxed);
  const uint32_t next = (tail + 1u) & (CAPACITY - 1u);
  if (next == m_head.load(std::memory_order_acquire))
    return false;

  m_data[tail] = byte;
  m_tail.store(next, std::memory_order_release);
  return true;
}

bool SpscByteRing::Pop(uint8_t* byte)
{
  const uint32_t head = m_head.load(std::memory_order_relaxed);
  if (head == m_tail.load(std::memory_order_acquire))
    return false;

  *byte = m_data[head];
  m_head.store((head + 1u) & (CAPACITY - 1u), std::memory_order_release);
  return true;
}

bool SpscByteRing::Pending() const
{
  return m_head.load(std::memory_order_acquire) != m_tail.load(std::memory_order_acquire);
}

void SpscByteRing::Clear()
{
  m_head.store(0, std::memory_order_relaxed);
  m_tail.store(0, std::memory_order_relaxed);
}

bool SioBridge::Transmit(int from, uint8_t byte)
{
  return m_forward[from & 1].Push(byte);
}

bool SioBridge::Receive(int side, uint8_t* byte)
{
  // Side N receives what the other side transmitted.
  return m_forward[(side & 1) ^ 1].Pop(byte);
}

bool SioBridge::Pending(int side) const
{
  return m_forward[(side & 1) ^ 1].Pending();
}

void SioBridge::Clear()
{
  m_forward[0].Clear();
  m_forward[1].Clear();
}

SioBridge& Bridge()
{
  static SioBridge bridge;
  return bridge;
}

} // namespace Splitscreen
