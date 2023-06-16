

#include "dev/testpiodevice.hh"
#include "debug/TestPio.hh"
#include <string>
#include <stdlib.h>
#include "pybind11/pybind11.h"
#include "pybind11/stl.h"
namespace gem5{

    TestPioDevice::TestPioDevice(Params &p): BasicPioDevice(p,p.pio_size){
    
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
    bool TestPioDevice::tryHandlePacket(Addr daddr,char* dataptr,size_t size,bool write){
        return handlePacket(daddr,dataptr,size,write);
    }
    bool TestPioDevice::handlePacket(Addr daddr,char* dataptr,size_t size,bool write){
        std::vector<char> data(dataptr,dataptr+size);
        pybind11::object& obj=pyObj();
        pybind11::object f=obj.attr("handlePacket");
        bool ret=f(daddr,size,data,write).cast<bool>();
        return ret;
    }
}