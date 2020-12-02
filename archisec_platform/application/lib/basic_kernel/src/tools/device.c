#include <libfdt.h>
#include <strings.h>
#include "aarch64/kernel_macro.h"
#include "basic/device.h"
#include "kernel/wrapper.h"

bMem_section_t bDTB_get_section(void* dft){
    bMem_section_t section;
    section.addr.ptr=dft;
    section.virt_addr.ptr=dft;
    section.size=fdt_get_header(dft,totalsize);
    return section;
}
char* bDTB_get_boot_args_sub(void* dft,int parent){
    int node,len;
    fdt_for_each_subnode(node, dft, parent)	{
        char* out=bDTB_get_boot_args_sub(dft,node);
        if(out!=BAD_ADDR) return out;
        struct fdt_property* prop=fdt_get_property(dft, node,"bootargs", &len);
        if(len>0)return prop->data;
    }
    return BAD_ADDR;
}
char* bDTB_get_boot_args(void* dft){
    return bDTB_get_boot_args_sub(dft,0);
}




void bDTB_property_dbg_info(void* dft,int property,int depth){

    int len;
    uint32_t prop_len=0;
    bKernel_t* ker=KERNEL_TPIDR();
    struct fdt_property* prop=fdt_get_property_by_offset(dft,property,&len);
    char* prop_name=fdt_string(dft,fdt32_to_cpu(prop->nameoff));

    
    for(int i=0;i<depth+1;i++)bKernel_printf(ker, "|\t");
    bKernel_printf(ker, "|-");
    prop_len=fdt32_to_cpu(prop->len);
    bKernel_printf(ker,"%s[%u]:", prop_name,prop_len);
    if(strcmp(prop_name,"reg")==0 && prop_len >7){
        for(int i=0;i<prop_len;i+=8){
          uint64_t v=fdt64_to_cpu(*((fdt64_t*)&prop->data[i]));
          bKernel_printf(ker,"0x%llx,",v);
        }
    }else if(strcmp(prop_name,"device_type")==0){
        bKernel_printf(ker,"%s,",prop->data);
    }else if(strcmp(prop_name,"bootargs")==0){
        bKernel_printf(ker,"%s,",prop->data);
    }else if(strcmp(prop_name,"enable-method")==0){
        bKernel_printf(ker,"%s,",prop->data);
        
    }else if(strcmp(prop_name,"compatible")==0){
            bKernel_printf(ker,"%s,",prop->data);
    }else if(strcmp(prop_name,"clock-output-names")==0){
            bKernel_printf(ker,"%s,",prop->data);
    }else if(strcmp(prop_name,"clock-names")==0){
            bKernel_printf(ker,"%s,",prop->data);
    }else if(prop_len%4==0){
         for(int i=0;i<prop_len;i+=4){
            uint32_t v=fdt32_to_cpu(*((fdt32_t*)&prop->data[i]));
            bKernel_printf(ker,"0x%x,",v);
         }
    }else{
         for(int i=0;i<prop_len;i++){
            bKernel_printf(ker,"%hhx,",prop->data[i]);
        }
    }
    bKernel_printf(ker,"\n");
}
int bDTB_count_CPU_sub(void* dft,int parent){
    int len,node;
    int count=0;
    fdt_for_each_subnode(node, dft, parent)	{
        if(fdt_first_subnode(dft,node)>0){
            count+=bDTB_count_CPU_sub(dft,node);
        }else{
            struct fdt_property* prop=fdt_get_property(dft, node,"device_type", &len);
            if(len>0){
                if(strcmp(&prop->data[0],"cpu")==0){
                    count+=1;
                }
            }else{
                count+=0;
            }
        }
    }
    return count;
}

int bDTB_count_CPU(void* dft){
    return bDTB_count_CPU_sub(dft,0);
}
bMem_section_t bDTB_get_ram(void* dft){
    int len,node;
    int count=0;
    bMem_section_t out={.addr=BAD_ADDR,.size=BAD_ADDR,.virt_addr=BAD_ADDR};
    fdt_for_each_subnode(node, dft, 0)	{
        if(fdt_first_subnode(dft,node)<=0){
            struct fdt_property* prop=fdt_get_property(dft, node,"device_type", &len);
            if(len>0){
                if(strcmp(&prop->data[0],"memory")==0){
                    prop=fdt_get_property(dft, node,"reg", &len);
                    if(len>0){
                        out.addr.ptr=fdt64_to_cpu(((fdt64_t*)prop->data)[0]);
                        out.size=fdt64_to_cpu(((fdt64_t*)prop->data)[1]);
                        return out;
                    }
                }
            }
        }
    }
    return out;
}
void bDTB_get_device_bound_sub(void* dft,int parent,size_t* start,size_t* end){
    int len,node;
    int count=0;
    
    fdt_for_each_subnode(node, dft, parent)	{
        if(fdt_first_subnode(dft,node)>0){
            bDTB_get_device_bound_sub(dft,node,start,end);
        }
        struct fdt_property* prop=fdt_get_property(dft, node,"reg", &len);
        if(len>0){
            //checking it's not the ram
            struct fdt_property* device_type=fdt_get_property(dft, node,"device_type", &len);
            if(len>0 && strcmp(device_type->data,"memory")==0)continue;//skipping if it's the ram
            uint32_t prop_len=fdt32_to_cpu(prop->len);
            if(prop_len%sizeof(size_t)==0){
                for(int i=0;i<(prop_len/sizeof(fdt64_t));i+=2){
                    size_t lstart=fdt64_to_cpu(((fdt64_t*)prop->data)[i]);
                    size_t lend=lstart+fdt64_to_cpu(((fdt64_t*)prop->data)[i+1]);
                    if(*start==BAD_ADDR || *start>lstart)*start=lstart;
                    if(*end==BAD_ADDR || *end<lend)*end=lend;
                }
                
            }
        }
        
    }
    return ;
}
bMem_section_t bDTB_get_device_bound(void* dft){
    size_t start=BAD_ADDR,end=BAD_ADDR;
    bMem_section_t out={.addr=BAD_ADDR_ULL,.size=BAD_ADDR_ULL,.virt_addr=BAD_ADDR_ULL};
    bDTB_get_device_bound_sub(dft,0,&start,&end);

    out.addr.ptr=(char*)start;
    out.size=end-start;
    return out;
}


void bDTB_dbg_info_subnode(void* dft,int parent,int depth){
     bKernel_t* ker=KERNEL_TPIDR();
     int len,node,property;
     fdt_for_each_subnode(node, dft, parent)	{
        
        for(int i=0;i<depth;i++)bKernel_printf(ker, "|\t");
        bKernel_printf(ker, "|->%s",fdt_get_name(dft,node,&len));
        if(fdt_first_subnode(dft,node)>0){
                bKernel_printf(ker," :\n");
                fdt_for_each_property_offset(property, dft, node)
                    bDTB_property_dbg_info(dft,property,depth);
                bDTB_dbg_info_subnode(dft,node,depth+1);
            
         
         }else{
             bKernel_printf(ker,":\n");
             fdt_for_each_property_offset(property, dft, node){
                bDTB_property_dbg_info(dft,property,depth);
             }
             for(int i=0;i<depth;i++)bKernel_printf(ker, "|\t"); 
             bKernel_printf(ker,"|_\n"); 
         }
    }
    for(int i=0;i<depth-1;i++)bKernel_printf(ker, "|\t"); 
    bKernel_printf(ker,"|_\n"); 
}

void bDTB_extract_device_sub(bList_t* list,void* dft,int parent,const char* device_type,const char* compatible,const char* device_name){
    int node,len;
    fdt_for_each_subnode(node, dft, parent)	{
        if(fdt_first_subnode(dft,node)>0){
            bDTB_extract_device_sub(list,dft,node,device_type,compatible,device_name);
        }
        struct fdt_property* prop_reg=fdt_get_property(dft, node,"reg", &len);
        if(len>0){//if a device don't have reg it is node adressable
            if(device_type!=NULL){
                struct fdt_property* prop=fdt_get_property(dft, node,"device_type", &len);
                if(len>0)
                    if(strcmp(prop->data,device_type)!=0)continue;
            }
            if(compatible!=NULL){
                struct fdt_property* prop=fdt_get_property(dft, node,"compatible", &len);
                if(len)
                    if(strstr(prop->data,compatible)==NULL)continue;
            }
            if(device_name!=NULL){
                char* name=fdt_get_name(dft,node,&len);
                if(len>0)
                    if(strstr(name,device_name)==NULL)continue;
            }
            

            if(prop_reg->len%16!=0)continue;
            //only node with suitable device_type
            bDevice_t* device=bList_push(list,sizeof(bDevice_t));
            device->paddr=(void*)fdt64_to_cpu(((size_t*)(prop_reg->data))[0]);
            device->vaddr=BAD_ADDR;
            device->range=fdt64_to_cpu(((size_t*)(prop_reg->data))[1]);
            device->dft_node_offset=node;
        }
        }

}
void bDTB_extract_device(bList_t* list,void* dft,const char* device_type, const char* compatible,const char * device_name){
    bDTB_extract_device_sub(list,dft,0,device_type,compatible,device_name);
    return list;
}


//**********************************************************
//UART
//**********************************************************
bUART_t bUART_init(bDevice_t* dev,void* dtb){
    
    if(dtb!=BAD_ADDR){
        int len;
        struct fdt_property* prop=fdt_get_property(dtb, dev->dft_node_offset,"compatible", &len);
        if(strstr(prop->data,"arm")!=NULL){
            bUART_t uart={.paddr=dev->paddr,.vaddr=dev->vaddr,.range=dev->range,.m=INIT_MUTEX};
            return uart;
        }
    }
   
    bUART_t uart_error={.paddr=BAD_ADDR,.vaddr=BAD_ADDR,.range=BAD_ADDR,.m=INIT_MUTEX};
    return uart_error;
    
}
char* bUART_addr(bUART_t * uart){
    return IS_MMU_ON()?uart->vaddr:uart->paddr;
}
void bUART_putchar(bUART_t* uart,char c){
    bUART_lock(uart);
    *bUART_addr(uart)=c;
    bUART_unlock(uart);
}
void bUART_write(bUART_t* uart,char* s,int len){
    bUART_lock(uart);
    for(int i=0;i<len;i++){
        if(s[i]=='\0')break;
        *bUART_addr(uart)=s[i];
    }
    bUART_unlock(uart);
}
void bUART_lock(bUART_t * uart){
    mutex_lock(&uart->m);
}
void bUART_unlock(bUART_t * uart){
    mutex_unlock(&uart->m);
}

void bDTB_dbg_info(void* dft){
    bKernel_t* ker=KERNEL_TPIDR();
    int len;
    bKernel_printf(ker, "DTB @%llx\n",dft);
    bKernel_printf(ker, "   -totalsize=%lx\n",fdt_totalsize(dft));
    bKernel_printf(ker, "   -fdt_off_dt_struct=%lx\n",fdt_off_dt_struct(dft));
    bKernel_printf(ker, "   -fdt_version=%lx\n",fdt_version(dft));
    bKernel_printf(ker, "   -fdt_boot_cpuid_phys=%lx\n",fdt_boot_cpuid_phys(dft));
    bKernel_printf(ker, "   -off_mem_rsvmap=%lx\n",fdt_off_mem_rsvmap(dft));
    
    bKernel_printf(ker,"CPU_count=%i\n",bDTB_count_CPU_sub(dft,0));
    bMem_section_t ram=bDTB_get_ram(dft);
    bMem_section_t dev=bDTB_get_device_bound(dft);

    bMem_section_info(&ram);
    bMem_section_info(&dev);
    bKernel_printf(ker, "%s\n",fdt_get_name(dft,0,&len));
    if(!len)bKernel_printf(ker, "%i\n",len);
    bDTB_dbg_info_subnode(dft,0,0);
    
}
