
#include "tools/palloc.h"

#ifdef UNIX_DEMO
    #include <stdio.h>
    #include <stdlib.h>
    #define dbg_printf printf
#endif

typedef size_t page_entry_template_t;
typedef struct bPalloc_base_U bPalloc_base_t;



// 
struct bPalloc_base_U{
    BOOL in_use;
    BOOL is_page;//TRUE if page_t
    bPalloc_page_unresolved_ptr_t master_page;
    union{
        bPalloc_page_t page;
        bPalloc_elem_t elem;
    } content;
};
//a foreign page is a page that is not allocated in the handle space
//be carefull when filling completely a bPalloc_page with type 0 => the last item must be another master;

//page 0 CAN't be foreign so there is no problem with the following macros
//because all the base are always inside the dedicated space 
//(the own that was provided at the initialization of the bPalloc)

//resolve addr pointing using a base (palloc) (avoid problem when accessing the struct from different address)
#define RESOLVE_ELEM_PTR(base,ptr) ((ptr!=BAD_ADDR&&base!=BAD_ADDR)?(bPalloc_elem_t*)((size_t)base + (size_t)ptr):(bPalloc_elem_t*)BAD_ADDR)
#define COMPUTE_ELEM_PTR(base,ptr) ((ptr!=BAD_ADDR&&base!=BAD_ADDR)?(bPalloc_elem_unresolved_ptr_t)((size_t)ptr - (size_t)base):BAD_ADDR)

#define RESOLVE_PAGE_PTR(base,ptr) ((ptr!=BAD_ADDR&&base!=BAD_ADDR)?(bPalloc_page_t*)((size_t)base + (size_t)ptr):(bPalloc_page_t*)BAD_ADDR)
#define COMPUTE_PAGE_PTR(base,ptr) ((ptr!=BAD_ADDR&&base!=BAD_ADDR)?(bPalloc_page_unresolved_ptr_t)((size_t)ptr - (size_t)base):BAD_ADDR)

#define RESOLVE_PTR(base,ptr) ((ptr!=BAD_ADDR&&base!=BAD_ADDR)?(ptr_t)((size_t)base + (size_t)ptr):(ptr_t)BAD_ADDR)
#define COMPUTE_PTR(base,ptr) ((ptr!=BAD_ADDR&&base!=BAD_ADDR)?(bPalloc_unresolved_ptr_t)((size_t)ptr - (size_t)base):BAD_ADDR)

//ALL ADDRESS are resolved from the palloc_t ptr

BOOL bPalloc_is_foreign(bPalloc_t* palloc,ptr_t addr,size_t s);//retun TRUE if the addr is not inside the base handled space

//function to access the table containing base element for allocation
//PAGE BASE TABLE FUNCTION (DONT REQUIRE RESOLVING ADDRESS)
bPalloc_base_t* bPalloc_page_base_table(bPalloc_page_t* page,bPalloc_t* palloc);
//length of the base elem table(page_id=0)
size_t bPalloc_page_base_table_length(bPalloc_page_t* page);
size_t bPalloc_page_base_table_occupied(bPalloc_page_t* page);
size_t bPalloc_page_base_table_remaining(bPalloc_page_t* page);
void bPalloc_page_base_table_occupied_incr(bPalloc_page_t* page);
void bPalloc_page_base_table_occupied_decr(bPalloc_page_t* page);
BOOL bPalloc_page_base_table_is_last(bPalloc_page_t* page);//retun TRUE if there is only one page remaining (return FALSE if type is not 0)
BOOL bPalloc_page_base_table_is_full(bPalloc_page_t* page);//retun TRUE if the page is full (return FALSE if type is not 0)
BOOL bPalloc_page_base_table_empty(bPalloc_page_t* page);//return TRUE if the page is empty 

//this function deduce property from page properties (they don't resolve any page ptr)
//retun TRUE if the page is not inside the base handled space
BOOL bPalloc_page_is_foreign(bPalloc_page_t* page,bPalloc_t* palloc);

//return true if a ptr is in the page
BOOL bPalloc_page_is_in(bPalloc_page_t* page,ptr_t ptr,bPalloc_t* palloc);

//setter and getter for hpage_addr (ensure hpage is addr is relative to the palloc (unless the page is foreign))
void bPalloc_page_set_hpage_addr(bPalloc_page_t* page,bPalloc_t* palloc,ptr_t value);
ptr_t bPalloc_page_get_hpage_addr(bPalloc_page_t* page,bPalloc_t* palloc);

//return BAD_ADDR if page_type is not 0
//not_last prevent from returning the last elem of table (could be blocking if it's not a 0 page)
//every elem returned have the master_page set
//don't set in use

//find a space of size s
//return BAD_ADDR if:
// -no space found
// -page_type is 0
//if a space is found it is automatically registered inside the elem chained list using the prov_elem
bPalloc_elem_addr_ptr_t bPalloc_page_find_space(bPalloc_t* palloc,bPalloc_page_t* page,size_t s,bPalloc_elem_t* prov_elem);

//return BAD_ADDR if page_type is not 0
//not_last prevent from returning the last elem of table (could be blocking if it's not a 0 page)
bPalloc_base_t* bPalloc_page_find_base(bPalloc_t* palloc,bPalloc_page_t* page,BOOL not_last);

bPalloc_base_t* bPalloc_find_base(bPalloc_t* palloc,BOOL not_last);

//remove a base (free the space it's using for other base to be allocated at)
void bPalloc_base_remove(bPalloc_t* palloc,bPalloc_base_t* base);

void bPalloc_page_extract(bPalloc_t* palloc,bPalloc_page_t* page);//theese function cut the element from the chained list
void bPalloc_elem_extract(bPalloc_t* palloc,bPalloc_elem_t* elem);

void bPalloc_page_remove(bPalloc_t* palloc,bPalloc_page_t* page);//these functions free the base elem for further usage (the obj  have to be cut from the chained list)
void bPalloc_elem_remove(bPalloc_t* palloc,bPalloc_elem_t* elem);

void bPalloc_elem_remove_force(bPalloc_t* palloc,bPalloc_elem_t* elem);//free the underlying base without any specfic operation (corrupt every struct related to this elem)
void bPalloc_page_remove_force(bPalloc_t* palloc,bPalloc_page_t* page);//free the underlying base without any specfic operation 

bPalloc_page_t* bPalloc_last_page(bPalloc_t* palloc);


//this 2 doesn't need palloc (no resolution)
bPalloc_base_t* bPalloc_base_from_page(bPalloc_page_t* page);
bPalloc_base_t* bPalloc_base_from_elem(bPalloc_elem_t* elem);

ptr_t bPalloc_elem_get_addr(bPalloc_elem_t* elem,bPalloc_t* palloc);
void  bPalloc_elem_set_offset(bPalloc_elem_t* elem,bPalloc_t* palloc,ptr_t addr);


//init function
bPalloc_page_t*  bPalloc_page_init(bPalloc_t* palloc,bPalloc_base_t* base,bPalloc_page_t* master_page);
bPalloc_elem_t* bPalloc_elem_init(bPalloc_t* palloc,bPalloc_base_t* base,bPalloc_page_t* master_page);




void bPalloc_page_dbg_info(bPalloc_page_t* page,bPalloc_t* palloc);
void bPalloc_elem_dbg_info(bPalloc_elem_t*  elem);


#define bPalloc_for_page(palloc,page) for(page=&(palloc->page_head);page!=BAD_ADDR;page=RESOLVE_PAGE_PTR(palloc,page->next))
#define bPalloc_for_base(page,base_tab,i,palloc) base_tab=bPalloc_page_base_table(page,palloc);for(i=0;i<bPalloc_page_base_table_length(page);i++)
#define bPalloc_for_elem(palloc,page,elem) for(elem=RESOLVE_ELEM_PTR(palloc,page->first_elem);elem!=BAD_ADDR;elem=RESOLVE_ELEM_PTR(palloc,elem->next))


//first address and last address of the space where dynamically allocated page are located
ptr_t bPalloc_start_addr(bPalloc_t* palloc){
    return (ptr_t)palloc+palloc->granule_s;
}
ptr_t bPalloc_end_addr(bPalloc_t* palloc){
    return (ptr_t)palloc+palloc->granule_s+palloc->total_size;
}

BOOL bPalloc_is_foreign(bPalloc_t* palloc,ptr_t addr,size_t s){
    return (addr>=bPalloc_start_addr(palloc) && (addr+s)<(bPalloc_start_addr(palloc)+palloc->total_size))?FALSE:TRUE;
}


bPalloc_page_t*  bPalloc_page_init(bPalloc_t* palloc,bPalloc_base_t* base,bPalloc_page_t* master_page){
    if(master_page->page_type==0){
        base->in_use=TRUE;
        base->is_page=TRUE;
        base->master_page=COMPUTE_PAGE_PTR(palloc, master_page);
        bPalloc_page_base_table_occupied_incr(master_page);
        bPalloc_page_t*  page=&base->content.page;
        page->first_elem=BAD_ADDR;
        page->page_type=0;
        page->next=BAD_ADDR;
        page->prev=BAD_ADDR;
        page->hpage_addr=BAD_ADDR_ULL;//authorized
        page->hpage_size=0;
        page->foreign=FALSE;
        page->hpage_vaddr=BAD_ADDR;
        page->hpage_occupied=0;
        return page;
    }else return BAD_ADDR;
}

bPalloc_elem_t*  bPalloc_elem_init(bPalloc_t* palloc,bPalloc_base_t* base,bPalloc_page_t* master_page){
    if(master_page->page_type==0){
        base->in_use=TRUE;
        base->is_page=FALSE;
        base->master_page=COMPUTE_PAGE_PTR(palloc, master_page);
        bPalloc_page_base_table_occupied_incr(master_page);
        bPalloc_elem_t*  elem=&base->content.elem;
        elem->next=BAD_ADDR;
        elem->prev=BAD_ADDR;
        elem->page=BAD_ADDR;
        elem->offset=BAD_ADDR_ULL;
        elem->size=0;
        return elem;
    }else return BAD_ADDR;
}



bPalloc_base_t* bPalloc_page_base_table(bPalloc_page_t* page,bPalloc_t* palloc){
    if(page->page_type==0){
        bPalloc_base_t* base_table=(bPalloc_base_t*)bPalloc_page_get_hpage_addr(page,palloc);
        return base_table;
    }else return BAD_ADDR;
}
size_t bPalloc_page_base_table_length(bPalloc_page_t* page){
    if(page->page_type==0){
        size_t length=page->hpage_size/sizeof(bPalloc_base_t);
        return length;
    }else return 0;
}
size_t bPalloc_page_base_table_occupied(bPalloc_page_t* page){
    if(page->page_type==0){
        size_t occupied=page->hpage_occupied;
        return occupied;
    }else return 0;
}

void bPalloc_page_base_table_occupied_incr(bPalloc_page_t* page){
    if(page->page_type==0){
        page->hpage_occupied+=1;
    }
};
void bPalloc_page_base_table_occupied_decr(bPalloc_page_t* page){
    if(page->page_type==0){
        page->hpage_occupied-=1;
    }
}



BOOL bPalloc_page_base_table_is_last(bPalloc_page_t* page){
    if(page->page_type==0){
        return (bPalloc_page_base_table_length(page)-bPalloc_page_base_table_occupied(page))==1?TRUE:FALSE;
    }return FALSE;
}


BOOL bPalloc_page_base_table_is_full(bPalloc_page_t* page){
    if(page->page_type==0){
        return (bPalloc_page_base_table_length(page)-bPalloc_page_base_table_occupied(page))<=0?TRUE:FALSE;
    }return FALSE;
}

size_t bPalloc_page_base_table_remaining(bPalloc_page_t* page){
    if(page->page_type==0){
        return (bPalloc_page_base_table_length(page)-bPalloc_page_base_table_occupied(page));
    }return 0;
}

BOOL bPalloc_page_base_table_empty(bPalloc_page_t* page){
    if(page->page_type==0){
        return bPalloc_page_base_table_occupied(page)==0;
    }else{
        return page->hpage_occupied==0;
    }
}


BOOL bPalloc_page_is_in(bPalloc_page_t* page,ptr_t ptr,bPalloc_t* palloc){
    ptr_t hpage_addr=bPalloc_page_get_hpage_addr(page,palloc);
    return (ptr>=hpage_addr&& ptr<hpage_addr+page->hpage_size)?TRUE:FALSE;
}
BOOL bPalloc_page_is_foreign(bPalloc_page_t* page,bPalloc_t* palloc){
    return page->foreign;
}

void bPalloc_page_set_hpage_addr(bPalloc_page_t* page,bPalloc_t* palloc,ptr_t value){
    if(value==BAD_ADDR) page->hpage_addr=BAD_ADDR_ULL;//authorized
    if(bPalloc_page_is_foreign(page,palloc)){
        page->hpage_addr=(bPalloc_unresolved_ptr_t)value;//authorized
    }else{
        page->hpage_addr=value-(char*)palloc;//authorized
    }
}
ptr_t bPalloc_page_get_hpage_addr(bPalloc_page_t* page,bPalloc_t* palloc){
    if(page->hpage_addr==BAD_ADDR_ULL) return BAD_ADDR;//authorized
    if(bPalloc_page_is_foreign(page,palloc)){//authorized
        return (ptr_t)page->hpage_addr;//authorized
    }else{
        return page->hpage_addr+(char*)palloc;//authorized
    }
}




bPalloc_base_t* bPalloc_page_find_base(bPalloc_t* palloc,bPalloc_page_t* page,BOOL not_last){
    if(page->page_type==0){
        if(!not_last || !bPalloc_page_base_table_is_last(page)){
            bPalloc_base_t* base_tab;size_t i;
            bPalloc_for_base(page,base_tab,i,palloc){
                if(!base_tab[i].in_use){//not in use
                    base_tab[i].master_page=COMPUTE_PAGE_PTR(palloc,page);//setting page
                    return &base_tab[i];
                }
            }
        }
    }
    return BAD_ADDR;
}

bPalloc_base_t* bPalloc_find_base(bPalloc_t* palloc,BOOL not_last){
    bPalloc_page_t * page;
    bPalloc_base_t* base;
    bPalloc_for_page(palloc,page){
        if(page->page_type==0){
            base=bPalloc_page_find_base(palloc,page,not_last);
            if(base!=BAD_ADDR)return base;
        }
    }
    return BAD_ADDR;
}

bPalloc_base_t* bPalloc_base_from_page(bPalloc_page_t* page){
    bPalloc_base_t* base=(bPalloc_base_t*)((ptr_t)page-((ptr_t)&(base->content.page)-(ptr_t)base));
    return base;
}
bPalloc_base_t* bPalloc_base_from_elem(bPalloc_elem_t* elem){
    bPalloc_base_t* base=(bPalloc_base_t*)((ptr_t)elem-((ptr_t)&(base->content.elem)-(ptr_t)base));
    return base;
}
bPalloc_page_t* bPalloc_last_page(bPalloc_t* palloc){
    bPalloc_page_t* page=&(palloc->page_head);
    while(page->next != BAD_ADDR){
        page=RESOLVE_PAGE_PTR(palloc,page->next);
    }
    return page;
}



//TODO modify this 

//dans certains cas la page proposé n'est pas à mettre en dernier
//insérer la page de manière à concervé la continuité de l'espace
//peut-être modifié la fonction pour ne rentrer et ne sortir que des élément de type page déja remplis et au bonne endroit.

BOOL bPalloc_add_page(bPalloc_t* palloc,ptr_t start,size_t s, ptr_t vaddr,int page_type){
    if(s%palloc->granule_s!=0)return FALSE; //page size is not a multiple of the granular size
    bPalloc_page_t* page,*last_page=BAD_ADDR;
    bPalloc_base_t* new_base=bPalloc_find_base(palloc,page_type==0?FALSE:TRUE);//can be last only if page_type==0
    bPalloc_page_t* new_page=bPalloc_page_init(palloc,new_base,RESOLVE_PAGE_PTR(palloc,new_base->master_page));
    
    new_page->foreign=bPalloc_is_foreign(palloc,start,s);
    bPalloc_page_set_hpage_addr(new_page,palloc,start);
    new_page->hpage_size=s;
    new_page->hpage_vaddr=vaddr;
    new_page->page_type=page_type;
    
    if(page_type==0 && bPalloc_page_is_foreign(new_page,palloc)) return FALSE;
    if(new_page->page_type==0){
        memset(start,0,new_page->hpage_size);
    }

    //exploring the chain list to search for a suitable place for the page (ranked in order of their hpage_addr)
    //the first page being attached to the Palloc there can't be a page before it
    bPalloc_for_page(palloc,page){
        last_page=page;
        ptr_t hpage_addr=bPalloc_page_get_hpage_addr(page,palloc);
        if((hpage_addr+page->hpage_size)<=start){//start after page
             if(page->next!=BAD_ADDR){//is there is a next page
                bPalloc_page_t* next_page=RESOLVE_PAGE_PTR(palloc,page->next);
                hpage_addr=bPalloc_page_get_hpage_addr(next_page,palloc);
                if((start+s)<hpage_addr)break;//yes so is the page before the start of the next page
             }
        }    
    }//if the page is foreign everything will be skip

    if(new_page!=BAD_ADDR && last_page!=BAD_ADDR){
         //setting up the page
        //chained plist
        new_page->prev=COMPUTE_PAGE_PTR(palloc,last_page);
        new_page->next=last_page->next;
        last_page->next=COMPUTE_PAGE_PTR(palloc,new_page);
        if(new_page->next!=BAD_ADDR)RESOLVE_PAGE_PTR(palloc,new_page->next)->prev=COMPUTE_PAGE_PTR(palloc,new_page);
        //info

        return TRUE;
    }
    return FALSE;
}

void* bPalloc_get_new_page(bPalloc_t* palloc,size_t s){
    if(s%palloc->granule_s!=0)return BAD_ADDR; //page size is not a multiple of the granular size
    bPalloc_page_t* page,*last_page=BAD_ADDR,*next_page;
    bPalloc_for_page(palloc,page){
        
        last_page=page;
        if(page->next==BAD_ADDR)break;
        next_page=RESOLVE_PAGE_PTR(palloc,page->next);
        if(bPalloc_page_is_foreign(next_page,palloc))break;//last pages are foreign so last_page is the last page to not be foreign
        size_t inter_space=bPalloc_page_get_hpage_addr(next_page,palloc)-(bPalloc_page_get_hpage_addr(page,palloc)+page->hpage_size);
        
        if(inter_space>=s)break;
    }
    //free space if after last_page
    ptr_t ptr=bPalloc_page_get_hpage_addr(last_page,palloc)+last_page->hpage_size;
    if(ptr+s>=bPalloc_end_addr(palloc)) return BAD_ADDR;//don't allocate beyond the end of the handled space
    return ptr;
}

bPalloc_elem_addr_ptr_t bPalloc_page_find_space(bPalloc_t* palloc,bPalloc_page_t* page,size_t s,bPalloc_elem_t* prov_elem){
    bPalloc_elem_t* elem=BAD_ADDR,*last_elem=BAD_ADDR;
    size_t inter_space;
    if(page->page_type==0) return BAD_ADDR_ULL;
    if((page->hpage_size-page->hpage_occupied)<s) return BAD_ADDR_ULL;//not enough space
    if(prov_elem==BAD_ADDR)return BAD_ADDR_ULL;
    //space between the start of the page and the first elem
    if(page->first_elem!=BAD_ADDR){
        inter_space=RESOLVE_ELEM_PTR(palloc,page->first_elem)->offset;
        if(inter_space>=s){//there is enough space between the start and the first elem
            prov_elem->prev=BAD_ADDR;
            prov_elem->next=page->first_elem;
            RESOLVE_ELEM_PTR(palloc,prov_elem->next)->prev=COMPUTE_ELEM_PTR(palloc,prov_elem);
            prov_elem->offset=0;//start of the page
            prov_elem->size=s;
            goto finish;
        }
    }
    bPalloc_for_elem(palloc,page,elem){
            last_elem=elem;
            if(elem->next==BAD_ADDR)break;
            inter_space=RESOLVE_ELEM_PTR(palloc,elem->next)->offset-(elem->offset+elem->size);
            if(inter_space>=s)break;  
    }
    if(last_elem==BAD_ADDR){//first elem of the list
        prov_elem->prev=BAD_ADDR;
        prov_elem->next=BAD_ADDR;
        prov_elem->size=s;
        prov_elem->offset=0;
        dbg_printf("elem->offset=%llx\n",prov_elem->offset);
    }else{
        if(last_elem->next==BAD_ADDR){//are we at the end
            if(((page->hpage_size)-(last_elem->offset+last_elem->size))<s)return BAD_ADDR_ULL;
        }
        prov_elem->offset=last_elem->offset+last_elem->size;
        prov_elem->size=s;
        //chained list
        prov_elem->prev=COMPUTE_ELEM_PTR(palloc,last_elem);
        prov_elem->next=last_elem->next;
        RESOLVE_ELEM_PTR(palloc,prov_elem->prev)->next=COMPUTE_ELEM_PTR(palloc,prov_elem);
        if(prov_elem->next!=BAD_ADDR)RESOLVE_ELEM_PTR(palloc,prov_elem->next)->prev=COMPUTE_ELEM_PTR(palloc,prov_elem);
    }
    finish:
    //if we reach here, the prov_elem contains a valid pointer and space
    if(prov_elem->prev==BAD_ADDR)page->first_elem = COMPUTE_ELEM_PTR(palloc,prov_elem);
    page->hpage_occupied+=prov_elem->size;//registering occupied spaces
    prov_elem->page=COMPUTE_PAGE_PTR(palloc,page);
    return prov_elem->offset;
}



void bPalloc_base_remove(bPalloc_t* palloc,bPalloc_base_t* base){
    bPalloc_page_base_table_occupied_decr(RESOLVE_PAGE_PTR(palloc,base->master_page));
    base->in_use=FALSE;
}
void bPalloc_page_extract(bPalloc_t* palloc,bPalloc_page_t* page){
    if(page->prev==BAD_ADDR)return;//first page=> no
    RESOLVE_PAGE_PTR(palloc,page->prev)->next=page->next;
    if(page->next!=BAD_ADDR)
        RESOLVE_PAGE_PTR(palloc,page->next)->prev=page->prev;
    page->next= BAD_ADDR;
    page->prev=BAD_ADDR;
    return;
}
void bPalloc_elem_extract(bPalloc_t* palloc,bPalloc_elem_t* elem){
    if(elem->next!=BAD_ADDR)
        RESOLVE_ELEM_PTR(palloc,elem->next)->prev=elem->prev;
    if(elem->prev!=BAD_ADDR)
        RESOLVE_ELEM_PTR(palloc,elem->prev)->next=elem->next;
    else
        RESOLVE_PAGE_PTR(palloc,elem->page)->first_elem=elem->next;//BAD_ADDR if it the last 

    elem->next=BAD_ADDR;
    elem->prev=BAD_ADDR;
    return;
}
//ONLY exception where addr can be accessed (it should not be accessed anywhere else) 

ptr_t bPalloc_elem_get_addr(bPalloc_elem_t* elem,bPalloc_t* palloc){
    bPalloc_page_t * page=RESOLVE_PAGE_PTR(palloc,elem->page);
    return (elem->offset!=BAD_ADDR_ULL)?(bPalloc_page_get_hpage_addr(page,palloc) + elem->offset):(BAD_ADDR);
}
void bPalloc_elem_set_offset(bPalloc_elem_t* elem,bPalloc_t* palloc,ptr_t addr){
    bPalloc_page_t * page=RESOLVE_PAGE_PTR(palloc,elem->page);
    elem->offset=addr-bPalloc_page_get_hpage_addr(page,palloc);
}


void bPalloc_page_remove(bPalloc_t* palloc,bPalloc_page_t* page){
    if(page->next== BAD_ADDR && page->prev==BAD_ADDR){//checking if the page is cut
        bPalloc_base_remove(palloc,bPalloc_base_from_page(page));
    }
}
void bPalloc_page_remove_force(bPalloc_t* palloc,bPalloc_page_t* page){
     bPalloc_base_remove(palloc,bPalloc_base_from_page(page));
}

void bPalloc_elem_remove(bPalloc_t* palloc,bPalloc_elem_t* elem){
    if(elem->next== BAD_ADDR && elem->prev==BAD_ADDR){//checking if the elem is cut
        //decounting its size
        if(elem->page!=BAD_ADDR)RESOLVE_PAGE_PTR(palloc,elem->page)->hpage_occupied-=elem->size;
        bPalloc_base_remove(palloc,bPalloc_base_from_elem(elem));
    }
}
void bPalloc_elem_remove_force(bPalloc_t* palloc,bPalloc_elem_t* elem){
    bPalloc_base_remove(palloc,bPalloc_base_from_elem(elem));
}

bPalloc_t* bPalloc_init(ptr_t ptr,size_t s,size_t granule_s){
    //force aligning on the granule_s boundary
    size_t mask=granule_s-1;
    bPalloc_t* palloc=(bPalloc_t*)((size_t)(ptr+mask)&(~mask));
    palloc->granule_s=granule_s;
    palloc->master_size=palloc->granule_s;
    //palloc->start_addr=(ptr_t)palloc+granule_s;
    palloc->total_size=(ptr+s)-(bPalloc_start_addr(palloc));

    //first page head (strange state)
    palloc->page_head.prev=BAD_ADDR;
    palloc->page_head.next=BAD_ADDR;
    palloc->page_head.hpage_addr=sizeof(bPalloc_t);//authorized
    palloc->page_head.hpage_size=granule_s-sizeof(bPalloc_t);
    palloc->page_head.hpage_vaddr=BAD_ADDR;
    palloc->page_head.hpage_occupied=0;
    palloc->page_head.page_type=0;
    return palloc;
}

size_t bPalloc_offset_from_base(bPalloc_t* palloc,size_t ptr){
    size_t palloc_base=(size_t)palloc;
    return ptr-palloc_base;
}

void* bPalloc_alloc(bPalloc_t* palloc,size_t s,int page_type,int* error_p,ptr_t* vaddr_p){
    //checking parameters
    if(error_p!=NULL)*error_p=0;
    if(palloc==BAD_ADDR)return BAD_ADDR;
    if(page_type==0) return BAD_ADDR;
    if(s>palloc->total_size) return BAD_ADDR;

    //checking elem
    if(error_p!=NULL)*error_p=2;
    bPalloc_base_t* base=bPalloc_find_base(palloc,TRUE);//set the base->master_page
    if(base==BAD_ADDR)return BAD_ADDR;
    if(error_p!=NULL)*error_p=1;
    bPalloc_elem_t* prov_elem=bPalloc_elem_init(palloc,base,RESOLVE_PAGE_PTR(palloc,base->master_page));
    //searching for space
    bPalloc_page_t* page;
    bPalloc_elem_addr_ptr_t ret=BAD_ADDR_ULL;
    bPalloc_for_page(palloc,page){
        if(page->page_type==page_type){
            ret=bPalloc_page_find_space(palloc,page,s,prov_elem);
            if(ret!=BAD_ADDR_ULL)goto finish;
        }
    }
    //nothing found
    bPalloc_elem_remove(palloc,prov_elem);//elem is not linked anywhere
    return BAD_ADDR;


    finish://found a space
    //elem is inside page
    if(vaddr_p!=NULL){
        if(page->hpage_vaddr!=BAD_ADDR){
            *vaddr_p=page->hpage_vaddr+(ret);
        }else{
            *vaddr_p=BAD_ADDR;
        }
    }
    if(error_p!=NULL)*error_p=0;
    return bPalloc_page_get_hpage_addr(page,palloc)+ret;
}

BOOL bPalloc_free(bPalloc_t* palloc,void* ptr){
    bPalloc_page_t * page;
    bPalloc_elem_t * elem;
    bPalloc_for_page(palloc,page){
        if(bPalloc_page_is_in(page,ptr,palloc)){
            bPalloc_for_elem(palloc,page,elem){
                if(bPalloc_elem_get_addr(elem,palloc)==ptr){//found
                   bPalloc_elem_extract(palloc,elem);
                   bPalloc_elem_remove(palloc,elem);
                   return TRUE;
                }
            }
        }
    }
    //not found
    return FALSE;
    
}

BOOL bPalloc_gc_page(bPalloc_t* palloc,bPalloc_page_info_t* page_info_p)
{
    if(page_info_p==NULL || page_info_p==BAD_ADDR) return FALSE;
    bPalloc_page_t* page;
    //search for at least one zero page
    bPalloc_page_t* zero_p=BAD_ADDR;//prevent from giving the zero page it found
    bPalloc_for_page(palloc,page){
        if(bPalloc_page_base_table_remaining(page)>1){
            zero_p=page;
            break;
        }
    }
    bPalloc_for_page(palloc,page){
        if(bPalloc_page_base_table_empty(page)){
            if(page->page_type!=0 || (zero_p!=page)){//if not found zero_p==BAD_ADDR and page can't be BAD_ADDR
                bPalloc_page_extract(palloc,page);
                page_info_p->i_hpage_addr=bPalloc_page_get_hpage_addr(page,palloc);
                page_info_p->i_hpage_size=page->hpage_size;
                page_info_p->i_hpage_vaddr=page->hpage_vaddr;
                page_info_p->i_page_type=page->page_type;
                //removing page
                bPalloc_page_remove(palloc,page);
                return TRUE;
            }
        }
    }
    
    return FALSE;

}

BOOL bPalloc_free_page(bPalloc_t* palloc,ptr_t page_ptr,size_t* size_p){
    //search for the page
    bPalloc_page_t* page_v,*p;
    bPalloc_for_page(palloc,p){
        page_v=p;
        if(bPalloc_page_is_in(page_v,page_ptr,palloc)) goto found;
    }
    //not found
    return FALSE;

    found:
    if(size_p!=NULL)
        *size_p=page_v->hpage_size;
    if(page_v->prev==BAD_ADDR) 
        return FALSE;//first page=>no
    bPalloc_page_extract(palloc,page_v);
    if(page_v->next!=BAD_ADDR||page_v->prev!=BAD_ADDR) return FALSE;//not extracted
    //page is extracted => deleting all the elements
    bPalloc_elem_t* elem,*last_elem=BAD_ADDR;
    //small trick to explore the chain list while deleting it's element
    bPalloc_for_elem(palloc,page_v,elem){
        if(last_elem!=BAD_ADDR)bPalloc_elem_remove_force(palloc,last_elem);
        last_elem=elem;
    }
    if(last_elem!=BAD_ADDR)bPalloc_elem_remove_force(palloc,last_elem);
    //all the elem in the page have been remove (base are freed)
    //Now we remove the page
    bPalloc_page_remove_force(palloc,page_v);
    return TRUE;
}

BOOL bPalloc_delete(bPalloc_t* palloc,bPalloc_page_deleter_t page_deleter){
    //removing elem is useless since there won't be reused
    //enunmerating page through the page_deleter
    bPalloc_page_t* page;
    bPalloc_for_page(palloc,page){
        if(page!=&palloc->page_head){//abusing the fact that we aren't doing anything
            page_deleter(bPalloc_page_get_hpage_addr(page,palloc),page->hpage_size,page->hpage_vaddr,page->page_type);
        }
    }
    //the memory is consider free even if we didn't do anything
    return TRUE;
}
void bPalloc_dbg_info(bPalloc_t* palloc){
    dbg_printf("palloc@%llx:\n",palloc);
    dbg_printf("\t-granule_s=%llx\n",palloc->granule_s);
    dbg_printf("\t-master_size=%llx\n",palloc->master_size);
    dbg_printf("\t-start_addr=%llx\n",bPalloc_start_addr(palloc));
    dbg_printf("\t-total_size=%llx\n",palloc->total_size);
    dbg_printf("\t-&page_head=%llx\n",&palloc->page_head);
    bPalloc_page_t* page;
    bPalloc_for_page(palloc,page){
        bPalloc_page_dbg_info(page,palloc);
    }
}



void bPalloc_page_dbg_info(bPalloc_page_t* page, bPalloc_t* palloc){
    dbg_printf("page@%llx:\n",page);
    dbg_printf("\t-next=%llx\n",page->next);
    dbg_printf("\t-prev=%llx\n",page->prev);
    dbg_printf("\t-page_type=%i\n",page->page_type);
    dbg_printf("\t-hpage_addr=%llx\n",bPalloc_page_get_hpage_addr(page,palloc));
    dbg_printf("\t-hpage_size=%llx\n",page->hpage_size);
    
    dbg_printf("\t-hpage_vaddr=%llx\n",page->hpage_vaddr);
    if(page->page_type==0){
        dbg_printf("\t-base_table_length=%i\n",bPalloc_page_base_table_length(page));
        dbg_printf("\t-base_table_occupied=%i\n",bPalloc_page_base_table_occupied(page));
        size_t i;bPalloc_base_t* base;
        dbg_printf("\t-base_table:\n");
        bPalloc_for_base(page,base,i,palloc){
            dbg_printf("\t\t-base[%i]@%llx->in_use=%i,is_page=%i,content=%llx\n",i,&base[i],
            base[i].in_use?1:0,base[i].is_page?1:0,&base[i].content);
        };
    }else{
        dbg_printf("\t-hpage_occupied=%llx\n",page->hpage_occupied);
        dbg_printf("\t-first_elem=%llx\n",page->first_elem);
        dbg_printf("\t-is_foreign=%llx\n",bPalloc_page_is_foreign(page,palloc));
        bPalloc_elem_t* elem;
        bPalloc_for_elem(palloc,page,elem){
            bPalloc_elem_dbg_info(elem);
        }
    }

}
void bPalloc_elem_dbg_info(bPalloc_elem_t*  elem){
    dbg_printf("elem@%llx:\n",elem);
    dbg_printf("\t-next=%llx\n",elem->next);
    dbg_printf("\t-prev=%llx\n",elem->prev);
    dbg_printf("\t-page=%llx\n",elem->page);
    dbg_printf("\t-offset=%llx\n",elem->offset);
    dbg_printf("\t-size=%llx\n",elem->size);
}


//DEMO UNIX 

#ifdef UNIX_DEMO
#define size_B 100*1024*1024
int main(int argc, char *argv[]){
    void* alloc,*alloc2,*alloc3;
    printf("testin palloc\n");
    char* space=malloc(size_B); ///BLOCK_1GB
    bPalloc_t * palloc=bPalloc_init(space,size_B,4*1024);
    printf("palloc started\n");
    //=> well' need to map the palloc_init for 1 page (granular_s)
    int error;char* vaddr_p;
    alloc=bPalloc_alloc(palloc,1024,1,&error,&vaddr_p);
    printf("res=%llx;error=%i,vaddr_p=%llx\n",alloc,error,vaddr_p);
    //error 1 => no page for allocation
    void* new_page=bPalloc_get_new_page(palloc,2*4*1024);
    //here you would need to add this page to your page table ()
    BOOL success=bPalloc_add_page(palloc,new_page,2*4*1024, BAD_ADDR,1);
    
    
    alloc=bPalloc_alloc(palloc,1024,1,&error,&vaddr_p);
    printf("res=%llx;error=%i,vaddr_p=%llx\n",alloc,error,vaddr_p);
    alloc2=bPalloc_alloc(palloc,1024,1,&error,&vaddr_p);
    printf("res=%llx;error=%i,vaddr_p=%llx\n",alloc2,error,vaddr_p);
    for(int i=0;i<50;i++){
        alloc3=bPalloc_alloc(palloc,10,1,&error,&vaddr_p);
        printf("alloc[%i]=res=%llx;error=%i,vaddr_p=%llx\n",i,alloc3,error,vaddr_p);
    }
    bPalloc_dbg_info(palloc);
    //we should add a new 0 page
    new_page=bPalloc_get_new_page(palloc,2*4*1024);
    success=bPalloc_add_page(palloc,new_page,2*4*1024, BAD_ADDR,0);
    bPalloc_dbg_info(palloc);
    printf ("success=%i\n",success?1:0);
     for(int i=0;i<50;i++){
        alloc3=bPalloc_alloc(palloc,10,1,&error,&vaddr_p);
        printf("alloc[%i]=res=%llx;error=%i,vaddr_p=%llx\n",i,alloc3,error,vaddr_p);
    }

    success=bPalloc_free(palloc,alloc);
    bPalloc_dbg_info(palloc);
    printf ("success=%i\n",success?1:0);

    //testing foreign pages
    char* foreign=malloc(4*1024);
    bPalloc_add_page(palloc,foreign,4*1024, BAD_ADDR,2);
    /*
    char* alloc4=bPalloc_alloc(palloc,100,2,&error,&vaddr_p);
    printf("alloc[%i]=res=%llx;error=%i,vaddr_p=%llx\n",i,alloc4,error,vaddr_p);
    */
}
#endif