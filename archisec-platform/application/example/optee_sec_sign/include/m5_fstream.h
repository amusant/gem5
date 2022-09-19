#include <iostream>
#include <stdint.h>
namespace gem5{
    class writefile : std::ostream{
            char* filename;
            uint64_t curr_off;
        public:
        writefile(const char* filename): filename(){
            curr_off;
        }
    }
}

