
#pragma once

#include "dev/dma_device.hh"
#include "dev/io_device.hh"
#include "mem/packet.hh"
#include "mem/packet_access.hh"
#include "params/TestPioDevice.hh"


namespace gem5
{
class TestPioDevice : public BasicPioDevice
{
  public:
  PARAMS(TestPioDevice);
  public:
    
    TestPioDevice(Params &p);
    virtual Tick read(PacketPtr pkt);
    virtual Tick write(PacketPtr pkt);
    bool handlePacket(Addr daddr,char* dataptr,size_t size,bool write);
    bool tryHandlePacket(Addr daddr,char* dataptr,size_t size,bool write);
};

}
