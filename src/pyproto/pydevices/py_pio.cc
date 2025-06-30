

#include "pyproto/pydevices/py_pio.hh"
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
            regs(p.regs),saved(p.saved)
        {

             DPRINTF(PyPio, "PyPioDevice created: r=%i, c=%i\n",p.regs.size(),p.saved.size());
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
        
        pybind11::object& obj=pyObj();
        pybind11::object f=obj.attr("read");
        PyData vec{std::vector<uint8_t>(pkt->getPtr<char>(),pkt->getPtr<char>()+pkt->getSize())};
        //From python read(self,daddr,data,secure)
        [[maybe_unused]] bool ret=
            f.operator()<py::return_value_policy::reference>(daddr,vec,pkt->isSecure()).cast<bool>();
        //copying response to the packet
        memcpy(pkt->getPtr<char>(),vec.data(),vec.size());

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

        pybind11::object& obj=pyObj();
        pybind11::object f=obj.attr("write");
        PyData vec{std::vector<uint8_t>(pkt->getPtr<char>(),pkt->getPtr<char>()+pkt->getSize())};
        //From python write(self,daddr,data,secure)
        [[maybe_unused]] bool ret=
            f.operator()<py::return_value_policy::reference>(daddr,vec,pkt->isSecure()).cast<bool>();
        

        pkt->makeAtomicResponse();
        
        return pioDelay;
    }

    void PyPioDevice::serialize( CheckpointOut &cp) const
    {   
        SERIALIZE_MAP(regs);
        SERIALIZE_MAP(saved);
    }

    void PyPioDevice::unserialize( CheckpointIn &cp)
    {
        UNSERIALIZE_MAP(regs);
        UNSERIALIZE_MAP(saved);
       
    }

}