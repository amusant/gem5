#include "tools/section.h"
#include <arm_neon.h>
#include "aarch64/kernel_macro.h"
#include "aarch64/tools.h"
#include "common_def.h"
//*************************************
//Memsection
//*************************************
bMem_section_t bMem_section_init(char* start,char* end){
	bMem_section_t temp={.addr.ptr=start,.size=(end-start),.virt_addr.ptr=BAD_ADDR};
	return temp;
}
#define COPY_BLOCK_TYPE uint64x2x4_t
//#define COPY_BLOCK_TYPE char
void bMem_section_copy(bMem_section_t* dest,const bMem_section_t* src){
	size_t o=0;
	for(;((o+sizeof(COPY_BLOCK_TYPE))<dest->size && (o+sizeof(COPY_BLOCK_TYPE))<src->size);o+=sizeof(COPY_BLOCK_TYPE)){
		*((COPY_BLOCK_TYPE*)&(dest->addr.ptr[o]))=*((COPY_BLOCK_TYPE*)&src->addr.ptr[o]);
	}
	for(;((o<dest->size) && (o<src->size));o++){
		dest->addr.ptr[o]=src->addr.ptr[o];
	}
}

void bMem_section_set(bMem_section_t* sec,char c){
	size_t o=0;size_t big;
	char* big_ptr=(char*)&big;
	big_ptr[0]=c;big_ptr[1]=c;big_ptr[2]=c;big_ptr[3]=c;big_ptr[4]=c;big_ptr[5]=c;big_ptr[6]=c;big_ptr[7]=c;
	for(;o<sec->size;o+=sizeof(size_t)){
		*((size_t*)&(sec->addr.ptr[o]))=big;
	}
	if(o!=sec->size) o-=sizeof(size_t);
	for(;o<sec->size;o++){
		sec->addr.ptr[o]=c;
	}
}
bAddr_t bMem_section_CurrAddr(bMem_section_t* sec){
	
	return  ((GET_EL()<2)&&IS_MMU_ON())?sec->virt_addr:sec->addr;
}


void bMem_section_info(bMem_section_t* sec){
	dbg_printf("section @%llx:\n",sec);
	dbg_printf("\taddr=%llx\n",sec->addr);
	dbg_printf("\tsize=%llx\n",sec->size);
	dbg_printf("\tvirt_addr=%llx\n",sec->virt_addr);
	dbg_printf("\tphys[%llx:%llx]\n",sec->addr,sec->addr.raw+sec->size);
	dbg_printf("\tvirt[%llx:%llx]\n",sec->virt_addr,sec->virt_addr.raw+sec->size);
}