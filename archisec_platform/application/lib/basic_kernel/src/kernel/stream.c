#include "kernel/stream.h"

#define EOF 'EOF'
bStream_t* bStream_init(bStream_t* st,bStream_close_t close,void* params){
    PHY_ASSIGN(st->params,0);
    st->getc = NULL;
    st->putc = NULL;
    st->gets = NULL;
    st->puts = NULL;
    st->flush= NULL;
    st->close= close;
    st->stream_id=NULL;
    st->stream_type=NULL;
    st->stream_name=NULL;
    st->lock=(mutex_t)INIT_MUTEX;
    st->buff.v=NULL;
    st->buff_size=NULL;
    return st;
}
void bStream_lock(bStream_t* st){
    mutex_lock(&st->lock);
}
void bStream_unlock(bStream_t* st){
    mutex_unlock(&st->lock);
}
int bStream_putc(bStream_t* st,int c){
    if(st && st->putc){
        return st->putc(c,PHY_(st,params));//return zero on success
    }else{
        return EOF;//return EOF on failure
    }
}
int bStream_getc(bStream_t* st){
    if(st && st->getc){
        return st->getc(PHY_(st,params));//return zero on success
    }else{
        return EOF;//return EOF on failure
    }
}
char* bStream_gets(bStream_t* st,char* str,int num){
    if(st && st->gets && VALID(str)){
        return st->gets(str,num,PHY_(st,params));//return str on success
    }else if(st && st->getc && VALID(str) && num>0){//read char until newline is found
        int i=0;
        for(i;i < num; i++){
            if((str[i]=st->getc(PHY_(st,params)))=='\n'){
                i++;
                break;
            }
            str[i-1]=0;//adding terminator

        }
        return str;//return str on success
    }else{
        return NULL;//return NULL on failure
    }
}
int bStream_puts(bStream_t* st,char* str){
     if(st && st->puts && VALID(str)){
        return st->puts(str,PHY_(st,params));
    }else if(st && st->putc && VALID(str)){
        int i=0;
        for(;str[i]!='\0'; i++){
            st->putc(str[i],st);
        }
        return i;//return non negative value on success(number of char written)
    }else{
        return EOF;//return EOF on failure
    }
}
int bStream_seek(bStream_t* st,long int offset, int origin){
    if(st && st->seek){
        return st->seek(PHY_(st,params),offset,origin);//return zero on success
    }else{
        return -1;//return non zero value on failure
    }
}
int bStream_flush(bStream_t* st){
    if(st && st->flush){
        return st->flush(PHY_(st,params));//return zero on success
    }else{
        return EOF;//return EOF on failure
    }
}
//this function will release all resources, 
int bStream_close(bStream_t* st){
    if(st && st->close){
        return st->close(st);//return zero on success
    }else{
        return EOF;//return EOF on failure
    }
}
