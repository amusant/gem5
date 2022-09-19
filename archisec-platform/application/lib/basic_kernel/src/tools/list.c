#include <stddef.h>
#include <string.h>
#include "tools/list.h"


//all pointer have to point to valid data as long as the structure is used.
//it is however possible to ask when destroying the structure to have the destructor also deallocating the params (using the provided deallocator).
bList_t* bList_init(bList_allocator_t allocator,void* allocator_params,bList_deallocator_t deallocator,void* deallocator_params){
    bList_t* this_l=(bList_t*)allocator(allocator_params,sizeof(bList_t));
    this_l->deallocator=deallocator;
    this_l->deallocator_params=deallocator_params;
    this_l->allocator=allocator;
    this_l->allocator_params=allocator_params; 
    this_l->head=BAD_ADDR;
    this_l->tail=BAD_ADDR;  
    this_l->length=0;
    return this_l;
}

void bList_clean(bList_t* list,int free_params){
    while(list->head != BAD_ADDR){
        bList_remove_e(list,list->tail);
    }
    void* deallocator_params=list->deallocator_params;
    void* allocator_params=list->allocator_params;
    bList_deallocator_t deallocator=list->deallocator;
    //list is now empty
    bList_deallocate(list,list);
    if(free_params){
        deallocator(deallocator_params,allocator_params);
        deallocator(deallocator_params,deallocator_params);
    }
}
//copy from another list (dont copy the alocator and params, just copy the reference)
bList_t* bList_copy(bList_t* list){
    bList_t* newlist=BAD_ADDR;
   return newlist;
}


#define MEM_OP_MACRO(ptr) if(ptr!=BAD_ADDR)ptr=addr_op(ptr,params)
bList_t* bList_addr_op(bList_t* list,void* (*addr_op)(void* addr,void* params),void* params){
    MEM_OP_MACRO(list);
    MEM_OP_MACRO(list->head);
    MEM_OP_MACRO(list->tail);
    MEM_OP_MACRO(list->allocator);
    MEM_OP_MACRO(list->allocator_params);
    MEM_OP_MACRO(list->deallocator);
    MEM_OP_MACRO(list->deallocator_params);
    bList_elem_t* elem=list->head;
    while(elem!= BAD_ADDR){
        MEM_OP_MACRO(elem->next);
        MEM_OP_MACRO(elem->prev);
        MEM_OP_MACRO(elem->data);
        elem=elem->next;
    }
    //the memory operation have been applied to the whole list
    return list;
}



void* bList_allocate(bList_t* list,size_t size){
    return list->allocator(list->allocator_params,size);
}

void bList_deallocate(bList_t* list,void* ptr){
    list->deallocator(list->deallocator_params,ptr);
}

bList_elem_t* bList_new_elem(bList_t* list){
    bList_elem_t* elem=bList_allocate(list,sizeof(bList_elem_t));
    elem->next=BAD_ADDR;
    elem->prev=BAD_ADDR;
    return elem;
}
bList_elem_t* bList_index_e(bList_t* list,int index){
    bList_elem_t* elem=list->head;
    for(int i=0;i<index;i++){
        if(elem->next== BAD_ADDR)break;
        elem=elem->next;
    }
    return elem; 
}
void* bList_index(bList_t* list,int index){
    bList_elem_t* elem=bList_index_e(list,index);
    if(elem!=BAD_ADDR)
        return elem->data; 
    else
        return BAD_ADDR;
}

bList_elem_t* bList_search_elem(bList_t* list,void* data_ptr){
    bList_elem_t* elem=list->head;
    if(list->head==BAD_ADDR)return BAD_ADDR;
    for(int i=0;elem->data!=data_ptr;i++){
        if(elem->next== BAD_ADDR)break;
        elem=elem->next;
    }
    if(elem->data!=data_ptr)return BAD_ADDR;
    return elem->data; 
}
//extract an elem from the list
bList_elem_t* bList_extract(bList_t* list,bList_elem_t* elem){
    //prev->next become current element next item
    if(elem->prev!= BAD_ADDR)
        elem->prev->next=elem->next;

    //next->prev become current element previous item
    if(elem->next!= BAD_ADDR)
        elem->next->prev=elem->prev;

    if(list->tail==elem){
        list->tail=elem->prev;
    }

    if(list->head==elem){
        list->head=elem->next;
    }
    list->length-=1;
    return elem;
}
void bList_insert_after_e(bList_t* list,bList_elem_t* ref,bList_elem_t* elem){
    if(elem!=BAD_ADDR){
        if(elem->prev==BAD_ADDR && elem->next==BAD_ADDR){
            if(list->tail==BAD_ADDR){//list is empty
                list->tail=elem;
                list->head=elem;
                list->length+=1;
            }else if(ref!=BAD_ADDR){
                elem->prev=ref;
                elem->next=ref->next;
                ref->next=elem;
                if(elem->next == BAD_ADDR)list->tail=elem;
                list->length+=1;
            }
        }
    }
}
void bList_insert_before_e(bList_t* list,bList_elem_t* ref,bList_elem_t* elem){
    if(elem!=BAD_ADDR){
        if(elem->prev==BAD_ADDR && elem->next==BAD_ADDR){
            if(list->tail==BAD_ADDR){//list is empty
                list->tail=elem;
                list->head=elem;
                list->length+=1;
            }else if(ref!=BAD_ADDR){
                elem->next=ref;
                elem->prev=ref->prev;
                ref->prev=elem;
                if(elem->prev == BAD_ADDR)list->head=elem;
                list->length+=1;
            }
        }
    }
}

//return a memory emplacement pushed at the end of the list with size @s
void* bList_push(bList_t* list,size_t s){
    bList_elem_t* elem=bList_new_elem(list);
    elem->size=s;
    elem->data=bList_allocate(list,elem->size);
    bList_insert_after_e(list,list->tail,elem);
    return elem->data;
}
//if size_p not NULL, it's set with the size of the returned data
//the elem structure is free'd but not the data (you can free it with the deallocator (bList_deallocate(list,ptr)))
void* bList_pop(bList_t* list, size_t* size_p){
    bList_elem_t* elem=bList_extract(list,list->tail);
    
    void* data=elem->data;
    if(size_p!=NULL && size_p!=BAD_ADDR){*size_p=elem->size;}
    bList_deallocate(list,elem);//free elem but not the data
    return data;
}



void bList_remove_e(bList_t* list,bList_elem_t* elem){
    //dbg_printf("elem@%llx:n=%llx,p=%llx\n",elem,elem->next,elem->prev);
    elem=bList_extract(list,elem);

    bList_deallocate(list,elem->data);
    bList_deallocate(list,elem);
}

bList_t* bList_join(bList_t* list_rcver,bList_t* list_donor){
    if(list_rcver->allocator==list_donor->allocator && list_rcver->deallocator==list_donor->deallocator){
        list_rcver->tail->next=list_donor->head;
        list_donor->head->prev=list_rcver->tail;
        list_rcver->tail=list_donor->tail;
        list_rcver->length+=list_donor->length;
        //emptying the donor
        list_donor->head=BAD_ADDR;
        list_donor->tail=BAD_ADDR;
        list_donor->length=0;
        return list_rcver;
    }else{
        return BAD_ADDR;
    }
}

//free the elem and its data
void bList_remove(bList_t* list,void* data_ptr){
    bList_elem_t* elem=bList_search_elem(list,data_ptr);
    bList_remove_e(list,elem);
}
//remove index
void bList_remove_i(bList_t* list,int index){
    bList_elem_t* elem=bList_index_e(list,index);
    bList_remove_e(list,elem);
}

void** bList_flatten(bList_t* list, size_t* len_p){
    char** out=bList_allocate(list,sizeof(char*)*list->length);
    int i=0;
    bList_foreach(elem,list){
        out[i]=elem->data;
    }
    if(len_p!=NULL && len_p!=BAD_ADDR){*len_p=list->length;}
    return (void**)out;
}
bList_elem_t** bList_flatten_e(bList_t* list, size_t* len_p){
    bList_elem_t** out=bList_allocate(list,sizeof(bList_elem_t*)*list->length);
    int i=0;
    bList_foreach(elem,list){
        out[i]=elem;
    }
    if(len_p!=NULL && len_p!=BAD_ADDR){*len_p=list->length;}
    return out;
}

void* bList_to_array(bList_t* list, size_t* len_p){
    if(len_p!=NULL && len_p!=BAD_ADDR){*len_p=list->length;}
    if(list->head==BAD_ADDR){
        return BAD_ADDR;
    }
    size_t s=list->head->size;
    char* out=bList_allocate(list,s*list->length);
    char* ptr=out;
    bList_foreach(elem,list){
        memcpy(ptr,elem->data,s);
        ptr+=s;
    }
    
    return out;
}




