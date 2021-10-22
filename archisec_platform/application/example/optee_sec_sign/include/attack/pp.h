//Prime and Probe
#pragma once
#include <stdint.h>
#include <stddef.h>
#include "timing.h"
typedef uint32_t bsize_t;//-> sign error if casted to size_t
typedef uint64_t PpTime_t ;
typedef size_t PpAddr_t;
typedef enum PpResult_E {
    PP_RESULT_OK=0,
    PP_RESULT_FAIL=1,
    PP_RESULT_BUFFER_OVERFLOW,

} PpResult_t;

#define PP_1MB (1024*1024)
#define PP_1KB (1024)
typedef struct PpCacheInfo_S{
    size_t size; //size in bytes
    uint32_t assoc;//associativity : number of ways
    bsize_t line_bsize;//line size in bit (64byte= 6)
    bsize_t index_bsize;// number of bit for the index
    bsize_t pageoffset_bsize;//number of bit for page offset
} PpCacheInfo_t;
bsize_t PpSize_to_bsize(size_t);
size_t PpBsize_to_size(bsize_t);
PpCacheInfo_t PpCacheInfo_ARMinit(size_t size,uint32_t assoc);
void PpCacheInfo_dbg(PpCacheInfo_t* pp_ci);
//size_t PpCache_info_prime_size(PpCacheInfo_t* pp_ci);

typedef enum PpVictimState_E{
    PP_VICTIM_NONE,
    PP_VICTIM_VIRT,
    PP_VICTIM_PHYS,
    PP_VICTIM_TR_UKN,
    PP_VICTIM_TR_FAIL,
    PP_VICTIM_TR_SUCC
}PpVictimState_t;
typedef struct PpTask_S{
    PpCacheInfo_t info;//info
    void* prime_alloc;//only for freeing
    char* prime_set;
    size_t prime_size;
    PpTime_t* prime_res;
    size_t prime_res_len;
    size_t victim;//victim address
    PpVictimState_t vic_state;
}PpTask_t;

PpTask_t* PpTask_init(PpCacheInfo_t* pp_ci,size_t victim_addr,PpVictimState_t  vic_st);
uint32_t* PpTask_victim_index_set(PpTask_t* pp_ta);
PpAddr_t* PpTask_victim_addr_set(PpTask_t* pp_ta);
PpResult_t PpTask_probe(PpTask_t* pp_ta,uint32_t start_index,size_t step);//step is in line
PpResult_t PpTask_prime(PpTask_t* pp_ta,uint32_t start_index,size_t step);
PpResult_t PpTask_probe_all(PpTask_t* pp_ta);
PpResult_t PpTask_probe_victim(PpTask_t* pp_ta);
PpResult_t PpTask_prime_all(PpTask_t* pp_ta);
PpResult_t PpTask_prime_victim(PpTask_t* pp_ta);
PpResult_t PpTask_victim_result(PpTask_t* pp_ta,PpTime_t** res_tab,size_t* tab_size);
PpResult_t PpTask_all_result(PpTask_t* pp_ta,PpTime_t** res_tab,size_t* tab_size);
PpResult_t PpTask_victim_result_dbg(PpTask_t* pp_ta);
PpResult_t PpTask_victim_result_max_dbg(PpTask_t* pp_ta);
void Pptask_close(PpTask_t* pp_ta);

void PpTask_dbg(PpTask_t* pp_ta);


#define get_time_stamp() arm_v8_get_timing()