#pragma once
#include <cstdint>

class SIO;

namespace Splitscreen {

// Connects two SIO1 chips through SioBridge. A null peer detaches both
// sides and leaves SIO in its single-player stub (TX dropped, RX reads 0xFF).
class LinkSession
{
public:
  static void Attach(SIO* a, SIO* b);
  // Move whatever the other side transmitted into this chip's RX FIFO and raise IRQ8.
  static void Drain(int side, SIO& rx);
  static bool Attached();
};

} // namespace Splitscreen
