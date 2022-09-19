#include "tools/salloc.h"
#include "common_def.h"

bSAlloc_elem_t* bSAlloc_elem_array(bSAlloc_t* salloc,size_t i){
    return &(salloc->elem_array[-i]);
}
bSAlloc_elem_t* bSAlloc_elem_array_start(bSAlloc_t* salloc){
    return &(salloc->elem_array[0]);
}
bSAlloc_elem_t* bSAlloc_elem_array_end(bSAlloc_t* salloc){
    return &(salloc->elem_array[salloc->array_size-1]);
}
int bSAlloc_isUsed(bSAlloc_elem_t* elem){
    return elem->status & ELEM_USED;
}
char* bSAlloc_blockstart(bSAlloc_t* salloc){
    return (char*)salloc+sizeof(bSAlloc_t);
}
size_t bSAlloc_available_size(bSAlloc_t* salloc){

    return bSAlloc_blockstart(salloc)-salloc->block_tab_end.ptr;
}

void bSAlloc_register_blockspace(bSAlloc_t* salloc,bSAlloc_elem_t* elem){
    if(elem->next==BAD_ADDR){//if last elem
        salloc->block_tab_end.ptr=elem->ptr+elem->size;
    }
}


void bSAlloc_unregister_blockspace(bSAlloc_t* salloc,bSAlloc_elem_t* elem){
    if(elem->next==BAD_ADDR){//if last elem
        salloc->block_tab_end.ptr=elem->ptr-1;//before this elem
    }
}

size_t bSAlloc_get_elem_index(bSAlloc_t* salloc,bSAlloc_elem_t* elem){
    size_t offset = salloc->elem_array-elem;//elem is smaller than elem array (negative index)
    return offset;//checking offset?
}
/*
void bSAlloc_free_elem(bSAlloc_t* salloc,bSAlloc_elem_t* elem){
    size_t index=bSAlloc_get_elem_index(salloc,elem);
    if(index==salloc->array_size-1){//last element
        elem->status=ELEM_FREE;
        salloc->array_size-=1;
    }else{
        elem->status=ELEM_FREE;
        salloc->array_size-=1;
    }
}
*/

bSAlloc_elem_t* bSAlloc_init_elem(bSAlloc_elem_t* elem){
    elem->subgranule_count=0;
    elem->master_granule=BAD_ADDR;
    elem->status=ELEM_FREE;
    elem->next=BAD_ADDR;
    elem->size=0;
    elem->ptr=BAD_ADDR;
    return elem;
}
bSAlloc_elem_t* bSAlloc_add_new_elem(bSAlloc_t* salloc){
    
    bSAlloc_elem_t* elem = bSAlloc_elem_array(salloc,salloc->array_size);
    if(salloc->block_tab_end.raw>=(size_t)elem){
        bSAlloc_init_elem(elem);
        salloc->array_size+=1;
        return elem;
    }else{
        return BAD_ADDR;
    }
}
void bSAlloc_free_elem(bSAlloc_t* salloc,bSAlloc_elem_t* elem){
    size_t ind=bSAlloc_get_elem_index(salloc,elem);
    
    if(ind<salloc->array_size){//checking if ind in bounds
        elem=bSAlloc_elem_array(salloc,ind);
        elem->status=ELEM_FREE;//deleting
        //recursive 
        ind=salloc->array_size-1;
        elem=bSAlloc_elem_array(salloc,ind);
        while(!bSAlloc_isUsed(elem)){
            salloc->array_size-=1;
            ind-=1;
            elem=bSAlloc_elem_array(salloc,ind);
        }
    }
}


bSAlloc_elem_t* bSAlloc_find_free_elem(bSAlloc_t* salloc){
    bSAlloc_elem_t* elem;
    size_t i=0;
    for(i=0;i<salloc->array_size;i++){
        elem=bSAlloc_elem_array(salloc,i);
        if(!bSAlloc_isUsed(elem)){
            break;
        }
    }
    if(i!=salloc->array_size){
        return elem;
    }
    return bSAlloc_add_new_elem(salloc);
}
bSAlloc_elem_t* bSAlloc_find_elem(bSAlloc_t* salloc,char* ptr){
    bSAlloc_elem_t* elem;
    size_t i=0;
    for(i=0;i<salloc->array_size;i++){
        elem=bSAlloc_elem_array(salloc,i);
        if(bSAlloc_isUsed(elem) && elem->ptr==ptr){
            break;
        }
    }
    if(i!=salloc->array_size){
        return elem;
    }
    return BAD_ADDR;
}


bSAlloc_t* bSAlloc_init(bMem_section_t* mem,size_t granular_s){
    void* ptr=bMem_section_CurrAddr(mem).ptr;
    bSAlloc_t* this=(bSAlloc_t*)ptr;
    this->mem=*mem;
    this->first=(bSAlloc_elem_t*)BAD_ADDR;
    this->elem_array=(bSAlloc_elem_t*)(ptr+mem->size-1-sizeof(bSAlloc_elem_t));
    this->array_size=0;
    bSAlloc_init_elem(bSAlloc_elem_array(this,0));//initing the first element
    this->granular_s=granular_s;
    return this;
}

bAddr_t bSAlloc_base_address(bSAlloc_t* salloc){
    return bMem_section_CurrAddr(&(salloc->mem));
}


bSAlloc_elem_t* bSAlloc_first_fit_ng(bSAlloc_t* salloc,size_t s){

    if(salloc->first == BAD_ADDR){//no table
        return BAD_ADDR;
    }else{//exploring the table
        bSAlloc_elem_t* elem=salloc->first;
        while(elem->next != BAD_ADDR){
            size_t inter_size=(char*)elem->next->ptr-((char*)elem->ptr+elem->size);
            if(inter_size>s)break;
            elem=elem->next;
        }
        return elem;
    }
}

char* bSAlloc_allocate_ng(bSAlloc_t* salloc,size_t s){
    size_t max_size=bSAlloc_available_size(salloc);
    if(s>max_size){
        return BAD_ADDR;
    }
    if(salloc->first == BAD_ADDR){
        //creating the table
        bSAlloc_elem_t* elem=bSAlloc_elem_array_start(salloc);
        bSAlloc_init_elem(elem);
        elem->status|=ELEM_USED;
        elem->size=s;
        elem->ptr=bSAlloc_blockstart(salloc);
        bSAlloc_unregister_blockspace(salloc,elem);
        return (char*)elem->ptr;
    }else{//table already initialized
        bSAlloc_elem_t* prev_elem=bSAlloc_first_fit_ng(salloc,s);
        bSAlloc_elem_t* elem=bSAlloc_find_free_elem(salloc);
        bSAlloc_elem_t* next_elem=prev_elem->next;
        elem->next=next_elem;
        elem->size=s;
        elem->status|=ELEM_USED;
        elem->ptr=(char*)prev_elem->ptr+prev_elem->size;
        prev_elem->next=elem;
        bSAlloc_unregister_blockspace(salloc,elem);
        return (char*)elem->ptr;
    }
    

}

void* bSAlloc_deallocate_ng(bSAlloc_t* salloc,void* ptr){
    bSAlloc_elem_t* elem=salloc->first;
    bSAlloc_elem_t* prev_elem=salloc->first;
    //searching for the elem
    while(elem->ptr!=ptr && elem->next!=BAD_ADDR){
        prev_elem=elem;
        elem=elem->next;
    }
    if(elem->ptr==ptr){//elem has a legal value
        //getting element out of the list
        prev_elem->next=elem->next;
        bSAlloc_unregister_blockspace(salloc,elem);
        bSAlloc_free_elem(salloc,elem);
        //elem is now free
        return GOOD_ADDR;
    }else{
        return BAD_ADDR;
    }

}


char* bSAlloc_allocate_g(bSAlloc_t* salloc,size_t s){
    return BAD_ADDR;
}

void* bSAlloc_deallocate_g(bSAlloc_t* salloc,void* ptr){
    return BAD_ADDR;
}

void* bSAlloc_alloc(bSAlloc_t* salloc, size_t s){
    if(salloc->granular_s==0){
        return bSAlloc_allocate_ng(salloc,s);
    }else{
        return bSAlloc_allocate_g(salloc,s);//not implemented yet
    }
}


void* bSAlloc_free(bSAlloc_t* salloc, void* ptr){
    if(salloc->granular_s==0){
        return bSAlloc_deallocate_ng(salloc,ptr);
    }else{
        return bSAlloc_deallocate_g(salloc,ptr);//not implemented yet
    }

}