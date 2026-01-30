/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */

/**
 * @file hsm_akcipher_internal.c
 *
 * @NO{S06E08C02I}
 * @ASIL{B}
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <tee_api_types.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <arm.h>

#include <tee_api_types.h>

#include "hsm_key_manager.h"
#include "hb_km_secure_key.h"
#include "hsm_km_drv.h"
#include "hsm_ipc_service.h"

#include <hsm_crypto_drv.h>
#include <drvcrypt_acipher.h>

#include <hsm_crypto_ipc.h>
#include "hsm_akcipher_internal.h"

#include <hb_km_secure_key.h>

TEE_Result hsm_akcipher_encrypt(Hsm_MsgSrvType *enc_msg, uint8_t *src, size_t src_len,
					  					uint8_t *dest, size_t *dest_len)
{
	TEE_Result ret = TEE_ERROR_GENERIC;
	Hsm_AcipherReq *enc_req;
	Hsm_CryptoReply *reply_msg = NULL;
	paddr_t src_phys = 0;
	paddr_t dst_phys = 0;
	uint8_t *dest_tmp = NULL;
#ifdef DDR_CACHE_COHERENCY
	uint8_t cache_flag = 0;
#endif /* DDR_CACHE_COHERENCY */

	if (enc_msg == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

#ifdef DDR_CACHE_COHERENCY
	if (0 == ((uintptr_t)dest & 0x3F) && (0 == *dest_len % DDR_CACHE_COHERENCY_SIZE)) {
		dest_tmp = dest;
	} else {
		dest_tmp = hsm_mem_alloc(*dest_len, HSM_MEM_TYPE_ALIGN | HSM_MEM_TYPE_ZEROED);
		if (NULL == dest_tmp) {
			return TEE_ERROR_OUT_OF_MEMORY;
		}
		memcpy(dest_tmp, dest, *dest_len);
		cache_flag = 1;
	}
#else
	dest_tmp = dest;
#endif /* DDR_CACHE_COHERENCY */

	enc_msg->HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_ASYM_ENC;
	enc_req = &enc_msg->HsmSrv.CryptoReq.Srv.AcipherReq;

	src_phys = virt_to_phys((void *)src);
	dst_phys = virt_to_phys(dest_tmp);

	enc_req->SrcPhyaddr = src_phys;
	enc_req->SrcLength = (uint32_t)src_len;

	enc_req->DstPhyaddr = dst_phys;
	enc_req->DstLength = (uint32_t)*dest_len;

	cache_operation(TEE_CACHECLEAN, (void *)src, src_len);
	cache_operation(TEE_CACHEFLUSH, dest_tmp, *dest_len);

	enc_req->KeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid(enc_req->KeyId);

	ret = hsm_crypto_ipc(enc_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("algo %d encrypt ipc fail with code 0x%x", enc_req->AcipherAlgo, ret);
#ifdef DDR_CACHE_COHERENCY
		if (cache_flag) {
			hsm_mem_free(dest_tmp);
		}
#endif /* DDR_CACHE_COHERENCY */
		return ret;
	}

	cache_operation(TEE_CACHEINVALIDATE, dest_tmp, *dest_len);

	*dest_len = reply_msg->OutLen;

#ifdef DDR_CACHE_COHERENCY
	if (cache_flag) {
		memcpy(dest, dest_tmp, *dest_len);
		hsm_mem_free(dest_tmp);
	}
#endif /* DDR_CACHE_COHERENCY */

	return TEE_SUCCESS;
}

TEE_Result hsm_akcipher_decrypt(Hsm_MsgSrvType *dec_msg, uint8_t *src, size_t src_len,
					  					uint8_t *dest, size_t *dest_len)
{
	TEE_Result ret = TEE_ERROR_GENERIC;
	Hsm_AcipherReq *dec_req;
	Hsm_CryptoReply *reply_msg = NULL;
	paddr_t src_phys = 0;
	paddr_t dst_phys = 0;
	uint8_t *dest_tmp = NULL;
#ifdef DDR_CACHE_COHERENCY
	uint8_t cache_flag = 0;
#endif /* DDR_CACHE_COHERENCY */

	if (dec_msg == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

#ifdef DDR_CACHE_COHERENCY
	if ((0 == ((uintptr_t)dest & 0x3F)) && (0 == *dest_len % DDR_CACHE_COHERENCY_SIZE)) {
		dest_tmp = dest;
	} else {
		dest_tmp = hsm_mem_alloc(*dest_len, HSM_MEM_TYPE_ALIGN | HSM_MEM_TYPE_ZEROED);
		if (NULL == dest_tmp) {
			return TEE_ERROR_OUT_OF_MEMORY;
		}
		memcpy(dest_tmp, dest, *dest_len);
		cache_flag = 1;
	}
#else
	dest_tmp = dest;
#endif /* DDR_CACHE_COHERENCY */

	dec_msg->HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_ASYM_ENC;

	dec_req = &dec_msg->HsmSrv.CryptoReq.Srv.AcipherReq;

	src_phys = virt_to_phys((void *)src);
	dst_phys = virt_to_phys(dest_tmp);

	dec_req->SrcPhyaddr = src_phys;
	dec_req->SrcLength = (uint32_t)src_len;

	dec_req->DstPhyaddr = dst_phys;
	dec_req->DstLength = (uint32_t)*dest_len;

	dec_req->KeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid(dec_req->KeyId);

	cache_operation(TEE_CACHECLEAN, (void *)src, src_len);
	cache_operation(TEE_CACHEFLUSH, dest_tmp, *dest_len);

	ret = hsm_crypto_ipc(dec_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("algo %d encrypt ipc fail with code 0x%x", dec_req->AcipherAlgo, ret);
#ifdef DDR_CACHE_COHERENCY
		if (cache_flag) {
			hsm_mem_free(dest_tmp);
		}
#endif /* DDR_CACHE_COHERENCY */
		return ret;
	}

	cache_operation(TEE_CACHEINVALIDATE, dest_tmp, *dest_len);

	*dest_len = reply_msg->OutLen;

#ifdef DDR_CACHE_COHERENCY
	if (cache_flag) {
		memcpy(dest, dest_tmp, *dest_len);
		hsm_mem_free(dest_tmp);
	}
#endif /* DDR_CACHE_COHERENCY */

	return TEE_SUCCESS;
}

TEE_Result hsm_akcipher_sign(Hsm_MsgSrvType *sign_msg, uint8_t *msg, size_t msg_len,
					  				uint8_t *sig, size_t *sig_len)
{
	TEE_Result ret = TEE_ERROR_GENERIC;
	Hsm_SignReq *sign_req;
	Hsm_CryptoReply *reply_msg = NULL;
	paddr_t data_phys = 0;
	paddr_t sign_phys = 0;
	uint8_t *sig_tmp = NULL;
#ifdef DDR_CACHE_COHERENCY
	uint8_t cache_flag = 0;
#endif /* DDR_CACHE_COHERENCY */

	if (sign_msg == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

#ifdef DDR_CACHE_COHERENCY
	if ((0 == ((uintptr_t)sig & 0x3F)) && (0 == *sig_len % DDR_CACHE_COHERENCY_SIZE)) {
		sig_tmp = sig;
	} else {
		sig_tmp = hsm_mem_alloc(*sig_len, HSM_MEM_TYPE_ALIGN | HSM_MEM_TYPE_ZEROED);
		if (NULL == sig_tmp) {
			return TEE_ERROR_OUT_OF_MEMORY;
		}
		memcpy(sig_tmp, sig, *sig_len);
		cache_flag = 1;
	}
#else
	sig_tmp = sig;
#endif /* DDR_CACHE_COHERENCY */

	sign_msg->HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_SIGN;

	sign_req = &sign_msg->HsmSrv.CryptoReq.Srv.SignReq;
		
	data_phys = virt_to_phys((void *)msg);
	sign_phys = virt_to_phys((void *)sig_tmp);
		
	sign_req->DataPhyaddr = data_phys;
	sign_req->DataLength = (uint32_t)msg_len;

	sign_req->SignaturePhyaddr = sign_phys;
	sign_req->SignatureLength = (uint32_t)*sig_len;

	sign_req->KeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid(sign_req->KeyId);

	cache_operation(TEE_CACHECLEAN, (void *)msg, msg_len);
	cache_operation(TEE_CACHEFLUSH, sig_tmp, *sig_len);

	ret = hsm_crypto_ipc(sign_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("algo %d sign ipc fail with code 0x%x", sign_req->SignAlgo, ret);
#ifdef DDR_CACHE_COHERENCY
		if (cache_flag) {
			hsm_mem_free(sig_tmp);
		}
#endif /* DDR_CACHE_COHERENCY */
		return ret;
	}

	cache_operation(TEE_CACHEINVALIDATE, sig_tmp, *sig_len);
	*sig_len = reply_msg->OutLen;

#ifdef DDR_CACHE_COHERENCY
	if (cache_flag) {
		memcpy(sig, sig_tmp, *sig_len);
		hsm_mem_free(sig_tmp);
	}
#endif /* DDR_CACHE_COHERENCY */

	return TEE_SUCCESS;
}

TEE_Result hsm_akcipher_verify(Hsm_MsgSrvType *verify_msg, uint8_t *msg, size_t msg_len,
					  				uint8_t *sig, size_t sig_len)
{
	TEE_Result ret = TEE_ERROR_GENERIC;
	Hsm_SignReq *verify_req;
	Hsm_CryptoReply *reply_msg = NULL;
	paddr_t data_phys = 0;
	paddr_t sign_phys = 0;
	uint8_t *sig_tmp = NULL;
#ifdef DDR_CACHE_COHERENCY
	uint8_t cache_flag = 0;
#endif /* DDR_CACHE_COHERENCY */

	if (verify_msg == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

#ifdef DDR_CACHE_COHERENCY
	if ((0 == ((uintptr_t)sig & 0x3F)) && (0 == sig_len % DDR_CACHE_COHERENCY_SIZE)) {
		sig_tmp = sig;
	} else {
		sig_tmp = hsm_mem_alloc(sig_len, HSM_MEM_TYPE_ALIGN | HSM_MEM_TYPE_ZEROED);
		if (NULL == sig_tmp) {
			return TEE_ERROR_OUT_OF_MEMORY;
		}
		memcpy(sig_tmp, sig, sig_len);
		cache_flag = 1;
	}
#else
	sig_tmp = sig;
#endif /* DDR_CACHE_COHERENCY */

	verify_msg->HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_SIGN;

	verify_req = &verify_msg->HsmSrv.CryptoReq.Srv.SignReq;

	data_phys = virt_to_phys((void *)msg);
	sign_phys = virt_to_phys((void *)sig_tmp);
		
	verify_req->DataPhyaddr = data_phys;
	verify_req->DataLength = (uint32_t)msg_len;

	verify_req->SignaturePhyaddr = sign_phys;
	verify_req->SignatureLength = (uint32_t)sig_len;

	verify_req->KeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid(verify_req->KeyId);

	cache_operation(TEE_CACHECLEAN, (void *)msg, msg_len);
	cache_operation(TEE_CACHECLEAN, (void *)sig_tmp, sig_len);

	ret = hsm_crypto_ipc(verify_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("algo %d verify ipc fail with code 0x%x", verify_req->SignAlgo, ret);
#ifdef DDR_CACHE_COHERENCY
		if (cache_flag) {
			hsm_mem_free(sig_tmp);
		}
#endif /* DDR_CACHE_COHERENCY */
		return TEE_ERROR_GENERIC;
	}

#ifdef DDR_CACHE_COHERENCY
	if (cache_flag) {
		memcpy(sig, sig_tmp, sig_len);
		hsm_mem_free(sig_tmp);
	}
#endif /* DDR_CACHE_COHERENCY */

	return TEE_SUCCESS;
}

static TEE_Result get_unique_key_description(char key_desc[32])
{
	int number_len;
	short int pos = thread_get_id();
	uint64_t cntpct = barrier_read_counter_timer();

	number_len = snprintf(key_desc, 31, "%ld-%d", cntpct, pos);
	if (number_len < 0) {
		EMSG("snprintf key description fail");
		return TEE_ERROR_BAD_FORMAT;
	}

	key_desc[31] = '\0';

	return TEE_SUCCESS;
}

TEE_Result hsm_add_share_secret_keyid(int64_t key_id, uint32_t key_bit_len, int64_t *optee_key_id)
{
	char key_desc[32] = { 0 };
	TEE_Result ret;

	ret = get_unique_key_description(key_desc);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("get unique key description fail 0x%x", ret);
		return ret;
	}

	return hobot_km_add_key_entry(key_id, (uint8_t *)key_desc, key_bit_len, TEE_TYPE_GENERIC_SECRET, HSM_CORE_TYPE_MAIN_A78, optee_key_id);
}

static TEE_Result optee_add_share_secret_keyid(struct hsm_key_obj *key_obj, int64_t key_id, uint32_t key_bit_len, int64_t *optee_key_id)
{
	char key_desc[32] = { 0 };
	TEE_Result ret;

	ret = get_unique_key_description(key_desc);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("get unique key description fail 0x%x", ret);
		return ret;
	}

	return hobot_km_add_key_entry_full(key_id, (uint8_t *)key_desc, key_bit_len, TEE_TYPE_GENERIC_SECRET, HSM_CORE_TYPE_MAIN_A78, optee_key_id, 1, key_obj);
}

static TEE_Result crypto_invalid_share_secret_keyid(struct hsm_km_param *key_param, uint32_t to_hsm, int64_t keyid)
{
	TEE_Result ret;
	
	key_param->key_type = TEE_TYPE_GENERIC_SECRET;
	key_param->pdesc->srv.revoke_req.key_id = keyid;

	if (to_hsm) {
		key_param->key_workspace = 0;
	} else {
		key_param->key_workspace = 1;
	}

	ret = hsm_km_key_revoke(key_param);
	if (ret) {
		EMSG("revoke share secret keyid 0x%lx fail 0x%x", keyid, ret);
	}

	return ret;
}

TEE_Result crypto_import_share_secret(uint32_t to_hsm, uint8_t *keydata, uint32_t keylen, int64_t *keyid)
{
	struct hsm_km_param import_param;
	hb_key_import_req *import_req;
	struct hsm_key_obj  key_obj = {0};
	hb_key_desc p_desc;
	int64_t import_keyid = 0;
    TEE_Result ret;

	if (keydata == NULL || keyid == NULL) {
		EMSG("hsm import share secret check param fail");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	import_param.part_id = HSM_CORE_TYPE_MAIN_A78;
	import_param.data_addr = keydata;
	import_param.data_len = keylen;
	import_param.key_obj = &key_obj;
	import_param.pdesc = &p_desc;

	import_param.pdesc->magic = HB_KM_HEAD_MAGIC;
	import_req = &import_param.pdesc->srv.import_req;
	import_req->key_data_addr = keydata;
	import_req->key_data_len = keylen;
	import_req->key_type = TEE_TYPE_GENERIC_SECRET;
	import_req->key_bit_len = keylen << 3;
	import_req->key_perm.key_flags = HB_KF_FUNC_DERIVE | HB_KF_ACCESS_EXPORTABLE;

	if (to_hsm) {
		import_req->key_workspace = 0;
	} else {
		import_req->key_workspace = 1;
	}

	ret = hsm_km_key_import(&import_param);
	if (ret) {
		EMSG("import share secret fail with code 0x%x", ret);
		return ret;
	}

	import_keyid = (int64_t)import_param.key_id_target[0];

	if (to_hsm) {
		ret = hsm_add_share_secret_keyid(import_keyid, keylen << 3, &import_keyid);
	} else {
		ret = optee_add_share_secret_keyid(&key_obj, import_keyid, keylen << 3, &import_keyid);
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("add secret key fail with code 0x%x", ret);
		(void)crypto_invalid_share_secret_keyid(&import_param, to_hsm, import_keyid);
		return ret;
	}

	*keyid = import_keyid;

    return ret;
}

