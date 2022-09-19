#include <stdint.h>
#include <stdio.h>


#define str1(x) #x
#define str(x) str1(x)

#define INDEX_BIT 9
#define AARCH64_ADDR_SIZE 48
#define ASSOC 8
#define OVER_EVICT 1

extern void* allocated_space_for_eviction;
extern void* base_address_for_congruence;
extern size_t INDEX_MASK;
extern size_t CONGRU_INCR;
extern char fast_read;

typedef struct evict_s {
	char n_prime_alias;
	void ** adress_table;
	uint64_t * time_table;
	uint64_t ref_hit_time;
} evict_s_t;


size_t cache_size_for_eviction(void);
size_t find_congurent_address(volatile void* addr, void* base_address, int alias_nb);
void evict_address(volatile void * address);

void init_prime_tab(evict_s_t* ev_s,void* address);
void reset_prime_tab(evict_s_t* ev_s);
uint64_t test_prime_tab(evict_s_t* ev_s);//return max value
void display_prime_tab(evict_s_t* ev_s);


void fast_evict_address(volatile void* address);
void fast_evict_address_n(volatile void* address, int n);
void fast_evict_n(volatile void* address, int padd, int reg, int n);
void fast_evict_n_d(volatile void* address, int padd, int reg, int n);



