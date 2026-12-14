#pragma once
#include "composite.h"
#include <cstdint>

class LibretroSettingsInterface;
class SIO;

namespace Splitscreen {

struct Config
{
  // Read from the core option. Stays false in effect until a second
  // PSXInstance can be booted; see psx_instance.h.
  bool enabled = false;
  Orientation orientation = Orientation::SideBySide;
  AudioMix audio = AudioMix::Mix;
  uint32_t slice_cycles = 1000;
};

const Config& GetConfig();

// Pulls swanstation_Link_* and detaches the serial peer. The second SIO
// does not exist yet, so Attach is always called with a null peer.
void ApplyConfig(LibretroSettingsInterface& si, SIO& primary);

} // namespace Splitscreen
