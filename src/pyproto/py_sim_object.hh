#include "python/pybind11/py_types.hh"
#include "sim/sim_object.hh"
namespace gem5{
class PySimObject:private Named{


    using PyObj=pybind11::object;
    PyObj* _pyObj;
    /**
     * @return This function returns the associated Python Object
     *
     * @ingroup api_simobject
     */
    public:
    PyObj &pyObj();

    void setPyObj(PyObj & obj);

    PySimObject();

    virtual ~PySimObject();

};
}