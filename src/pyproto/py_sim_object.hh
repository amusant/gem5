#include "python/pybind11/py_types.hh"

#include "sim/sim_object.hh"
//#include "params/PySimObject.hh"

namespace pybind11{
    class object;class handle;
    namespace detail{
      template<class T> class object_api;
      class pyobject_tag;
    }
}

namespace gem5{
class PySimObjectBase{
    public:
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
    PySimObjectBase();

    virtual ~PySimObjectBase();
   
};
template <typename sim_object>
class PySimObject : public sim_object, public PySimObjectBase{
    public:
    using Params= typename sim_object::Params;
    using sim_object::init;
    PySimObject(const Params &p):sim_object(p),PySimObjectBase(){}
    void CCstartup() {
        sim_object::startup();
    }
    virtual ~PySimObject(){}

};
};