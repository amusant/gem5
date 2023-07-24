
#include "base/types.hh"
#include "dev/pydevices/py_packet.hh"
#include "sim/init.hh"
#include "pybind11/pybind11.h"
#include "pybind11/stl.h"
#include <pybind11/stl_bind.h>
namespace py= pybind11;
namespace gem5{
    static void pio_packet_module_init( py::module_ &m_internal){
            py::class_<PyPioPacket>(m_internal, "PyPioPacket")
            .def(py::init<>())
            .def_readwrite("daddr", &PyPioPacket::daddr)
            .def_readwrite("size", &PyPioPacket::size)
            .def_readwrite("data", &PyPioPacket::data,py::return_value_policy::reference)
            .def_readwrite("write", &PyPioPacket::write);
            
    }

    static EmbeddedPyBind embed_obj("PyPioPacket",pio_packet_module_init,"");

}