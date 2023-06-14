

#include "dev/testpiodevice.hh"
#include "debug/TestPio.hh"
#include <string>
#include <stdlib.h>
namespace gem5{

    TestPioDevice::TestPioDevice(const Params &p): BasicPioDevice(p,p.pio_size) {

    }

    

    Tick TestPioDevice::read(PacketPtr pkt){
        assert(pkt->getAddr() >= pioAddr && pkt->getAddr() < pioAddr + pioSize);

        Addr daddr = pkt->getAddr() - pioAddr;

        DPRINTF(TestPio, "(@%llx) read register %#x\n", pioAddr,daddr);
        return pioDelay;
    }

    Tick TestPioDevice::write(PacketPtr pkt){
        Addr daddr = pkt->getAddr() - pioAddr;
        assert(pkt->getAddr() >= pioAddr && pkt->getAddr() < pioAddr + pioSize);
        std::string data;
        const char* dataPtr=pkt->getPtr<char>();
        for (int i=0;i<pkt->getSize();i++){
            std::stringstream ss;
            ss<< std::hex << dataPtr[i]; 
            std::string res ( ss.str() );
            data.append(res);
        }
        DPRINTF(TestPio, "(@%llx) write register %#x with %s\n", pioAddr,daddr,data.c_str());
        return pioDelay;
    }

}