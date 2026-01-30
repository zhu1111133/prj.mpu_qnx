/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */

/**
 * @file hsm_aead_drv.c
 *
 * @NO{S06E08C03I}
 * @ASIL{B}
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <initcall.h>
#include <tee_api_types.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <tee/tee_cryp_utl.h>

#include <hsm_crypto_drv.h>
#include <drvcrypt_authenc.h>
#include <hsm_crypto_ipc.h>

#include <hb_km_secure_key.h>
#include "hsm_ipc_service.h"

#define HSM_AEAD_DST_LENGTH (32)

/**
 * @struct hsm_aead_ctx
 * Define the aead hsm driver context
 * @NO{S06E08C03}
 */
struct hsm_aead_ctx {
	struct crypto_authenc_ctx aead_drv_ctx;	/**< aead ctx from OPTEE crypto core */
	Hsm_AlgoType	aead_algo;				/**< aead algorithm, used in HSM */
	uint32_t		auth_mode;
	size_t 			block_size;				/**< block size */
	uint32_t 		hsm_req_id;				/**< represent the operation process which is from HSM */
	uint8_t 		ccm_B0[16];

	uint32_t		encrypt;
	uint8_t 		last_block[16];
}__attribute__((aligned(4)));

static struct hsm_aead_ctx *to_hsm_aead_ctx(struct crypto_authenc_ctx *ctx)
{
	assert(ctx != NULL);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	return container_of(ctx, struct hsm_aead_ctx, aead_drv_ctx);
}

/**
 * @brief Allocate the HSM aead data context
 *
 * @param[out] ctx Caller context variable 
 * @param[in] algo Algorithm ID of the context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_aead_allocate(void **ctx, uint32_t algo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	struct hsm_aead_ctx *c = calloc(1, sizeof(*c));
	if (c == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	switch (algo) {
	case TEE_ALG_AES_CCM:
		c->aead_algo = HSM_ALGO_AES;
		c->auth_mode = HSM_AUTH_CIPHER_MODE_CCM;
		break;
	case TEE_ALG_AES_GCM:
		c->aead_algo = HSM_ALGO_AES;
		c->auth_mode = HSM_AUTH_CIPHER_MODE_GCM;
		break;
	case TEE_ALG_SM4_CCM:
		c->aead_algo = HSM_ALGO_SM4;
		c->auth_mode = HSM_AUTH_CIPHER_MODE_CCM;
		break;
	case TEE_ALG_SM4_GCM:
		c->aead_algo = HSM_ALGO_SM4;
		c->auth_mode = HSM_AUTH_CIPHER_MODE_GCM;
		break;
	default:
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(c);
		return TEE_ERROR_NOT_IMPLEMENTED;
	}

	if (tee_cipher_get_block_size(algo, &c->block_size)) {
		EMSG("fail to get algo 0x%x block size %ld", algo, c->block_size);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(c);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	c->hsm_req_id = HSM_INITIAL_REQ_ID;
	*ctx = &c->aead_drv_ctx;

	return TEE_SUCCESS;
}


/**
 * @brief Free HSM aead data context resource
 *
 * @param[in] ctx Caller context variable 
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_aead_free(void *ctx)
{
	struct hsm_aead_ctx *c = NULL;
	Hsm_MsgSrvType aead_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_AeadReq *aead_req = NULL;
	TEE_Result ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_aead_ctx(ctx);
	if (c == NULL) {
		return;
	}

	if (c->hsm_req_id != HSM_INITIAL_REQ_ID) {
		memset((void*)&aead_msg, 0, sizeof(Hsm_MsgSrvType));

		aead_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_AEAD;

		aead_req = &aead_msg.HsmSrv.CryptoReq.Srv.AeadReq;

		aead_req->ReqType = HSM_CRYPTO_REQUEST_DESTROY;
		aead_req->ReqId = c->hsm_req_id;
		aead_req->AeadAlgo = HSM_ALGO_AES;
		aead_req->AuthMode = HSM_AUTH_CIPHER_MODE_GCM;
		ret = hsm_crypto_ipc(&aead_msg, &reply_msg);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ret != TEE_SUCCESS) {
			EMSG("aead destroy ipc fail with code 0x%x", ret);
		}
	}

	memset(c, 0, sizeof(*c));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(c);
	c = NULL;

	return;
}

static void hsm_ccm_get_B0(uint8_t *nonce, uint8_t M_bytes, uint32_t L_bytes, uint32_t aad_bytes, uint32_t c_bytes, uint8_t B0[16])
{
	uint8_t *tmp;
	uint32_t c_bytes_big;

    //B0 flag
    B0[0] = 0;
    B0[0] |= (M_bytes - (uint8_t)2) / (uint8_t)2;
    B0[0] <<= 3;
    B0[0] |= (uint8_t)L_bytes - (uint8_t)1;

    if(0U != aad_bytes) {
        B0[0] |= (uint8_t)0x40;    //with aad flag
    }

    //B0 nonce
    if(nonce != (&(B0[1]))) {
        memcpy(&(B0[1]), nonce, (uint32_t)(15U - L_bytes));
        if(16U >= L_bytes) {
            memset(&(B0[16U - L_bytes]), 0, L_bytes);
        }
    }

    //B0 message byte length	
	c_bytes_big = TEE_U32_TO_BIG_ENDIAN(c_bytes);
	tmp = (uint8_t *)&c_bytes_big;

    if(L_bytes <= 4U) {
        memcpy(&(B0[16U - L_bytes]), &(tmp[4U - L_bytes]), L_bytes);
    } else {
        memcpy(&(B0[16-4]), tmp, 4);
    }
}

static TEE_Result hsm_aead_init_check_gcm(struct drvcrypt_authenc_init *dinit)
{
	size_t nonce_length;

	nonce_length = dinit->nonce.length;

	//gcm nonce length: 12
	if (nonce_length != 12U) {
		EMSG("hsm gcm unsupport iv len %ld, should be (12)", nonce_length);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

static TEE_Result hsm_aead_init_check_ccm(struct hsm_aead_ctx *c, struct drvcrypt_authenc_init *dinit, uint32_t L_bytes)
{
	size_t nonce_length;
	size_t tmp = 0;
	uint32_t len = 0;

	nonce_length = dinit->nonce.length;

	//ccm nonce length: 7-13
	if (nonce_length > 13U || nonce_length < 7U) {
		EMSG("hsm ccm unsupport iv len %ld, should be (7-13)", nonce_length);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	/* check ccm payloadlen < 256 L */
	tmp = dinit->payload_len;
	while(0U != tmp) {
		len++;
		tmp >>= 8;
	}
	
	if(len > L_bytes) {
		EMSG("ccm payload_len %ld shoule shorter than 256 L(%d)", dinit->payload_len, L_bytes);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	
	hsm_ccm_get_B0(dinit->nonce.data, (uint8_t)dinit->tag_len, L_bytes, 
					(uint32_t)dinit->aad_len, (uint32_t)dinit->payload_len, c->ccm_B0);

	return TEE_SUCCESS;
}

static TEE_Result hsm_aead_init_check(struct hsm_aead_ctx *c, struct drvcrypt_authenc_init *dinit)
{
	uint32_t L_bytes;

    if (dinit->aad_len > SZ_1K) {
		EMSG("aad length %ld cannot larger than 1k", dinit->aad_len);
        return TEE_ERROR_BAD_PARAMETERS;
    }

	if (dinit->key.data == NULL || dinit->key.length != HSM_KEY_ID_LENGTH) {	
		EMSG("bad key data, hsm only support key id");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	L_bytes = 15U - (uint32_t)dinit->nonce.length;

	if ((c->auth_mode == HSM_AUTH_CIPHER_MODE_CCM)) {
		return hsm_aead_init_check_ccm(c, dinit, L_bytes);
	} else {
		return hsm_aead_init_check_gcm(dinit);
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void hsm_aead_init_prepare(struct hsm_aead_ctx *c, Hsm_AeadReq *aead_req, struct drvcrypt_authenc_init *dinit)
{
	Hsm_AeadInit *InitReq = NULL;

	InitReq = &aead_req->Req.InitReq;

	aead_req->AeadAlgo = c->aead_algo;
	aead_req->AuthMode = c->auth_mode;
	aead_req->ReqType = HSM_CRYPTO_REQUEST_INIT;
	InitReq->EncryptDir = dinit->encrypt ? HSM_CIPHER_DIR_ENCRYPT : HSM_CIPHER_DIR_DECRYPT;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	InitReq->KeyId = (uint32_t)*((int64_t *)(void *)dinit->key.data);
	InitReq->KeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid(InitReq->KeyId);

	memcpy(InitReq->Iv, dinit->nonce.data, dinit->nonce.length);
	InitReq->IvLength = (uint32_t)dinit->nonce.length;

	InitReq->AadLength = (uint32_t)dinit->aad_len;
	InitReq->TagLength = (uint32_t)dinit->tag_len;
	InitReq->PayloadLength = (uint32_t)dinit->payload_len;

	return;
}

/**
 * @brief Initialization of the aead operation
 *
 * @param[in] dinit init context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_aead_init(struct drvcrypt_authenc_init *dinit)
{
	struct hsm_aead_ctx *c = NULL;
	Hsm_MsgSrvType aead_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_AeadReq *aead_req = NULL;
	TEE_Result ret;

	if (dinit == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_aead_ctx(dinit->ctx);

	ret = hsm_aead_init_check(c, dinit);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("aead init check fail");
		return ret;
	}

	memset((void*)&aead_msg, 0, sizeof(Hsm_MsgSrvType));

	aead_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_AEAD;
	aead_req = &aead_msg.HsmSrv.CryptoReq.Srv.AeadReq;

	hsm_aead_init_prepare(c, aead_req, dinit);

	ret = hsm_crypto_ipc(&aead_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("aead init ipc fail with code 0x%x", ret);
		return ret;
	}

	c->hsm_req_id = reply_msg->HsmId;

	return TEE_SUCCESS;
}

//to get B1 block(if aad exists), please make sure all parameters are valid
//caution: *aad_offset will be the necessary byte length of add head, to build B1 block
static void hsm_ccm_get_B1(uint8_t *aad, uint32_t aad_bytes, uint32_t *aad_offset, uint8_t out[16])
{
	uint8_t *tmp;
    uint32_t current_bytes, left_bytes;
	uint32_t aad_bytes_big;

	aad_bytes_big = TEE_U32_TO_BIG_ENDIAN(aad_bytes);
	tmp = (uint8_t *)&aad_bytes_big;

    if(aad_bytes < ((1U << 16U) - (1U << 8U))) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        memcpy(out, tmp + 2, 2);
        current_bytes = 2;
        left_bytes = 16 - 2;
    } else {
        out[0] = 0xFF;
        out[1] = 0xFE;
        memcpy(&(out[2]), tmp, 4);
        current_bytes = 6;
        left_bytes = 16 - 6;
    }

    if(aad_bytes <= left_bytes) {
        memcpy(&(out[current_bytes]), aad, aad_bytes);
        if (aad_bytes < left_bytes) {
        	memset(&(out[current_bytes + aad_bytes]), 0, (uint32_t)(left_bytes - aad_bytes));
        }
        *aad_offset = aad_bytes;
    } else {
        memcpy(&(out[current_bytes]), aad, left_bytes);
        *aad_offset = left_bytes;
    }
}

static void hsm_aead_aad_update_cache(Hsm_AeadUpdate *update_req, uint8_t *data, uint32_t len)
{
	update_req->AadPhyaddr = virt_to_phys(data);
	update_req->AadLength = len;
	
	cache_operation(TEE_CACHECLEAN, data, len);
}

static TEE_Result hsm_aead_update_ipc_request(struct hsm_aead_ctx *c, Hsm_MsgSrvType *req_msg)
{
	Hsm_CryptoReply *reply_msg = NULL;
	uint32_t reply_id;
	uint32_t req_id;
	TEE_Result ret;

	req_id = c->hsm_req_id;

	ret = hsm_crypto_ipc(req_msg, &reply_msg);
	reply_id = reply_msg->HsmId;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("aead update aad ipc fail with code 0x%x", ret);
		c->hsm_req_id = (reply_id == HSM_INITIAL_REQ_ID) ? HSM_INITIAL_REQ_ID : req_id;
		return ret;
	}

	if (req_id != reply_msg->HsmId) {
		EMSG("aead update aad req id check fail %d %d", req_id, reply_id);
		ret = TEE_ERROR_GENERIC;
	}

	return ret;
}

static TEE_Result hsm_aead_update_aad_ccm(struct hsm_aead_ctx *c, Hsm_MsgSrvType *msg, Hsm_AeadReq *req, struct drvcrypt_authenc_update_aad *dupdate)
{
	Hsm_AeadUpdate *update_req = NULL;
	uint8_t *B0_aad_data = NULL;
	uint32_t B0_aad_size;
	uint8_t *B0 = NULL;
	uint32_t B0_size;
	uint8_t *aad = NULL;
	uint32_t aad_length;
	uint32_t aad_offset;
	uint32_t tmp_len;
	TEE_Result ret;

	update_req = &req->Req.UpdateReq;

	aad = dupdate->aad.data;
	aad_length = (uint32_t)dupdate->aad.length;

	B0 = c->ccm_B0;
	B0_size = (uint32_t)sizeof(c->ccm_B0);

	if (aad_length == 0U) {
		hsm_aead_aad_update_cache(update_req, B0, B0_size);
	} else {
		//B0 + B1 + aad
		//block aligned
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		B0_aad_size = 32U + ROUNDUP(aad_length, c->block_size);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		B0_aad_data = calloc(1, B0_aad_size);
		if (B0_aad_data == NULL) {
			EMSG("ccm update aad malloc 0x%x size memory fail", B0_aad_size);
			return TEE_ERROR_OUT_OF_MEMORY;
		}

		memcpy(B0_aad_data, B0, 16); //B0,size 16

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		hsm_ccm_get_B1(aad, aad_length, &aad_offset, B0_aad_data + 16);//B1,size 16
		if(aad_offset < aad_length) {
			tmp_len = aad_length - aad_offset;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            memcpy(B0_aad_data + 32, aad + aad_offset, tmp_len);
		}

		hsm_aead_aad_update_cache(update_req, B0_aad_data, B0_aad_size);

	}

	ret = hsm_aead_update_ipc_request(c, msg);

	if (B0_aad_data != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(B0_aad_data);
		B0_aad_data = NULL;
	}

	return ret;
}

static TEE_Result hsm_aead_update_aad_gcm(struct hsm_aead_ctx *c, Hsm_MsgSrvType *msg, Hsm_AeadReq *req, struct drvcrypt_authenc_update_aad *dupdate)
{
	Hsm_AeadUpdate *update_req = NULL;
	uint8_t *aad = NULL;
	uint32_t aad_length;
	uint8_t *aligned_aad_data = NULL;
	uint32_t aligned_aad_size = 0;
	TEE_Result ret;

	update_req = &req->Req.UpdateReq;

	aad = dupdate->aad.data;
	aad_length = (uint32_t)dupdate->aad.length;

	/* aad data block aligned */
	if (aad_length % c->block_size) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		aligned_aad_size = ROUNDUP(aad_length, c->block_size);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		aligned_aad_data = calloc(1, aligned_aad_size);
		if (aligned_aad_data == NULL) {
			EMSG("gcm update aad malloc 0x%x size memory fail", aligned_aad_size);
			return TEE_ERROR_OUT_OF_MEMORY;
		}

		memcpy(aligned_aad_data, aad, aad_length);
		update_req->AadPhyaddr = virt_to_phys(aligned_aad_data);
		update_req->AadLength = aad_length;
		cache_operation(TEE_CACHECLEAN, aligned_aad_data, aligned_aad_size);
	} else {
		hsm_aead_aad_update_cache(update_req, aad, aad_length);
	}

	ret = hsm_aead_update_ipc_request(c, msg);

	if (aligned_aad_data != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(aligned_aad_data);
		aligned_aad_data = NULL;
	}
	return ret;
}

static TEE_Result hsm_aead_update_aad_r(struct hsm_aead_ctx *c, struct drvcrypt_authenc_update_aad *dupdate)
{
	Hsm_MsgSrvType aead_msg;
	Hsm_AeadReq *aead_req;
	uint32_t aead_mode;

	aead_mode = c->auth_mode;

	memset((void*)&aead_msg, 0, sizeof(Hsm_MsgSrvType));

	aead_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_AEAD;
	aead_req = &aead_msg.HsmSrv.CryptoReq.Srv.AeadReq;

	aead_req->AeadAlgo = c->aead_algo;
	aead_req->AuthMode = aead_mode;
	aead_req->ReqType = HSM_CRYPTO_REQUEST_AAD;
	aead_req->ReqId = c->hsm_req_id;

	if (aead_mode == HSM_AUTH_CIPHER_MODE_CCM) {
		return hsm_aead_update_aad_ccm(c, &aead_msg, aead_req, dupdate);
	} else {
		return hsm_aead_update_aad_gcm(c, &aead_msg, aead_req, dupdate);
	}
}

/**
 * @brief set authentication data, can be called muliple times
 *
 * @param[in] dupdate Operation context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_aead_update_aad(struct drvcrypt_authenc_update_aad *dupdate)
{
	struct hsm_aead_ctx *c = NULL;
	size_t aad_length;
	uint32_t aead_mode;
	TEE_Result ret;

	if (dupdate == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	aad_length = dupdate->aad.length;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_aead_ctx(dupdate->ctx);

	aead_mode = c->auth_mode;

	//gcm: aad = 0, do nothing
	if (aead_mode == HSM_AUTH_CIPHER_MODE_GCM && aad_length == 0U) {
		return TEE_SUCCESS;
	}

	ret = hsm_aead_update_aad_r(c, dupdate);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("aead update aad fail with code 0x%x", ret);
		return ret;
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hsm_aead_update_payload_process(struct hsm_aead_ctx *c, Hsm_MsgSrvType *aead_msg, struct drvcrypt_authenc_update_payload *d)
{
	TEE_Result ret;
	Hsm_AeadReq *aead_req = NULL;
	Hsm_AeadUpdate *update_req = NULL;
	uint8_t *aligned_src = NULL;
	uint8_t *src;
	uint32_t src_len;
	uint64_t src_addr;
	void *payload_tmp = NULL;
#ifdef DDR_CACHE_COHERENCY
	uint8_t cache_flag = 0;
#endif /* DDR_CACHE_COHERENCY */

	aead_req = &aead_msg->HsmSrv.CryptoReq.Srv.AeadReq;
	update_req = &aead_req->Req.UpdateReq;

	aead_req->AeadAlgo = c->aead_algo;
	aead_req->AuthMode = c->auth_mode;
	aead_req->ReqType = HSM_CRYPTO_REQUEST_UPDATE;
	aead_req->ReqId = c->hsm_req_id;

	src = d->src.data;
	src_len = (uint32_t)d->src.length;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	src_addr = (uint64_t)d->src.data;

	if (src_addr % 4U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		aligned_src = calloc(1, src_len);
		if (aligned_src == NULL) {
			EMSG("aead update payload alloc len %d fail", src_len);
			return TEE_ERROR_OUT_OF_MEMORY;
		}

		memcpy(aligned_src, src, src_len);
	} else {
		aligned_src = src;
	}

#ifdef DDR_CACHE_COHERENCY
	if ((0 == ((uintptr_t)d->dst.data & 0x3F)) && (0 == d->dst.length % DDR_CACHE_COHERENCY_SIZE)) {
		payload_tmp = d->dst.data;
	} else {
		payload_tmp = hsm_mem_alloc(d->dst.length, HSM_MEM_TYPE_ALIGN | HSM_MEM_TYPE_ZEROED);
		if (NULL == payload_tmp) {
			ret = TEE_ERROR_OUT_OF_MEMORY;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		memcpy(payload_tmp, d->dst.data, d->dst.length);
		cache_flag = 1;
	}
#else
	payload_tmp = d->dst.data;
#endif /* DDR_CACHE_COHERENCY */

	update_req->SrcPhyaddr = virt_to_phys(aligned_src);
	update_req->SrcLength = src_len;
	update_req->DstPhyaddr = virt_to_phys(payload_tmp);
	update_req->DstLength = (uint32_t)d->dst.length;

	ret = hsm_mem_check_dma_addr(update_req->SrcPhyaddr, update_req->DstPhyaddr);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	cache_operation(TEE_CACHECLEAN, aligned_src, src_len);
	cache_operation(TEE_CACHEFLUSH, payload_tmp, d->dst.length);

	ret = hsm_aead_update_ipc_request(c, aead_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("aead update payload fail with code 0x%x", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	cache_operation(TEE_CACHEINVALIDATE, payload_tmp, d->dst.length);
#ifdef DDR_CACHE_COHERENCY
	if (cache_flag) {
		memcpy(d->dst.data, payload_tmp, d->dst.length);
	}
#endif /* DDR_CACHE_COHERENCY */


err:
#ifdef DDR_CACHE_COHERENCY
	if (NULL != payload_tmp && 1 == cache_flag) {
		hsm_mem_free(payload_tmp);
	}
#endif /* DDR_CACHE_COHERENCY */
	if (src_addr % 4U) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(aligned_src);
	}

	return ret;
}


/**
 * @brief set encrypt/decrypt data, can be called muliple times
 *
 * @param[in] d Operation context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_aead_update_payload(struct drvcrypt_authenc_update_payload *d)
{
	struct hsm_aead_ctx *c = NULL;
	Hsm_MsgSrvType aead_msg;

	if (d == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_aead_ctx(d->ctx);

	if (d->src.length % c->block_size) {
		EMSG("aead update data size %ld must be block size aligned", d->src.length);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memset((void*)&aead_msg, 0, sizeof(Hsm_MsgSrvType));

	aead_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_AEAD;

	return hsm_aead_update_payload_process(c, &aead_msg, d);
}

static TEE_Result hsm_aead_final_update_check(struct hsm_aead_ctx *ctx, struct drvcrypt_authenc_final *dfinal,
												Hsm_MsgSrvType *req_msg)
{
	if (ctx == NULL || dfinal == NULL || req_msg == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (dfinal->src.length > 16U) {
		EMSG("aead last update length %ld is larger than 16, please update first", dfinal->src.length);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	if (dfinal->dst.length < dfinal->src.length) {
		EMSG("aead last update dst length %ld is shorter than src length %ld", dfinal->dst.length, dfinal->src.length);
		dfinal->dst.length = dfinal->src.length;
		return TEE_ERROR_SHORT_BUFFER;
	}

	return TEE_SUCCESS;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void hsm_aead_final_update_prepare(struct hsm_aead_ctx *ctx, Hsm_AeadReq *aead_req,
													struct drvcrypt_authenc_final *dfinal, uint8_t *last_dst, uint32_t last_dst_len)
{
	Hsm_AeadUpdate *final_req = NULL;
	uint8_t *src;
	uint32_t src_len;

	aead_req->AeadAlgo = ctx->aead_algo;
	aead_req->AuthMode = ctx->auth_mode;
	aead_req->ReqType = HSM_CRYPTO_REQUEST_FINAL;
	aead_req->ReqId = ctx->hsm_req_id;

	final_req = &aead_req->Req.FinalReq;

	src = dfinal->src.data;
	src_len = (uint32_t)dfinal->src.length;

	if (src_len) {
		memcpy(ctx->last_block, src, src_len);

		final_req->SrcPhyaddr = virt_to_phys(ctx->last_block);
		final_req->SrcLength = src_len;
		cache_operation(TEE_CACHECLEAN, ctx->last_block, sizeof(ctx->last_block));
		
		final_req->DstPhyaddr = virt_to_phys(last_dst);;
		final_req->DstLength = last_dst_len;
		cache_operation(TEE_CACHEFLUSH, last_dst, last_dst_len);
	}
}

static TEE_Result hsm_aead_final_update(struct hsm_aead_ctx *ctx, struct drvcrypt_authenc_final *dfinal,
												Hsm_MsgSrvType *req_msg)
{
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_AeadReq *aead_req = NULL;
#ifdef DDR_CACHE_COHERENCY
	uint8_t last_dst[2 * HSM_AEAD_DST_LENGTH] __attribute__((aligned(DDR_CACHE_COHERENCY_SIZE)));
#else
	uint8_t last_dst[HSM_AEAD_DST_LENGTH];
#endif /* DDR_CACHE_COHERENCY */
	uint32_t last_dst_len;
	uint32_t src_len;
	uint8_t *dst;
	uint8_t *tag;
	size_t tag_len;
	TEE_Result ret;
	uint32_t reply_id = HSM_INITIAL_REQ_ID - 1U;
	uint32_t req_id;

	ret = hsm_aead_final_update_check(ctx, dfinal, req_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		return ret;
	}

	src_len = (uint32_t)dfinal->src.length;
	dst = dfinal->dst.data;

	req_msg->HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_AEAD;
	
	aead_req = &req_msg->HsmSrv.CryptoReq.Srv.AeadReq;

	last_dst_len = HSM_AEAD_DST_LENGTH;

	hsm_aead_final_update_prepare(ctx, aead_req, dfinal, last_dst, last_dst_len);

	req_id = ctx->hsm_req_id;

	ret = hsm_crypto_ipc(req_msg, &reply_msg);
	if (reply_msg != NULL) {
		reply_id = reply_msg->HsmId;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("aead encrypt final ipc fail with code 0x%x", ret);
		ctx->hsm_req_id = (reply_id == HSM_INITIAL_REQ_ID) ? HSM_INITIAL_REQ_ID : req_id;
		return ret;
	}

	ctx->hsm_req_id = HSM_INITIAL_REQ_ID;

	cache_operation(TEE_CACHEINVALIDATE, last_dst, last_dst_len);

	if (ctx->encrypt) {
		tag = dfinal->tag.data;
		tag_len = dfinal->tag.length;
#ifdef DDR_CACHE_COHERENCY
		cache_operation(TEE_CACHEINVALIDATE, reply_msg->Out, tag_len);
#endif /* DDR_CACHE_COHERENCY */
		memcpy(tag, reply_msg->Out, tag_len);
	}

	memcpy(dst, last_dst, src_len);
	dfinal->dst.length = src_len;

	return TEE_SUCCESS;
}

/**
 * @brief  complete the encrypt operation and compute the tag
 *
 * @param[in] dfinal Operation update context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_aead_enc_final(struct drvcrypt_authenc_final *dfinal)
{
	struct hsm_aead_ctx *c = NULL;
	Hsm_MsgSrvType aead_msg;
	Hsm_AeadUpdate *final_req = NULL;
	size_t tag_length;
	TEE_Result ret;

	if (dfinal == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_aead_ctx(dfinal->ctx);

	c->encrypt = 1U;
	tag_length = dfinal->tag.length;

	if (tag_length > HSM_MAX_TAG_LENGTH) {
		EMSG("tag length %ld error", tag_length);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memset((void*)&aead_msg, 0, sizeof(Hsm_MsgSrvType));

	final_req = &aead_msg.HsmSrv.CryptoReq.Srv.AeadReq.Req.FinalReq;
	final_req->EncryptDir = HSM_CIPHER_DIR_ENCRYPT;
	final_req->TagLength = (uint32_t)tag_length;

	ret = hsm_aead_final_update(c, dfinal, &aead_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("aead encrypt final update fail with code 0x%x", ret);
		return ret;
	}

	return TEE_SUCCESS;
}


/**
 * @brief  complete the decrypt operation and compute the tag
 *
 * @param[in] dfinal Operation update context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_aead_dec_final(struct drvcrypt_authenc_final *dfinal)
{
	struct hsm_aead_ctx *c = NULL;
	Hsm_MsgSrvType aead_msg;
	Hsm_AeadUpdate *final_req = NULL;
	size_t tag_length;
	TEE_Result ret;

	if (dfinal == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = to_hsm_aead_ctx(dfinal->ctx);

	c->encrypt = 0U;
	tag_length = dfinal->tag.length;

	if (tag_length > HSM_MAX_TAG_LENGTH) {
		EMSG("tag length %ld error", tag_length);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memset((void*)&aead_msg, 0, sizeof(Hsm_MsgSrvType));

	final_req = &aead_msg.HsmSrv.CryptoReq.Srv.AeadReq.Req.FinalReq;

	final_req->EncryptDir = HSM_CIPHER_DIR_DECRYPT;
	memcpy(final_req->Tag, dfinal->tag.data, tag_length);
	final_req->TagLength = (uint32_t)tag_length;

	ret = hsm_aead_final_update(c, dfinal, &aead_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("aead decrypt final update fail with code 0x%x", ret);
		return ret;
	}

	return ret;
}


static void hsm_aead_final(void *ctx __unused)
{
	//nothing to do
	return;
}

/**
 * @brief copy the aead hsm context
 *
 * @param[out] dst_ctx dest context memcpy
 * @param[in]	src_ctx source context memcpy
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_aead_copy_state(void *dst_ctx, void *src_ctx)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hsm_aead_ctx *src = to_hsm_aead_ctx(src_ctx);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hsm_aead_ctx *dst = to_hsm_aead_ctx(dst_ctx);

	memcpy(dst, src, sizeof(*dst));
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct drvcrypt_authenc hsm_driver_authenc = {
	.alloc_ctx = hsm_aead_allocate,
	.free_ctx = hsm_aead_free,
	.init = hsm_aead_init,
	.update_aad = hsm_aead_update_aad,
	.update_payload = hsm_aead_update_payload,
	.enc_final = hsm_aead_enc_final,
	.dec_final = hsm_aead_dec_final,
	.final = hsm_aead_final,
	.copy_state = hsm_aead_copy_state,
};

static TEE_Result hsm_register_authenc(void)
{
	return drvcrypt_register_authenc(&hsm_driver_authenc);
}

driver_init_late(hsm_register_authenc);
