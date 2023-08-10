#include "pybind11/pybind11.h"
#include "pybind11/stl.h"
#include <pybind11/stl_bind.h>

namespace gem5{
    class DataVec{
        public:
        std::vector<uint8_t> d;
        public:
        DataVec(){}
        DataVec(const size_t& s):d(s){}
        DataVec(std::vector<uint8_t>& d_i):d(d_i){}
        DataVec(std::vector<uint8_t>&& d_i):d(d_i){}
        DataVec(DataVec &dv)=delete;
        DataVec(DataVec &&dv)=delete;
        DataVec& operator=(const gem5::DataVec& v){d=v.d;return *this;}
        size_t size(){return d.size();};
        uint8_t* data(){return d.data();};
    };

}
