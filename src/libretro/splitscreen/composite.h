#pragma once
#include <cstdint>

namespace Splitscreen {

enum class Orientation
{
  SideBySide,
  TopAndBottom
};

enum class AudioMix
{
  // (sample0 + sample1) / 2, both speakers.
  Mix,
  // Player 1 downmixed to the left speaker, player 2 to the right.
  Pan
};

// One software framebuffer in XRGB8888. stride is in pixels; 0 means width.
struct FrameView
{
  const uint32_t* pixels = nullptr;
  uint32_t width = 0;
  uint32_t height = 0;
  uint32_t stride = 0;
};

// Nearest-neighbor each view into its half of a tightly packed XRGB8888
// destination. A null or empty view fills its half with black. Side-by-side
// is the 16:9 / Xbox layout; top-and-bottom keeps 4:3 handheld pixels square.
void CompositeFrames(const FrameView& a, const FrameView& b, Orientation orientation, uint32_t* dest,
                     uint32_t dest_width, uint32_t dest_height);

// Stereo interleaved int16, `frames` pairs. A null buffer is silence.
void MixStereo(const int16_t* a, const int16_t* b, uint32_t frames, AudioMix mode, int16_t* dest);

} // namespace Splitscreen
