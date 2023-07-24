
#pragma once

#include "dev/dma_device.hh"
#include "dev/io_device.hh"
#include "mem/packet.hh"
#include "mem/packet_access.hh"
#include "params/PyPioDevice.hh"
#include "dev/pydevices/py_packet.hh"


namespace gem5
{
class PyPioDevice : public BasicPioDevice
{
  private:
    PyMap<std::string,uint64_t>& regs;
    std::map<std::string,std::string>& config;
  public:
  PARAMS(PyPioDevice);
  public:
    void startup() override;
    PyPioDevice(Params &p);
    virtual Tick read(PacketPtr pkt);
    virtual Tick write(PacketPtr pkt);
    bool handlePacket(Addr daddr,char* dataptr,size_t size,bool write);
    bool tryHandlePacket(Addr daddr,char* dataptr,size_t size,bool write);
    /**
      * Serialize this object to the given output stream.
      * @param os The stream to serialize to.
      */
    void serialize(CheckpointOut &cp) const override;

    /**
     * Reconstruct the state of this object from a checkpoint.
     * @param base The base name of the counter object.
     * @param cp The checkpoint use.
     * @param section The section name of this object
     */
    void unserialize(CheckpointIn &cp) override;
};

}
