// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2018, Linaro Limited
 */
#define _POSIX_SOURCE
#include <err.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include "m5_tools.h"
#include <openssl/bn.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>

/* OP-TEE TEE client API (built by optee_client) */
#include <tee_client_api.h>

/* For the UUID (found in the TA's h-file(s)) */
#include <acipher_ta.h>

static void usage(int argc, char *argv[])
{
	const char *pname = "acipher";
	
	if (argc)
		pname = argv[0];
	fprintf(stderr, "usage: %s <key_size> <string to encrypt>\n", pname);
	exit(1);
}

static void get_args(int argc, char *argv[], size_t *key_size, void **inbuf,
		     size_t *inbuf_len)
{
	char *ep;
	long ks;

	if (argc != 3) {
		warnx("Unexpected number of arguments %d (expected 2)",
		      argc - 1);
		usage(argc, argv);
	}

	ks = strtol(argv[1], &ep, 0);
	if (*ep) {
		warnx("cannot parse key_size \"%s\"", argv[1]);
		usage(argc, argv);
	}
	if (ks < 0 || ks == LONG_MAX) {
		warnx("bad key_size \"%s\" (%ld)", argv[1], ks);
		usage(argc, argv);
	}
	*key_size = ks;

	*inbuf = argv[2];
	*inbuf_len = strlen(argv[2]);
}

static void teec_err(TEEC_Result res, uint32_t eo, const char *str)
{
	errx(1, "%s: %#" PRIx32 " (error origin %#" PRIx32 ")", str, res, eo);
}
TEEC_Result gen_keys(TEEC_Session* sess,size_t key_size){
	TEEC_Operation op;
	TEEC_Result res;
	uint32_t eo;
	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_NONE,
					 TEEC_NONE, TEEC_NONE);
	op.params[0].value.a = key_size;
	printf("Generating keys inside the TA\n");
	res = TEEC_InvokeCommand(sess, TA_ACIPHER_CMD_GEN_KEY, &op, &eo);
	if (res){
		teec_err(res, eo, "TEEC_InvokeCommand(TA_ACIPHER_CMD_GEN_KEY)");
		return res;
	}
	printf("keys generated\n");
	return res;		
	
}
TEEC_Result open_keys(TEEC_Session* sess){
	TEEC_Operation op;
	TEEC_Result res;
	uint32_t eo;
	memset(&op, 0, sizeof(op));
	printf("Loading Keys from public.pem and private.pem\n");
	FILE* priv_file=fopen("private.pem","r");
	FILE* pub_file=fopen("public.pem","r");
	RSA* rsa_priv = PEM_read_RSAPrivateKey(priv_file, NULL, NULL, NULL);
	printf("file_read:%li>%li\n",(size_t)priv_file,(size_t)rsa_priv);
	RSA* rsa_pub = PEM_read_RSA_PUBKEY(pub_file, NULL, NULL, NULL);
	printf("file_read:%li>%li\n",(size_t)pub_file,(size_t)rsa_pub);

	//printf("RSA_check_key:%li\n"RSA_check_key(rsa));
	fclose(priv_file);
	fclose(pub_file);
	const BIGNUM* mod_bn=NULL,*priv_bn=NULL,*pub_bn=NULL;
	//e is public,d is private
	RSA_get0_key(rsa_priv, &mod_bn,NULL,&priv_bn);
	RSA_get0_key(rsa_pub,NULL,&pub_bn,NULL);
	size_t modulus_size=BN_num_bytes(mod_bn);
	size_t public_size=BN_num_bytes(pub_bn);
	size_t private_size=BN_num_bytes(priv_bn);
	printf("keys_extracted:\n") ;
	printf("mod_bn=%li,private_bn=%li,public_bn=%li\n",(size_t)mod_bn,(size_t)priv_bn,(size_t)pub_bn);
	printf("mod_size=%li,private_size=%li,public_size=%li\n",modulus_size,private_size,public_size);
	char* modulus= malloc(modulus_size+1);
	char* public_key=malloc(public_size+1);
	char* private_key= malloc(private_size+1);
	BN_bn2bin(mod_bn, (unsigned char *)modulus);
	BN_bn2bin(pub_bn, (unsigned char *)public_key);
	BN_bn2bin(priv_bn, (unsigned char *)private_key);
	modulus[modulus_size]=0;
	public_key[public_size]=0;
	private_key[private_size]=0;
	printf("Passing keys to the TA\n");
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_TEMP_INPUT,TEEC_MEMREF_TEMP_INPUT,
					 TEEC_MEMREF_TEMP_INPUT, TEEC_NONE);
	op.params[0].tmpref.buffer=public_key;
	op.params[0].tmpref.size=public_size;
	op.params[1].tmpref.buffer=private_key;
	op.params[1].tmpref.size=private_size;
	op.params[2].tmpref.buffer=modulus;
	op.params[2].tmpref.size=modulus_size;
	res = TEEC_InvokeCommand(sess, TA_ACIPHER_CMD_LOAD_KEY, &op, &eo);
	if (res){
		teec_err(res, eo, "TEEC_InvokeCommand(TA_ACIPHER_CMD_LOAD_KEY)");
		return res;
	}
	printf("keys loaded\n");
	return res;	
		 
}
int main(int argc, char *argv[])
{
	TEEC_Result res;
	uint32_t eo;
	TEEC_Context ctx;
	TEEC_Session sess;
	TEEC_Operation op;
	size_t key_size;
	void *inbuf;
	size_t inbuf_len;
	size_t n;
	const TEEC_UUID uuid = TA_ACIPHER_UUID;
	
	get_args(argc, argv, &key_size, &inbuf, &inbuf_len);
	printf("launching the Host application with:\n");
	printf("key_size:%li\n",key_size);
	printf("message(%li):",inbuf_len);
	for(size_t i=0;i<inbuf_len;i++)
		printf("%c",((char*)inbuf)[i]);
	printf("\n");
	res = TEEC_InitializeContext(NULL, &ctx);
	if (res)
		errx(1, "TEEC_InitializeContext(NULL, x): %#" PRIx32, res);
	printf("Opening session\n");
	res = TEEC_OpenSession(&ctx, &sess, &uuid, TEEC_LOGIN_PUBLIC, NULL,
			       NULL, &eo);
	if (res)
		teec_err(res, eo, "TEEC_OpenSession(TEEC_LOGIN_PUBLIC)");

	open_keys(&sess);
	
	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_TEMP_INPUT,
					 TEEC_MEMREF_TEMP_OUTPUT,
					 TEEC_NONE, TEEC_NONE);
	op.params[0].tmpref.buffer = inbuf;
	op.params[0].tmpref.size = inbuf_len;
	op.params[1].tmpref.size=0;
	printf("Calling to Prepare out buffer\n");
	res = TEEC_InvokeCommand(&sess, TA_ACIPHER_CMD_ENCRYPT, &op, &eo);
	if (eo != TEEC_ORIGIN_TRUSTED_APP || res != TEEC_ERROR_SHORT_BUFFER)
		teec_err(res, eo, "TEEC_InvokeCommand(TA_ACIPHER_CMD_ENCRYPT)");

	op.params[1].tmpref.buffer = malloc(op.params[1].tmpref.size);
	if (!op.params[1].tmpref.buffer)
		err(1, "Cannot allocate out buffer of size %zu",
		    op.params[1].tmpref.size);
	printf("Launching hash and sign process\n");
	signal_attack1();
	res = TEEC_InvokeCommand(&sess, TA_ACIPHER_CMD_ENCRYPT, &op, &eo);
	if (res)
		teec_err(res, eo, "TEEC_InvokeCommand(TA_ACIPHER_CMD_ENCRYPT)");
	printf("Encrypted buffer: ");
	for (n = 0; n < op.params[1].tmpref.size; n++)
		printf("%02x ", ((uint8_t *)op.params[1].tmpref.buffer)[n]);
	printf("\n");
	signal_attack2();
	return 0;
}
