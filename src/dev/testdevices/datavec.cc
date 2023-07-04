#include "dev/testdevices/datavec.hh"
#include "sim/init.hh"
namespace py= pybind11;
 namespace gem5{
 static void datavec_init( py::module_ &m_internal){
            //py::bind_vector<std::vector<uint8_t>>(m_internal, "DataVec",py::module_local());
            py::class_<DataVec>(m_internal, "DataVec")
            .def(py::init<const size_t&>())
            .def("__len__", [](const DataVec &v) { return v.d.size(); })
            .def("__getitem__", [](DataVec &v,size_t i){return v.d[i];} ,py::arg("i"))
            .def("__setitem__",[](DataVec &v,size_t i,uint8_t val){v.d[i]=val;} 
                ,py::arg("i"),py::arg("__value__"))
            .def("__repr__",[](DataVec &v) {std::string dataview;char  buff[8];
                for (auto a:v.d) {
                    snprintf(buff,8,"0x%hx,",a);
                    dataview.append(buff);
                }
                return "["+dataview+"]";
            });
            
    }

    static EmbeddedPyBind embed_obj("DataVec",datavec_init,"");
}