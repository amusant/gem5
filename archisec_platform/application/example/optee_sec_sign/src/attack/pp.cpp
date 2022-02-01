#include <math.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h> 
#include <stdio.h>
#include "pp.h"

#define CACHE_ALIGNED __attribute__((aligned (16384)))

CACHE_ALIGNED bsize_t PpSize_to_bsize(size_t s){
    return log2l(s);
}
CACHE_ALIGNED int virt_to_phys_user(uintptr_t *paddr, pid_t pid, uintptr_t vaddr);
size_t ppVirt_to_Phys(void* addr){
    uintptr_t phy=-1;
    if(virt_to_phys_user(&phy,getpid(),(uintptr_t)addr)!=0)
        printf("address translation failure : %lx\n",(size_t)addr);
    return phy;
}
CACHE_ALIGNED size_t PpBsize_to_size(bsize_t b){
    return 1ul<<b;
};

CACHE_ALIGNED void PpTLB_allocate(void* start,size_t size){
    size_t f_size=size-(size%sizeof(size_t));
    for(size_t* a=(size_t*)start;a!=((size_t*)start+f_size);a+=sizeof(size_t))
        *a=0xdeadbeef;
}

CACHE_ALIGNED PpCacheInfo_t PpCacheInfo_ARMinit(size_t size,uint32_t assoc){
    PpCacheInfo_t r;
    r.size=size;
    r.assoc=assoc;
    r.line_bsize=6;
    r.index_bsize=PpSize_to_bsize(size/assoc)-r.line_bsize;
    r.pageoffset_bsize=12;
    return r;
}
CACHE_ALIGNED size_t PpCacheInfo_index_mask(PpCacheInfo_t* pp_ci){
    return PpBsize_to_size(pp_ci->index_bsize)-1;
}
CACHE_ALIGNED size_t PpCacheInfo_line_size(PpCacheInfo_t* pp_ci){
    return PpBsize_to_size(pp_ci->line_bsize);
}
CACHE_ALIGNED size_t PpCacheInfo_pagesize(PpCacheInfo_t* pp_ci){
    return PpBsize_to_size(pp_ci->pageoffset_bsize);
}
CACHE_ALIGNED void PpCacheInfo_dbg(PpCacheInfo_t* pp_ci){
    printf("CacheInfo@%lx:\n",(uint64_t)pp_ci);
    printf("\t-size=%lx\n",pp_ci->size);
    printf("\t-assoc=%u\n",pp_ci->assoc);
    printf("\t-line_bsize=%i\n",pp_ci->line_bsize);
    printf("\t-index_bsize=%i\n",pp_ci->index_bsize);
    printf("\t-pageoffset_bsize=%i\n",pp_ci->pageoffset_bsize);
}

CACHE_ALIGNED PpVictim_t* PpVictim_init(size_t addr,PpVictimState_t vic_st){
    PpVictim_t* vic=(PpVictim_t*)malloc(sizeof(PpVictim_t));
    vic->addr=addr;
    vic->state=vic_st;
    vic->index=-1;
    vic->step=-1;
    return vic;
}
CACHE_ALIGNED void PpVictim_close(PpVictim_t* vic){
    if(vic!=NULL)
        free(vic);
}


CACHE_ALIGNED inline PpTime_t PpTask_delta_time(PpTask_t* pp_ta,int i){
    return PpCacheQuietArray_access(pp_ta->prime_res_end,i)-PpCacheQuietArray_access(pp_ta->prime_res_start,i);
}


CACHE_ALIGNED void PpTask_comp_stepindex(PpTask_t* pp_ta,PpVictim_t* victim,PpBool_t force_dir_pos){
    size_t index_mask=PpCacheInfo_index_mask(&(pp_ta->info));
    size_t assoc=pp_ta->info.assoc;
    size_t index_unknown=PpBsize_to_size(
            pp_ta->info.line_bsize+pp_ta->info.index_bsize- pp_ta->info.pageoffset_bsize
            );//account for the part of the index we can't know because of virtual addressing
    if(victim->probe_dir==PP_DIR_POS || force_dir_pos){
        switch(victim->state){
            case PP_VICTIM_TR_UKN:
            case PP_VICTIM_VIRT:
            case PP_VICTIM_TR_FAIL:
                victim->step=(index_mask+1)/index_unknown;
                victim->index=(victim->addr>>pp_ta->info.line_bsize)&(victim->step-1);
            break;
            case PP_VICTIM_PHYS:
            case PP_VICTIM_TR_SUCC:
                victim->step=index_mask+1;
                victim->index=(victim->addr>>pp_ta->info.line_bsize)&index_mask;
            break;
            default:
            case  PP_VICTIM_NONE:
            victim->step=1;
            victim->index=0;
            break;
        }
    }else{
            switch(victim->state){
                case PP_VICTIM_TR_UKN:
                case PP_VICTIM_VIRT:
                case PP_VICTIM_TR_FAIL:
                    victim->step=-(index_mask+1)/index_unknown;
                    victim->index=(victim->addr>>pp_ta->info.line_bsize)&(victim->step-1)+assoc*(index_mask+1);
                break;
                case PP_VICTIM_PHYS:
                case PP_VICTIM_TR_SUCC:
                    victim->step=-(index_mask+1);
                    victim->index=(victim->addr>>pp_ta->info.line_bsize)&index_mask+assoc*(index_mask+1);
                break;
                default:
                case  PP_VICTIM_NONE:
                victim->step=-1;
                victim->index=0;
                break;
        }
    }
}


//
CACHE_ALIGNED PpResult_t PpTask_check_contiguous(PpTask_t* pp_ta){
    size_t index_mask=PpCacheInfo_index_mask(&(pp_ta->info));
    size_t step=index_mask+1;
    size_t start_index = 0;
    size_t line_size=PpCacheInfo_line_size(&(pp_ta->info));
    size_t start_addr=(size_t)pp_ta->prime_set+start_index*line_size;
    size_t real_step=line_size*step;
    size_t half_step=line_size*step/2;
    for(size_t addr=start_addr;addr<(size_t)(pp_ta->prime_set+pp_ta->prime_size);addr+=real_step){
        size_t phy=ppVirt_to_Phys((void*)addr);
        size_t index=index_mask&(phy>>pp_ta->info.line_bsize);
        printf("test:addr@%lx=>phy=%lx,index=0x%lx\n",addr,phy,index);
        if(index!=0)
            return PP_RESULT_FAIL;
        phy=ppVirt_to_Phys((void*)(addr+half_step));
        index=index_mask&(phy>>pp_ta->info.line_bsize);
        printf("test:addr@%lx=>phy=%lx,index=0x%lx\n",addr,phy,index);
        if(index!=0x200)
            return PP_RESULT_FAIL;
    }
    return PP_RESULT_OK;
}
CACHE_ALIGNED PpResult_t PpTask_update_phy_tab(PpTask_t* pp_ta){
    size_t step=1;
    size_t start_index = 0;
    size_t line_size=PpCacheInfo_line_size(&(pp_ta->info));
    size_t start_addr=(size_t)pp_ta->prime_set+start_index*line_size;
    size_t real_step=line_size*step;

    size_t addr=start_addr;
    for(size_t i=start_index;i<pp_ta->prime_res_len;i+=step){
        PpCacheQuietArray_access(pp_ta->prime_phy_addr,i)=ppVirt_to_Phys((void*)addr);
        addr+=real_step;
    }
    return PP_RESULT_OK;
}


CACHE_ALIGNED PpResult_t PpTask_allocate_prime(PpTask_t* pp_ta){
    pp_ta->prime_size=pp_ta->info.size;
    size_t size_to_allocate=pp_ta->prime_size;
    size_t pagesize=PpCacheInfo_pagesize(&(pp_ta->info));
    
    size_t line_size=PpBsize_to_size(pp_ta->info.line_bsize);
    size_t set_size=PpBsize_to_size(pp_ta->info.line_bsize+pp_ta->info.index_bsize);
    size_t bound_size=pagesize>set_size?pagesize:set_size;
    size_t bound_mask=bound_size-1;

    //res
    pp_ta->prime_res_len=pp_ta->prime_size/line_size;
    PpCacheQuietArray_init(pp_ta->prime_res_start,pp_ta->prime_res_len,set_size);
    PpCacheQuietArray_init(pp_ta->prime_res_end,pp_ta->prime_res_len,set_size);
    PpCacheQuietArray_init(pp_ta->prime_phy_addr,pp_ta->prime_res_len,set_size);

    //considering bigest boundaries alignment
    size_to_allocate+=2*bound_size;
    do{
        pp_ta->prime_alloc=aligned_alloc(sysconf(_SC_PAGESIZE), size_to_allocate);
        PpTLB_allocate(pp_ta->prime_alloc,size_to_allocate);
        uintptr_t phy=ppVirt_to_Phys(pp_ta->prime_alloc);
        printf("alloc_start=%lx@pa=%lx\n",(size_t)pp_ta->prime_alloc,phy);
        printf("alloc_end=%lx\n",((size_t)pp_ta->prime_alloc+size_to_allocate));

        //realign
        size_t delta=(((size_t)phy+(bound_size))&~bound_mask)-phy;
        pp_ta->prime_set=(char*)((size_t)pp_ta->prime_alloc+delta);
        printf("set_end=%lx\n",(size_t)(pp_ta->prime_set+pp_ta->prime_size));

    }while(PpTask_check_contiguous(pp_ta)!=PP_RESULT_OK);
    //PpTask_update_phy_tab(pp_ta);
    return PP_RESULT_OK;
}
CACHE_ALIGNED PpResult_t PpTask_free_prime(PpTask_t* pp_ta){
    pp_ta->prime_size=0;
    pp_ta->prime_set=NULL;
    pp_ta->prime_res_len=0;
    PpCacheQuietArray_free(pp_ta->prime_res_start);
    PpCacheQuietArray_free(pp_ta->prime_res_end);
    free(pp_ta->prime_alloc);
    pp_ta->prime_alloc=NULL;
    return PP_RESULT_OK;
}


CACHE_ALIGNED PpTask_t* PpTask_init(PpCacheInfo_t* pp_ci){
    PpTask_t* pp_ta=(PpTask_t*)malloc(sizeof(PpTask_t));
    pp_ta->info=*pp_ci;
    pp_ta->aberrant_ct=1000000000;
    PpTask_allocate_prime(pp_ta);
    return pp_ta;
}

CACHE_ALIGNED PpResult_t PpTask_prime_all(PpTask_t* pp_ta,PpBool_t dbg){
    return  PpTask_prime(pp_ta,0,1,dbg);
}


CACHE_ALIGNED PpResult_t PpTask_prime_victim(PpTask_t* pp_ta,PpVictim_t* vic,PpBool_t dbg){
    PpTask_comp_stepindex(pp_ta,vic,PP_FALSE);
    if(dbg)
        printf("vic=%lx,victim_index=0x%lx ,step=0x%lx\n",vic->addr,vic->index,vic->step);
    return PpTask_prime(pp_ta,vic->index,vic->step,dbg);
}
CACHE_ALIGNED PpResult_t PpTask_probe_victim(PpTask_t* pp_ta,PpVictim_t* vic){
    PpTask_comp_stepindex(pp_ta,vic,PP_FALSE);
    return PpTask_probe(pp_ta,vic->index,vic->step);
}


CACHE_ALIGNED PpResult_t PpTask_probe_all(PpTask_t* pp_ta){
    return PpTask_probe(pp_ta,0,1);
}

CACHE_ALIGNED void PpTask_access(size_t addr);
inline void PpTask_access(size_t addr){
    __asm("ISB\n DSB SY\n");
    __asm("LDR x15,[%0]\n"::"r"(addr):"x15");
    __asm("ISB\n DSB SY\n");
}

//probe the prime set starting at index : **start_index** and 
//by steping based on **step** which contains the number of line contains in each step;
CACHE_ALIGNED PpResult_t PpTask_probe(PpTask_t* pp_ta,uint32_t start_index,size_t step){//step is in line
    size_t line_size=PpCacheInfo_line_size(&(pp_ta->info));
    size_t start_addr=(size_t)pp_ta->prime_set+start_index*line_size;
    size_t real_step=line_size*step;
    size_t addr=start_addr;
    size_t start,end;
    pp_ta->last_probe_time=get_time_stamp();
    for(size_t i=start_index;i<pp_ta->prime_res_len && i>0;i+=step){
        start=get_time_stamp();
        PpTask_access(addr);
        end=get_time_stamp();
        PpCacheQuietArray_access(pp_ta->prime_res_start,i)=start;
        PpCacheQuietArray_access(pp_ta->prime_res_end,i)=end;
        addr+=real_step;
    }
    return PP_RESULT_OK;
}

CACHE_ALIGNED void PpTask_addr_dbg(PpTask_t* pp_ta,size_t addr){
    uintptr_t phy=0;
    virt_to_phys_user(&phy,getpid(),addr);
    size_t line_size=PpCacheInfo_line_size(&pp_ta->info);
    size_t line_offset=phy&(line_size-1);
    size_t index_mask=PpCacheInfo_index_mask(&pp_ta->info);
    size_t index=index_mask&(phy>>pp_ta->info.line_bsize);
    printf("addr@%lx=>phy=%lx,off=0x%lx,index=0x%lx\n",addr,phy,line_offset,index);
}

CACHE_ALIGNED PpResult_t PpTask_prime(PpTask_t* pp_ta,uint32_t start_index,size_t step,PpBool_t dbg){//step is in line
    size_t line_size=PpCacheInfo_line_size(&(pp_ta->info));
    size_t start_addr=(size_t)pp_ta->prime_set+start_index*line_size;
    size_t real_step=line_size*step;
    size_t addr=start_addr;
    for(size_t i=start_index;i<pp_ta->prime_res_len&&i>0;i+=step){
        PpCacheQuietArray_access(pp_ta->prime_res_start,i)=0;
        PpCacheQuietArray_access(pp_ta->prime_res_end,i)=0;
        PpCacheQuietArray_access(pp_ta->prime_phy_addr,i)=ppVirt_to_Phys((void*)addr);
        PpTask_access(addr);
        if(dbg)
            PpTask_addr_dbg(pp_ta,addr);
        addr+=real_step;
    }
    return PP_RESULT_OK;
}
/*
CACHE_ALIGNED PpResult_t PpTask_victim_result(PpTask_t* pp_ta,PpTime_t** res_tab,size_t* tab_size){
    size_t step,index,ltab_size;
    PpTask_comp_stepindex(pp_ta,&step,&index);
    ltab_size=pp_ta->prime_res_len/step;
    if(tab_size==NULL) //no size information
        return PP_RESULT_FAIL;

    if(res_tab!=NULL && *tab_size>=ltab_size){
        int j=0;
        for(size_t i=index;i<pp_ta->prime_res_len;i+=step){
            *res_tab[j++]=PpTask_delta_time(pp_ta,i);
        }
        return PP_RESULT_OK;
    }
    *tab_size=ltab_size;
    return PP_RESULT_BUFFER_OVERFLOW;
}
CACHE_ALIGNED PpResult_t PpTask_victim_result_dbg(PpTask_t* pp_ta){
    size_t step,index;
    PpTask_comp_stepindex(pp_ta,&step,&index);
    int j=0;
    size_t line_size=PpCacheInfo_line_size(&(pp_ta->info));
    size_t start_addr=(size_t)pp_ta->prime_set+index*line_size;
    size_t real_step=line_size*step;
    size_t addr=start_addr;
    for(size_t i=index;i<pp_ta->prime_res_len;i+=step){
            printf("[%i]@%lx %li>%li\n",j++,
            PpCacheQuietArray_access(pp_ta->prime_phy_addr,i),
            PpCacheQuietArray_access(pp_ta->prime_res_start,i),
             PpTask_delta_time(pp_ta,i));
            addr+=real_step;
    }
    return PP_RESULT_OK;
}

CACHE_ALIGNED PpResult_t PpTask_victim_result_max_dbg(PpTask_t* pp_ta){
    size_t step,index;
    PpTask_comp_stepindex(pp_ta,&step,&index);
    size_t i=index;
    PpTime_t max=PpTask_delta_time(pp_ta,i); 
    for(i+=step;i<pp_ta->prime_res_len;i+=step){
        if(PpTask_delta_time(pp_ta,i)>max)
            max=PpTask_delta_time(pp_ta,i);
    }
    printf("max=%lu\n",max);
    return PP_RESULT_OK;
}
CACHE_ALIGNED PpResult_t PpTask_victim_result_synt_dbg(PpTask_t* pp_ta){
    return PpTask_addr_result_synt_dbg(pp_ta,&pp_ta->victim);
}
*/
CACHE_ALIGNED PpResult_t PpTask_victim_result_synt_dbg(PpTask_t* pp_ta,PpVictim_t* vic){
    PpTask_comp_stepindex(pp_ta,vic,PP_TRUE);
    size_t i=vic->index;
    PpTime_t max=PpTask_delta_time(pp_ta,i);
    PpTime_t sum=0;
    int count=0;
    size_t step=vic->step;
    for(i+=step;i<pp_ta->prime_res_len;i+=step){
        size_t dt=PpTask_delta_time(pp_ta,i);
        sum+=dt;
        count++;
        if(dt>max)
            max=dt;
    }
    printf("0x%lx:%li>max=%lu,av=%lu\n",vic->addr,
    PpCacheQuietArray_access(pp_ta->prime_res_start,vic->index)
    ,max,sum/count);
    return PP_RESULT_OK;
}


CACHE_ALIGNED PpResult_t PpTask_victim_result_quiet_dbg(PpTask_t* pp_ta,PpVictim_t* vic,PpSynResult_t* res){
    PpTask_comp_stepindex(pp_ta,vic,PP_TRUE);
    PpBool_t force=PP_FALSE;//force result even if aberrant
    PpBool_t first;size_t i;PpTime_t max,sum;int count;
    retry:
    i=vic->index;
    first=PP_TRUE;
    max=0;
    sum=0;
    count=0;
    for(;i<pp_ta->prime_res_len;i+=vic->step){
        size_t dt=PpTask_delta_time(pp_ta,i);
        if(dt<pp_ta->aberrant_ct || force){
            sum+=dt;
            count++;
            if(first){
                 max=dt;
                 first=PP_FALSE;
            }else{
                if(dt>max)
                    max=dt;
            }
        }
    }
    if(first){
        force=PP_TRUE;
        goto retry;
    }
    res->victim_addr=vic->addr;
    res->start=PpCacheQuietArray_access(pp_ta->prime_res_start,vic->index);
    res->end=PpCacheQuietArray_access(pp_ta->prime_res_end,i-vic->step);
    res->average=sum/count;
    res->max=max;
    return PP_RESULT_OK;
}


CACHE_ALIGNED void PpTask_dbg(PpTask_t* pp_ta){
    printf("PpTask@%lx:\n",(uint64_t)pp_ta);
    printf("\t-info:");
    PpCacheInfo_dbg(&(pp_ta->info));
    
    printf("\t-prime_alloc=%lx@phy=%lx\n",(uint64_t)pp_ta->prime_alloc,ppVirt_to_Phys(pp_ta->prime_alloc));
    printf("\t-prime_set=%lx@phy=%lx\n",(uint64_t)pp_ta->prime_set,ppVirt_to_Phys(pp_ta->prime_set));
    printf("\t-prime_size=%lx\n",(uint64_t)pp_ta->prime_size);
    printf("\t-prime_res_start=%lx\n",(uint64_t)pp_ta->prime_res_start.ptr);
    printf("\t-prime_res_end=%lx\n",(uint64_t)pp_ta->prime_res_end.ptr);
    printf("\t-prime_res_len=%li\n",(uint64_t)pp_ta->prime_res_len);
}