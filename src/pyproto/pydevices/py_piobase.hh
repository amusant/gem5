
#include "mem/tport.hh"
#include "params/BasicPioDevice.hh"
#include "params/PioDevice.hh"
#include "sim/clocked_object.hh"
#include "pyproto/py_sim_object.hh"
namespace gem5
{

class PioDevice;
class System;

template <class Device>
class PyPioPort : public SimpleTimingPort
{
  protected:
    /** The device that this port serves. */
    Device *device;

    Tick
    recvAtomic(PacketPtr pkt) override
    {
        // Technically the packet only reaches us after the header delay,
        // and typically we also need to deserialise any payload.
        Tick receive_delay = pkt->headerDelay + pkt->payloadDelay;
        pkt->headerDelay = pkt->payloadDelay = 0;

        const Tick delay =
            pkt->isRead() ? device->read(pkt) : device->write(pkt);
        assert(pkt->isResponse() || pkt->isError());
        return delay + receive_delay;
    }

    AddrRangeList
    getAddrRanges() const override
    {
        return device->getAddrRanges();
    }

  public:
    PyPioPort(Device *dev) :
        SimpleTimingPort(dev->name() + ".pio", dev), device(dev)
    {}
};

class PyBasicPioDevice : public PySimObject<ClockedObject>
{

     protected:
    System *sys;

    /** The pioPort that handles the requests for us and provides us requests
     * that it sees. */
    PyPioPort<PyBasicPioDevice> pioPort;

        
    Addr pioAddr;

    /** Size that the device's address range. */
    Addr pioSize;


    /** Pure virtual function that the device must implement. Called
     * when a read command is recieved by the port.
     * @param pkt Packet describing this request
     * @return number of ticks it took to complete
     */
    virtual Tick read(PacketPtr pkt) = 0;

    /** Pure virtual function that the device must implement. Called when a
     * write command is recieved by the port.
     * @param pkt Packet describing this request
     * @return number of ticks it took to complete
     */
    virtual Tick write(PacketPtr pkt) = 0;

   public:
    using PySimObjectParams=PySimObject::Params;
    PyBasicPioDevice(const Params &p,System *sys,Addr pioAddr,Addr pioSize);
    virtual ~PyBasicPioDevice() override;

    void init() override;

    Port &getPort(const std::string &if_name,
            PortID idx=InvalidPortID) override;



    public:

    /**
     * Determine the address ranges that this device responds to.
     *
     * @return a list of non-overlapping address ranges
     */
    AddrRangeList getAddrRanges() const;

    friend class PyPioPort<PyBasicPioDevice>;
};
};