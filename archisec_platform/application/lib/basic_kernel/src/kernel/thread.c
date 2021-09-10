#include "kernel/thread.h"
#include "aarch64/registers.h"

void bThread_restore_context(bThread_t* th) {
	//calling a function dirty x30 (x30 is handle separatly by the)
	//restore the alloc table( disable MMU and renable it)

	//restore PSTATE(/ SPSR_ELX) , restore ELR_ELX (~x30) ,
	//PSTATE is store in 4 register (CurrentEL, DAIF(interupt mask), NZCV (condition flag) and SPSel(0:SP_EL0,1:SP_ELn)
	//PSTATE:
	//CurrentEL
	//CurrentEL|SPSEL[3:0]=>[3:0]
	//=>M4=RW [4]
	//=>RES0 [5]
	//DAIF[9:6]=>[9:6]
	//=>BTYPE[11:10]
	//SSBS[12]=>[12]
	//=>RES0[19:13]
	//=>IL[20]
	//=>SS[21]
	//PAN[22]=>[22]
	//UAO[23]=>[23]
	//DIT[24]=>[24]
	//TCO[25]=>[25]
	//=>RES0[27:26]
	//NZCV[31:28]=>[31:28]
	//PSTATE=NZCV|TCO|DIT|UAO|PAN|SSBS|DAIF|CurrentEL|SPSEL

	//restore the corruptible register
	//using the same function for exception OR using another function that store them in the bThread_state_t structure


}

bThread_t* bThread_init(void* addr) {
	bThread_t* t = (bThread_t*)addr;
	t->alloc_head.v = (void*)BAD_ADDR;
	t->pt_head.v = (void*)BAD_ADDR;

	t->heap_ptr.v = (void*)BAD_ADDR;
	t->stack_ptr.v = (void*)ZERO_ADDR;//this is a bad addr for a stack pointer
	//t->libc_sbrk = (void*)BAD_ADDR;

	t->state = NONE;
	return t;
}
bThread_table_t* bThread_table_init(void* addr){
	bThread_table_t* t = (bThread_table_t*)addr;
	bThread_init(&(t->th));
	t->next_th.v=BAD_ADDR;
	return t;
}

void bThread_setup(bThread_t* t, void* fun, pstate_t p) {
	memset((char*)(t->ctx.X), 0, 31 * sizeof(size_t));
	t->ctx.pstate = p;
	t->ctx.PC = fun;
	t->ctx.SP = (size_t)PHY_(t,stack_ptr);
}

//thread
bThread_t* bThread_create(void* th_mem, size_t s, bPT_head_t* pt_head) {
	bThread_t* t = bThread_init(th_mem);
	t->heap_ptr.v = (char*)th_mem + sizeof(bThread_t);
	t->stack_ptr.v = (char*)th_mem + s;
	t->pt_head.v = pt_head;
	return t;
}

//take "s" from the thread "t" memory to build an alloc table

void* bThread_build_alloc_table(bThread_t* t, size_t s) {
	if (PHY_(t,alloc_head) == BAD_ADDR && PHY_(t,heap_ptr) != BAD_ADDR) {

		t->alloc_head.v = bAlloc_init_table(PHY_(t,heap_ptr), s);
		return GOOD_ADDR;
	}
	return BAD_ADDR;
}

void bThread_launch_in_exception(bThread_t* t) {
	//dbg_printf("starting thread %llx @ CPU[%i]\n", t, GET_CPUID());
	t->state = STARTED;
	bContext_restore_in_exception(&(t->ctx), GET_EL());//bye bye

}

void bThread_debug_info(bThread_t* t) {
	dbg_printf("t@%llx:\n", t);
	dbg_printf("	pt_head=%llx:\n", t->pt_head);
	dbg_printf("	state=%llx:\n", t->state);
	dbg_printf("	alloc_head=%llx:\n", t->alloc_head);
	dbg_printf("	heap_ptr=%llx:\n", t->heap_ptr);
	dbg_printf("	stack_ptr=%llx:\n", t->stack_ptr);
	//dbg_printf("	libc_sbrk_end=%llx:\n", t->libc_sbrk_end);
	//dbg_printf("	libc_sbrk=%llx:\n", t->libc_sbrk);
	dbg_printf("	PC=%llx:\n", t->ctx.PC);
	dbg_printf("		SP=%llx:\n", t->ctx.SP);
	dbg_printf("		Pstate=%llx:\n", t->ctx.pstate);
}
