
#include "dev/pydevices/datavec.hh"
namespace gem5{
    struct PyPioPacket{
        Addr daddr;
        DataVec data;
        size_t size;
        bool write;
        PyPioPacket(){}
        PyPioPacket(Addr daddr,size_t size,bool write):daddr(daddr),
            data(size),size(size),write(write){}
        PyPioPacket(Addr daddr,DataVec& data,size_t size,bool write):daddr(daddr),
            data(data.d),size(size),write(write){}
    };
}