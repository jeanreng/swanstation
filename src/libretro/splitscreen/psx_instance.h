#pragma once
#include <cstdint>

namespace Splitscreen {

// Target owner for one PS1. Nothing here is live yet.
//
// libretro SwanStation keeps a single process-global machine. A second
// instance cannot boot until each of these moves off the globals below,
// because the two machines would share memory maps and fastmem:
//
//   CPU::g_state, CPU::g_using_interpreter   src/core/cpu_core.h
//     The recompiler addresses GPR/GTE fields as offsets from this struct
//     and caches the fastmem base in a host register. Switching instances
//     means reloading that base (and each instance's own fastmem arena)
//     between slices. Separate JIT buffers are required on Xbox UWP, where
//     executable pages are limited, and on the H700, where two interpreters
//     will not hold 60 fps.
//   Bus::g_ram, g_ram_size, g_ram_mask, g_bios
//   g_dma, g_gpu, g_spu, g_cdrom, g_mdec, g_pad, g_timers
//   g_interrupt_controller, g_sio, g_settings (per instance, not shared)
//   System:: namespace functions in src/core/system.cpp
//
// Until that move, LinkSession refuses to attach a peer and the core keeps
// booting one machine. SIO1 itself can already forward bytes: see SIO::SetTxSink.
//
// Input, once two instances exist:
//   RetroArch port 0 -> instance 0 pad 1
//   RetroArch port 1 -> instance 1 pad 1
//   Memory card 1    -> <game>.srm and <game>.p2.srm
// Video stays on the software renderer at 1x. CompositeFrames blends the two
// XRGB8888 views into the single buffer passed to video_cb(), which keeps
// Android, Xbox UWP (no GL/Vulkan context fight) and Linux KMS on one path.
// retro_run() will step the two CPUs in slice_cycles chunks (default 1000)
// so a link handshake is not stuck behind a full frame.

struct PSXInstance
{
  int index = 0;
  bool booted = false;
};

} // namespace Splitscreen
