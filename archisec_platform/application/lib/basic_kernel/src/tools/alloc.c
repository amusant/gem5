#include "basic/alloc.h"
#include <string.h>

//*************
//aloc
//*************
bAlloc_elem_t* init_alloc_elem(void* addr) {
	bAlloc_elem_t* temp = (bAlloc_elem_t*)addr;
	temp->next = BAD_ADDR;
	temp->prev = BAD_ADDR;
	temp->ptr=(char*)addr+sizeof(bAlloc_elem_t);//the pointer for the block is just after the struct
	temp->size=0;
	return temp;
}


//Create alloc table in a space that start at "start" and that has a size "s"
//start is the pointer for the free space

//s is the available size=> the actual size will be in head->total_size

bAlloc_table_t* bAlloc_init_table(void* start, size_t s) {
	bAlloc_table_t* head = (bAlloc_table_t*)start;
	head->start_ptr = (char*)start + sizeof(bAlloc_table_t);
	head->total_size = s - sizeof(bAlloc_table_t);
	//buffer_printf_unsafe(buff_kernel, 100, "init alloc table@%llx,start=%llx ,size=%llx\n",head,head->start_ptr,head->total_size);
	head->head = BAD_ADDR;
	head->tail = BAD_ADDR;
	return head;
}
bAlloc_elem_t* bAlloc_info(void* addr) {
	bAlloc_elem_t* block = (bAlloc_elem_t*)((char*)addr - sizeof(bAlloc_elem_t));
	if (block->size == 0)return BAD_ADDR;
	if (block->ptr != addr)return BAD_ADDR;
	return block;
}
void bAlloc_addr_op(bAlloc_table_t* head,char*(*addr_op)(char*)){
	head=(bAlloc_table_t*)addr_op((char*)head);
	head->start_ptr=addr_op((char*)head->start_ptr);
	head->head=(bAlloc_elem_t*)addr_op((char*)head->head);
	bAlloc_elem_t* block=head->head;

	block->ptr=addr_op(block->ptr);
	block->prev=block->prev==BAD_ADDR?block->prev:(bAlloc_elem_t*)addr_op((char*)block->prev);

	while(block->next!=BAD_ADDR){
		block->next=(bAlloc_elem_t*)addr_op((char*)block->next);
		block=block->next;
		block->ptr=addr_op(block->ptr);
		block->prev=(block->prev==BAD_ADDR?block->prev:(bAlloc_elem_t*)addr_op((char*)block->prev));
	}
	head->tail=(bAlloc_elem_t*)addr_op((char*)head->tail);
}


void* bAlloc_alloc(bAlloc_table_t* head, size_t s) {
	//char buff_kernel[100];
	if(s==0)return BAD_ADDR;
	size_t r_size = s + sizeof(bAlloc_elem_t);//real size (taking into account the structure)
	if (r_size <= head->total_size) {//the table can fit the block
		if (head->head != BAD_ADDR) {//the table is not empty
			bAlloc_elem_t* block = head->head;
			if (block->next != BAD_ADDR) {//at least 2 element


				do {//unless we reach the end of the table
					//dbg_printf("b=%llx,n=%llx,p=%llx\n",block,block->next,block->prev);
					block = block->next;
					size_t remaining_space = (((size_t)block) - (((size_t)block->prev) + block->prev->size+sizeof(bAlloc_elem_t)));

					if (remaining_space > r_size) {//found space
						//dbg_printf("b_prev=%llx,b=%llx\n",block->prev,block);
						//dbg_printf("space found=%llx\n",remaining_space);
						block = block->prev;//we will insert after this block
						break;
					}

				} while (block->next != BAD_ADDR);
				//we reach the end of the table
			}

			//we are at the point were we have to put a new block
			if (block->next == BAD_ADDR) {//if we are at the end
				//dbg_printf("end_reached block->ptr=%llx\n",block->ptr);
				if ((((size_t)block->ptr) + block->size + r_size) > (((size_t)head->start_ptr) + head->total_size))
					return BAD_ADDR;//the block won't fit at the end
			}
			//inserting here(between block and block->next
			bAlloc_elem_t* temp = init_alloc_elem((char*)block->ptr + block->size);
			temp->size = s;
			temp->prev = block;
			temp->next = block->next;
			temp->prev->next = temp;//critical point
			
			//buffer_printf_unsafe(buff_kernel, 100, "allocated a bloc @ %llx , size=%llx,prev@%llx\n", temp, temp->size, temp->prev);
			//finishing 
			if (temp->next == BAD_ADDR)head->tail = temp;
			else temp->next->prev=temp;//
			//dbg_printf("block_insert@%llx\n",temp->ptr);
			return temp->ptr;
		}
		else {
			//table is empty

			bAlloc_elem_t* temp = init_alloc_elem(head->start_ptr);
			temp->size = s;
			temp->next = BAD_ADDR;
			temp->prev = BAD_ADDR;
			head->head = temp;//the block is now defined
			head->tail = temp;
			//buffer_printf_unsafe(buff_kernel, 100, "allocated a bloc @ %llx , size=%llx,prev@%llx\n", temp, temp->size, temp->prev);
			//dbg_printf("block@%llx\n",temp->ptr);
			return temp->ptr;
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
		block->prev->next = block->next;
		if (block->next == BAD_ADDR)head->tail = block->prev;
	}
	else {
		//freeing the first block
		head->head = block->next;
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
			char* end_ptr = block->ptr + s;
			char* heap_limit_ptr = head->start_ptr + head->total_size;
			if (end_ptr > heap_limit_ptr)return BAD_ADDR;
			//we can increase the block size
			block->size = s;
			return block->ptr;

		}
		else {//there is a block after this one
			if ((block->ptr - (char*)block->next) > s) {//there is enough space between the 2
				block->size = s;//no need to check
				return block->ptr;
			}
			else {//there is not enough space between the 2
				bAlloc_elem_t* new_block = bAlloc_alloc(head, s);
				memcpy(block->ptr, new_block->ptr, block->size);
				bAlloc_free(head, addr);

				if (block == BAD_ADDR)return BAD_ADDR;
				return block->ptr;
			}
		}
	}
	else {//no increase in size
		block->size = s;
		return block->ptr;
	}
}