#include <stddef.h>
#pragma once
typedef union bAddr_U{
	char* ptr;
	size_t raw;
} bAddr_t;
typedef bAddr_t	bPAddr_t ;
typedef bAddr_t	bVAddr_t ;

typedef struct bMem_section_S {
	bPAddr_t addr;
	size_t size;
	bVAddr_t virt_addr;
} bMem_section_t;
//TODO modify to only handle memory task => translation should be done by translation related code (not memory related one)

void bMem_section_copy(bMem_section_t* dest, const bMem_section_t* src);
bMem_section_t bMem_section_init(char* start,char* end);
bAddr_t bMem_section_CurrAddr(bMem_section_t* sec);
void bMem_section_info(bMem_section_t* sec);

