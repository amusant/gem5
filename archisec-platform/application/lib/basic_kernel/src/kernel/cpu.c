#include "kernel/cpu.h"

#include <string.h>

__asm (".align 12");
EXCEPTION_HANDLER_TEXT(cpu_original_exception_text,cpu_original_exception_handler);
__asm (".align 12");
extern char cpu_original_exception_text;
extern char cpu_original_exception_handler;

bCPU_t* bCPU_init(void* data_page,void* text_page,size_t page_size){
    bCPU_t* cpu=(bCPU_t*)(data_page);
    
    cpu->text_page.v=text_page;
    cpu->data_page.v=data_page;
    cpu->granule_s=page_size;
    /*EL1*/
    cpu->handler_el1.except_stack=data_page+cpu->granule_s-sizeof(size_t);
    cpu->handler_el1.vbar=text_page;
    /*EL2*/
    cpu->handler_el2.except_stack=data_page+cpu->granule_s-sizeof(size_t);
    cpu->handler_el2.vbar=text_page;
    /*EL3*/
    cpu->handler_el3.except_stack=data_page+cpu->granule_s-sizeof(size_t);
    cpu->handler_el3.vbar=text_page;

    memcpy(text_page,&cpu_original_exception_text,page_size);
    size_t handler_text_offset=&cpu_original_exception_handler-&cpu_original_exception_text;
    //setting handler reference
    bException_handler_t** handler=text_page+handler_text_offset;
    handler[0]=&cpu->handler_el1;//0x804a8280
    handler[1]=&cpu->handler_el2;
    handler[2]=&cpu->handler_el3;
    return cpu;
}

void bCPU_exception_routine(bCPU_t* cpu,bException_routine_table2_t* routine_table,int EL){
    switch(EL){
        case 1:
            cpu->handler_el1.exception_table2=routine_table;
        break;
        case 2:
            cpu->handler_el2.exception_table2=routine_table;
        break;
        case 3:
            cpu->handler_el3.exception_table2=routine_table;
        break;
    }
}

void  bCPU_vbar(bCPU_t* cpu){
    size_t handler_text_offset=&cpu_original_exception_text-&cpu_original_exception_handler;
    bException_handler_t** handler=PHY_(cpu,text_page)+handler_text_offset;
    switch(GET_EL()){
        case 3:
            cpu->handler_el3.except_stack=PHY_(cpu,data_page)+cpu->granule_s-sizeof(size_t);
            cpu->handler_el3.vbar=PHY_(cpu,text_page);
            cpu->handler_el3.exception_table2=PHY_(cpu,routine_table_el3);
            dbg_printf("setting VBAR_EL3 to=%llx\n",cpu->handler_el3.vbar);
            SET_SREG(VBAR_EL3, cpu->handler_el3.vbar );
        case 2:
            cpu->handler_el2.except_stack=PHY_(cpu,data_page)+cpu->granule_s-sizeof(size_t);
            cpu->handler_el2.vbar=PHY_(cpu,text_page);
            cpu->handler_el2.exception_table2=PHY_(cpu,routine_table_el2);
            dbg_printf("setting VBAR_EL2 to=%llx\n",cpu->handler_el2.vbar);
            SET_SREG(VBAR_EL2, cpu->handler_el2.vbar );
        case 1:
            cpu->handler_el1.except_stack=PHY_(cpu,data_page)+cpu->granule_s-sizeof(size_t);
            cpu->handler_el1.vbar=PHY_(cpu,text_page);
            cpu->handler_el1.exception_table2=PHY_(cpu,routine_table_el1);
            dbg_printf("setting VBAR_EL1 to=%llx\n",cpu->handler_el1.vbar);
            SET_SREG(VBAR_EL1, cpu->handler_el1.vbar );
    }

}
bContext_storage_t* bCPU_routine_example(bContext_storage_t* ctx,bException_handler_t* handler){
    dbg_printf("CPU routine example");
    bContext_storage_info(ctx);
    return ctx;
}
void bCPU_default_routine(bException_routine_table2_t* routine){
    routine->EL0_t.FIQ=bCPU_routine_example;
    routine->EL0_t.IRQ=bCPU_routine_example;
    routine->EL0_t.SError=bCPU_routine_example;
    routine->EL0_t.Synchronous=bCPU_routine_example;

    routine->ELX_t.Synchronous=bCPU_routine_example;
    routine->ELX_t.FIQ=bCPU_routine_example;
    routine->ELX_t.IRQ=bCPU_routine_example;
    routine->ELX_t.SError=bCPU_routine_example;

    routine->LOWER_EL32_t.Synchronous=bCPU_routine_example;
    routine->LOWER_EL32_t.FIQ=bCPU_routine_example;
    routine->LOWER_EL32_t.IRQ=bCPU_routine_example;
    routine->LOWER_EL32_t.SError=bCPU_routine_example;

    routine->LOWER_EL64_t.Synchronous=bCPU_routine_example;
    routine->LOWER_EL64_t.FIQ=bCPU_routine_example;
    routine->LOWER_EL64_t.IRQ=bCPU_routine_example;
    routine->LOWER_EL64_t.SError=bCPU_routine_example;

}

