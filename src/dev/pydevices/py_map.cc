#include "dev/pydevices/py_map.hh"
#include "sim/init.hh"

namespace py= pybind11;

#define MACRO_PY_MAP(name,store_t,m_internal) \
     py::class_<PyMap<std::string,store_t>>(m_internal, name) \
            .def(py::init<>()) \
            .def(py::init<std::map<std::string,store_t>>())\
            .def("__len__", &PyMap<std::string,store_t>::size) \
            .def("__getitem__", &PyMap<std::string,store_t>::getitem ,py::arg("k"))\
            .def("__setitem__", &PyMap<std::string,store_t>::setitem,py::arg("key"),py::arg("__value__"))\
            .def("__delitem__",&PyMap<std::string,store_t>::delitem,py::arg("key"))\
            .def("__contains__",&PyMap<std::string,store_t>::contains,py::arg("key"))\
            .def("keys",&PyMap<std::string,store_t>::keys)\
            .def("values",&PyMap<std::string,store_t>::values)\
            .def("__iter__", [](PyMap<std::string,store_t> &r) { return py::make_iterator(r.begin(), r.end()); },\
                         py::keep_alive<0, 1>() /* Essential: keep object alive while iterator exists */)\
            ;\
            py::implicitly_convertible<std::map<std::string,store_t>,PyMap<std::string,store_t>>();\
            py::implicitly_convertible<py::dict,PyMap<std::string,store_t>>();\

 namespace gem5{
using RegMap=PyMap<std::string,uint64_t>;

 static void pymap_init( py::module_ &m_internal){
            MACRO_PY_MAP("PyRegDict",uint64_t,m_internal);
            MACRO_PY_MAP("PyStrDict",std::string,m_internal);
    }

    static EmbeddedPyBind embed_obj("PyMap",pymap_init,"");
}