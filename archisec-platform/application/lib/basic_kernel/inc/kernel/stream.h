
#pragma once
#include "kernel/phys_ptr.h"
#include "aarch64/atomic.h"
#include <stddef.h>
//the purpose of this class is proposing a general behaviour for handling
// Uart and file; 
//When initied : they first init the bStream_t
//Then they register their function inside.

typedef struct bStream_S bStream_t;
typedef int (*bStream_getc_t)(void* params);
typedef int (*bStream_putc_t)(int c,void* params);
typedef char* (*bStream_gets_t)(char* str,int num,void* params);
typedef int (*bStream_puts_t)(char* str,void* params);
typedef int (*bStream_seek_t)(void* params, long int offset, int origin);
typedef int (*bStream_flush_t)(void* params);
typedef int (*bStream_close_t)(bStream_t* st);
struct bStream_S
{
     //these are tools for the OS to handle stream (they are all inited to NULL)
    //params is the underlying object that will be provided to all the functions
    //it have to inited by the dedicated constructor for your stream and have to be cleaned by the provided close function
    int stream_id;//
    int stream_type;
    char* stream_name;//NULL is empty
    PHY_PTR(void) params;//this is the params for all the function for handling stream operations
    //this are classical stream function and will be call when the stream is given to any libc stream function (fopen,fgetc,...)
    bStream_getc_t getc;
    bStream_putc_t putc;
    //if puts and/or gets are not provided the stream will try to use put and getc to emulate the function
    bStream_gets_t gets;
    bStream_puts_t puts;
    bStream_seek_t seek;
    bStream_flush_t flush;

    //close: this function have to free the stream (it is in a sense the destructor for the bStream_t structure)
    bStream_close_t close;

    //small mutex provided locking stream (it's not check by any function)
    mutex_t lock;
    //tools for streams no check for that 
    //(your close function have to handle possible illegal state)
    //these are just bundle in to make building tool using stream easier
    PHY_PTR(char) buff;
    size_t buff_size;
};
// FILE* can be bStream_t* it will simplify



//params ressouces is given to the stream and owned by it for all its lifetime
//close function have to be provided: it is the bStream_t destructor 
bStream_t* bStream_init(bStream_t* st,bStream_close_t close,void* params);
int bStream_putc(bStream_t* st,int c);
int bStream_getc(bStream_t* st);
char* bStream_gets(bStream_t* st,char* str,int num);
int bStream_puts(bStream_t* st,char* str);
int bStream_seek(bStream_t* st,long int offset, int origin);
int bStream_flush(bStream_t* st);
//this function will release all resources: it will call st->close that will try to free the bStream_t structure.
//after a call to this function the bStream_t object is considered free'd.
//return EOF on failure and 0 on success
int bStream_close(bStream_t* st);
void bStream_lock(bStream_t* st); 
void bStream_unlock(bStream_t* st);