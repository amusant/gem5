#pragma once

#include "dev/dma_device.hh"
#include "mem/packet.hh"
#include "mem/packet_access.hh"
#include "pyproto/pydevices/py_piobase.hh"
#include "python/pybind11/py_types.hh"
#include "params/PyPioDevice.hh"

namespace gem5
{
class PyPioDevice : public PyBasicPioDevice
{
  private:
    /** Delay that the device experinces on an access. */
    Tick pioDelay;


    PyMap<std::string,uint64_t>& regs;
    PyMap<std::string,std::string>& saved;
  public:
  PARAMS(PyPioDevice);
  public:
    PyPioDevice(Params &p);
    virtual Tick read(PacketPtr pkt);
    virtual Tick write(PacketPtr pkt);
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
