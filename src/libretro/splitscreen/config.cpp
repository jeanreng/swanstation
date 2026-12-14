#include "splitscreen_config.h"
#include "link_session.h"
#include "libretro_settings_interface.h"
#include "common/log.h"
#include "core/sio.h"
#include <string>

Log_SetChannel(Splitscreen);

namespace Splitscreen {
namespace {

Config s_config;
bool s_announced = false;

Orientation ParseOrientation(const std::string& value)
{
  if (value == "stacked")
    return Orientation::TopAndBottom;
  return Orientation::SideBySide;
}

AudioMix ParseAudio(const std::string& value)
{
  if (value == "pan")
    return AudioMix::Pan;
  return AudioMix::Mix;
}

uint32_t ParseSlice(int cycles)
{
  if (cycles == 500 || cycles == 2000)
    return static_cast<uint32_t>(cycles);
  return 1000;
}

} // namespace

const Config& GetConfig()
{
  return s_config;
}

void ApplyConfig(LibretroSettingsInterface& si, SIO& primary)
{
  Config next;
  next.enabled = si.GetBoolValue("Link", "Splitscreen", false);
  next.orientation = ParseOrientation(si.GetStringValue("Link", "Orientation", "side"));
  next.audio = ParseAudio(si.GetStringValue("Link", "Audio", "mix"));
  next.slice_cycles = ParseSlice(si.GetIntValue("Link", "SliceCycles", 1000));
  s_config = next;

  // No second machine to bridge to. See PSXInstance.
  LinkSession::Attach(&primary, nullptr);

  if (next.enabled && !s_announced)
  {
    s_announced = true;
    Log_WarningPrintf("Link split screen is armed (%s, %s, %u cycle slices) but the second PS1 "
                      "instance is not booted. System state is still process-global.",
                      next.orientation == Orientation::TopAndBottom ? "top/bottom" : "side by side",
                      next.audio == AudioMix::Pan ? "panned" : "mixed", next.slice_cycles);
  }
  if (!next.enabled)
    s_announced = false;
}

} // namespace Splitscreen
