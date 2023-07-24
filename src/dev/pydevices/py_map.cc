#include "dev/pydevices/py_map.hh"
#include "sim/init.hh"

namespace py= pybind11;
 namespace gem5{
using RegMap=PyMap<std::string,uint64_t>;
 static void pymap_init( py::module_ &m_internal){

            py::class_<RegMap>(m_internal, "PyRegDict")
            .def(py::init<>())
            .def(py::init<std::map<std::string,uint64_t>>())
            .def("__len__", &RegMap::size)
            .def("__getitem__", &RegMap::getitem ,py::arg("k"))
            .def("__setitem__", &RegMap::setitem,py::arg("key"),py::arg("__value__"))
            .def("__delitem__",&RegMap::delitem,py::arg("key"))
            .def("__contains__",&RegMap::contains,py::arg("key"))
            .def("keys",&RegMap::keys)
            .def("values",&RegMap::values)
            .def("__iter__", [](RegMap &r) { return py::make_iterator(r.begin(), r.end()); },
                         py::keep_alive<0, 1>() /* Essential: keep object alive while iterator exists */)
            ;
            py::implicitly_convertible<std::map<std::string,uint64_t>,RegMap>();
            py::implicitly_convertible<py::dict,RegMap>();
    }

    static EmbeddedPyBind embed_obj("PyRegDict",pymap_init,"");
}