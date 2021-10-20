// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2018, Linaro Limited
 */

#include <inttypes.h>

#include <tee_internal_api.h>

#include <acipher_ta.h>
#include "m5_tools.h"
#include <mbedtls/pk.h>
struct acipher {
	TEE_ObjectHandle key;
};

static TEE_Result cmd_gen_key(struct acipher *state, uint32_t pt,
			      TEE_Param params[TEE_NUM_PARAMS])
{

	TEE_Result res;
	uint32_t key_size;
	TEE_ObjectHandle key;
	const uint32_t key_type = TEE_TYPE_RSA_KEYPAIR;
	const uint32_t exp_pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
						TEE_PARAM_TYPE_NONE,
						TEE_PARAM_TYPE_NONE,
						TEE_PARAM_TYPE_NONE);

	if (pt != exp_pt)
		return TEE_ERROR_BAD_PARAMETERS;

	key_size = params[0].value.a;

	res = TEE_AllocateTransientObject(key_type, key_size, &key);
	if (res) {
		EMSG("TEE_AllocateTransientObject(%#" PRIx32 ", %" PRId32 "): %#" PRIx32, key_type, key_size, res);
		return res;
	}

	res = TEE_GenerateKey(key, key_size, NULL, 0);
	if (res) {
		EMSG("TEE_GenerateKey(%" PRId32 "): %#" PRIx32,
		     key_size, res);
		TEE_FreeTransientObject(key);
		return res;
	}

	TEE_FreeTransientObject(state->key);
	state->key = key;
	return TEE_SUCCESS;
	
}
static TEE_Result cmd_load_key(struct acipher *state, uint32_t pt,
			      TEE_Param params[TEE_NUM_PARAMS])
{

	TEE_Result res;
	uint32_t key_size;
	TEE_ObjectHandle key;
	const uint32_t key_type = TEE_TYPE_RSA_KEYPAIR;
	const uint32_t exp_pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
						TEE_PARAM_TYPE_MEMREF_INPUT,
						TEE_PARAM_TYPE_MEMREF_INPUT,
						TEE_PARAM_TYPE_NONE);

	if (pt != exp_pt)
		return TEE_ERROR_BAD_PARAMETERS;

	

	res = TEE_AllocateTransientObject(key_type, key_size, &key);
	if (res) {
		EMSG("TEE_AllocateTransientObject(%#" PRIx32 ", %" PRId32 "): %#" PRIx32, key_type, key_size, res);
		return res;
	}
	char* pub_buf=params[0].memref.buffer;
	size_t pub_size=params[0].memref.size;
	char* priv_buf=params[1].memref.buffer;
	size_t priv_size=params[1].memref.size;
	
	mbedtls_pk_context pk;
	mbedtls_pk_init(&pk);
	mbedtls_pk_setup(&pk, mbedtls_pk_info_from_type(MBEDTLS_PK_RSA));
	mbedtls_rsa_context *pk_pair = mbedtls_pk_rsa(pk);

	mbedtls_pk_parse_key(&pk,(uint8_t*)priv_buf,priv_size,NULL,NULL);
	mbedtls_pk_parse_public_key(&pk,(uint8_t*)pub_buf,pub_size);
	TEE_Attribute  rsa_pair_attr[3];
	TEE_Attribute* modulus=&rsa_pair_attr[0];
	TEE_Attribute* pub=&rsa_pair_attr[1];
	TEE_Attribute* priv=&rsa_pair_attr[2];
	TEE_InitRefAttribute(modulus,TEE_ATTR_RSA_MODULUS,&pk_pair->N,mbedtls_mpi_size(&pk_pair->N));
	TEE_InitRefAttribute(pub,TEE_ATTR_RSA_PUBLIC_EXPONENT ,&pk_pair->E,mbedtls_mpi_size(&pk_pair->E));
	TEE_InitRefAttribute(priv,TEE_ATTR_RSA_PRIVATE_EXPONENT ,&pk_pair->D,mbedtls_mpi_size(&pk_pair->D));
	//populate modulus
	

	res = TEE_PopulateTransientObject(key, rsa_pair_attr,3);
	if (res) {
		EMSG("TEE_PopulateTransientObject(): %#", res);
		TEE_FreeTransientObject(key);
		return res;
	}

	TEE_FreeTransientObject(state->key);
	state->key = key;
	return TEE_SUCCESS;
	
}



static TEE_Result cmd_enc(struct acipher *state, uint32_t pt,
			  TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res;
	const void *inbuf;
	uint32_t inbuf_len;
	void *outbuf;
	uint32_t outbuf_len;
	char hash[64];
	uint32_t hash_len=64;
	TEE_OperationHandle op,op_hash;
	TEE_ObjectInfo key_info;
	const uint32_t alg = TEE_ALG_RSASSA_PKCS1_V1_5_SHA1;
	const uint32_t exp_pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
						TEE_PARAM_TYPE_MEMREF_OUTPUT,
						TEE_PARAM_TYPE_NONE,
						TEE_PARAM_TYPE_NONE);

	if (pt != exp_pt)
		return TEE_ERROR_BAD_PARAMETERS;
	if (!state->key)
		return TEE_ERROR_BAD_STATE;

	res = TEE_GetObjectInfo1(state->key, &key_info);
	if (res) {
		EMSG("TEE_GetObjectInfo1: %#" PRIx32, res);
		return res;
	}

	inbuf = params[0].memref.buffer;
	inbuf_len = params[0].memref.size;
	outbuf = params[1].memref.buffer;
	outbuf_len = params[1].memref.size;


	res = TEE_AllocateOperation(&op, alg, TEE_MODE_SIGN,
				    key_info.maxObjectSize);
	if (res) {
		EMSG("TEE_AllocateOperation(TEE_MODE_SIGN, %#" PRIx32 ", %" PRId32 "): %#" PRIx32, alg, key_info.keySize, res);
		return res;
	}
	res=TEE_AllocateOperation(&op_hash ,TEE_ALG_SHA1, TEE_MODE_DIGEST, 0);
	if (res) {
		EMSG("TEE_AllocateOperation(TEE_MODE_DIGEST, %#" PRIx32 ", %" PRId32 "): %#" PRIx32, alg, key_info.keySize, res);
		return res;
	}
	res= TEE_DigestDoFinal(op_hash, inbuf, inbuf_len, hash, &hash_len);
	

	if (res != TEE_SUCCESS) {
		EMSG("Final failed");
		return res;
	}
	res = TEE_SetOperationKey(op, state->key);
	if (res) {
		EMSG("TEE_SetOperationKey: %#" PRIx32, res);
		goto out;
	}
	m5_roi();//ROI IN
	res = TEE_AsymmetricSignDigest(op, NULL, 0, hash, hash_len, outbuf,
				    &outbuf_len);
		EMSG("TEE_AsymmetricSignDigest finished");
	m5_roi();//ROI OUT
	if (res) {
		EMSG("TEE_AsymmetricSignDigest(%" PRId32 ", %" PRId32 "): %#" PRIx32, hash_len, params[1].memref.size, res);
	}
	params[1].memref.size = outbuf_len;

out:
	TEE_FreeOperation(op);
	TEE_FreeOperation(op_hash);
	return res;

}

TEE_Result TA_CreateEntryPoint(void)
{
	/* Nothing to do */
	return TEE_SUCCESS;
}

void TA_DestroyEntryPoint(void)
{
	/* Nothing to do */
}

TEE_Result TA_OpenSessionEntryPoint(uint32_t __unused param_types,
					TEE_Param __unused params[4],
					void **session)
{
	struct acipher *state;

	/*
	 * Allocate and init state for the session.
	 */
	state = TEE_Malloc(sizeof(*state), 0);
	if (!state)
		return TEE_ERROR_OUT_OF_MEMORY;

	state->key = TEE_HANDLE_NULL;

	*session = state;

	return TEE_SUCCESS;
}

void TA_CloseSessionEntryPoint(void *session)
{
	struct acipher *state = session;

	TEE_FreeTransientObject(state->key);
	TEE_Free(state);
}

TEE_Result TA_InvokeCommandEntryPoint(void *session, uint32_t cmd,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	switch (cmd) {
	case TA_ACIPHER_CMD_GEN_KEY:
		return cmd_gen_key(session, param_types, params);
	case TA_ACIPHER_CMD_ENCRYPT:
		return cmd_enc(session, param_types, params);
	case TA_ACIPHER_CMD_LOAD_KEY:
	return cmd_load_key(session, param_types, params);
	default:
		EMSG("Command ID %#" PRIx32 " is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}
