// Standalone check for the bridge and compositor. Not part of the core.
//   c++ -std=c++17 -DSPLITSCREEN_SELFTEST -Isrc/libretro/splitscreen \
//       src/libretro/splitscreen/selftest.cpp \
//       src/libretro/splitscreen/sio_bridge.cpp \
//       src/libretro/splitscreen/composite.cpp
#include "composite.h"
#include "sio_bridge.h"
#include <cstdio>
#include <cstring>

static int g_fails = 0;

static void Expect(bool cond, const char* message)
{
  if (!cond)
  {
    std::fprintf(stderr, "FAIL: %s\n", message);
    g_fails++;
  }
}

static void TestBridge()
{
  Splitscreen::SioBridge bridge;
  uint8_t out = 0;
  Expect(!bridge.Receive(1, &out), "empty receive");

  for (int i = 0; i < 255; i++)
    Expect(bridge.Transmit(0, static_cast<uint8_t>(i)), "fill 0->1");
  Expect(!bridge.Transmit(0, 0xFF), "ring full");

  for (int i = 0; i < 255; i++)
  {
    Expect(bridge.Receive(1, &out), "drain 0->1");
    Expect(out == static_cast<uint8_t>(i), "byte matches");
  }
  Expect(!bridge.Pending(1), "drained");

  Expect(bridge.Transmit(1, 0xAB), "1->0 transmit");
  Expect(bridge.Receive(0, &out) && out == 0xAB, "1->0 receive");
}

static void TestComposite()
{
  const uint32_t red[4] = {0x00FF0000u, 0x00FF0000u, 0x00FF0000u, 0x00FF0000u};
  const uint32_t blue[4] = {0x000000FFu, 0x000000FFu, 0x000000FFu, 0x000000FFu};
  Splitscreen::FrameView a{red, 2, 2, 2};
  Splitscreen::FrameView b{blue, 2, 2, 2};
  uint32_t dest[8] = {};

  Splitscreen::CompositeFrames(a, b, Splitscreen::Orientation::SideBySide, dest, 4, 2);
  Expect(dest[0] == 0x00FF0000u && dest[1] == 0x00FF0000u, "left half red");
  Expect(dest[2] == 0x000000FFu && dest[3] == 0x000000FFu, "right half blue");

  std::memset(dest, 0, sizeof(dest));
  Splitscreen::CompositeFrames(a, b, Splitscreen::Orientation::TopAndBottom, dest, 2, 4);
  Expect(dest[0] == 0x00FF0000u, "top red");
  Expect(dest[4] == 0x000000FFu, "bottom blue");

  const int16_t player0[] = {1000, 3000, -1000, -3000};
  const int16_t player1[] = {3000, 1000, -3000, -1000};
  int16_t mixed[4] = {};
  Splitscreen::MixStereo(player0, player1, 2, Splitscreen::AudioMix::Mix, mixed);
  Expect(mixed[0] == 2000 && mixed[1] == 2000, "mix averages");

  int16_t panned[4] = {};
  Splitscreen::MixStereo(player0, player1, 2, Splitscreen::AudioMix::Pan, panned);
  Expect(panned[0] == 2000 && panned[1] == 2000, "pan downmixes each player to one speaker");
  Expect(panned[2] == -2000 && panned[3] == -2000, "pan second frame");
}

int main()
{
  TestBridge();
  TestComposite();
  if (g_fails != 0)
  {
    std::fprintf(stderr, "%d failure(s)\n", g_fails);
    return 1;
  }
  std::puts("splitscreen selftest ok");
  return 0;
}
