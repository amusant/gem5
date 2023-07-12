#include "dev/testdevices/testma.hh"


#include <algorithm>
#include <cassert>
#include <cstring>
#include <utility>

#include "base/logging.hh"
#include "base/trace.hh"
#include "debug/TestMA.hh"
#include "debug/Drain.hh"
#include "sim/clocked_object.hh"
#include "sim/system.hh"
namespace gem5{

PacketPtr
TestMaPort::MaReqState::createPacket()
{
    RequestPtr req = std::make_shared<Request>(
            gen.addr(), gen.size(), flags, id);
    req->setStreamId(sid);
    req->setSubstreamId(ssid);
    req->taskId(context_switch_task_id::DMA);

    PacketPtr pkt = new Packet(req, cmd);

    if (data)
        pkt->dataStatic(data + gen.complete());

    pkt->senderState = this;
    return pkt;
}


TestMaPort::TestMaPort(ClockedObject *dev, System *s,
                 uint32_t sid, uint32_t ssid)
    : RequestPort(dev->name() + ".ma", dev),
      device(dev), sys(s), requestorId(s->getRequestorId(dev)),
      defaultSid(sid), defaultSSid(ssid), cacheLineSize(s->cacheLineSize())
{ }


Tick
TestMaPort::maAction(Packet::Command cmd, Addr addr, int size,
                   uint8_t *data,Request::Flags flag)
{
    DPRINTF(TestMA, "Starting MA for addr: %#x size: %d \n", addr, size);

    // One DMA request sender state for every action, that is then
    // split into many requests and packets based on the block size,
    // i.e. cache line size.
    MaReqState state(cmd, addr, cacheLineSize, size,
                data, flag, requestorId, defaultSid, defaultSSid);

    // In zero time, also initiate the sending of the packets for the request
    // we have just created. For atomic this involves actually completing all
    // the requests.
    
    Tick delay=0;
    const bool bypass = sys->bypassCaches();
   do{
        delay+=bypass ? sendAtomicBdReq(&state) : sendAtomicReq(&state);
        // Check if we're done, since handleResp may delete state.
   }while (state.gen.next());
   return  delay;
}

Port &
TestMaDevice::getPort(const std::string &if_name, PortID idx)
{
    if (if_name == "ma") {
        return maPort;
    }
    return PioDevice::getPort(if_name, idx);
}

Tick TestMaPort::handleRespPacket(PacketPtr pkt,Tick lat){
    auto *state = dynamic_cast<MaReqState*>(pkt->senderState);
    assert(pkt->isResponse());
    // Update the number of bytes received based on the request rather
    // than the packet as the latter could be rounded up to line sizes.
    Tick delay= handleResp(state,pkt->getAddr(),pkt->getSize(),lat);
    delete pkt;
    return delay;
}
Tick TestMaPort::handleResp(MaReqState *state, Addr addr, Addr size, Tick lat){
    state->numBytes +=size;
    assert(state->totBytes >= state->numBytes);
    return lat;
}

Tick
TestMaPort::sendAtomicReq(MaReqState *state)
{
    PacketPtr pkt = state->createPacket();
    DPRINTF(TestMA, "Sending  DMA for addr: %#x size: %d\n",
            state->gen.addr(), state->gen.size());
    Tick lat = sendAtomic(pkt);
    if (gem5::debug::TestMA){
        std::string dataview;uint8_t* ptr=pkt->getPtr<uint8_t>();
        char  buff[8];
        for (int i = 0; i < pkt->getSize(); i++) {
            snprintf(buff,8,"%hx,",ptr[i]);
            dataview.append(buff);
        }
        DPRINTF(TestMA, "Receive DMA for addr: %#x size: %d with (%s)\n",
            state->gen.addr(), state->gen.size(),dataview);
    }
    
    return handleRespPacket(pkt,lat);
    
}




Tick
TestMaPort::sendAtomicBdReq(MaReqState *state)
{
    Tick delay;

    auto bd_it = memBackdoors.contains(state->gen.addr());
    if (bd_it == memBackdoors.end()) {
        // We don't have a backdoor for this address, so use a packet.

        PacketPtr pkt = state->createPacket();
        DPRINTF(TestMA, "Sending DMA for addr: %#x size: %d\n",
                state->gen.addr(), state->gen.size());

        MemBackdoorPtr bd = nullptr;
        Tick lat = sendAtomicBackdoor(pkt, bd);

        // If we got a backdoor, record it.
        if (bd && memBackdoors.insert(bd->range(), bd) != memBackdoors.end()) {
            // Invalidation callback which finds this backdoor and removes it.
            auto callback = [this](const MemBackdoor &backdoor) {
                for (auto it = memBackdoors.begin();
                        it != memBackdoors.end(); it++) {
                    if (it->second == &backdoor) {
                        memBackdoors.erase(it);
                        return;
                    }
                }
                panic("Got invalidation for unknown memory backdoor.");
            };
            bd->addInvalidationCallback(callback);
        }

        // Check if we're done now, since handleResp may delete state.
        delay=handleRespPacket(pkt,lat);
    } else {
        // We have a backdoor that can at least partially satisfy this request.
        DPRINTF(TestMA, "Handling DMA for addr: %#x size %d through backdoor\n",
                state->gen.addr(), state->gen.size());

        const auto *bd = bd_it->second;
        // Offset of this access into the backdoor.
        const Addr offset = state->gen.addr() - bd->range().start();
        // How many bytes we still need.
        const Addr remaining = state->totBytes - state->gen.complete();
        // How many bytes this backdoor can provide, starting from offset.
        const Addr available = bd->range().size() - offset;

        // How many bytes we're going to handle through this backdoor.
        const Addr handled = std::min(remaining, available);

        // If there's a buffer for data, read/write it.
        if (state->data) {
            uint8_t *bd_data = bd->ptr() + offset;
            uint8_t *state_data = state->data + state->gen.complete();
            if (MemCmd(state->cmd).isRead())
                memcpy(state_data, bd_data, handled);
            else
                memcpy(bd_data, state_data, handled);
        }

        // Advance the chunk generator past this region of memory.
        state->gen.setNext(state->gen.addr() + handled);

        // Check if we're done now, since handleResp may delete state.
        delay=handleResp(state, state->gen.addr(), handled);
    }
    return delay;
}

void
TestMaDevice::maWrite(Addr addr, DataVec& data)
{
    supplementaryDelay+=maPort.maAction(MemCmd::WriteReq, addr, data.d.size(), data.d.data());
    if (gem5::debug::TestMA){
        std::string dataview;char  buff[8];
        for (auto a: data.d) {
            snprintf(buff,8,"0x%hx,",a);
            dataview.append(buff);
        }
        DPRINTF(TestMA, " maWrite for addr: %#x size: %d with (%s)\n",
          addr, data.d.size(),dataview);
    }    
}
void
TestMaDevice::maRead(Addr addr, DataVec& data)
{
    
    supplementaryDelay+=maPort.maAction(MemCmd::ReadReq, addr,data.d.size(), data.d.data());
    if (gem5::debug::TestMA){
        std::string dataview;char  buff[8];
        for (auto a: data.d) {
            snprintf(buff,8,"0x%hx,",a);
            dataview.append(buff);
        }
        DPRINTF(TestMA, " maRead for addr: %#x size: %d with (%s)\n",
          addr, data.d.size(),dataview);
    }
}


TestMaDevice::TestMaDevice(Params &p)
    : TestPioDevice(p), maPort(this, sys, p.sid, p.ssid)
{ }
void
TestMaDevice::init()
{
    panic_if(!maPort.isConnected(),
             "MA port of %s not connected to anything!", name());
    TestPioDevice::init();
}
DrainState
TestMaPort::drain()
{
        return DrainState::Drained;
}



}

