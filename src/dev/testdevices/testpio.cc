

#include "dev/testdevices/testpio.hh"
#include "debug/TestPio.hh"
#include <string>
#include <stdlib.h>
#include "pybind11/pybind11.h"
#include "pybind11/stl.h"
#include <pybind11/stl_bind.h>
#include "sim/init.hh"
PYBIND11_MAKE_OPAQUE(std::vector<uint8_t>);

namespace gem5{
    struct PioPacket{
        Addr daddr;
        std::vector<uint8_t> data;
        size_t size;
        bool write;
    };
    namespace py= pybind11;
    static void pio_packet_module_init( py::module_ &m_internal){
            py::class_<PioPacket>(m_internal, "PioPacket")
            .def(py::init<>())
            .def_readwrite("daddr", &PioPacket::daddr)
            .def_readwrite("size", &PioPacket::size)
            .def_readwrite("data", &PioPacket::data)
            .def_readwrite("write", &PioPacket::write);
            py::bind_vector<std::vector<uint8_t>>(m_internal, "DataVec");
    }

    static EmbeddedPyBind embed_obj("PioPacket",pio_packet_module_init,"TestPioDevice");

    TestPioDevice::TestPioDevice(Params &p): BasicPioDevice(p,p.pio_size){
    }

    

    Tick TestPioDevice::read(PacketPtr pkt){
        assert(pkt->getAddr() >= pioAddr && pkt->getAddr() < pioAddr + pioSize);

        Addr daddr = pkt->getAddr() - pioAddr;
        DPRINTF(TestPio, "(@%llx) read register %#x\n", pioAddr,daddr);
        memset((void*)pkt->getPtr<char>(),0,pkt->getSize());
        handlePacket(daddr,pkt->getPtr<char>(),pkt->getSize(),false);
        pkt->makeAtomicResponse();
       
        return pioDelay;
    }

    Tick TestPioDevice::write(PacketPtr pkt){
        Addr daddr = pkt->getAddr() - pioAddr;
        assert(pkt->getAddr() >= pioAddr && pkt->getAddr() < pioAddr + pioSize);
        std::string data;
        if(gem5::debug::TestPio){
            const char* dataPtr=pkt->getPtr<char>();
            for (int i=0;i<pkt->getSize();i++){
                std::stringstream ss;
                ss<< std::hex << dataPtr[i]; 
                std::string res ( ss.str() );
                data.append(res);
            }
            DPRINTF(TestPio, "(@%llx) write register %#x with %s\n", pioAddr,daddr,data.c_str());
        }
        handlePacket(daddr,pkt->getPtr<char>(),pkt->getSize(),true);
        pkt->makeAtomicResponse();
        
        return pioDelay;
    }
    bool TestPioDevice::tryHandlePacket(Addr daddr,char* dataptr,size_t size,bool write){
        return handlePacket(daddr,dataptr,size,write);
    }

    bool TestPioDevice::handlePacket(Addr daddr,char* dataptr,size_t size,bool write){
        //std::vector<char> data(dataptr,dataptr+size);

        pybind11::object& obj=pyObj();
        pybind11::object f=obj.attr("handlePacket");
        
        PioPacket p={daddr,
            std::vector<uint8_t>(dataptr,dataptr+size)
            ,size,write};
        bool ret=f.operator()<py::return_value_policy::reference>(p).cast<bool>();
        memcpy(dataptr,p.data.data(),size);
        return ret;
    }
}