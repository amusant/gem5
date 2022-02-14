//Prime and Probe
#pragma once
#include <stdint.h>
#include <stddef.h>
#include "timing.h"
typedef uint32_t bsize_t;//-> sign error if casted to size_t
typedef uint64_t PpTime_t ;
typedef size_t PpAddr_t;
typedef enum PpBool_E {
    PP_FALSE=0,
    PP_TRUE=0XFFFFFFFFFFFFFFFF
} PpBool_t;

typedef enum PpResult_E {
    PP_RESULT_OK=0,
    PP_RESULT_FAIL=1,
    PP_RESULT_BUFFER_OVERFLOW,

} PpResult_t;


typedef enum PpDir_E {
    PP_DIR_POS=0,
    PP_DIR_NEG=1
} PpDir_t;

#define PP_1MB (1024*1024)
#define PP_1KB (1024)
typedef struct PpCacheInfo_S{
    size_t size; //size in bytes
    uint32_t assoc;//associativity : number of ways
    bsize_t line_bsize;//line size in bit (64byte= 6)
    bsize_t index_bsize;// number of bit for the index
    bsize_t pageoffset_bsize;//number of bit for page offset
} PpCacheInfo_t;
size_t ppVirt_to_Phys(void* addr);
bsize_t PpSize_to_bsize(size_t);
size_t PpBsize_to_size(bsize_t);
PpCacheInfo_t PpCacheInfo_ARMinit(size_t size,uint32_t assoc);
void PpCacheInfo_dbg(PpCacheInfo_t* pp_ci);


#define PpCacheQuietArray_t(type) struct {type* ptr;size_t set_s;} 

#define PpCacheQuietArray_access(arr,i) (*((__typeof__(arr.ptr))(((char*)arr.ptr)+(i)*arr.set_s)))
//supposing line size is bigger than the size of an element of the array
#define PpCacheQuietArray_init(arr,len,set_s) arr=(__typeof__(arr)){(__typeof__(arr.ptr))malloc(set_s*len),set_s}
#define PpCacheQuietArray_free(arr) free(arr.ptr)
//size_t PpCache_info_prime_size(PpCacheInfo_t* pp_ci);

typedef enum PpVictimState_E{
    PP_VICTIM_NONE,
    PP_VICTIM_VIRT,
    PP_VICTIM_PHYS,
    PP_VICTIM_TR_UKN,
    PP_VICTIM_TR_FAIL,
    PP_VICTIM_TR_SUCC
}PpVictimState_t;
typedef struct  PpVictim_S {
    size_t addr;//victim address
    PpVictimState_t state;
    size_t index;//-1 by default
    long int step;//-1 by default (in cache line)
    PpDir_t probe_dir;
} PpVictim_t;
typedef struct PpSynResult_S  {
    size_t victim_addr;
    PpTime_t start;
    PpTime_t end;
    PpTime_t max;
    PpTime_t sec_max;
    PpTime_t average;
}PpSynResult_t;


typedef struct PpTask_S{
    PpCacheInfo_t info;//info
    void* prime_alloc;//only for freeing
    char* prime_set;
    size_t prime_size;
    PpCacheQuietArray_t(PpTime_t) prime_res_start;
    PpCacheQuietArray_t(PpTime_t)  prime_res_end;
    PpCacheQuietArray_t(size_t) prime_phy_addr;//same size than prime_res
    size_t prime_res_len;
    //last time
    PpTime_t last_probe_time;
    PpTime_t aberrant_ct;
}PpTask_t;


PpTask_t* PpTask_init(PpCacheInfo_t* pp_ci);//leaking memory to have a corect cache allocation (throwing away allocations that aren't contiguous accross a full cache-way(all the sets)) 
void Pptask_close(PpTask_t* pp_ta);

uint32_t* PpTask_victim_index_set(PpTask_t* pp_ta);
PpAddr_t* PpTask_victim_addr_set(PpTask_t* pp_ta);
PpResult_t PpTask_probe(PpTask_t* pp_ta,uint32_t start_index,int64_t step);//step is in line
PpResult_t PpTask_prime(PpTask_t* pp_ta,uint32_t start_index,int64_t step,PpBool_t dbg);

PpVictim_t* PpVictim_init(size_t addr,PpVictimState_t vic_st);
void PpVictim_close(PpVictim_t* vic);
inline void PpVictim_invert_dir(PpVictim_t* vic){
    vic->probe_dir=(vic->probe_dir==PP_DIR_POS)?PP_DIR_NEG:PP_DIR_POS;
}

PpResult_t PpTask_probe_all(PpTask_t* pp_ta);
PpResult_t PpTask_probe_victim(PpTask_t* pp_ta,PpVictim_t* vic);

PpResult_t PpTask_prime_all(PpTask_t* pp_ta, PpBool_t dbg);
PpResult_t PpTask_prime_victim(PpTask_t* pp_ta,PpVictim_t* vic, PpBool_t dbg);


//PpResult_t PpTask_victim_result(PpTask_t* pp_ta,PpTime_t** res_tab,size_t* tab_size);
PpResult_t PpTask_all_result(PpTask_t* pp_ta,PpTime_t** res_tab,size_t* tab_size);
//PpResult_t PpTask_victim_result_dbg(PpTask_t* pp_ta);
//PpResult_t PpTask_victim_result_max_dbg(PpTask_t* pp_ta);

//PpResult_t PpTask_victim_result_synt_dbg(PpTask_t* pp_ta);
//PpResult_t PpTask_victim_result_quiet_dbg(PpTask_t* pp_ta,PpSynResult_t* res);

PpResult_t PpTask_victim_result_synt_dbg(PpTask_t* pp_ta,PpVictim_t* vic);
PpResult_t PpTask_victim_result_quiet_dbg(PpTask_t* pp_ta,PpVictim_t* vic,PpSynResult_t* res);


void PpTask_dbg(PpTask_t* pp_ta);

#define get_time_stamp() arm_v8_get_timing()