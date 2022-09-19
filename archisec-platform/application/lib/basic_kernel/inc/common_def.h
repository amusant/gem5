//***********
//Basic kernel definition
//************
//BAD addresse is defined in a way that it can't be a legitimate adress for containing any data
#define BAD_ADDR (void*)0xFFFFFFFFFFFFFFFFLL
#define ONE_ADDR (void*)0xFFFFFFFFFFFFFFFFLL
#define BAD_ADDR_ULL (size_t)0xFFFFFFFFFFFFFFFFLL
#define BAD_ADDR_ULL (size_t)0xFFFFFFFFFFFFFFFFLL
//good addres is then defined for some function that return a void* that want to return that they succeeded (yes GOOD_ADDR==NULL==FALSE i know)
#define GOOD_ADDR (void*)0LL
#define ZERO_ADDR (void*)0LL
//return TRUE if addres is BAD (==BAD_ADDR)
#define BAD(addr) (BAD_ADDR==addr)
//return TRUE if addres is GOOD (!=BAD_ADDR)
#define GOOD(addr) (BAD_ADDR!=addr)

//valid for both libc and BAD_ADDR standards 
#define VALID(addr) (GOOD(addr) && addr != NULL)

#define BOOL char
#define TRUE -1
#define FALSE 0


//BASIC KERNEL STRUCTURE
#define KERNEL_RESERVED_SPACE (64ll*1024ll*1024ll)//64MB
#define KER_STACK_SIZE 256*0x400ll//128KB
#define KERNEL_DBG_BUFFER_SIZE 120
typedef unsigned char uchar;


void dbg_printf(const char* format, ...);