#include <libfdt.h>
#include <strings.h>
#include "aarch64/kernel_macro.h"
#include "tools/device.h"
#include "kernel/wrapper.h"
#include "kernel/debug.h"

bMem_section_t bDTB_get_section(void* dft){
    bMem_section_t section;
    section.addr.ptr=dft;
    section.virt_addr.ptr=dft;
    section.size=fdt_get_header(dft,totalsize);
    return section;
}
char bDTB_have_node_named(void* dft,int parent,char* srch_name){
    int node,len;
    fdt_for_each_subnode(node, dft, parent)	{
        const char* node_name=fdt_get_name(dft,node,&len);
            if(strstr(node_name,srch_name)!=NULL) return TRUE;
    }
    return FALSE;
}

//return  -1 if not found
int bDTB_find_node_named(void* dft,int parent,char* srch_name){
    int node,len;
    fdt_for_each_subnode(node, dft, parent)	{
        const char* node_name=fdt_get_name(dft,node,&len);
            if(strstr(node_name,srch_name)!=NULL) return node;
    }
    return -1;
}


const char* bDTB_get_boot_args_sub(void* dft,int parent){
    int node,len;
    fdt_for_each_subnode(node, dft, parent)	{
        const char* out=bDTB_get_boot_args_sub(dft,node);
        if(out!=BAD_ADDR) return out;
        const struct fdt_property* prop=fdt_get_property(dft, node,"bootargs", &len);
        if(len>0)return prop->data;
    }
    return BAD_ADDR;
}
const char* bDTB_get_boot_args(void* dft){
    return bDTB_get_boot_args_sub(dft,0);
}

size_t bDTB_extract_addr(const char* node_name){
    char* ref=strchr(node_name,'@')+1;
    size_t a=strtoll(ref,NULL , 16);
    return a;
}


void bDTB_property_dbg_info(void* dft,int property,int depth){

    int len;
    uint32_t prop_len=0;
    //bKernel_t* ker=KERNEL_TPIDR();
    const struct fdt_property* prop=fdt_get_property_by_offset(dft,property,&len);
    const char* prop_name=fdt_string(dft,fdt32_to_cpu(prop->nameoff));

    
    for(int i=0;i<depth+1;i++)dbg_printf( "|\t");
    dbg_printf( "|");
    prop_len=fdt32_to_cpu(prop->len);
    dbg_printf( "-");
    /*int prop_name_len=strlen(prop_name);
    dbg_printf( "@l=%i$",prop_name_len);
    for(int j=0;j<prop_name_len;j++){
        dbg_printf( "%c",prop_name[j]);
    }*/
    dbg_printf("%s[",prop_name);
    dbg_printf("%u]:",prop_len);
    if(strcmp(prop_name,"reg")==0 && prop_len >7){
        for(int i=0;i<prop_len;i+=8){
          uint64_t v=fdt64_to_cpu(*((fdt64_t*)&prop->data[i]));
          dbg_printf("0x%llx,",v);
        }
    }else if(strcmp(prop_name,"device_type")==0){
        dbg_printf("%s,",prop->data);
    }else if(strcmp(prop_name,"bootargs")==0){
        dbg_printf("%s,",prop->data);
    }else if(strcmp(prop_name,"enable-method")==0){
        dbg_printf("%s,",prop->data);
        
    }else if(strcmp(prop_name,"compatible")==0){
            dbg_printf("%s,",prop->data);
    }else if(strcmp(prop_name,"clock-output-names")==0){
            dbg_printf("%s,",prop->data);
    }else if(strcmp(prop_name,"clock-names")==0){
            dbg_printf("%s,",prop->data);
    }else if(prop_len%4==0){
         for(int i=0;i<prop_len;i+=4){
            uint32_t v=fdt32_to_cpu(*((fdt32_t*)&prop->data[i]));
            dbg_printf("0x%x,",v);
         }
    }else{
         for(int i=0;i<prop_len;i++){
            dbg_printf("%hhx,",prop->data[i]);
        }
    }
    dbg_printf("\n");
}
int bDTB_count_CPU_sub(void* dft,int parent){
    int len,node;
    int count=0;
    fdt_for_each_subnode(node, dft, parent)	{
        if(fdt_first_subnode(dft,node)>0){
            count+=bDTB_count_CPU_sub(dft,node);
        }else{
            const struct fdt_property* prop=fdt_get_property(dft, node,"device_type", &len);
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
    //int count=0;
    bMem_section_t out={.addr={BAD_ADDR},.size=BAD_ADDR_ULL,.virt_addr={BAD_ADDR}};
    fdt_for_each_subnode(node, dft, 0)	{
        const char* node_name=fdt_get_name(dft,node,&len);
        if(fdt_first_subnode(dft,node)<=0){
            const struct fdt_property* prop=fdt_get_property(dft, node,"device_type", &len);
            
            if(len>0){
                //dbg_printf("node_name=%s\n",node_name);
                //dbg_printf("prop->data=%s\n",prop->data);
                if(strcmp(&prop->data[0],"memory")==0){
                    //uart_puts("found");
                    prop=fdt_get_property(dft, node,"reg", &len);
                    //uart_puts("found");
                    if(len>0){
                        //uart_puts("reg ok");
                        if(len>8){
                            out.addr.ptr=(char*)fdt64_to_cpu(((fdt64_t*)prop->data)[0]);
                            out.size=fdt64_to_cpu(((fdt64_t*)prop->data)[1]);
                            return out;
                        }else{
                            //uart_puts("extract addr");
                            out.addr.raw=bDTB_extract_addr(node_name);
                            //uart_puts("finished addr");
                            //dbg_printf("len=%i,",len);
                            if(len>4)
                                out.size=fdt64_to_cpu(((fdt64_t*)prop->data)[0]);
                            else
                                out.size=fdt32_to_cpu(((fdt32_t*)prop->data)[0]);
                            //uart_puts("conv");
                            return out;
                        }
                    }
                }
            }
        }
    }
    return out;
}
void bDTB_get_device_bound_sub(void* dft,int parent,size_t* start,size_t* end){
    int len,node;
    //int count=0;
    
    fdt_for_each_subnode(node, dft, parent)	{
        if(fdt_first_subnode(dft,node)>0){
            bDTB_get_device_bound_sub(dft,node,start,end);
        }
        const struct fdt_property* prop=fdt_get_property(dft, node,"reg", &len);
        if(len>0){
            //checking it's not the ram
            const struct fdt_property* device_type=fdt_get_property(dft, node,"device_type", &len);
            if(len>0 && strcmp(device_type->data,"memory")==0)continue;//skipping if it's the ram
            uint32_t prop_len=fdt32_to_cpu(prop->len);
            if(prop_len%sizeof(size_t)==0){
                for(int i=0;i<(prop_len/sizeof(fdt64_t));i+=2){
                    size_t lstart=fdt64_to_cpu(((fdt64_t*)prop->data)[i]);
                    size_t lend=lstart+fdt64_to_cpu(((fdt64_t*)prop->data)[i+1]);
                    if(*start==BAD_ADDR_ULL || *start>lstart)*start=lstart;
                    if(*end==BAD_ADDR_ULL || *end<lend)*end=lend;
                }
                
            }
        }
        
    }
    return ;
}
bMem_section_t bDTB_get_device_bound(void* dft){
    size_t start=BAD_ADDR_ULL,end=BAD_ADDR_ULL;
    bMem_section_t out={.addr={BAD_ADDR},.size=BAD_ADDR_ULL,.virt_addr={BAD_ADDR}};
    int soc_node=bDTB_find_node_named(dft,0,"soc");
    if(soc_node>0){//special method
        int len;
        const struct fdt_property* ranges=fdt_get_property(dft, soc_node,"ranges",&len);
        
        if(len>0 && len%2==0 && len>=8){
            int half_len=len/2;
            
            for(size_t i=0;i<half_len-4;i+=4){
                fdt32_t* fdt32_s= (fdt32_t*)&ranges->data[i];
                fdt32_t* fdt32_len=(fdt32_t*)(ranges->data+half_len+i);
                size_t range_s=fdt32_to_cpu(*fdt32_s);
                size_t range_len=fdt32_to_cpu(*fdt32_len);
                size_t range_e=range_s+range_len;
                if(start==BAD_ADDR_ULL || range_s<start)start=range_s;
                if(end==BAD_ADDR_ULL || end<range_e)end=range_e;
                
            }
            goto finish;
        }
    }
    //classical method
    bDTB_get_device_bound_sub(dft,0,&start,&end);
    
    finish:
    out.addr.ptr=(char*)start;
    out.size=end-start;
    return out;
}


void bDTB_dbg_info_subnode(void* dft,int parent,int depth){
     //bKernel_t* ker=KERNEL_TPIDR();
     int len,node,property;
     fdt_for_each_subnode(node, dft, parent) {
        const char* node_name=fdt_get_name(dft,node,&len);
        for(int i=0;i<depth;i++)dbg_printf( "|\t");
        dbg_printf("|_\n");
        for(int i=0;i<depth;i++)dbg_printf( "|\t");
        dbg_printf( "|->%s",node_name);
        if(fdt_first_subnode(dft,node)>0){
                dbg_printf(" :\n");
                fdt_for_each_property_offset(property, dft, node)
                    bDTB_property_dbg_info(dft,property,depth);
                bDTB_dbg_info_subnode(dft,node,depth+1);
            
         
         }else{
             dbg_printf(":\n");
             fdt_for_each_property_offset(property, dft, node){
                bDTB_property_dbg_info(dft,property,depth);
             }
             for(int i=0;i<depth;i++)dbg_printf( "|\t"); 
             dbg_printf("|\n"); 
         }
    }
    for(int i=0;i<depth-1;i++)dbg_printf( "|\t"); 
    dbg_printf("|\n"); 
}

void bDTB_extract_device_sub(bList_t* list,void* dft,int parent,const char* device_type,const char* compatible,const char* device_name){
    int node,len_reg,len;
    fdt_for_each_subnode(node, dft, parent)	{
        if(fdt_first_subnode(dft,node)>0){
            bDTB_extract_device_sub(list,dft,node,device_type,compatible,device_name);
        }
        const struct fdt_property* prop_reg=fdt_get_property(dft, node,"reg", &len_reg);
        if(len_reg>0){//if a device don't have reg it is node adressable
            if(device_type!=NULL){
                const struct fdt_property* prop=fdt_get_property(dft, node,"device_type", &len);
                if(len>0)
                    if(strcmp(prop->data,device_type)!=0)continue;
            }
            if(compatible!=NULL){
                const struct fdt_property* prop=fdt_get_property(dft, node,"compatible", &len);
                if(len>0)
                    if(strstr(prop->data,compatible)==NULL)continue;
            }
            if(device_name!=NULL){
                const char* name=fdt_get_name(dft,node,&len);
                if(len>0)
                    if(strstr(name,device_name)==NULL)continue;
            }
            //dbg_printf("uart device");
            len_reg=fdt32_to_cpu(prop_reg->len);
            if(len_reg%16==0){
                
                //only node with suitable device_type
                bDevice_t* device=bList_push(list,sizeof(bDevice_t));
                device->paddr=(void*)fdt64_to_cpu(((fdt64_t*)(prop_reg->data))[0]);
                device->vaddr=BAD_ADDR;
                device->range=fdt64_to_cpu(((fdt64_t*)(prop_reg->data))[1]);
                device->dft_node_offset=node;
            }else if(len_reg%8==0){
                bDevice_t* device=bList_push(list,sizeof(bDevice_t));
                //dbg_printf("uart device");
                device->paddr=(void*)(fdt32_to_cpu(((fdt32_t*)(prop_reg->data))[0])+0ULL);
                device->vaddr=BAD_ADDR;
                device->range=fdt32_to_cpu(((fdt32_t*)(prop_reg->data))[1]);
                device->dft_node_offset=node;
            }
        }
    }    
        

}
void bDTB_extract_device(bList_t* list,void* dft,const char* device_type, const char* compatible,const char * device_name){
    bDTB_extract_device_sub(list,dft,0,device_type,compatible,device_name);
}


void bDTB_dbg_info(void* dft){
    //bKernel_t* ker=KERNEL_TPIDR();
    //int len;
    dbg_printf( "DTB @%llx\n",dft);
    dbg_printf( "   -totalsize=%lx\n",fdt_totalsize(dft));
    dbg_printf( "   -fdt_off_dt_struct=%lx\n",fdt_off_dt_struct(dft));
    dbg_printf( "   -fdt_version=%lx\n",fdt_version(dft));
    dbg_printf( "   -fdt_boot_cpuid_phys=%lx\n",fdt_boot_cpuid_phys(dft));
    dbg_printf( "   -off_mem_rsvmap=%lx\n",fdt_off_mem_rsvmap(dft));
    dbg_printf( "   -check_header=%lx\n",fdt_check_header(dft));
    //dbg_printf( "%s\n",fdt_get_name(dft,0,&len));
    //if(!len)dbg_printf( "%i\n",len);
    bDTB_dbg_info_subnode(dft,0,0);


    dbg_printf("CPU_count=%i\n",bDTB_count_CPU_sub(dft,0));
    bMem_section_t ram=bDTB_get_ram(dft);
    bMem_section_t dev=bDTB_get_device_bound(dft);

    bMem_section_info(&ram);
    bMem_section_info(&dev);
    
    
}