// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file akcipher_ta_api.c
 *
 * @NO{S06E05C02U}
 * @ASIL{B}
 */

#include <inttypes.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <utee_defines.h>
#include <util.h>

#include <crypto_ta_api.h>
#include <akcipher_ta.h>

static const char *sm2_default_id = "1234567812345678";
static uint32_t sm2_default_id_len = 16;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const uint8_t rsa_modulus_1024[] = {
	0xab, 0x42, 0x30, 0x54, 0x02, 0x15, 0x19, 0x4f, 0x03, 0x15, 0x73, 0xdf,
	0x96, 0x4c, 0x23, 0xeb, 0xd3, 0xd5, 0xf2, 0xff, 0x17, 0xf4, 0x1f, 0x5c,
	0x41, 0x26, 0x3e, 0x20, 0x15, 0x6d, 0x0a, 0x70, 0x8d, 0x9e, 0x9e, 0x67,
	0x47, 0x87, 0x6a, 0x15, 0xb5, 0x40, 0x38, 0x99, 0x64, 0x90, 0xc1, 0x32,
	0x32, 0x95, 0xc7, 0x63, 0x0a, 0xac, 0x5b, 0xcc, 0x21, 0x6b, 0x51, 0x7b,
	0xa5, 0xef, 0x7b, 0x62, 0x12, 0x34, 0x2d, 0x8d, 0xb6, 0x0d, 0x24, 0x92,
	0xa4, 0x83, 0xd4, 0x3b, 0xa5, 0x29, 0xe2, 0x94, 0xfc, 0xcd, 0x5e, 0xcb,
	0xc6, 0x52, 0x7b, 0xf7, 0x65, 0x80, 0x1f, 0x63, 0xcb, 0x4f, 0x40, 0x27,
	0x5b, 0x2d, 0x2a, 0x9f, 0xce, 0x9b, 0x33, 0x97, 0xeb, 0xbe, 0xcb, 0x34,
	0x22, 0xff, 0x5f, 0x21, 0x21, 0xba, 0x75, 0xb3, 0xba, 0x8f, 0x00, 0x9e,
	0x08, 0x66, 0x86, 0x4a, 0x8e, 0x40, 0xb2, 0x5f
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const uint8_t rsa_public_exponent[] = {
	0x01, 0x00, 0x01
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const uint8_t rsa_private_exponent[] = {
	0x91, 0xaa, 0x4f, 0xae, 0xf4, 0xc2, 0x7b, 0x6f, 0x60, 0x21, 0x1c, 0x18,
	0xde, 0x1e, 0xcf, 0x22, 0xe4, 0x60, 0x83, 0x3a, 0x04, 0x66, 0xc9, 0x51,
	0xcf, 0xbc, 0x36, 0x75, 0x55, 0xa4, 0x14, 0x90, 0x1d, 0x75, 0x00, 0x28,
	0xba, 0x87, 0x6c, 0x6d, 0x20, 0x68, 0x8a, 0x7b, 0xb6, 0x35, 0x05, 0x8e,
	0xab, 0xc6, 0x07, 0xfc, 0xae, 0xf4, 0x61, 0x74, 0x24, 0x2c, 0xc2, 0xf6,
	0xd7, 0xf1, 0xf5, 0x4f, 0xd3, 0x68, 0x86, 0x9b, 0x40, 0x47, 0x74, 0x51,
	0x2a, 0xe3, 0x87, 0xe3, 0x6f, 0x8c, 0x2e, 0x71, 0xb9, 0xe1, 0x49, 0x62,
	0x8b, 0x1f, 0x00, 0x92, 0x51, 0x82, 0x5b, 0x56, 0xeb, 0x55, 0x4e, 0x17,
	0x67, 0x91, 0x74, 0xc3, 0x01, 0xdc, 0x34, 0xda, 0x56, 0x03, 0x3c, 0x5d,
	0x50, 0xb5, 0xa5, 0xf5, 0xd0, 0xe1, 0x84, 0x7f, 0x2c, 0x16, 0x86, 0x34,
	0x1d, 0xb1, 0x8f, 0xd9, 0xb4, 0x0b, 0x35, 0x79
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const uint8_t private_256[] = {
/* d */
	0x00, 0x2a, 0x10, 0xb1, 0xb5, 0xb9, 0xfa, 0x0b, 0x78, 0xd3, 0x8e, 0xd2,
	0x9c, 0xd9, 0xce, 0xc1, 0x85, 0x20, 0xe0, 0xfe, 0x93, 0x02, 0x3e, 0x35,
	0x50, 0xbb, 0x71, 0x63, 0xab, 0x49, 0x05, 0xc6
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const uint8_t public_x_256[] = {
/* Qx */
	0xe9, 0xcd, 0x2e, 0x8f, 0x15, 0xbd, 0x90, 0xcb, 0x07, 0x07, 0xe0, 0x5e,
	0xd3, 0xb6, 0x01, 0xaa, 0xce, 0x7e, 0xf5, 0x71, 0x42, 0xa6, 0x46, 0x61,
	0xea, 0x1d, 0xd7, 0x19, 0x9e, 0xbb, 0xa9, 0xac
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const uint8_t public_y_256[] = {
/* Qy */
	0xc9, 0x6b, 0x01, 0x15, 0xbe, 0xd1, 0xc1, 0x34, 0xb6, 0x8f, 0x89, 0x58,
	0x4b, 0x04, 0x0a, 0x19, 0x4b, 0xfa, 0xd9, 0x4a, 0x40, 0x4f, 0xdb, 0x37,
	0xad, 0xad, 0x10, 0x7d, 0x5a, 0x0b, 0x4c, 0x5e
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const uint8_t ed448_456[] = {
	0xec, 0x17, 0x2b, 0x93, 0xad, 0x5e, 0x56, 0x3b,
	0xf4, 0x93, 0x2c, 0x70, 0xe1, 0x24, 0x50, 0x34,
	0xc3, 0x54, 0x67, 0xef, 0x2e, 0xfd, 0x4d, 0x64,
	0xeb, 0xf8, 0x19, 0x68, 0x34, 0x67, 0xe2, 0xbf,
	0xec, 0x17, 0x2b, 0x93, 0xad, 0x5e, 0x56, 0x3b,
	0xf4, 0x93, 0x2c, 0x70, 0xe1, 0x24, 0x50, 0x34,
	0xc3, 0x54, 0x67, 0xef, 0x2e, 0xfd, 0x4d, 0x64,
	0x64
};

struct akcipher_algo_tab akcipher_algos[] = {
	{TA_ALGO_RSASSA_PKCS1_V1_5_SHA256, 		TEE_ALG_RSASSA_PKCS1_V1_5_SHA256, 		TEE_TYPE_RSA_KEYPAIR, 1024, 0},
	{TA_ALGO_RSASSA_PKCS1_V1_5_SHA384, 		TEE_ALG_RSASSA_PKCS1_V1_5_SHA384, 		TEE_TYPE_RSA_KEYPAIR, 1024, 0},
	{TA_ALGO_RSASSA_PKCS1_V1_5_SHA512, 		TEE_ALG_RSASSA_PKCS1_V1_5_SHA512, 		TEE_TYPE_RSA_KEYPAIR, 1024, 0},
	{TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256, 	TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA256, 	TEE_TYPE_RSA_KEYPAIR, 1024, 0},
	{TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384, 	TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA384, 	TEE_TYPE_RSA_KEYPAIR, 1024, 0},
	{TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512, 	TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA512, 	TEE_TYPE_RSA_KEYPAIR, 1024, 0},
	{TA_ALGO_RSAES_PKCS1_V1_5, 				TEE_ALG_RSAES_PKCS1_V1_5, 				TEE_TYPE_RSA_KEYPAIR, 1024, 0},
	{TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA256, 	TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA256, 	TEE_TYPE_RSA_KEYPAIR, 1024, 0},
	{TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA384, 	TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA384, 	TEE_TYPE_RSA_KEYPAIR, 1024, 0},
	{TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA512, 	TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA512, 	TEE_TYPE_RSA_KEYPAIR, 1024, 0},
	
	{TA_ALGO_ECDSA_P256,	TEE_ALG_ECDSA_P256,	TEE_TYPE_ECDSA_KEYPAIR, 256, TEE_ECC_CURVE_NIST_P256},
	{TA_ALGO_ECDSA_P384,	TEE_ALG_ECDSA_P384,	TEE_TYPE_ECDSA_KEYPAIR, 384, TEE_ECC_CURVE_NIST_P384},
	{TA_ALGO_ECDSA_P521,	TEE_ALG_ECDSA_P521,	TEE_TYPE_ECDSA_KEYPAIR, 521, TEE_ECC_CURVE_NIST_P521},

	{TA_ALG_SM2_PKE,		(int)TEE_ALG_SM2_PKE,		TEE_TYPE_SM2_PKE_KEYPAIR, 256, TEE_ECC_CURVE_SM2},
	{TA_ALG_SM2_DSA_SM3,	TEE_ALG_SM2_DSA_SM3,	TEE_TYPE_SM2_DSA_KEYPAIR, 256, TEE_ECC_CURVE_SM2},
	{TA_ALGO_ED25519,		TEE_ALG_ED25519,		TEE_TYPE_ED25519_KEYPAIR, 256, TEE_ECC_CURVE_25519},
	{TA_ALGO_ED448,			TEE_ALG_ED448,			TEE_TYPE_ED448_KEYPAIR,   456, TEE_ECC_CURVE_448},
};

int akcipher_algo_count = (int)ARRAY_SIZE(akcipher_algos);

TEE_Result crypto_akcipher_alloc_ctx(struct akcipher_ctx **ctx)
{
	struct akcipher_ctx *sess;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sess = (struct akcipher_ctx *)TEE_Malloc((uint32_t)sizeof(*sess), TEE_MALLOC_FILL_ZERO);
	if (sess == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	*ctx = sess;
	sess->key_handle = (TEE_ObjectHandle)TEE_HANDLE_NULL;
	sess->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	DMSG("akcipher session %p: newly allocated", *ctx);
	return TEE_SUCCESS;
}

void crypto_akcipher_free_ctx(struct akcipher_ctx *ctx)
{
	TEE_OperationHandle op_handle;
	TEE_ObjectHandle key_handle;

	if (ctx == NULL)
		return;

	key_handle = ctx->key_handle;
	
	/* Release the session resources */
	if (key_handle != (TEE_ObjectHandle)TEE_HANDLE_NULL) {
		TEE_FreeTransientObject(key_handle);
		ctx->key_handle = (TEE_ObjectHandle)TEE_HANDLE_NULL;
	}

	op_handle = ctx->op_handle;
	if (op_handle != (TEE_OperationHandle)TEE_HANDLE_NULL) {
		TEE_FreeOperation(op_handle);
		ctx->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	}

	TEE_MemFill(ctx, 0, (uint32_t)sizeof(*ctx));
	TEE_Free(ctx);
	ctx = NULL;
}

static TEE_Result check_key(struct akcipher_ctx *ctx, uint8_t *key, uint32_t key_len)
{
	if (ctx == NULL || key == NULL)
		return TEE_ERROR_BAD_PARAMETERS;
	
	if (key_len != HSM_KEY_ID_LENGTH) {
		EMSG("rsa keyid len %d not match %ld", key_len, HSM_KEY_ID_LENGTH);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

static TEE_Result alloc_key_handle(struct akcipher_ctx *ctx)
{
	TEE_Result res;

	/* Free potential previous transient object */
	if (ctx->key_handle != (TEE_ObjectHandle)TEE_HANDLE_NULL) {
		TEE_FreeTransientObject(ctx->key_handle);
	}

	res = TEE_AllocateTransientObject(ctx->obj_type, ctx->obj_key_size, &ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("algo %d alloc key object failed return 0x%x", ctx->tee_algo, res);
		return res;
	}

	return TEE_SUCCESS;
}


static void rsa_set_dummy_key(TEE_Attribute attr[9], uint32_t key_id)
{
	TEE_InitRefAttribute(&attr[0], TEE_ATTR_RSA_MODULUS, 
		rsa_modulus_1024, (uint32_t)sizeof(rsa_modulus_1024));
	TEE_InitRefAttribute(&attr[1], TEE_ATTR_RSA_PUBLIC_EXPONENT, 
		rsa_public_exponent, (uint32_t)sizeof(rsa_public_exponent));
	TEE_InitRefAttribute(&attr[2], TEE_ATTR_RSA_PRIVATE_EXPONENT, 
		rsa_private_exponent, (uint32_t)sizeof(rsa_private_exponent));
	TEE_InitRefAttribute(&attr[3], TEE_ATTR_RSA_PRIME1, 
		rsa_private_exponent, (uint32_t)sizeof(rsa_private_exponent));
	TEE_InitRefAttribute(&attr[4], TEE_ATTR_RSA_PRIME2, 
		rsa_private_exponent, (uint32_t)sizeof(rsa_private_exponent));
	TEE_InitRefAttribute(&attr[5], TEE_ATTR_RSA_EXPONENT1, 
		rsa_private_exponent, (uint32_t)sizeof(rsa_private_exponent));
	TEE_InitRefAttribute(&attr[6], TEE_ATTR_RSA_EXPONENT2, 
		rsa_private_exponent, (uint32_t)sizeof(rsa_private_exponent));
	TEE_InitRefAttribute(&attr[7], TEE_ATTR_RSA_COEFFICIENT, 
		rsa_private_exponent, (uint32_t)sizeof(rsa_private_exponent));
	TEE_InitValueAttribute(&attr[8], TEE_ATTR_RSA_KEYID, key_id, 0);

	return;
}

/**
 * @brief set rsa keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct akcipher_ctx
 * @param[in] key: pointer of key id
 * @param[in] key_len: length of key id 
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result rsa_setkey(struct akcipher_ctx *ctx, uint8_t *key, uint32_t key_len)
{
	TEE_Attribute attr[9];
	TEE_Result res;
	uint32_t key_id;
	int main_algo;

	res = check_key(ctx, key, key_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	main_algo = (int)TEE_ALG_GET_MAIN_ALG(ctx->tee_algo);

	if (main_algo != TEE_MAIN_ALGO_RSA)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctx->obj_type != TEE_TYPE_RSA_KEYPAIR)
		return TEE_ERROR_BAD_PARAMETERS;

	res = alloc_key_handle(ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_id = (uint32_t)*((int64_t *)(void *)key);

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	rsa_set_dummy_key(attr, key_id);

	res = TEE_PopulateTransientObject(ctx->key_handle, attr, 9);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("rsa algo %d populate key object failed return 0x%x", ctx->tee_algo, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	res = TEE_SetOperationKey(ctx->op_handle, ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("rsa algo %d set key failed return 0x%x", ctx->tee_algo, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

static void ecc_set_dummy_key(TEE_Attribute attr[4], uint32_t key_id)
{
	TEE_InitRefAttribute(&attr[0], TEE_ATTR_ECC_PRIVATE_VALUE, private_256, (uint32_t)sizeof(private_256));
	TEE_InitRefAttribute(&attr[1], TEE_ATTR_ECC_PUBLIC_VALUE_X, public_x_256, (uint32_t)sizeof(public_x_256));
	TEE_InitRefAttribute(&attr[2], TEE_ATTR_ECC_PUBLIC_VALUE_Y, public_y_256, (uint32_t)sizeof(public_y_256));
	TEE_InitValueAttribute(&attr[3], TEE_ATTR_ECC_KEYID, key_id, 0);

	return;
}

/**
 * @brief set ecc keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct akcipher_ctx
 * @param[in] key: pointer of key id
 * @param[in] key_len: length of key id 
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result ecc_setkey(struct akcipher_ctx *ctx, uint8_t *key, uint32_t key_len)
{
	TEE_Attribute attr[5];
	uint32_t count = 0;
	TEE_Result res;
	uint32_t key_id;
	int main_algo;

	res = check_key(ctx, key, key_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	main_algo = (int)TEE_ALG_GET_MAIN_ALG(ctx->tee_algo);

	if (main_algo != TEE_MAIN_ALGO_ECDSA && 
		main_algo != TEE_MAIN_ALGO_SM2_DSA_SM3 &&
		main_algo != TEE_MAIN_ALGO_SM2_PKE)
		return TEE_ERROR_BAD_PARAMETERS;

 	if (ctx->obj_key_size != 256U && ctx->obj_key_size != 384U && ctx->obj_key_size != 521U)
		return TEE_ERROR_BAD_PARAMETERS;

	res = alloc_key_handle(ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_id = (uint32_t)*((int64_t *)(void *)key);

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	ecc_set_dummy_key(attr, key_id);
	count = 4;

	//256 key
	if (main_algo == TEE_MAIN_ALGO_ECDSA) {
		TEE_InitValueAttribute(&attr[count], TEE_ATTR_ECC_CURVE, ctx->curve, 0);
		count++;
	}

	res = TEE_PopulateTransientObject(ctx->key_handle, attr, count);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("ecc algo %d populate key object failed return 0x%x", ctx->tee_algo, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	res = TEE_SetOperationKey(ctx->op_handle, ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("ecc algo %d set key failed return 0x%x", ctx->tee_algo, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

static void eddsa_set_dummy_key(TEE_Attribute attr[3], int main_algo, uint32_t key_id)
{
	if (main_algo == TEE_MAIN_ALGO_ED25519) {
		TEE_InitRefAttribute(&attr[0], TEE_ATTR_ED25519_PRIVATE_VALUE, private_256, (uint32_t)sizeof(private_256));
		TEE_InitRefAttribute(&attr[1], TEE_ATTR_ED25519_PUBLIC_VALUE, public_x_256, (uint32_t)sizeof(public_x_256));
		TEE_InitValueAttribute(&attr[2], TEE_ATTR_ED25519_KEYID, key_id, 0);
	}

	if (main_algo == TEE_MAIN_ALGO_ED448) {
		TEE_InitRefAttribute(&attr[0], TEE_ATTR_ED448_PRIVATE_VALUE, ed448_456, (uint32_t)sizeof(ed448_456));
		TEE_InitRefAttribute(&attr[1], TEE_ATTR_ED448_PUBLIC_VALUE, ed448_456, (uint32_t)sizeof(ed448_456));
		TEE_InitValueAttribute(&attr[2], TEE_ATTR_ED448_KEYID, key_id, 0);
	}

	return;
}

/**
 * @brief set eddsa keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct akcipher_ctx
 * @param[in] key: pointer of key id
 * @param[in] key_len: length of key id 
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result eddsa_set_key(struct akcipher_ctx *ctx, uint8_t *key, uint32_t key_len)
{
	TEE_Attribute attr[3];
	uint32_t count = 0;
	TEE_Result res;
	uint32_t key_id;
	int main_algo;

	res = check_key(ctx, key, key_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	main_algo = (int)TEE_ALG_GET_MAIN_ALG(ctx->tee_algo);

	if (main_algo != TEE_MAIN_ALGO_ED25519 && main_algo != TEE_MAIN_ALGO_ED448)
		return TEE_ERROR_BAD_PARAMETERS;

 	if (ctx->obj_key_size != 256U && ctx->obj_key_size != 456U)
		return TEE_ERROR_BAD_PARAMETERS;

	res = alloc_key_handle(ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_id = (uint32_t)*((int64_t *)(void *)key);

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	eddsa_set_dummy_key(attr, main_algo, key_id);
	count = 3;

	res = TEE_PopulateTransientObject(ctx->key_handle, attr, count);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("eddsa algo %d populate key object failed return 0x%x", ctx->tee_algo, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	res = TEE_SetOperationKey(ctx->op_handle, ctx->key_handle);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("eddsa algo %d set key failed return 0x%x", ctx->tee_algo, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

/**
 * @brief set akcipher keyid data, which is provided by key management module
 *
 * @param[in] ctx: pointer of the struct akcipher_ctx
 * @param[in] key: pointer of key id
 * @param[in] key_len: length of key id 
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result crypto_akcipher_setkey(struct akcipher_ctx *ctx, uint8_t *key, uint32_t key_len)
{
	TEE_Result res;

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (TEE_ALG_GET_MAIN_ALG(ctx->tee_algo) == (uint32_t)TEE_MAIN_ALGO_RSA) {
		res = rsa_setkey(ctx, key, key_len);
	} else if (TEE_ALG_GET_MAIN_ALG(ctx->tee_algo) == (uint32_t)TEE_MAIN_ALGO_ECDSA ||
			TEE_ALG_GET_MAIN_ALG(ctx->tee_algo) == (uint32_t)TEE_MAIN_ALGO_ECIES ||
			TEE_ALG_GET_MAIN_ALG(ctx->tee_algo) == (uint32_t)TEE_MAIN_ALGO_SM2_DSA_SM3 ||
			TEE_ALG_GET_MAIN_ALG(ctx->tee_algo) == (uint32_t)TEE_MAIN_ALGO_SM2_PKE) {
		res = ecc_setkey(ctx, key, key_len);
	} else if (TEE_ALG_GET_MAIN_ALG(ctx->tee_algo) == (uint32_t)TEE_MAIN_ALGO_ED25519 ||
			TEE_ALG_GET_MAIN_ALG(ctx->tee_algo) == (uint32_t)TEE_MAIN_ALGO_ED448) {
		res = eddsa_set_key(ctx, key, key_len);
	} else {
		res = TEE_ERROR_BAD_PARAMETERS;
		EMSG("unsupport akcipher algo %d", ctx->tee_algo);
	}
		
	return res;
}

static TEE_Result get_akcipher_obj(struct akcipher_ctx *ctx, uint32_t algo)
{
	int i = 0;

	for (i = 0; i < akcipher_algo_count; i++) {
		if (algo == akcipher_algos[i].tee_algo) {
			ctx->obj_type = akcipher_algos[i].obj_type;
			ctx->obj_key_size = akcipher_algos[i].obj_key_size;
			ctx->curve = akcipher_algos[i].curve;
			return TEE_SUCCESS;
		}
	}

	EMSG("unsupported akcipher algo 0x%x", algo);
	return TEE_ERROR_BAD_PARAMETERS;
}

TEE_Result crypto_akcipher_init(struct akcipher_ctx *ctx, uint32_t algo, TEE_OperationMode mode,
										uint8_t *key, uint32_t key_len)
{
	TEE_Result res;

	if (ctx == NULL || key == NULL || key_len == 0U)
		return TEE_ERROR_BAD_PARAMETERS;

	ctx->tee_algo = algo;
	ctx->mode = (uint32_t)mode;

	res = get_akcipher_obj(ctx, algo);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	algo = ctx->tee_algo|TEE_ALG_HSM_TAG;
	/* Allocate operation */
	res = TEE_AllocateOperation(&ctx->op_handle,
				    (uint32_t)algo,
				    ctx->mode,
				    ctx->obj_key_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("akcipher init failed to allocate operation");
		ctx->op_handle = (TEE_OperationHandle)TEE_HANDLE_NULL;
	}

  	res = crypto_akcipher_setkey(ctx, key, key_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("akcipher set key failed to set key 0x%x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

err:
	return res;
}

static TEE_Result crypto_akcipher_encrypt(struct akcipher_ctx *ctx, TEE_Attribute *attr, uint32_t count,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len)
{
	TEE_Result res;

	if (ctx == NULL || src == NULL || src_len == 0U)
		return TEE_ERROR_BAD_PARAMETERS;

	if (dst_len == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (src_len > SZ_16K) {
		EMSG("src len %d can not be larger than 1k\n", src_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	TEE_InitValueAttribute(&attr[count], TEE_ATTR_HSM_CRYPTO, 1, 0);
	count++;

	res = TEE_AsymmetricEncrypt(ctx->op_handle, attr, count, src, src_len, dst, dst_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS && res != TEE_ERROR_SHORT_BUFFER) {
		EMSG("akcipher algo 0x%x encrypt failed with code 0x%x", ctx->tee_algo, res);
	}

	return res;
}

static TEE_Result crypto_akcipher_decrypt(struct akcipher_ctx *ctx, TEE_Attribute *attr, uint32_t count,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len)
{
	TEE_Result res;

	if (ctx == NULL || src == NULL || src_len == 0U)
		return TEE_ERROR_BAD_PARAMETERS;

	if (dst_len == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (src_len > SZ_16K) {
		EMSG("src len %d can not be larger than 1k\n", src_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	TEE_InitValueAttribute(&attr[count], TEE_ATTR_HSM_CRYPTO, 1, 0);
	count++;

	res = TEE_AsymmetricDecrypt(ctx->op_handle, attr, count, src, src_len, dst, dst_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS && res != TEE_ERROR_SHORT_BUFFER) {
		EMSG("akcipher algo 0x%x encrypt failed with code 0x%x", ctx->tee_algo, res);
	}

	return res;
}

TEE_Result crypto_rsa_pkcsv1_5_encrypt(struct akcipher_ctx *ctx,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len)
{
	TEE_Attribute attr[1];

	//todo:增加校验

	if (ctx->tee_algo != (uint32_t)TEE_ALG_RSAES_PKCS1_V1_5) {
		EMSG("algo 0x%x do not match rsa pkcs v1.5", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return crypto_akcipher_encrypt(ctx, attr, 0, src, src_len, dst, dst_len);
}

TEE_Result crypto_rsa_pkcsv1_5_decrypt(struct akcipher_ctx *ctx,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len)
{
	TEE_Attribute attr[1];

	//todo:增加校验

	if (ctx->tee_algo != (uint32_t)TEE_ALG_RSAES_PKCS1_V1_5) {
		EMSG("algo 0x%x do not match rsa pkcs v1.5", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return crypto_akcipher_decrypt(ctx, attr, 0, src, src_len, dst, dst_len);
}

TEE_Result crypto_sm2_pke_encrypt(struct akcipher_ctx *ctx,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len)
{
	TEE_Attribute attr[1];

	//todo:增加校验

	if (ctx->tee_algo != (uint32_t)TEE_ALG_SM2_PKE) {
		EMSG("algo 0x%x do not match rsa pkcs v1.5", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return crypto_akcipher_encrypt(ctx, attr, 0, src, src_len, dst, dst_len);
}

TEE_Result crypto_sm2_pke_decrypt(struct akcipher_ctx *ctx,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len)
{
	TEE_Attribute attr[1];

	//todo:增加校验

	if (ctx->tee_algo != (uint32_t)TEE_ALG_SM2_PKE) {
		EMSG("algo 0x%x do not match rsa pkcs v1.5", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return crypto_akcipher_decrypt(ctx, attr, 0, src, src_len, dst, dst_len);
}


TEE_Result crypto_rsa_oaep_encrypt(struct akcipher_ctx *ctx, const uint8_t *label, uint32_t label_len,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len)
{
	TEE_Attribute attr[2];
	uint32_t count = 0;

	//todo:增加校验

	if (ctx->tee_algo != (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA256 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA384 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA512) {
		EMSG("algo 0x%x do not match rsa oaep", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	if ((label != NULL) && (label_len != 0U)) {
		TEE_InitRefAttribute(&attr[count], TEE_ATTR_RSA_OAEP_LABEL, label, label_len);
		count++;
	}

	return crypto_akcipher_encrypt(ctx, attr, count, src, src_len, dst, dst_len);
}

TEE_Result crypto_rsa_oaep_decrypt(struct akcipher_ctx *ctx, const uint8_t *label, uint32_t label_len,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len)
{
	TEE_Attribute attr[2];
	uint32_t count = 0;

	//todo:增加校验

	if (ctx->tee_algo != (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA256 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA384 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSAES_PKCS1_OAEP_MGF1_SHA512) {
		EMSG("algo 0x%x do not match rsa oaep", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	if ((label != NULL) && (label_len != 0U)) {
		TEE_InitRefAttribute(&attr[count], TEE_ATTR_RSA_OAEP_LABEL, label, label_len);
		count++;
	}

	return crypto_akcipher_decrypt(ctx, attr, count, src, src_len, dst, dst_len);
}


static TEE_Result crypto_akcipher_sign(struct akcipher_ctx *ctx, TEE_Attribute *attr, uint32_t count,
										const uint8_t *msg, uint32_t msg_len,
										uint8_t *sig, uint32_t *sig_len)
{
	TEE_Result res;

	if (ctx == NULL || msg == NULL || msg_len == 0U) {
		EMSG("msg %p msg_len %d\n", msg, msg_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (sig_len == NULL) {
		EMSG("sig_len is NULL\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->tee_algo != (uint32_t)TEE_ALG_ED25519 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_ED448 &&
		msg_len > (uint32_t)TEE_SHA512_HASH_SIZE) {
		EMSG("msg len %d can not be larger than digest len %d\n", msg_len, TEE_SHA512_HASH_SIZE);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	TEE_InitValueAttribute(&attr[count], TEE_ATTR_HSM_CRYPTO, 1, 0);
	count++;

	res = TEE_AsymmetricSignDigest(ctx->op_handle, attr, count, msg, msg_len, sig, sig_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS && res != TEE_ERROR_SHORT_BUFFER) {
		EMSG("akcipher algo 0x%x sign failed with code 0x%x", ctx->tee_algo, res);
	}

	return res;
}

static TEE_Result crypto_akcipher_verify(struct akcipher_ctx *ctx, TEE_Attribute *attr, uint32_t count,
										const uint8_t *msg, uint32_t msg_len,
										const uint8_t *sig, uint32_t sig_len)
{
	TEE_Result res;

	if (ctx == NULL || msg == NULL || msg_len == 0U || sig == NULL || sig_len == 0U) {
		EMSG("akcipher verify check param fail %p %p %d %p %d\n", 
			ctx, msg, msg_len, sig, sig_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (ctx->op_handle == (TEE_OperationHandle)TEE_HANDLE_NULL)
		return TEE_ERROR_BAD_STATE;

	if (ctx->tee_algo != (uint32_t)TEE_ALG_ED25519 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_ED448 &&
		msg_len > (uint32_t)TEE_SHA512_HASH_SIZE) {
		EMSG("msg len %d can not be larger than digest len %d\n", msg_len, TEE_SHA512_HASH_SIZE);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	TEE_InitValueAttribute(&attr[count], TEE_ATTR_HSM_CRYPTO, 1, 0);
	count++;

	res = TEE_AsymmetricVerifyDigest(ctx->op_handle, attr, count, msg, msg_len, sig, sig_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		if (res == TEE_ERROR_SIGNATURE_INVALID) {
			EMSG("akcipher algo 0x%x signature is invalid", ctx->tee_algo);
		} else {
			EMSG("akcipher algo 0x%x verify failed with code 0x%x", ctx->tee_algo, res);
		}
	}

	return res;
}

TEE_Result crypto_rsa_pkcsv1_5_sign(struct akcipher_ctx *ctx, 
										const uint8_t *msg, uint32_t msg_len,
										uint8_t *sig, uint32_t *sig_len)
{
	TEE_Attribute attr[1];

	//todo:增加校验

	if (ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_V1_5_SHA256 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_V1_5_SHA384 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_V1_5_SHA512) {
		EMSG("algo 0x%x do not match rsa pkcs v1.5", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return crypto_akcipher_sign(ctx, attr, 0, msg, msg_len, sig, sig_len);
}

TEE_Result crypto_rsa_pkcsv1_5_verify(struct akcipher_ctx *ctx, 
										const uint8_t *msg, uint32_t msg_len,
										const uint8_t *sig, uint32_t sig_len)
{
	TEE_Attribute attr[1];

	//todo:增加校验

	if (ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_V1_5_SHA256 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_V1_5_SHA384 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_V1_5_SHA512) {
		EMSG("algo 0x%x do not match rsa pkcs v1.5", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return crypto_akcipher_verify(ctx, attr, 0, msg, msg_len, sig, sig_len);
}

TEE_Result crypto_rsa_pss_sign(struct akcipher_ctx *ctx, int32_t salt_len,
									const uint8_t *msg, uint32_t msg_len,
									uint8_t *sig, uint32_t *sig_len)
{
	TEE_Attribute attr[2];
	uint32_t count = 0;

	if (ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA256 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA384 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA512) {
		EMSG("algo 0x%x do not match rsa pkcs pss", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	TEE_InitValueAttribute(&attr[count], TEE_ATTR_RSA_PSS_SALT_LENGTH, (uint32_t)salt_len, 0);
	count++;

	return crypto_akcipher_sign(ctx, attr, count, msg, msg_len, sig, sig_len);
}

TEE_Result crypto_rsa_pss_verify(struct akcipher_ctx *ctx, uint32_t salt_len,
									const uint8_t *msg, uint32_t msg_len,
									const uint8_t *sig, uint32_t sig_len)
{
	TEE_Attribute attr[2];
	uint32_t count = 0;

	if (ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA256 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA384 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA512) {
		EMSG("algo 0x%x do not match rsa pkcs pss", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	TEE_InitValueAttribute(&attr[count], TEE_ATTR_RSA_PSS_SALT_LENGTH, salt_len, 0);
	count++;

	return crypto_akcipher_verify(ctx, attr, count, msg, msg_len, sig, sig_len);
}

TEE_Result crypto_sm2_dsa_sign(struct akcipher_ctx *ctx, const uint8_t *id, uint32_t id_len,
									const uint8_t *msg, uint32_t msg_len,
									uint8_t *sig, uint32_t *sig_len)
{
	TEE_Attribute attr[2];
	uint32_t count = 0;

	if (ctx->tee_algo != (uint32_t)TEE_ALG_SM2_DSA_SM3) {
		EMSG("algo 0x%x do not match sm2 dsa", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	/* use default id */
	if (id == NULL || id_len == 0U) {
		TEE_InitRefAttribute(&attr[count], TEE_ATTR_SM2_DSA_ID, sm2_default_id, sm2_default_id_len);
	} else {
		TEE_InitRefAttribute(&attr[count], TEE_ATTR_SM2_DSA_ID, id, id_len);
	}
	count++;

	return crypto_akcipher_sign(ctx, attr, count, msg, msg_len, sig, sig_len);
}

TEE_Result crypto_sm2_dsa_verify(struct akcipher_ctx *ctx, const uint8_t *id, uint32_t id_len,
									const uint8_t *msg, uint32_t msg_len,
									const uint8_t *sig, uint32_t sig_len)
{
	TEE_Attribute attr[2];
	uint32_t count = 0;

	if (ctx->tee_algo != (uint32_t)TEE_ALG_SM2_DSA_SM3) {
		EMSG("algo 0x%x do not match sm2 dsa", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	/* use default id */
	if (id == NULL || id_len == 0U) {
		TEE_InitRefAttribute(&attr[count], TEE_ATTR_SM2_DSA_ID, sm2_default_id, sm2_default_id_len);
	} else {
		TEE_InitRefAttribute(&attr[count], TEE_ATTR_SM2_DSA_ID, id, id_len);
	}
	count++;

	return crypto_akcipher_verify(ctx, attr, count, msg, msg_len, sig, sig_len);
}

TEE_Result crypto_ecdsa_sign(struct akcipher_ctx *ctx,
									const uint8_t *msg, uint32_t msg_len,
									uint8_t *sig, uint32_t *sig_len)
{
	TEE_Attribute attr[1];

	if (ctx->tee_algo != (uint32_t)TEE_ALG_ECDSA_P256 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_ECDSA_P384 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_ECDSA_P521) {
		EMSG("algo 0x%x do not match ecdsa", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return crypto_akcipher_sign(ctx, attr, 0, msg, msg_len, sig, sig_len);
}

TEE_Result crypto_ecdsa_verify(struct akcipher_ctx *ctx,
									const uint8_t *msg, uint32_t msg_len,
									const uint8_t *sig, uint32_t sig_len)
{
	TEE_Attribute attr[1];

	if (ctx->tee_algo != (uint32_t)TEE_ALG_ECDSA_P256 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_ECDSA_P384 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_ECDSA_P521) {
		EMSG("algo 0x%x do not match ecdsa", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return crypto_akcipher_verify(ctx, attr, 0, msg, msg_len, sig, sig_len);
}

TEE_Result crypto_eddsa_sign(struct akcipher_ctx *ctx, uint32_t ph_flag, 
									const uint8_t *context, uint32_t context_len,
									const uint8_t *msg, uint32_t msg_len,
									uint8_t *sig, uint32_t *sig_len)
{
	TEE_Attribute attr[3];
	uint32_t count = 0;

	if (ctx->tee_algo != (uint32_t)TEE_ALG_ED25519 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_ED448) {
		EMSG("algo 0x%x do not match eddsa", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	/* PH mode, ctx_len：0-255 */
	if (ph_flag == 1U && ((context == NULL && context_len != 0U) || (context_len > 255U))) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	/* CTX mode, ctx_len：1-255 */
	if (context != NULL && (context_len < 1U || context_len > 255U))
		return TEE_ERROR_BAD_PARAMETERS;

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	if (ph_flag) {
		TEE_InitValueAttribute(&attr[count], TEE_ATTR_EDDSA_PREHASH, 1, 0);
		count++;
	}
	if (context_len > 0U) {
		TEE_InitRefAttribute(&attr[count], TEE_ATTR_EDDSA_CTX, context, context_len);
		count++;
	}

	return crypto_akcipher_sign(ctx, attr, count, msg, msg_len, sig, sig_len);
}

TEE_Result crypto_eddsa_verify(struct akcipher_ctx *ctx, uint32_t ph_flag, 
									const uint8_t *context, uint32_t context_len,
									const uint8_t *msg, uint32_t msg_len,
									const uint8_t *sig, uint32_t sig_len)
{
	TEE_Attribute attr[3];
	uint32_t count = 0;

	if (ctx->tee_algo != (uint32_t)TEE_ALG_ED25519 &&
		ctx->tee_algo != (uint32_t)TEE_ALG_ED448) {
		EMSG("algo 0x%x do not match eddsa", ctx->tee_algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	/* PH mode, ctx_len：0-255 */
	if (ph_flag == 1U && ((context == NULL && context_len != 0U) || (context_len > 255U))) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	/* CTX mode, ctx_len：1-255 */
	if (context != NULL && (context_len < 1U || context_len > 255U))
		return TEE_ERROR_BAD_PARAMETERS;

	TEE_MemFill(attr, 0, (uint32_t)sizeof(attr));

	if (ph_flag) {
		TEE_InitValueAttribute(&attr[count], TEE_ATTR_EDDSA_PREHASH, 1, 0);
		count++;
	}
	if (context_len > 0U) {
		TEE_InitRefAttribute(&attr[count], TEE_ATTR_EDDSA_CTX, context, context_len);
		count++;
	}

	return crypto_akcipher_verify(ctx, attr, count, msg, msg_len, sig, sig_len);
}



