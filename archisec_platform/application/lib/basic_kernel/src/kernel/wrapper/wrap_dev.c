#include "kernel/wrapper.h"
#include <string.h>
#include <stdarg.h>
#include <aarch64/kernel_macro.h>


//*****************************************************************
//DTB/DEVICE WRAPPER
//*****************************************************************
extern char _bootmem_start,_bootmem_end;
void bKernel_dtb_extract(bKernel_t* ker){
	void* dtb=bMem_section_CurrAddr(&ker->dtb).ptr;
	bKernel_init_cpus(ker,bDTB_count_CPU(dtb));
	//bDTB_dbg_info(ker->dtb.addr.ptr);
	//bPT_head_t* demo_table = bPT_init_size(bKernel_alloc(ker,10*1024*1024),10*1024*1024);
	//demo_table->info.TTBR= 2;
	//bPT_MemSection_t bootmem_map;
	//bPT_MemSection_t devices_map;
	//bPT_MemSection_t ram_map;
	
	
	ker->dev_map.mem=bDTB_get_device_bound(dtb);
	ker->ram_map.mem=bDTB_get_ram(dtb);

	if(ker->kernel_mode){
		ker->bootmem_map.mem=bMem_section_init((void*)0x0,ker->dev_map.mem.addr.raw);
	}else{
		ker->bootmem_map.mem=bMem_section_init(&_bootmem_start,&_bootmem_end);
	}
	//bKernel_printf(ker,"RAM MAP:");
	//bMem_section_info(&ker->ram_map.mem);
	//bMem_section_info(&ker->bootmem_map.mem);
	//bKernel_printf(ker,"DEV MAP:");
	//bMem_section_info(&ker->dev_map.mem);
	



	ker->bootmem_map.mem.virt_addr.raw=ker->bootmem_map.mem.addr.raw;
	ker->dev_map.mem.virt_addr.raw=ker->dev_map.mem.addr.raw;
	ker->ram_map.mem.virt_addr.raw=ker->ram_map.mem.addr.raw;
	//bMem_section_info(&ker->ram_map.mem);

	//bPT_entry_t ram_entry=DEFAULT_TABLE_ENTRY,dev_entry=DEFAULT_TABLE_ENTRY,boot_entry=DEFAULT_TABLE_ENTRY;
	ker->ram_map.template.raw= PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX1;
	ker->dev_map.template.raw= PT_LOW_AF | PT_LOW_SH_INNER  | PT_LOW_AP_RW_EL1 | PT_LOW_IDX0;
	ker->bootmem_map.template.raw= PT_LOW_AF | PT_LOW_SH_OUTER  | PT_LOW_AP_R_EL1 | PT_LOW_IDX1;
	bPT_page_info_t ram_info=bPT_map_section(PHY_(ker,phys_pt_head),&ker->ram_map);
	bPT_page_info_t dev_info=bPT_map_section(PHY_(ker,phys_pt_head) ,&ker->dev_map);
	bMem_section_info(&ker->ram_map.mem);
	bMem_section_info(&ker->dev_map.mem);
	if(!ker->kernel_mode){
		bPT_page_info_t boot_info=bPT_map_section(PHY_(ker,phys_pt_head) ,&ker->bootmem_map);
	}
	//bPT_dbg_page_info(&ram_info);
	//bPT_dbg_page_info(&dev_info);
	//bPT_head_dbg_info(demo_table,0);
	bList_t* list=bKernel_reserve_list(ker);
	bDTB_extract_device(list,dtb,NULL,NULL,"uart");
	//bDTB_extract_device(list,dtb,NULL,NULL,"serial");
	ker->uart_list=bKernel_reserve_list(ker);
	bList_foreach(item,list){
		bDevice_t* dev=item->data;
		dev->vaddr=bKernel_dev_vaddr(ker,dev->paddr);
		bUART_t uart=bUART_init_dtb(dev,dtb);
		*((bUART_t*)bList_push(ker->uart_list,sizeof(bUART_t)))=uart;
		bUART_t* uart2=ker->uart_list->tail->data; 
	}
	bKernel_free_list(list);
}

char* bKernel_get_boot_args(bKernel_t* ker){
	return bDTB_get_boot_args(bMem_section_CurrAddr(&ker->dtb).ptr);
}
void bKernel_extract_args(bKernel_t * ker){
	
	char* bootargs=bKernel_get_boot_args(ker);
	//dbg_printf("%s\n",bootargs);
	char* commandline=bootargs;
	char* pch=strpbrk ( commandline,"\" '");

	char* comma_start=NULL;
	char* comma_end=NULL;
	char* last_pch=commandline;
	bList_t* arg_list=bKernel_alloc_list(ker);
	while(*last_pch!='\0'){
		if(*(pch)=='\"' || *(pch)=='\''){
			if(comma_start==NULL){
				comma_start=pch;
			}else if(comma_end==NULL){
			  comma_end=pch;
			}
		}else{
			int len=0;
			if(comma_start==NULL && comma_end==NULL){
				len=pch-last_pch;
				comma_start=last_pch;
				comma_end=pch;
				
			}else if(comma_start!=NULL && comma_end!=NULL){
				len=comma_end-comma_start;
			}
			if(len>0){
				char* arg;
				arg=bKernel_alloc(ker,len);
				strncpy(arg,comma_start+1,len);
				arg[len-1]='\0';
				*((char**)bList_push(arg_list,sizeof(char*)))=arg;
			}
			if(comma_start!=NULL && comma_end!=NULL){
				comma_start=NULL;
				comma_end=NULL;
			}				
		}
		last_pch=pch;
		if(pch!=NULL)pch=strpbrk (pch+1,"\" '");
		if(pch==NULL)pch=commandline+strlen(commandline);
	}
	size_t len;
	ker->argv=bList_to_array(arg_list,&len);
	ker->argc=len;
	bKernel_free_list(arg_list);
	
}

//kernel UART
int bKernel_have_uart(bKernel_t* ker){
	return (ker->uart_list!=BAD_ADDR && ker->uart_list->length>0);
}

bUART_t* bKernel_get_uart(bKernel_t * ker,int i){
	if(i<0)i=ker->uart_list->length+i;
	if(i<ker->uart_list->length){
		return (bUART_t*)bList_index(ker->uart_list,i);
	}else{
		return BAD_ADDR;
	}
	 
}

void bKernel_uart_write(bKernel_t * ker,int i,const char* s,int len){
	bUART_t* uart;
	
	if(i<ker->uart_list->length){
		uart=bList_index(ker->uart_list,i);
	}else{
		uart=bList_index(ker->uart_list,0);
	}
	if(uart!=BAD_ADDR){
		bUART_write(uart,s,len);
	}else{
		bDbg_prints_kernel(ker,s,len);
	}
}

void bKernel_uart_putchar(bKernel_t * ker,int i,char c){
	bUART_t* uart;
	if(i<ker->uart_list->length){
		uart=bList_index(ker->uart_list,i);
	}else{
		uart=bList_index(ker->uart_list,0);
	}
	if(uart!=BAD_ADDR){
		bUART_putchar(uart,c);
	}else{
		bUART_putchar(&ker->dbg_uart,c);
	} 
}
