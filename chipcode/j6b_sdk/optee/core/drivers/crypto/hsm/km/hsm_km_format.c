// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2018-2019, Linaro Limited
 * Copyright (c) 2020, Arm Limited.
 * Copyright (c) 2020, Open Mobile Platform LLC
 */
/**
 * @file hb_km_format.c
 *
 * @NO{S06E05C01}
 * @ASIL{B}
 */

#include <string.h>
#include <malloc.h>
#include <stdlib.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <utee_defines.h>
#include <utee_syscalls.h>
#include <tee/tee_obj.h>

#include <crypto/crypto.h>
#include <utee_defines.h>
#include <kernel/mutex.h>
#include <kernel/pseudo_ta.h>
#include <kernel/user_ta.h>
#include <kernel/cache_helpers.h>

#include "hsm_km_format.h"
#include "hsm_interface.h"

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
void hsm_km_kbuf_free(struct hsm_key_buf *buf)
{
	if (buf != NULL) {
		if (buf->data != NULL) {
			hsm_mem_free(buf->data);
			buf->data = NULL;
		}

		buf->length = 0;
		buf->paddr = 0;
	}
}

//hsm_km_kbuf_alloc(buf, size, HSM_MEM_TYPE_ZEROED);
TEE_Result hsm_km_kbuf_alloc(struct hsm_key_buf *buf, size_t sizeb, uint8_t type)
{
#ifdef DDR_CACHE_COHERENCY
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf->data = hsm_mem_alloc(sizeb, type|HSM_MEM_TYPE_ALIGN);
#else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf->data = hsm_mem_alloc(sizeb, type);
#endif
	if (buf->data == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	buf->paddr = virt_to_phys(buf->data);
	if (buf->paddr == 0u) {
		hsm_km_kbuf_free(buf);
		buf->data = NULL;
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	buf->length = sizeb;

	return TEE_SUCCESS;
}
TEE_Result hsm_km_get_rsakey_size(uint32_t key_size_bit, uint16_t *sizeb_n, uint16_t *sizeb_e, uint16_t *sizeb_elm)
{
	uint32_t RetVal = 0;

    switch(key_size_bit) {
		case 4096:
			*sizeb_e   = HSM_RSA_PUB_E_SIZEW_MAX<<2;
			*sizeb_elm = 256;
			*sizeb_n = *sizeb_elm*2u;
            break;
		case 3072:
			*sizeb_e   = HSM_RSA_PUB_E_SIZEW_MAX<<2;
			*sizeb_elm = 192;
			*sizeb_n = *sizeb_elm*2u;
            break;
		case 2048:
			*sizeb_e   = HSM_RSA_PUB_E_SIZEW_MAX<<2;
			*sizeb_elm = 128;
			*sizeb_n = *sizeb_elm*2u;
            break;

        default:
			RetVal = TEE_ERROR_BAD_PARAMETERS;
    }

	return RetVal;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
TEE_Result hsm_km_get_ecckey_size(uint8_t key_type, uint8_t curve_type, uint16_t *sizeb_pub, uint16_t *sizeb_pri)
{
	uint32_t RetVal = 0;

    switch(key_type) {
		case HSM_KEY_TYPE_X25519_PAIR:
		case HSM_KEY_TYPE_X25519_PUB:
		case HSM_KEY_TYPE_ED25519_PUB:
		case HSM_KEY_TYPE_ED25519_PAIR:
			*sizeb_pub = HSM_ED25519_PUB_KEY_SIZEW<<2;
			*sizeb_pri = HSM_ED25519_PRIV_KEY_SIZEW<<2;
            break;
		case HSM_KEY_TYPE_X448_PUB:
		case HSM_KEY_TYPE_X448_PAIR:
			*sizeb_pub = X448_PARAM_KEY_WORD_LEN<<2;
			*sizeb_pri = X448_PARAM_KEY_WORD_LEN<<2;
            break;
		case HSM_KEY_TYPE_ED448_PAIR:
		case HSM_KEY_TYPE_ED448_PUB:
			*sizeb_pub = ED448_PARAM_KEY_WORD_LEN<<2;
			*sizeb_pri = ED448_PARAM_KEY_WORD_LEN<<2;
            break; 
        case HSM_KEY_TYPE_SM2_PUB:
		case HSM_KEY_TYPE_SM2_PAIR:
			if(curve_type == HSM_ECC_CURVE_SM2) {
				*sizeb_pub = HSM_SM2_PUB_SIZEW<<2;
				*sizeb_pri = HSM_SM2_PRI_SIZEW<<2;
			} else {
          			RetVal = TEE_ERROR_BAD_PARAMETERS;
			}
            break;
        case HSM_KEY_TYPE_SM9_MENC_PUB:
		case HSM_KEY_TYPE_SM9_MENC_PAIR:
			*sizeb_pub = HSM_SM9_PUB_MENC_SIZEW<<2;
			*sizeb_pri = HSM_SM9_PRI_MENC_SIZEW<<2;
            break;
        case HSM_KEY_TYPE_SM9_MSIGN_PUB:
		case HSM_KEY_TYPE_SM9_MSIGN_PAIR:
			*sizeb_pub = HSM_SM9_PUB_MSIGN_SIZEW<<2;
			*sizeb_pri = HSM_SM9_PRI_MSIGN_SIZEW<<2;
            break;
        case HSM_KEY_TYPE_SM9_MEXC_PUB:
		case HSM_KEY_TYPE_SM9_MEXC_PAIR:
			*sizeb_pub = HSM_SM9_PUB_MEXC_SIZEW<<2;
			*sizeb_pri = HSM_SM9_PRI_MEXC_SIZEW<<2;
            break;
        case HSM_KEY_TYPE_SM9_TEXC_PUB:
		case HSM_KEY_TYPE_SM9_TEXC_PAIR:
			*sizeb_pub = HSM_SM9_PUB_TEXC_SIZEW<<2;
			*sizeb_pri = HSM_SM9_PRI_TEXC_SIZEW<<2;
            break;
        case HSM_KEY_TYPE_ECC_PUB:
		case HSM_KEY_TYPE_ECC_PAIR:
			if(curve_type == HSM_ECC_CURVE_NIST_P256) {
				*sizeb_pri = HSM_P256_SIZEW<<2;
				*sizeb_pub = (HSM_P256_SIZEW<<3);
			} else if(curve_type == HSM_ECC_CURVE_NIST_P384) {
				*sizeb_pri = HSM_P384_SIZEW<<2;
				*sizeb_pub = HSM_P384_SIZEW<<3;
			} else if(curve_type == HSM_ECC_CURVE_NIST_P521) {
				*sizeb_pri = HSM_P521_SIZEW<<2;
				*sizeb_pub = HSM_P521_SIZEW<<3;
			} else {
          			RetVal = TEE_ERROR_BAD_PARAMETERS;
			}
            break;

        default:
			RetVal = TEE_ERROR_BAD_PARAMETERS;
    }
	return RetVal;
}

#if 0
static void hsm_km_rsa_free_keypair(struct rsa_keypair *key)
{
	crypto_bignum_free(key->e);
	crypto_bignum_free(key->d);
	crypto_bignum_free(key->n);
	crypto_bignum_free(key->p);
	crypto_bignum_free(key->q);
	crypto_bignum_free(key->qp);
	crypto_bignum_free(key->dp);
	crypto_bignum_free(key->dq);
}
static TEE_Result hsm_km_rsa_alloc_keypair(struct rsa_keypair *key, size_t size_bits)
{
	EMSG("Allocate Keypair of %zu bits", size_bits);

	/* Initialize all input key fields to 0 */
	memset(key, 0, sizeof(struct rsa_keypair));

	/* Allocate the Public Exponent to maximum size */
	key->e = crypto_bignum_allocate(256);
	if (!key->e)
		goto err_alloc_keypair;

	/* Allocate the Private Exponent [d = 1/e mod LCM(p-1, q-1)] */
	key->d = crypto_bignum_allocate(size_bits);
	if (!key->d)
		goto err_alloc_keypair;

	/* Allocate the Modulus (size_bits) [n = p * q] */
	key->n = crypto_bignum_allocate(size_bits);
	if (!key->n)
		goto err_alloc_keypair;

	/* Allocate the prime number p of size (size_bits / 2) */
	key->p = crypto_bignum_allocate(size_bits / 2);
	if (!key->p)
		goto err_alloc_keypair;

	/* Allocate the prime number q of size (size_bits / 2) */
	key->q = crypto_bignum_allocate(size_bits / 2);
	if (!key->q)
		goto err_alloc_keypair;

	/* Allocate dp (size_bits / 2) [d mod (p-1)] */
	key->dp = crypto_bignum_allocate(size_bits / 2);
	if (!key->dp)
		goto err_alloc_keypair;

	/* Allocate dq (size_bits / 2) [d mod (q-1)] */
	key->dq = crypto_bignum_allocate(size_bits / 2);
	if (!key->dq)
		goto err_alloc_keypair;

	/* Allocate qp (size_bits / 2) [1/q mod p] */
	key->qp = crypto_bignum_allocate(size_bits / 2);
	if (!key->qp)
		goto err_alloc_keypair;

	return TEE_SUCCESS;

err_alloc_keypair:
	EMSG("Allocation error");

	hsm_km_rsa_free_keypair(key);

	return TEE_ERROR_OUT_OF_MEMORY;
}
#endif

#if 0
static void hsm_km_rsa_free_publickey(struct rsa_public_key *key)
{
	crypto_bignum_free(key->e);
	crypto_bignum_free(key->n);
}
/*
 * Allocate a RSA public key
 *
 * @key        Public Key
 * @size_bits  Key size in bits
 */
static TEE_Result hsm_km_rsa_alloc_publickey(struct rsa_public_key *key, size_t size_bits)
{
	EMSG("Allocate Public Key of %zu bits", size_bits);

	/* Initialize all input key fields to 0 */
	memset(key, 0, sizeof(*key));

	/* Allocate the Public Exponent to maximum size */
	key->e = crypto_bignum_allocate(256);
	if (!key->e)
		goto err_alloc_publickey;

	/* Allocate the Modulus (size_bits) [n = p * q] */
	key->n = crypto_bignum_allocate(size_bits);
	if (!key->n)
		goto err_alloc_publickey;

	return TEE_SUCCESS;

err_alloc_publickey:
	EMSG("Allocation error");

	crypto_bignum_free(key->e);
	crypto_bignum_free(key->n);

	return TEE_ERROR_OUT_OF_MEMORY;
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
TEE_Result hsm_km_rsa_keypair_alloc(struct hsm_rsa_keypair *key, uint32_t data_len, uint32_t key_size, uint8_t is_pub, uint8_t have_info)
{
	TEE_Result res = TEE_SUCCESS;
	uint16_t sizeb_n;
	uint16_t sizeb_e;
	uint16_t sizeb_elm;
	uint16_t sizeb_all = 0;
	uint16_t info_size = 0;

	res = hsm_km_get_rsakey_size(key_size, &sizeb_n, &sizeb_e, &sizeb_elm);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}
	if (have_info == HSM_KM_INFO_CONTAINER)
	{
		info_size = (uint16_t)HSM_KM_INFO_SIZE;
	}
	if(is_pub)
	{
		sizeb_all = info_size + sizeb_n + sizeb_e;
	}
	else
	{
		sizeb_all = info_size + 2u * sizeb_n + sizeb_e + sizeb_elm*5u;
	}

	if(data_len < sizeb_all) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	return hsm_km_kbuf_alloc(&key->rsa_key_buf, sizeb_all, HSM_MEM_TYPE_ZEROED);
}

#if 0
static TEE_Result hsm_km_rsa_key_check(mbedtls_rsa_context *inkey, uint16_t sizeb_elm, uint16_t sizeb_e, uint8_t is_pub)
{
	// TEE_Result res = TEE_SUCCESS;
	size_t size_n = 0;
	size_t size_e = 0;
	size_t size_p = 0;
	size_t size_q = 0;
	size_t size_dp = 0;
	size_t size_dq = 0;
	size_t size_qp = 0;

	size_n = crypto_bignum_num_bytes((void *)&inkey->N);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(BYTE_ALIGN(size_n, HSM_KM_ALIGN_SIZE) != sizeb_elm*2u)
	{
		return TEE_ERROR_BAD_FORMAT;
	}
	size_e = crypto_bignum_num_bytes((void *)&inkey->E);
	if(size_e > sizeb_e)
	{
		return TEE_ERROR_BAD_FORMAT;
	}

	if(is_pub == 0u)
	{
		size_p = crypto_bignum_num_bytes((void *)&inkey->P);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(BYTE_ALIGN(size_p, HSM_KM_ALIGN_SIZE) != sizeb_elm)
		{
			return TEE_ERROR_BAD_FORMAT;
		}
		size_q = crypto_bignum_num_bytes((void *)&inkey->Q);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(BYTE_ALIGN(size_q, HSM_KM_ALIGN_SIZE) != sizeb_elm)
		{
			return TEE_ERROR_BAD_FORMAT;
		}
		size_dp = crypto_bignum_num_bytes((void *)&inkey->DP);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(BYTE_ALIGN(size_dp, HSM_KM_ALIGN_SIZE) != sizeb_elm)
		{
			return TEE_ERROR_BAD_FORMAT;
		}
		size_dq = crypto_bignum_num_bytes((void *)&inkey->DQ);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(BYTE_ALIGN(size_dq, HSM_KM_ALIGN_SIZE) != sizeb_elm)
		{
			return TEE_ERROR_BAD_FORMAT;
		}
		size_qp = crypto_bignum_num_bytes((void *)&inkey->QP);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(BYTE_ALIGN(size_qp, HSM_KM_ALIGN_SIZE) != sizeb_elm)
		{
			return TEE_ERROR_BAD_FORMAT;
		}
	}
	return TEE_SUCCESS;
}

TEE_Result hsm_km_rsa_keypub_bn2bin(struct hsm_rsa_keypair *outkey, mbedtls_rsa_context *inkey, uint8_t __unused key_type, uint32_t key_size)
{
	TEE_Result res = TEE_SUCCESS;
	uint16_t sizeb_n = 0;
	uint16_t sizeb_e = 0;
	uint16_t sizeb_elm = 0;
	uint16_t sizeb_all = 0;
	uint8_t is_pub = 1;
	uint8_t *data = NULL;

	res = hsm_km_get_rsakey_size(key_size, &sizeb_n, &sizeb_e, &sizeb_elm);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	DMSG("RSA Convert Key size %u bytes", sizeb_n + sizeb_e);

	res = hsm_km_rsa_key_check(inkey, sizeb_elm, sizeb_e, is_pub);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	sizeb_all = sizeb_n + sizeb_e;

	res = hsm_km_kbuf_alloc(&outkey->rsa_key_buf, sizeb_all, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		return res;
	}

	outkey->elem_size[HSM_RSA_CRT_ELM_N] = sizeb_n;
	data = outkey->rsa_key_buf.data;
	crypto_bignum_bn2bin((void *)&inkey->N, data);

	outkey->elem_size[HSM_RSA_CRT_ELM_E] = sizeb_e;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + sizeb_n;
	crypto_bignum_bn2bin((void *)&inkey->E, data);

	cache_operation(TEE_CACHECLEAN, outkey->rsa_key_buf.data, sizeb_all);

	return res;
}

TEE_Result hsm_km_rsa_keypair_bn2bin(struct hsm_rsa_keypair *outkey, mbedtls_rsa_context *inkey, uint8_t __unused key_type, uint32_t key_size)
{
	TEE_Result res = TEE_SUCCESS;
	uint16_t sizeb_n = 0;
	uint16_t sizeb_e = 0;
	uint16_t sizeb_elm = 0;
	uint16_t sizeb_all = 0;
	uint8_t is_pub = 0;
	uint8_t *data = NULL;

	res = hsm_km_get_rsakey_size(key_size, &sizeb_n, &sizeb_e, &sizeb_elm);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	DMSG("ECC Convert Key size %u bytes", sizeb_n + sizeb_e + sizeb_elm*5u);

	res = hsm_km_rsa_key_check(inkey, sizeb_elm, sizeb_e, is_pub);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	sizeb_all = sizeb_n + sizeb_e + sizeb_elm*5u;

	res = hsm_km_kbuf_alloc(&outkey->rsa_key_buf, sizeb_all, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		return res;
	}

	outkey->elem_size[HSM_RSA_CRT_ELM_N] = sizeb_n;
	data = outkey->rsa_key_buf.data;
	crypto_bignum_bn2bin((void *)&inkey->N, data);

	outkey->elem_size[HSM_RSA_CRT_ELM_E] = sizeb_e;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + sizeb_n;
	crypto_bignum_bn2bin((void *)&inkey->E, data);

	outkey->elem_size[HSM_RSA_CRT_ELM_P] = sizeb_elm;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + sizeb_e;
	crypto_bignum_bn2bin((void *)&inkey->P, data);

	outkey->elem_size[HSM_RSA_CRT_ELM_Q] = sizeb_elm;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + sizeb_elm;
	crypto_bignum_bn2bin((void *)&inkey->Q, data);

	outkey->elem_size[HSM_RSA_CRT_ELM_DP] = sizeb_elm;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + sizeb_elm;
	crypto_bignum_bn2bin((void *)&inkey->DP, data);

	outkey->elem_size[HSM_RSA_CRT_ELM_DQ] = sizeb_elm;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + sizeb_elm;
	crypto_bignum_bn2bin((void *)&inkey->DQ, data);

	outkey->elem_size[HSM_RSA_CRT_ELM_QP] = sizeb_elm;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + sizeb_elm;
	crypto_bignum_bn2bin((void *)&inkey->QP, data);

	cache_operation(TEE_CACHECLEAN, outkey->rsa_key_buf.data, sizeb_all);

	return res;
}
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
TEE_Result hsm_km_rsa_key_bin2bin(struct hsm_rsa_keypair *outkey, uint8_t *key_data, size_t data_size, uint8_t key_type, uint32_t key_size_bit)
{
	TEE_Result res = TEE_SUCCESS;
	uint16_t sizeb_n = 0;
	uint16_t sizeb_e = 0;
	uint16_t sizeb_elm = 0;
	uint16_t sizeb_all = 0;

	res = hsm_km_get_rsakey_size(key_size_bit, &sizeb_n, &sizeb_e, &sizeb_elm);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	if (key_type == HSM_KEY_TYPE_RSA_PUB) {
		sizeb_all = sizeb_n + sizeb_e;
	} else if(key_type == HSM_KEY_TYPE_RSA_PAIR){
		sizeb_all = sizeb_n + sizeb_e + sizeb_elm*5u;
	} else {
		EMSG("bad type");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if(data_size < sizeb_all)
	{
		return TEE_ERROR_BAD_PARAMETERS;
	}

	data_size = sizeb_all;

	res = hsm_km_kbuf_alloc(&outkey->rsa_key_buf, data_size, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		return res;
	}

	memcpy(outkey->rsa_key_buf.data, key_data, data_size);

	outkey->elem_size[HSM_RSA_CRT_ELM_N] = sizeb_n;
	outkey->elem_size[HSM_RSA_CRT_ELM_E] = sizeb_e;

	if (key_type == HSM_KEY_TYPE_RSA_PUB) {
		outkey->elem_size[HSM_RSA_CRT_ELM_P] = 0;
		outkey->elem_size[HSM_RSA_CRT_ELM_Q] = 0;
		outkey->elem_size[HSM_RSA_CRT_ELM_DP] = 0;
		outkey->elem_size[HSM_RSA_CRT_ELM_DQ] = 0;
		outkey->elem_size[HSM_RSA_CRT_ELM_QP] = 0;
		outkey->elem_size[HSM_RSA_CRT_ELM_D] = 0;
	} else if(key_type == HSM_KEY_TYPE_RSA_PAIR){
		outkey->elem_size[HSM_RSA_CRT_ELM_P] = sizeb_elm;
		outkey->elem_size[HSM_RSA_CRT_ELM_Q] = sizeb_elm;
		outkey->elem_size[HSM_RSA_CRT_ELM_DP] = sizeb_elm;
		outkey->elem_size[HSM_RSA_CRT_ELM_DQ] = sizeb_elm;
		outkey->elem_size[HSM_RSA_CRT_ELM_QP] = sizeb_elm;
		outkey->elem_size[HSM_RSA_CRT_ELM_D] = 0;
	} else {
		EMSG("bad type");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	cache_operation(TEE_CACHECLEAN, outkey->rsa_key_buf.data, data_size);

	return res;
}

#if 0
static void hsm_km_ecc_free_keypair(struct ecc_public_key *key)
{
	crypto_bignum_free(key->x);
	crypto_bignum_free(key->y);	
}
static TEE_Result hsm_km_ecc_alloc_keypair(struct ecc_keypair *key, size_t size_bits)
{
	EMSG("Allocate Keypair of %zu bits", size_bits);

	/* Initialize the key fields to NULL */
	memset(key, 0, sizeof(*key));

	/* Allocate Secure Scalar */
	key->d = crypto_bignum_allocate(size_bits);
	if (!key->d)
		goto err;

	/* Allocate Public coordinate X */
	key->x = crypto_bignum_allocate(size_bits);
	if (!key->x)
		goto err;

	/* Allocate Public coordinate Y */
	key->y = crypto_bignum_allocate(size_bits);
	if (!key->y)
		goto err;

	return TEE_SUCCESS;

err:
	EMSG("Allocation error");

	hsm_km_ecc_free_keypair(key);
	return TEE_ERROR_OUT_OF_MEMORY;
}


/*
 * Allocate an ECC Public Key
 *
 * @key        Public Key
 * @size_bits  Key size in bits
 */
static TEE_Result hsm_km_ecc_alloc_publickey(struct ecc_public_key *key,
					size_t size_bits)
{
	EMSG("Allocate Public Key of %zu bits", size_bits);

	/* Initialize the key fields to NULL */
	memset(key, 0, sizeof(*key));

	/* Allocate Public coordinate X */
	key->x = crypto_bignum_allocate(size_bits);
	if (!key->x)
		goto err;

	/* Allocate Public coordinate Y */
	key->y = crypto_bignum_allocate(size_bits);
	if (!key->y)
		goto err;

	return TEE_SUCCESS;

err:
	EMSG("Allocation error");

	crypto_bignum_free(key->x);

	return TEE_ERROR_OUT_OF_MEMORY;
}

/*
 * Free an ECC public key
 *
 * @key  Public Key
 */
static void hsm_km_ecc_free_publickey(struct ecc_public_key *key)
{
	crypto_bignum_free(key->x);
	crypto_bignum_free(key->y);
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
TEE_Result hsm_km_ecc_keypair_alloc(struct hsm_ecc_keypair *key, uint32_t data_len, uint8_t key_type, uint8_t curve_type, uint8_t is_pub, uint8_t have_info)
{
	TEE_Result res = TEE_SUCCESS;
	uint16_t sizeb_pub;
	uint16_t sizeb_pri;
	uint16_t sizeb_all;
	uint16_t info_size = 0;

	res = hsm_km_get_ecckey_size(key_type, curve_type, &sizeb_pub, &sizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	if (have_info == HSM_KM_INFO_CONTAINER)
	{
		info_size = (uint16_t)HSM_KM_INFO_SIZE;
	}

	if(is_pub) {
		sizeb_all = info_size + sizeb_pub;
	} else {
		sizeb_all = info_size + sizeb_pub + sizeb_pri;
	}

	if(data_len < sizeb_all) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	return hsm_km_kbuf_alloc(&key->ecc_key_buf, sizeb_all, HSM_MEM_TYPE_ZEROED);
}
#if 0
static TEE_Result hsm_km_ecc_key_check(mbedtls_ecp_keypair *inkey, uint16_t sizeb_pub, uint16_t sizeb_pri, uint8_t is_pub)
{
	// TEE_Result res = TEE_SUCCESS;
	size_t size_x = 0;
	size_t size_y = 0;
	size_t size_d = 0;

	size_x = crypto_bignum_num_bytes((void *)&inkey->Q.X);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(BYTE_ALIGN(size_x, HSM_KM_ALIGN_SIZE) != (sizeb_pub>>1))
	{
		return TEE_ERROR_BAD_FORMAT;
	}
	size_y = crypto_bignum_num_bytes((void *)&inkey->Q.Y);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(BYTE_ALIGN(size_y, HSM_KM_ALIGN_SIZE) != (sizeb_pub>>1))
	{
		return TEE_ERROR_BAD_FORMAT;
	}

	if(is_pub == 0u)
	{
		size_d = crypto_bignum_num_bytes((void *)&inkey->d);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(BYTE_ALIGN(size_d, HSM_KM_ALIGN_SIZE) != sizeb_pri)
		{
			return TEE_ERROR_BAD_FORMAT;
		}
	}
	return TEE_SUCCESS;
}
TEE_Result hsm_km_ecc_keypub_bn2bin(struct hsm_ecc_keypair *outkey, mbedtls_ecp_keypair *inkey, uint8_t key_type, uint8_t curve_type)
{
	TEE_Result res = TEE_SUCCESS;
	uint16_t sizeb_pub = 0;
	uint16_t sizeb_pri = 0;
	uint16_t size_all = 0;
	uint8_t is_pub = 1;
	uint8_t *data = NULL;

	res = hsm_km_get_ecckey_size(key_type, curve_type, &sizeb_pub, &sizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	DMSG("ECC Convert Key size %u bytes", sizeb_pub + sizeb_pri);

	res = hsm_km_ecc_key_check(inkey, sizeb_pub, sizeb_pri, is_pub);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	size_all = sizeb_pub + sizeb_pri;

	res = hsm_km_kbuf_alloc(&outkey->ecc_key_buf, size_all, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		return res;
	}

	outkey->elem_size[HSM_ECC_ELM_X] = (size_t)sizeb_pub>>1;
	data = outkey->ecc_key_buf.data;
	crypto_bignum_bn2bin((void *)&inkey->Q.X, data);

	outkey->elem_size[HSM_ECC_ELM_Y] = (size_t)sizeb_pub>>1;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + (sizeb_pub>>1);
	crypto_bignum_bn2bin((void *)&inkey->Q.Y, data);

	cache_operation(TEE_CACHECLEAN, outkey->ecc_key_buf.data, size_all);

	DMSG("ECC Convert Keypair size %u bytes", size_all);

	return res;
}

/*
 * Convert Crypto ECC Key to local ECC Keypair Key
 * Don't convert the exponent e not used in decrytion
 *
 * @outkey    [out] Output keypair in local format
 * @inkey     Input key in TEE Crypto format
 * @size_sec  Security size in bytes
 */
TEE_Result hsm_km_ecc_keypair_bn2bin(struct hsm_ecc_keypair *outkey, mbedtls_ecp_keypair *inkey, uint8_t key_type, uint8_t curve_type)
{
	TEE_Result res = TEE_SUCCESS;
	uint16_t sizeb_pub = 0;
	uint16_t sizeb_pri = 0;
	uint16_t size_all = 0;
	uint8_t is_pub = 0;
	uint8_t *data = NULL;

	res = hsm_km_get_ecckey_size(key_type, curve_type, &sizeb_pub, &sizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	DMSG("ECC Convert Key size %u bytes", sizeb_pub + sizeb_pri);

	res = hsm_km_ecc_key_check(inkey, sizeb_pub, sizeb_pri, is_pub);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	size_all = sizeb_pub + sizeb_pri;

	res = hsm_km_kbuf_alloc(&outkey->ecc_key_buf, size_all, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		return res;
	}

	outkey->elem_size[HSM_ECC_ELM_X] = (size_t)sizeb_pub>>1;
	data = outkey->ecc_key_buf.data;
	crypto_bignum_bn2bin((void *)&inkey->Q.X, data);

	outkey->elem_size[HSM_ECC_ELM_Y] = (size_t)sizeb_pub>>1;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + (sizeb_pub>>1);
	crypto_bignum_bn2bin((void *)&inkey->Q.Y, data);

	outkey->elem_size[HSM_ECC_ELM_D] = sizeb_pri;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + (sizeb_pub>>1);
	crypto_bignum_bn2bin((void *)&inkey->d, data);

	cache_operation(TEE_CACHECLEAN, outkey->ecc_key_buf.data, size_all);

	DMSG("ECC Convert Keypair size %u bytes", size_all);

	return res;
}
#endif

static TEE_Result hsm_km_ecc_key_get_size_all(uint8_t key_type, uint16_t sizeb_pub, uint16_t sizeb_pri, uint16_t *size_all)
{
	TEE_Result res = TEE_SUCCESS;

	if (key_type == HSM_KEY_TYPE_ECC_PUB || key_type == HSM_KEY_TYPE_SM2_PUB
	  || key_type == HSM_KEY_TYPE_SM9_MSIGN_PUB || key_type == HSM_KEY_TYPE_SM9_MENC_PUB
	  || key_type == HSM_KEY_TYPE_SM9_MEXC_PUB || key_type == HSM_KEY_TYPE_SM9_TEXC_PUB) {
		*size_all = sizeb_pub;
	} else if(key_type == HSM_KEY_TYPE_ECC_PAIR || key_type == HSM_KEY_TYPE_SM2_PAIR
	  || key_type == HSM_KEY_TYPE_SM9_MSIGN_PAIR || key_type == HSM_KEY_TYPE_SM9_MENC_PAIR
	  || key_type == HSM_KEY_TYPE_SM9_MEXC_PAIR || key_type == HSM_KEY_TYPE_SM9_TEXC_PAIR){
		*size_all = sizeb_pub + sizeb_pri;
	} else {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return res;
}

TEE_Result hsm_km_ecc_key_bin2bin(struct hsm_ecc_keypair *outkey, uint8_t *key_data, size_t data_size, uint8_t key_type, uint8_t curve_type)
{
	TEE_Result res = TEE_SUCCESS;
	uint16_t sizeb_pub = 0;
	uint16_t sizeb_pri = 0;
	uint16_t size_all = 0;

	DMSG("ECC Convert Key size %zu bytes", data_size);

	res = hsm_km_get_ecckey_size(key_type, curve_type, &sizeb_pub, &sizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	res = hsm_km_ecc_key_get_size_all(key_type, sizeb_pub, sizeb_pri, &size_all);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	if(data_size < size_all) {
		EMSG("data size %ld size all %d", data_size, size_all);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	data_size = size_all;

	res = hsm_km_kbuf_alloc(&outkey->ecc_key_buf, data_size, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("error");
		return res;
	}

	memcpy(outkey->ecc_key_buf.data, key_data, data_size);

	outkey->elem_size[HSM_ECC_ELM_X] = (size_t)sizeb_pub>>1;
	outkey->elem_size[HSM_ECC_ELM_Y] = (size_t)sizeb_pub>>1;

	if (key_type == HSM_KEY_TYPE_ECC_PUB || key_type == HSM_KEY_TYPE_SM2_PUB)
	{
		outkey->elem_size[HSM_ECC_ELM_D] = sizeb_pri;
	}
	else if(key_type == HSM_KEY_TYPE_ECC_PAIR || key_type == HSM_KEY_TYPE_SM2_PAIR)
	{
		outkey->elem_size[HSM_ECC_ELM_D] = sizeb_pri;
	}
	else {
		outkey->elem_size[HSM_ECC_ELM_D] = 0;
	}

	cache_operation(TEE_CACHECLEAN, outkey->ecc_key_buf.data, data_size);

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
TEE_Result hsm_km_sym_keyobj_alloc(struct hsm_common_keyobj *key, uint32_t data_len, size_t size_bits, uint8_t have_info)
{
	uint16_t   size_byte = (uint16_t)(size_bits>>3);
	uint16_t   info_size = 0;

	if(size_byte == 0u || size_byte > HSM_KM_SYM_MAX_BYTES)
	{
		return TEE_ERROR_BAD_FORMAT;
	}
	if(data_len < size_byte) {
		EMSG("%s:%d,data_len invalid\n",__func__,__LINE__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (have_info == HSM_KM_INFO_CONTAINER)
	{
		info_size = (uint16_t)HSM_KM_INFO_SIZE;
	}

	return hsm_km_kbuf_alloc(&key->com_key_buf, (size_t)size_byte+info_size, HSM_MEM_TYPE_ZEROED);
}

TEE_Result hsm_km_sym_key_bin2bin(struct hsm_common_keyobj *outkey, uint8_t *key_data, uint32_t data_len, size_t size_bits)
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t    *data = NULL;
	uint16_t   size_byte = (uint16_t)(size_bits>>3);

	if (size_bits == 0u)
	{
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if(data_len < size_byte) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hsm_km_kbuf_alloc(&outkey->com_key_buf, size_byte, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		return res;
	}

	outkey->elem_size = size_byte;
	data = outkey->com_key_buf.data;
	memcpy(data, key_data, size_byte);
	cache_operation(TEE_CACHECLEAN, outkey->com_key_buf.data, size_byte);

	return res;
}

TEE_Result hsm_km_exenc_key_bin2bin(struct hsm_common_keyobj *outkey, uint8_t *key_data, uint32_t data_len)
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t    *data = NULL;

	res = hsm_km_kbuf_alloc(&outkey->com_key_buf, data_len, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	outkey->elem_size = data_len;
	data = outkey->com_key_buf.data;
	memcpy(data, key_data, data_len);
	cache_operation(TEE_CACHECLEAN, outkey->com_key_buf.data, data_len);

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
TEE_Result hsm_km_edx_keyobj_alloc(struct hsm_edx_keypair *key, uint32_t data_len, uint8_t key_type, uint8_t curve_type, uint8_t is_pub, uint8_t have_info)
{
	TEE_Result res = TEE_SUCCESS;
	uint16_t sizeb_pub = 0;
	uint16_t sizeb_pri = 0;
	uint16_t sizeb_all = 0;
	uint16_t info_size = 0;

	res = hsm_km_get_ecckey_size(key_type, curve_type, &sizeb_pub, &sizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	if (have_info == HSM_KM_INFO_CONTAINER)
	{
		info_size = (uint16_t)HSM_KM_INFO_SIZE;
	}

	if(is_pub) {
		sizeb_all = info_size + sizeb_pub;
	} else {
		sizeb_all = info_size + sizeb_pub + sizeb_pri;
	}

	if(data_len < sizeb_all) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return hsm_km_kbuf_alloc(&key->edx_key_buf, sizeb_all, HSM_MEM_TYPE_ZEROED);
}

TEE_Result hsm_km_edx_keypub_bin2bin(struct hsm_edx_keypair *outkey, uint8_t *key_data, uint32_t data_len, uint8_t key_type, uint8_t curve_type)
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t    *data = NULL;
	uint16_t   sizeb_pub;
	uint16_t   sizeb_pri;

	res = hsm_km_get_ecckey_size(key_type, curve_type, &sizeb_pub, &sizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}
	if(data_len < sizeb_pub) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = hsm_km_kbuf_alloc(&outkey->edx_key_buf, sizeb_pub, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	outkey->elem_size[HSM_EDX_ELM_PUB] = sizeb_pub;
	data = outkey->edx_key_buf.data;
	memcpy(data, key_data, sizeb_pub);
	cache_operation(TEE_CACHECLEAN, outkey->edx_key_buf.data, sizeb_pub);

	return res;
}

TEE_Result hsm_km_edx_keypair_bin2bin(struct hsm_edx_keypair *outkey, uint8_t *key_data, uint32_t data_len, uint8_t key_type, uint8_t curve_type)
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t    *data = NULL;
	uint16_t   sizeb_pub;
	uint16_t   sizeb_pri;
	uint16_t   sizeb_all;

	res = hsm_km_get_ecckey_size(key_type, curve_type, &sizeb_pub, &sizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
		return res;
	}

	sizeb_all = sizeb_pub + sizeb_pri;
	if(data_len < sizeb_pri)
	{
		EMSG("%s:%d,res=%d data_len %d sizeb_pri %d\n",__func__,__LINE__,res, data_len, sizeb_pri);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hsm_km_kbuf_alloc(&outkey->edx_key_buf, sizeb_all, HSM_MEM_TYPE_ZEROED);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
	{
		return res;
	}

	outkey->elem_size[HSM_EDX_ELM_PUB] = sizeb_pub;
	data = outkey->edx_key_buf.data;
	memset(data, (int)'a', sizeb_pub);

	outkey->elem_size[HSM_EDX_ELM_PRIV] = sizeb_pri;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	data = data + sizeb_pub;
	memcpy(data, key_data, sizeb_pri);

	cache_operation(TEE_CACHECLEAN, outkey->edx_key_buf.data, sizeb_all);

	return res;
}