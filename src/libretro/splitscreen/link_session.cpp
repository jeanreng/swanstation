#include "link_session.h"
#include "psx_instance.h"
#include "sio_bridge.h"
#include "core/sio.h"

namespace Splitscreen {
namespace {

bool s_attached = false;

void Sink(void* userdata, uint8_t byte)
{
  const int from = static_cast<int>(reinterpret_cast<intptr_t>(userdata));
  Bridge().Transmit(from, byte);
}

} // namespace

void LinkSession::Attach(SIO* a, SIO* b)
{
  Bridge().Clear();
  if (!a || !b)
  {
    if (a)
      a->SetTxSink(nullptr, nullptr);
    if (b)
      b->SetTxSink(nullptr, nullptr);
    s_attached = false;
    return;
  }

  a->SetTxSink(&Sink, reinterpret_cast<void*>(static_cast<intptr_t>(0)));
  b->SetTxSink(&Sink, reinterpret_cast<void*>(static_cast<intptr_t>(1)));
  s_attached = true;
}

void LinkSession::Drain(int side, SIO& rx)
{
  uint8_t byte = 0;
  while (Bridge().Receive(side, &byte))
    rx.DeliverRxByte(byte);
}

bool LinkSession::Attached()
{
  return s_attached;
}

} // namespace Splitscreen
