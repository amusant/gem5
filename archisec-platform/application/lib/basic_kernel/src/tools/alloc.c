#include "tools/alloc.h"
#include <string.h>
#ifdef UNIX_DEMO 
	#include <stdlib.h>
	#include <stdio.h>
	#define dbg_printf printf
#endif

#define RESOLVE_ELEM_PTR(base,ptr) ((ptr!=BAD_ADDR&&base!=BAD_ADDR)?(bAlloc_elem_t*)((size_t)base+(size_t)ptr):(bAlloc_elem_t*)BAD_ADDR)
#define COMPUTE_ELEM_PTR(base,ptr) ((ptr!=BAD_ADDR&&base!=BAD_ADDR)?(bAlloc_unresolved_elem_ptr_t)((size_t)ptr-(size_t)base):BAD_ADDR)

//*************
//aloc
//*************
bAlloc_elem_t* init_alloc_elem(void* addr) {
	bAlloc_elem_t* temp = (bAlloc_elem_t*)addr;
	temp->next = BAD_ADDR;
	temp->prev = BAD_ADDR;
	temp->size=0;
	return temp;
}
void* bAlloc_ptr(bAlloc_elem_t*  elem){
	return (char*)elem+sizeof(bAlloc_elem_t);//the pointer for the block is just after the struct
}
void* bAlloc_start_ptr(bAlloc_table_t* head){
	return (char*)head + sizeof(bAlloc_table_t);//the pointer for the block is just after the struct
}

//Create alloc table in a space that start at "start" and that has a size "s"
//start is the pointer for the free space

//s is the available size=> the actual size will be in head->total_size

bAlloc_table_t* bAlloc_init_table(void* start, size_t s) {
	bAlloc_table_t* head = (bAlloc_table_t*)start;
	head->total_size = s - sizeof(bAlloc_table_t);
	//dbg_printf( "init alloc table@%llx,start=%llx ,size=%llx\n",head,head->start_ptr,head->total_size);
	head->head = BAD_ADDR;
	head->tail = BAD_ADDR;
	return head;
}
//alloc info are already resolved
bAlloc_elem_t* bAlloc_info(void* addr) {
	bAlloc_elem_t* block = (bAlloc_elem_t*)((char*)addr - sizeof(bAlloc_elem_t));
	if (block->size == 0)return BAD_ADDR;
	if (bAlloc_ptr(block) != addr)return BAD_ADDR;
	return block;
}

void bAlloc_addr_op(bAlloc_table_t* head,char*(*addr_op)(char*)){
	/*
	head=(bAlloc_table_t*)addr_op((char*)head);
	//dbg_printf("h=%llx,st=%llx\n",head,head->head);
	head->start_ptr=addr_op((char*)head->start_ptr);
	head->head=(bAlloc_elem_t*)addr_op((char*)head->head);
	bAlloc_elem_t* block=head->head;

	block->prev=block->prev==BAD_ADDR?block->prev:(bAlloc_elem_t*)addr_op((char*)block->prev);

	while(block->next!=BAD_ADDR){
		block->next=(bAlloc_elem_t*)addr_op((char*)block->next);
		//dbg_printf("1)b=%llx,n=%llx\n",block,block->next);
		block=block->next;
		block->prev=(block->prev==BAD_ADDR?block->prev:(bAlloc_elem_t*)addr_op((char*)block->prev));
	}
	head->tail=(bAlloc_elem_t*)addr_op((char*)head->tail);
	*/
}



void* bAlloc_alloc(bAlloc_table_t* head, size_t s) {
	s=(s+0xf)&~0xf;//alig on 4bit boundary
	//char buff_kernel[100];
	if(s==0)return BAD_ADDR;
	size_t r_size = s + sizeof(bAlloc_elem_t);//real size (taking into account the structure)
	if (r_size <= head->total_size) {//the table can fit the block
		if (head->head != BAD_ADDR) {//the table is not empty
		    //dbg_printf("table not empty\n");
			bAlloc_elem_t* block = RESOLVE_ELEM_PTR(head,head->head);
			if (block->next != BAD_ADDR) {//at least 2 element
				do {//unless we reach the end of the table
					//dbg_printf("1)b=%llx,n=%llx,p=%llx\n",block,RESOLVE_ELEM_PTR(head,block->next),RESOLVE_ELEM_PTR(head,block->prev));
					block = RESOLVE_ELEM_PTR(head,block->next);
					//dbg_printf("2)b=%llx,n=%llx,p=%llx\n",block,RESOLVE_ELEM_PTR(head,block->next),RESOLVE_ELEM_PTR(head,block->prev));
					size_t remaining_space = (((size_t)block) - (((size_t)RESOLVE_ELEM_PTR(head,block->prev)) + RESOLVE_ELEM_PTR(head,block->prev)->size+sizeof(bAlloc_elem_t)));
					//dbg_printf("here\n");
					if (remaining_space > r_size) {//found space
						//dbg_printf("b_prev=%llx,b=%llx\n",block->prev,block);
						//dbg_printf("space found=%llx\n",remaining_space);
						block = RESOLVE_ELEM_PTR(head,block->prev);//we will insert after this block
						break;
					}
					//dbg_printf("here2\n");
				} while (block->next != BAD_ADDR);
				//we reach the end of the table
			}

			//we are at the point were we have to put a new block
			if (block->next == BAD_ADDR) {//if we are at the end
				//dbg_printf("end_reached block->ptr=%llx\n",block->ptr);
				if (((size_t)bAlloc_ptr(block) + block->size + r_size) > (((size_t)bAlloc_start_ptr(head)) + head->total_size)){
					dbg_printf("block_dont fit r_size=%llx\n",r_size);
					return BAD_ADDR;//the block won't fit at the end
				}
					
					
			}
			//dbg_printf("block_initt@%llx\n",(char*)block->ptr + block->size);
			//inserting here(between block and block->next
			bAlloc_elem_t* temp = init_alloc_elem((char*)bAlloc_ptr(block) + block->size);
			
			temp->size = s;
			//always update one prev and one next
			temp->prev = COMPUTE_ELEM_PTR(head,block);
			temp->next = block->next;
			//always update one prev and one next
			RESOLVE_ELEM_PTR(head,temp->prev)->next = COMPUTE_ELEM_PTR(head,temp);//critical point
			//buffer_printf_unsafe(buff_kernel, 100, "allocated a bloc @ %llx , size=%llx,prev@%llx\n", temp, temp->size, temp->prev);
			
			//finishing 
			if (temp->next == BAD_ADDR)
				head->tail = COMPUTE_ELEM_PTR(head,temp);
			else 
				RESOLVE_ELEM_PTR(head,temp->next)->prev = COMPUTE_ELEM_PTR(head,temp);//
			//dbg_printf("block_insert@%llx\n",bAlloc_ptr(temp));
			return bAlloc_ptr(temp);
		}
		else {
			//table is empty
			//dbg_printf("table empty\n");
			bAlloc_elem_t* temp = init_alloc_elem(bAlloc_start_ptr(head));
			temp->size = s;
			//always update one prev and one next
			temp->next = BAD_ADDR;
			temp->prev = BAD_ADDR;

			head->head = COMPUTE_ELEM_PTR(head,temp);//the block is now defined
			head->tail = COMPUTE_ELEM_PTR(head,temp);
			//buffer_printf_unsafe(buff_kernel, 100, "allocated a bloc @ %llx , size=%llx,prev@%llx\n", temp, temp->size, temp->prev);
			//dbg_printf("block@%llx\n",temp->ptr);
			return bAlloc_ptr(temp);
		}

	}
	else {//stop allocating 100000000TB (it won't fit in the ram)
		dbg_printf("no allocation for alloc_tab@%llx,tab_size=%llx, size=%llx=>r_size=%llx\n", head, head->total_size, s, r_size);
		return BAD_ADDR;
	}
}
void* bAlloc_free(bAlloc_table_t* head, void* addr) {
	//the struct is just behind;
	
	bAlloc_elem_t* block = bAlloc_info(addr);
	//dbg_printf("free=%llx\n",block);
	if (block == BAD_ADDR)return BAD_ADDR;
	if (block->prev != BAD_ADDR) {
		//always update one prev and one next
		RESOLVE_ELEM_PTR(head,block->prev)->next = block->next;
	
		if (block->next == BAD_ADDR)
			head->tail = block->prev;
		else RESOLVE_ELEM_PTR(head,block->next)->prev = block->prev;
	}
	else {
		//freeing the first block
		head->head = block->next;
		if(block->next!=BAD_ADDR){
			RESOLVE_ELEM_PTR(head,block->next)->prev=BAD_ADDR;
		}
		//this ensure that the last block empty the heap
	}
	return GOOD_ADDR;
}


void* bAlloc_realloc(bAlloc_table_t* head, void* addr, size_t s) {
	bAlloc_elem_t* block = bAlloc_info(addr);
	if (block == BAD_ADDR) return BAD_ADDR;
	//int64_t delta_s = s - block->size;
	if (s > 0) {

		if (block->next == BAD_ADDR) {// no block just after this one
			//we just have to check it doesn't go beyond the limite
			char* end_ptr = bAlloc_ptr(block) + s;
			char* heap_limit_ptr = bAlloc_start_ptr(head) + head->total_size;
			if (end_ptr > heap_limit_ptr)return BAD_ADDR;
			//we can increase the block size
			block->size = s;
			return bAlloc_ptr(block);

		}
		else {//there is a block after this one
			if (((char*)RESOLVE_ELEM_PTR(head,block->next)-(char*)bAlloc_ptr(block)) > s) {//there is enough space between the 2
				block->size = s;//no need to check
				//dbg_printf("enough space between block\n");
				return bAlloc_ptr(block);
			}
			else {//there is not enough space between the 2
				bAlloc_elem_t* new_block = bAlloc_info(bAlloc_alloc(head, s));
				memcpy(bAlloc_ptr(block), bAlloc_ptr(new_block), block->size);
				bAlloc_free(head, addr);

				if (block == BAD_ADDR)return BAD_ADDR;
				return bAlloc_ptr(new_block);
			}
		}
	}
	else {//no increase in size
		block->size = s;
		return bAlloc_ptr(block);
	}
}


#ifdef UNIX_DEMO 
	int main(int argc, char* argv[]){
		void* test_ptr2,*test_ptr,*test_ptr3,*test_ptr4,*test_ptr5,*realloc_ptr;
		char* space =malloc(10*1024);
		bAlloc_table_t* table=bAlloc_init_table(space,10*1024);
		test_ptr=bAlloc_alloc(table,8);
		dbg_printf("ptr=%llx\n",test_ptr);
		test_ptr2=bAlloc_alloc(table,100);
		dbg_printf("ptr=%llx\n",test_ptr2);
		dbg_printf("res=%llx\n",bAlloc_free(table, test_ptr));
		dbg_printf("res=%llx\n",bAlloc_free(table, test_ptr2));
		
		test_ptr4=bAlloc_alloc(table,100);
		test_ptr3=bAlloc_alloc(table,100);
		test_ptr2=bAlloc_alloc(table,100);
		test_ptr=bAlloc_alloc(table,8);
		test_ptr5=bAlloc_alloc(table,64);
		realloc_ptr=bAlloc_realloc(table, test_ptr, 32);
		dbg_printf("ptr3=%llx\n",test_ptr3);
		dbg_printf("ptr=%llx\n",test_ptr);
		dbg_printf("realloc ptr=%llx\n",realloc_ptr);
		dbg_printf("ptr2=%llx\n",test_ptr2);
		dbg_printf("ptr4=%llx\n",test_ptr4);
		dbg_printf("ptr5=%llx\n",test_ptr5);
	}	
#endif