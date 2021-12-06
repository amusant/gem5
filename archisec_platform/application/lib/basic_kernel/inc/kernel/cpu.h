#pragma once
#include "kernel/exception.h"
#include "kernel/phys_ptr.h"

//per CPU struct
struct bCPU_S{
    int id;
    size_t granule_s;//page size

    //data_page
    //there should be no direct modification to handler (there are only modified when setting the vbar)
    bException_handler_t handler_el3;
    bException_handler_t handler_el2;
    bException_handler_t handler_el1;

    PHY_PTR(bException_routine_table2_t)  routine_table_el1;
    PHY_PTR(bException_routine_table2_t)  routine_table_el2;
    PHY_PTR(bException_routine_table2_t)  routine_table_el3;

    PHY_PTR(void) text_page;//this page is dedicated to running exception routine
    PHY_PTR(void) data_page;//data page is also where the struct is located
    
};

typedef struct bCPU_S bCPU_t;
bCPU_t* bCPU_init(void* data_page,void* text_page,size_t page_size);



void bCPU_exception_routine(bCPU_t* cpu, bException_routine_table2_t* routine_table,int EL);
void bCPU_vbar(bCPU_t* cpu);

