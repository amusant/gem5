#include "kernel/wrapper.h"

enum bKernel_SecureCode {
bSecureCode_CALL_RETURN=0,/*RETURN from secure, CALL from unsecure */
bSecureCode_TEST=0xffff
} ;
/*
bContext_storage_t* bKernel_from_secure_to_nonsecure(bContext_storage_t* ctx,bException_handler_t* handler,uint32_t imm16){
    switch((enum bKernel_SecureCode)imm16){
        case bSecureCode_CALL_RETURN:
        break
    }
    return ctx;
}*/
bContext_storage_t* bKernel_from_nonsecure_to_secure(bContext_storage_t* ctx,bException_handler_t* handler,uint32_t imm16){
    switch((enum bKernel_SecureCode)imm16){
        case bSecureCode_CALL_RETURN:
            handler->pending_context=*ctx;
            /*x0 is the called functions (all other register are argument)*/
            ctx->PC=(char*)ctx->X[0];
            for(int i=0;i<16;i++){
                ctx->X[i]=ctx->X[i+1];
            }
            /*TO SECURE*/
            OR_SREG(SCR_EL3,SCR_SecureEL2);
            AND_SREG(SCR_EL3,~SCR_NSECURE);
        break;
    }
    return ctx;
}
bContext_storage_t* bKernel_from_secure_to_nonsecure(bContext_storage_t* ctx,bException_handler_t* handler,uint32_t imm16){
    switch((enum bKernel_SecureCode)imm16){
        case bSecureCode_CALL_RETURN:/*returning*/

            handler->pending_context.PC+=4;/*skipin the call*/
            handler->pending_context.X[0]=ctx->X[0];
            /*restoring context*/
            *ctx=handler->pending_context;
            /*TO NONSECURE*/
            AND_SREG(SCR_EL3,SCR_SecureEL2);
            OR_SREG(SCR_EL3,SCR_NSECURE);
        break;
    }
    return ctx;
}

bContext_storage_t* bKernel_secure_monitor(bContext_storage_t* ctx,bException_handler_t* handler,size_t routine_offset){
         /*if syndrome value indicate a SMCX */ 
         esr_t esr=bException_syndrome();
        if(esr.info.ec==0b010111){//authorized SMC call from ARCH64
        uint16_t imm16=esr.info.iss;
        /*if comming from unsecure world*/
            if(GET_SREG(SCR_EL3)&SCR_NSECURE)
            {
                return bKernel_from_secure_to_nonsecure(ctx,handler,imm16);
            }else{
                return bKernel_from_nonsecure_to_secure(ctx, handler,imm16);
            }       
            /*SWITCH SMC possible command (maybe folow OPTEE specification*/
            /*if legitime => put current context in*/ 
            /* doing thing according to parameters (also following OPTEE specification)*/
        return ctx;
        }
    return ctx;

}