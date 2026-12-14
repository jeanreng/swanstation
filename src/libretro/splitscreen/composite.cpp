#include "composite.h"

namespace Splitscreen {
namespace {

uint32_t Sample(const FrameView& src, uint32_t x_in_half, uint32_t y_in_half, uint32_t half_w, uint32_t half_h)
{
  if (!src.pixels || src.width == 0 || src.height == 0 || half_w == 0 || half_h == 0)
    return 0;

  const uint32_t stride = src.stride != 0 ? src.stride : src.width;
  uint32_t sx = static_cast<uint32_t>((static_cast<uint64_t>(x_in_half) * src.width) / half_w);
  uint32_t sy = static_cast<uint32_t>((static_cast<uint64_t>(y_in_half) * src.height) / half_h);
  if (sx >= src.width)
    sx = src.width - 1;
  if (sy >= src.height)
    sy = src.height - 1;
  return src.pixels[static_cast<uint64_t>(sy) * stride + sx];
}

int16_t Saturate(int32_t sample)
{
  if (sample > 32767)
    return 32767;
  if (sample < -32768)
    return -32768;
  return static_cast<int16_t>(sample);
}

int16_t StereoAt(const int16_t* buffer, uint32_t index)
{
  return buffer ? buffer[index] : 0;
}

} // namespace

void CompositeFrames(const FrameView& a, const FrameView& b, Orientation orientation, uint32_t* dest,
                     uint32_t dest_width, uint32_t dest_height)
{
  if (!dest || dest_width == 0 || dest_height == 0)
    return;

  const bool side = orientation == Orientation::SideBySide;
  const uint32_t half_w = side ? dest_width / 2u : dest_width;
  const uint32_t half_h = side ? dest_height : dest_height / 2u;

  for (uint32_t y = 0; y < dest_height; y++)
  {
    for (uint32_t x = 0; x < dest_width; x++)
    {
      const bool second = side ? (x >= half_w) : (y >= half_h);
      const uint32_t lx = second && side ? x - half_w : x;
      const uint32_t ly = second && !side ? y - half_h : y;
      const FrameView& src = second ? b : a;
      dest[static_cast<uint64_t>(y) * dest_width + x] = Sample(src, lx, ly, half_w, half_h);
    }
  }
}

void MixStereo(const int16_t* a, const int16_t* b, uint32_t frames, AudioMix mode, int16_t* dest)
{
  if (!dest)
    return;

  for (uint32_t frame = 0; frame < frames; frame++)
  {
    const uint32_t i = frame * 2u;
    if (mode == AudioMix::Pan)
    {
      const int32_t left = (static_cast<int32_t>(StereoAt(a, i)) + static_cast<int32_t>(StereoAt(a, i + 1))) / 2;
      const int32_t right = (static_cast<int32_t>(StereoAt(b, i)) + static_cast<int32_t>(StereoAt(b, i + 1))) / 2;
      dest[i] = Saturate(left);
      dest[i + 1] = Saturate(right);
    }
    else
    {
      dest[i] = Saturate((static_cast<int32_t>(StereoAt(a, i)) + static_cast<int32_t>(StereoAt(b, i))) / 2);
      dest[i + 1] =
        Saturate((static_cast<int32_t>(StereoAt(a, i + 1)) + static_cast<int32_t>(StereoAt(b, i + 1))) / 2);
    }
  }
}

} // namespace Splitscreen
