#include "python/pybind11/py_types.hh"
#include "sim/init.hh"
#include "pybind11/pybind11.h"
#include "pybind11/stl.h"

namespace py= pybind11;

//MACRO to implement a string map to a type store_t
#define MACRO_PY_MAP(name,key_t,store_t,m_internal) \
     py::class_<PyMap<key_t,store_t>>(m_internal, name) \
            .def(py::init<>()) \
            .def(py::init<std::map<key_t,store_t>>())\
            .def("__len__", &PyMap<key_t,store_t>::size) \
            .def("__getitem__", &PyMap<key_t,store_t>::getitem ,py::arg("k"))\
            .def("__setitem__", &PyMap<key_t,store_t>::setitem,py::arg("key"),py::arg("__value__"))\
            .def("__delitem__",&PyMap<key_t,store_t>::delitem,py::arg("key"))\
            .def("__contains__",&PyMap<key_t,store_t>::contains,py::arg("key"))\
            .def("keys",&PyMap<key_t,store_t>::keys)\
            .def("values",&PyMap<key_t,store_t>::values)\
            .def("__iter__", [](PyMap<key_t,store_t> &r) { return py::make_iterator(r.begin(), r.end()); },\
                         py::keep_alive<0, 1>() /* Essential: keep object alive while iterator exists */)\
            ;\
            py::implicitly_convertible<std::map<key_t,store_t>,PyMap<key_t,store_t>>();\
            py::implicitly_convertible<py::dict,PyMap<key_t,store_t>>();\


 namespace gem5{
    static void py_data_init( py::module_ &m_internal){
               py::class_<PyData>(m_internal, "PyData")
               .def(py::init<const size_t&>())
               .def("__len__", [](const PyData &v) { return v.d.size(); })
               .def("__getitem__", [](PyData &v,size_t i){return v.d[i];} ,py::arg("i"))
               .def("__setitem__",[](PyData &v,size_t i,uint8_t val){v.d[i]=val;} 
                   ,py::arg("i"),py::arg("__value__"))
               .def("__repr__",[](PyData &v) {std::string dataview;char  buff[8];
                   for (auto a:v.d) {
                       snprintf(buff,8,"0x%hx,",a);
                       dataview.append(buff);
                   }
                   return "["+dataview+"]";
               });
               
       }

    static void pytypes_init( py::module_ &m_internal){
            py_data_init(m_internal);
            MACRO_PY_MAP("PyRegDict",std::string,uint64_t,m_internal);
            MACRO_PY_MAP("PyUint64Map",uint64_t,uint64_t,m_internal);
            MACRO_PY_MAP("PyStrDict",std::string,std::string,m_internal);
    }

    static EmbeddedPyBind embed_obj("types",pytypes_init,"");
}