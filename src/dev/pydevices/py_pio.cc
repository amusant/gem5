

#include "dev/pydevices/py_pio.hh"
#include "debug/PyPio.hh"
#include <string>
#include <stdlib.h>
#include "pybind11/pybind11.h"
#include "pybind11/stl.h"
#include <pybind11/stl_bind.h>
#include "sim/init.hh"
PYBIND11_MAKE_OPAQUE(std::vector<uint8_t>);

namespace gem5{
    namespace py= pybind11;
    PyPioDevice::PyPioDevice(Params &p):BasicPioDevice(p,p.pio_size),
            regs(p.regs),config(p.config)
        {

             DPRINTF(PyPio, "PyPioDevice created: r=%i, c=%i\n",p.regs.size(),p.config.size());
    }
    void PyPioDevice::startup(){
        py::object& obj=pyObj();
        py::object f=obj.attr("startup");
        //calling startup python function
        f.operator()<py::return_value_policy::reference>();
    }
    
    Tick PyPioDevice::read(PacketPtr pkt){
        assert(pkt->getAddr() >= pioAddr && pkt->getAddr() < pioAddr + pioSize);

        Addr daddr = pkt->getAddr() - pioAddr;
        DPRINTF(PyPio, "(@%llx) read register %#x\n", pioAddr,daddr);
        memset((void*)pkt->getPtr<char>(),0,pkt->getSize());
        handlePacket(daddr,pkt->getPtr<char>(),pkt->getSize(),false);
        pkt->makeAtomicResponse();
       
        return pioDelay;
    }

    Tick PyPioDevice::write(PacketPtr pkt){
        Addr daddr = pkt->getAddr() - pioAddr;
        assert(pkt->getAddr() >= pioAddr && pkt->getAddr() < pioAddr + pioSize);
        std::string data;
        if(gem5::debug::PyPio){
            const char* dataPtr=pkt->getPtr<char>();
            for (int i=0;i<pkt->getSize();i++){
                std::stringstream ss;
                ss<< std::hex << dataPtr[i]; 
                std::string res ( ss.str() );
                data.append(res);
            }
            DPRINTF(PyPio, "(@%llx) write register %#x with %s\n", pioAddr,daddr,data.c_str());
        }
        handlePacket(daddr,pkt->getPtr<char>(),pkt->getSize(),true);
        pkt->makeAtomicResponse();
        
        return pioDelay;
    }
    bool PyPioDevice::tryHandlePacket(Addr daddr,char* dataptr,size_t size,bool write){
        return handlePacket(daddr,dataptr,size,write);
    }

    bool PyPioDevice::handlePacket(Addr daddr,char* dataptr,size_t size,bool write){
        //std::vector<char> data(dataptr,dataptr+size);

        pybind11::object& obj=pyObj();
        pybind11::object f=obj.attr("handlePacket");
        DataVec vec{std::vector<uint8_t>(dataptr,dataptr+size)};
        PyPioPacket p(daddr,vec,size,write);
        bool ret=f.operator()<py::return_value_policy::reference>(p).cast<bool>();
        memcpy(dataptr,p.data.d.data(),size);
        return ret;
    }
    void PyPioDevice::serialize( CheckpointOut &cp) const
    {   
        SERIALIZE_MAP(regs);
        SERIALIZE_MAP(config);
    }

    void PyPioDevice::unserialize( CheckpointIn &cp)
    {
        UNSERIALIZE_MAP(regs);
        UNSERIALIZE_MAP(config);
       
    }

}