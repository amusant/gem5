#include "pyproto/py_sim_object.hh"
#include "pybind11/pybind11.h"
namespace py = pybind11;

namespace gem5
{
PySimObjectBase::PyObj& PySimObjectBase::pyObj(){
    if(_pyObj!=nullptr)
        return *_pyObj; 
    /*trying the ugly workaroud*/
    py::module_ m5 = py::module_::import("m5.SimObject");
    py::object obj=m5.attr("instanceDict").attr("__getitem__")(name());
    if(!obj)
        panic("failed to extract obj from instanceDict"); 

    _pyObj=new py::object(std::move(obj));
    return *_pyObj;

}
void PySimObjectBase::setPyObj(PyObj & obj){
    _pyObj=new py::object(std::move(obj));
}
//void PySimObjectBase::startup(){
//        py::object& obj=pyObj();
//        py::object f=obj.attr("startup");
//        //calling startup python function
//        f.operator()<py::return_value_policy::reference>();
//}
PySimObjectBase::PySimObjectBase():_pyObj(nullptr){}
PySimObjectBase::~PySimObjectBase(){}
};