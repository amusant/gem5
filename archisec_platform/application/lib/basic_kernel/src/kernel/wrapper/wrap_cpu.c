

#include "kernel/wrapper.h"

/*
ker->cpu_count
ker->cpus[cpu_count]
*/
#define PAGE_SIZE (4*1024ull)
void bKernel_init_cpus(bKernel_t* ker,int count){
    bKernel_mutex_lock(ker);
    ker->cpu_count = count;
    ker->cpus.v=bReserve_alloc_unsafe(ker,count*sizeof(bCPU_t*));
    for(int i=0;i<count;i++){
        void* data_page=bReserve_alloc_by_PageEntry_unsafe(ker,PAGE_SIZE,bPageEntry_KERNEL_PAGE);
        void* text_page=bReserve_alloc_by_PageEntry_unsafe(ker,PAGE_SIZE,bPageEntry_KERNEL_PAGE);
        bCPU_t * cpu=bCPU_init(data_page,text_page,PAGE_SIZE);
        cpu->routine_table_el1.v=&ker->main_exception_table_el1;
        cpu->routine_table_el2.v==&ker->main_exception_table_el2;
        cpu->routine_table_el3.v==&ker->main_exception_table_el3;
        PHY_(ker,cpus)[i].v=cpu;
        bKernel_map_phys_with_PageEntry(ker,text_page,PAGE_SIZE,bPageEntry_KERNEL_EXEC_PAGE);
    }
   bKernel_init_default_exception(ker);
   bKernel_mutex_unlock(ker);
}
bContext_storage_t* bKernel_default_exception_routine(bContext_storage_t* ctx,bException_handler_t* handler,size_t routine_offset){
    dbg_printf("default exception test : %llx \n",routine_offset);
    bContext_storage_info(ctx);
    ctx->PC=(void*)((size_t)ctx->PC+4);
    return ctx;
}
#define DEFAULT_EL_ROUTINE_TABLE {bKernel_default_exception_routine,bKernel_default_exception_routine,bKernel_default_exception_routine,bKernel_default_exception_routine}
void bKernel_init_default_exception(bKernel_t* ker){
    bException_routine_table2_t def_table={DEFAULT_EL_ROUTINE_TABLE,DEFAULT_EL_ROUTINE_TABLE,DEFAULT_EL_ROUTINE_TABLE,DEFAULT_EL_ROUTINE_TABLE};
    ker->main_exception_table_el1=def_table;
    ker->main_exception_table_el2=def_table;
    ker->main_exception_table_el3=def_table;
}


void bKernel_register_cpus(bKernel_t* ker){
    
}

void bKernel_vbar(bKernel_t* ker){
    size_t cpuid=get_cpuid();
    bCPU_t* cpu=PHY_ACCESS(ker,PHY_(ker,cpus)[cpuid]);
    if(GET_EL()){

    }
    bCPU_vbar(cpu);
}