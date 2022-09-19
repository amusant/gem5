//overwrite memory operations that contains might contains PREFETCH when MMU was disabled
#include "aarch64/kernel_macro.h"
#include <stddef.h>
#include <arm_neon.h>
#include <stdint.h>

#define COPY_BLOCK_TYPE uint64_t

void* basic_memorymove(void *dest, const void *src, size_t n){
    __asm volatile("nop");
    size_t o=0;
    char* dest_ptr=(char*)dest;
    char* src_ptr=(char*)src;
  if(((((size_t)dest_ptr)&0x7)==0) && ((((size_t)src_ptr)&0x7)==0))
	  for(;o+sizeof(COPY_BLOCK_TYPE)<n ;o+=sizeof(COPY_BLOCK_TYPE)){
		  *((COPY_BLOCK_TYPE*)&dest_ptr[o])=*((COPY_BLOCK_TYPE*)&src_ptr[o]);  
	  }
	for(;o<n;o++){
		dest_ptr[o]=src_ptr[o];
	}
    return dest;
}
void * basic_memset ( void * ptr, int value, size_t n ){
    //COPY_BLOCK_TYPE val_block;
    char* ptr_ptr=(char*)ptr;
    size_t o=0;
    /*
    if((((size_t)ptr)&0x7)==0){//if aligned
      for(size_t b=0;b<sizeof(COPY_BLOCK_TYPE);b++){
        ((char*)&val_block)[b]=value;
      }
    
      for(;o+sizeof(COPY_BLOCK_TYPE)<n;o+=sizeof(COPY_BLOCK_TYPE)){
		    *((COPY_BLOCK_TYPE*)&ptr_ptr[o])=val_block;   
  	  }
    }
    */
    for(;o<n;o++){
		ptr_ptr[o]=value;
	}
  
    return ptr;
}


void *memset ( void * ptr, int value, size_t n ){
 return basic_memset(ptr,value,n);
}


void *memmove(void *dest, const void *src, size_t n){
    return basic_memorymove(dest,src,n);
}
void * memcpy(void *dest, const void *src, size_t n){
    return basic_memorymove(dest,src,n);
}


int memcmp (const  void* m1, const  void* m2, size_t n)
{

  unsigned char *s1 = (unsigned char *) m1;
  unsigned char *s2 = (unsigned char *) m2;
  while (n--)
    {
      if (*s1 != *s2)
	{
	  return *s1 - *s2;
	}
      s1++;
      s2++;
    }
  return 0;
}


void* memchr(
	const void* src_void ,
	int c ,
	size_t length)
{
  const unsigned char *src = (const unsigned char *) src_void;
  unsigned char d = c;
    while (length--)
        {
          if (*src == d)
            return (void *) src;
          src++;
        }
      return NULL;
}