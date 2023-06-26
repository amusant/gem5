#include "dev/testdevices/testpio.hh"

#include "base/addr_range_map.hh"
#include "base/chunk_generator.hh"
#include "base/circlebuf.hh"
#include "dev/io_device.hh"
#include "mem/backdoor.hh"
#include "params/TestMaDevice.hh"
#include "sim/drain.hh"
#include "sim/system.hh"

namespace gem5 {
    class ClockedObject;
class TestMaPort : public RequestPort, public Drainable
{
  /*
  This port allow simple memory access from TestDevices (It deoesn't implement full DMA transaction)
  */
  private:
    AddrRangeMap<MemBackdoorPtr, 1> memBackdoors;


    struct MaReqState : public Packet::SenderState
    {

        /** Total number of bytes that this transaction involves. */
        const Addr totBytes;

        /** Number of bytes that have been acked for this transaction. */
        Addr numBytes = 0;

        /** Object to track what chunks of bytes to send at a time. */
        ChunkGenerator gen;

        /** Pointer to a buffer for the data. */
        uint8_t *const data = nullptr;

        /** The flags to use for requests. */
        const Request::Flags flags;

        /** The requestor ID to use for requests. */
        const RequestorID id;

        /** Stream IDs. */
        const uint32_t sid;
        const uint32_t ssid;

        /** Command for the request. */
        const Packet::Command cmd;

        MaReqState(Packet::Command _cmd, Addr addr, Addr chunk_sz, Addr tb,
                    uint8_t *_data, Request::Flags _flags, RequestorID _id,
                    uint32_t _sid, uint32_t _ssid)
            : totBytes(tb),
              gen(addr, tb, chunk_sz), data(_data), flags(_flags), id(_id),
              sid(_sid), ssid(_ssid), cmd(_cmd)
        {}

        PacketPtr createPacket();
    };

    /** Send the next packet from a DMA request in atomic mode. */
    Tick sendAtomicReq(MaReqState *state);
    /**
     * Send the next packet from a DMA request in atomic mode, and request
     * and/or use memory backdoors if possible.
     */
    Tick sendAtomicBdReq(MaReqState *state);

    /**
     * Handle a response packet by updating the corresponding DMA
     * request state to reflect the bytes received, and also update
     * the pending request counter. If the DMA request that this
     * packet is part of is complete, then signal the completion event
     * if present, potentially with a delay added to it.
     *
     * @param pkt Response packet to handler
     * @param delay Additional delay for scheduling the completion event
     */
    Tick handleRespPacket(PacketPtr pkt,Tick lat=0);
    Tick handleResp(MaReqState *state, Addr addr, Addr size, Tick lat=0);

  public:
    /** The device that owns this port. */
    ClockedObject *const device;

    /** The system that device/port are in. This is used to select which mode
     * we are currently operating in. */
    System *const sys;

    /** Id for all requests */
    const RequestorID requestorId;

  protected:

    /** Default streamId */
    const uint32_t defaultSid;

    /** Default substreamId */
    const uint32_t defaultSSid;

    const int cacheLineSize;

    protected:
    bool recvTimingResp(PacketPtr pkt) override{
        panic("TestMaDevice doesn't use Timing Mode");
    };
    void recvReqRetry() override{
        panic("TestMaDevice doesn't use Timing Mode");
    };

  public:

    TestMaPort(ClockedObject *dev, System *s, uint32_t sid=0, uint32_t ssid=0);

    //MaAction return the delay that was required to do this actions
    Tick
    maAction(Packet::Command cmd, Addr addr, int size,
              uint8_t *data, Request::Flags flag=0);


    DrainState drain() override;
};

class TestMaDevice : public TestPioDevice
{
    Tick supplementaryDelay;
   protected:
    TestMaPort maPort;

  public:
    PARAMS(TestMaDevice);
    TestMaDevice(Params &p);
    virtual ~TestMaDevice() = default;

    void
    maWrite(Addr addr, std::vector<uint8_t>& data)
    {
        supplementaryDelay+=maPort.maAction(MemCmd::WriteReq, addr, data.size(), data.data());
    }

    void
    maRead(Addr addr, std::vector<uint8_t>& data)
    {
        
        supplementaryDelay+=maPort.maAction(MemCmd::ReadReq, addr,data.size(), data.data());
    }


    void init() override;

    unsigned int cacheBlockSize() const { return sys->cacheLineSize(); }

    Port &getPort(const std::string &if_name,
                  PortID idx=InvalidPortID) override;

};


}