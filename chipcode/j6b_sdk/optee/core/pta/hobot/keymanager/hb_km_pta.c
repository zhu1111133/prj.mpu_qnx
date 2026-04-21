// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2018-2019, Linaro Limited
 * Copyright (c) 2020, Arm Limited.
 * Copyright (c) 2020, Open Mobile Platform LLC
 */
/**
 * @file hb_km_pta.c
 *
 * @NO{S06E05C01}
 * @ASIL{B}
 */

#include <string.h>
#include <malloc.h>
#include <tee_api.h>
#include <stdlib.h>
#include <utee_syscalls.h>
#include <tee_api_types.h>
#include <tee/tee_obj.h>
#include <tee/tee_cryp_pbkdf2.h>
#include <crypto/crypto.h>
#include <crypto/crypto_impl.h>
#include <utee_defines.h>
#include <kernel/mutex.h>
#include <kernel/pseudo_ta.h>
#include <kernel/user_ta.h>
#include "mbedtls/pk.h"
#include "hsm_key_manager.h"
#include "hsm_ipc_service.h"
#include "hsm_interface.h"
#include "hb_km_pta.h"
#include "hb_km_secure_key.h"
#include "hsm_km_drv.h"

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define PRIV_MASK 0x01000000u
#define MAX_KEYID_SLOT 200u
/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
static struct hobot_km_ctx g_ctx;
static struct hobot_km_kek g_kek = { 0 };
static struct hobot_km_entry *hobot_km_keyid_list[MAX_KEYID_SLOT];

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int sha256_nolock(unsigned char *payload, unsigned int payload_len, unsigned char *outbuf);

static TEE_Result hb_km_check_448_type(uint32_t key_type)
{
	uint32_t RetVal = TEE_SUCCESS;

	switch(key_type) {
		case TEE_TYPE_X448_KEYPAIR:
		case TEE_TYPE_X448_PUBLIC_KEY:
		case TEE_TYPE_ED448_KEYPAIR:
		case TEE_TYPE_ED448_PUBLIC_KEY:
			RetVal = TEE_SUCCESS;
			break;

		default:
			RetVal = TEE_ERROR_BAD_PARAMETERS;
	}
	return RetVal;
}

static TEE_Result set_new_optee_keyid(struct hobot_km_entry *entry)
{
	TEE_Result res = TEE_ERROR_STORAGE_NO_SPACE;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (hb_km_check_448_type(entry->key_type)  == TEE_SUCCESS || entry->key_workspace == 1) {
		entry->optee_key_id = entry->hsm_key_id;
		res = TEE_SUCCESS;
	} else {
		mutex_lock(&g_ctx.keylist_mutex);
		for (uint32_t i = 0; i < MAX_KEYID_SLOT; ++i) {
			if (hobot_km_keyid_list[i] == NULL) {
				hobot_km_keyid_list[i] = entry;
				entry->optee_key_id = (int64_t)i + (int64_t)MAX_KEYID_SLOT;
				res = TEE_SUCCESS;
				break;
			}
		}
		mutex_unlock(&g_ctx.keylist_mutex);
	}

	return res;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief destroy hobot_km_entry
 *
 * @param[in] head: list of hobot_km_entry
 * @param[in] entry: hobot_km_entry to be deleted
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void hobot_km_key_destroy(struct hobot_km_ctx_head *head,struct hobot_km_entry *entry)
{
	if (entry == NULL) {
		return;
	}
	if(entry->key_data != NULL){
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(entry->key_data);
		entry->key_data = NULL;
	}

	TAILQ_REMOVE(head, entry, link);

	if(entry != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(entry);
		entry = NULL;
	}
}
/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief get hobot_km_entry
 *
 * @param[in] ctx: g_ctx
 * @param[in] key_handle: key id
 *
 * @return hobot_km_entry: success; NULL: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct hobot_km_entry *hobot_km_get_entry(struct hobot_km_ctx *ctx, uint32_t key_handle)
{
	struct hobot_km_entry *var, *next, *res = NULL;
	mutex_lock(&ctx->key_mutex);
	TAILQ_FOREACH_SAFE(var, &ctx->key_ctxes, link, next) {
		if (var->optee_key_id == (int64_t)key_handle) {
			if (var->optee_key_id != (int64_t)g_ctx.kek.key_id)
				res = var;
			break;
		}
	}
	mutex_unlock(&ctx->key_mutex);
	return res;
}
/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief clear all keys of a partition
 *
 * @param[in] ctx: partition id
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_clear_part(uint32_t part_type)
{
	TEE_Result res;
	struct hobot_km_entry *entry, *entry_next;
	struct hsm_km_param hsm_param;
	hb_key_desc keydesc;

	mutex_lock(&g_ctx.key_mutex);
	TAILQ_FOREACH_SAFE(entry, &g_ctx.key_ctxes, link, entry_next) {
		if (entry->part_id == part_type) {
			hsm_param.key_obj = &entry->key_obj;
			hsm_param.key_type = entry->key_type;
			hsm_param.key_workspace = entry->key_workspace;
			hsm_param.part_id = part_type;
			hsm_param.session_ptr = &g_ctx;
			keydesc.srv.revoke_req.key_id = entry->hsm_key_id;
			hsm_param.pdesc = &keydesc;
			keydesc.magic = HB_KM_HEAD_MAGIC;
			res = hsm_km_key_revoke(&hsm_param);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s: hsm_km_key_revoke fail(0x%x)\n", __func__, res);
				continue;
			}
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (hb_km_check_448_type(entry->key_type) != TEE_SUCCESS && entry->key_workspace == 0) {
				mutex_lock(&g_ctx.keylist_mutex);
				hobot_km_keyid_list[(uint32_t)entry->optee_key_id - MAX_KEYID_SLOT] = NULL;
				mutex_unlock(&g_ctx.keylist_mutex);
			}
			hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
		}
	}
	mutex_unlock(&g_ctx.key_mutex);

	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief hash digest
 *
 * @param[in] payload: src addr of message data
 * @param[in] payload_len: length of message data
 * @param[out] outbuf: dst addr of digest data 
 * @param[out] out_len: length of digest data
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_sha256(uint8_t *payload, uint32_t payload_len,
									uint8_t *outbuf, uint32_t out_len)
{
	void *ctx = NULL;
	TEE_Result res = TEE_SUCCESS;

	if(out_len < (uint32_t)TEE_SHA256_HASH_SIZE) {
		EMSG("%s %d:out_len error, %d\n", __func__, __LINE__, out_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = crypto_hash_alloc_ctx(&ctx, TEE_ALG_SHA256, 1);
	if (res) {
		EMSG("%s %d:mac_alloc_ctx failed!res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	res = crypto_hash_init(ctx);
	if (res) {
		EMSG("%s %d:mac_alloc_ctx failed!res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	res = crypto_hash_update(ctx, payload, payload_len);
	if (res) {
		EMSG("%s %d:mac_alloc_ctx failed!res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	res = crypto_hash_final(ctx, outbuf, out_len);
	if (res) {
		EMSG("%s %d:mac_alloc_ctx failed!res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

_exit:
	crypto_hash_free_ctx(ctx);
	return res;
}

static TEE_Result hobot_km_crypt(TEE_OperationMode mode, uint8_t *input, size_t ilen,
				 uint8_t *output, struct hobot_km_kek *kek)
{
	TEE_Result res = TEE_SUCCESS;
	struct crypto_cipher_ctx *ctx = NULL;

	res = crypto_aes_ecb_alloc_ctx(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	res = crypto_cipher_init(ctx, mode, kek->key, HOBOT_KM_KEK_SIZE, NULL, 0, NULL, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	res = crypto_cipher_update(ctx, mode, true, input, ilen, output);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	crypto_cipher_final(ctx);

_exit:
	crypto_cipher_free_ctx(ctx);

	return res;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief reset km
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_clear_all(struct hobot_km_ctx __unused *ctx, uint32_t param_types,
					TEE_Param __unused params[TEE_NUM_PARAMS])
{
	uint16_t   part_type = 0;
	uint16_t   part_id = 0;
	TEE_Result res = TEE_SUCCESS;

	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT, TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hsm_ipc_get_part(&part_type, &part_id);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:fail to handle in hsm\n",__func__);
		return res;
	}
	res = hobot_km_clear_part(part_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s hobot_km_key_put failed(0x%x)\n", __func__,res);
	}

	return res;
}
/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief reset km
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_reset_part(struct hobot_km_ctx __unused *ctx, uint32_t __unused param_types,
					TEE_Param __unused params[TEE_NUM_PARAMS])
{
	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief generate a kek
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_kek_gen(struct hobot_km_kek *kek, int32_t enlock)
{
	uint32_t i = 0;
	uint16_t   part_type = 0;
	TEE_Result res = TEE_SUCCESS;
	uint8_t sha256buf[TEE_SHA256_HASH_SIZE];
	struct hsm_km_param hsm_param;
	uint16_t tmp_part_id = 0;

	res = hsm_ipc_get_part(&part_type, &tmp_part_id);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s:fail to handle in hsm\n",__func__);
		return res;
	}
	hsm_param.part_id = tmp_part_id;
	// hsm_param.pdesc = malloc(sizeof(hb_key_desc));
	hsm_param.session_ptr = NULL;

	res = hsm_km_kek_derive(&hsm_param, kek->key, enlock);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_kek_derive fail(0x%x)\n", __func__, res);
		return res;
	}
	kek->key_id = hsm_param.key_id_target[0];

	if(enlock){
		res = hobot_km_sha256(kek->key, (uint32_t)sizeof(kek->key), sha256buf, (uint32_t)TEE_SHA256_HASH_SIZE);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s:calulate kek iv failed, res 0x%x\n", __func__, res);
			return res;
		}
	} else {
		res = (TEE_Result)sha256_nolock(kek->key, (uint32_t)sizeof(kek->key), sha256buf);
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s:calulate kek iv failed, res 0x%x\n", __func__, res);
			return res;
		}
	}
	memset(kek->iv, 0, HOBOT_KM_KEK_IV_SIZE);
	for(i = 0; i < (uint32_t)TEE_SHA256_HASH_SIZE; i++) {
		kek->iv[i % HOBOT_KM_KEK_IV_SIZE] += sha256buf[i];
	}

	return res;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief generate a new key
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hobot_km_gen_key(struct hobot_km_ctx *ctx, uint32_t param_types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	hb_key_desc p_desc;
	struct hobot_km_entry *entry;
	struct hsm_km_param hsm_param;
	uint32_t   part_id = 0;
	int32_t found = 0;

	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT, TEE_PARAM_TYPE_MEMREF_INOUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (params[1].memref.buffer == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	memcpy((void *)&p_desc, params[1].memref.buffer, sizeof(hb_key_desc));

	part_id = params[0].value.a;

	mutex_lock(&ctx->key_mutex);
	TAILQ_FOREACH(entry, &ctx->key_ctxes, link)
	{
		if (entry->part_id != part_id ||
			strlen((char *)entry->desc_str) != strlen(p_desc.srv.gen_req.key_name) ||
			strncmp((char *)entry->desc_str, p_desc.srv.gen_req.key_name, strlen((char *)entry->desc_str)) != 0) {
			continue;
		} else {
			found = 1;
			break;
		}
	}

	if (found) {
		EMSG("%s:key_ctxes existed desc\n", __func__);
		mutex_unlock(&ctx->key_mutex);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	mutex_unlock(&ctx->key_mutex);

	hsm_param.part_id = params[0].value.a;
	hsm_param.pdesc = &p_desc;
	hsm_param.session_ptr = ctx;
	hsm_param.AddrIdb = (uint32_t)virt_to_phys(params[2].memref.buffer);
	hsm_param.data_len = params[2].memref.size;

	cache_operation(TEE_CACHECLEAN, params[2].memref.buffer, params[2].memref.size);

	/* Add key to global list */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	entry = malloc(sizeof(struct hobot_km_entry));
	if (entry == NULL) {
		EMSG("%s:entry malloc failed!\n", __func__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	memset(entry,0,sizeof(struct hobot_km_entry));
	hsm_param.key_obj = &entry->key_obj;

	res = hsm_km_key_add(&hsm_param);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key_add fail(0x%x)\n", __func__, res);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(entry);
		return res;
	}

	entry->hsm_key_id = (int64_t)hsm_param.key_id_target[0];
	entry->ref_count = 1;
	entry->key_size = p_desc.srv.gen_req.key_bit_len;
	entry->key_type = p_desc.srv.gen_req.key_type;
	//WAITTODO part_id
	entry->part_id = hsm_param.part_id;
	entry->perm = hsm_param.perm;
	if(strlen(p_desc.srv.gen_req.key_name)>0u &&
	   strlen(p_desc.srv.gen_req.key_name) < HB_MAX_PATH_LEN) {
		strncpy((char *)entry->desc_str,p_desc.srv.gen_req.key_name,HB_MAX_PATH_LEN);
	}
	res = set_new_optee_keyid(entry);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: optee keyid is full(0x%x)\n", __func__, res);
		p_desc.srv.revoke_req.key_id = entry->hsm_key_id;
		res = hsm_km_key_revoke(&hsm_param);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s: optee keyid revoke failed(0x%x)\n", __func__, res);
		}
		res = TEE_ERROR_STORAGE_NO_SPACE;
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(entry);
		return res;
	}
	mutex_lock(&ctx->key_mutex);
	TAILQ_INSERT_TAIL(&ctx->key_ctxes, entry, link);
	mutex_unlock(&ctx->key_mutex);

	params[0].value.a = (uint32_t)entry->optee_key_id;

	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief get key id of kek
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_get_kek_id(struct hobot_km_ctx *ctx, uint32_t param_types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT, TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	params[0].value.a = ctx->kek.key_id;

	return TEE_SUCCESS;
}

static bool hobot_km_search_keyid_in_key_ctxes(struct hobot_km_entry **entry_ptr, struct hobot_km_ctx *ctx, hb_key_desc *p_desc)
{
	bool found = false;
	struct hobot_km_entry *entry;
	TAILQ_FOREACH(entry, &ctx->key_ctxes, link)
	{
		if (entry->optee_key_id != p_desc->srv.revoke_req.key_id) {
			continue;
		} else {
			p_desc->srv.revoke_req.key_id = entry->hsm_key_id;
			found = true;
			*entry_ptr = entry;
			break;
		}
	}
	return found;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief delete key material
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_delete_key(struct hobot_km_ctx *ctx,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	struct hobot_km_entry *entry;
	hb_key_desc p_desc;
	struct hsm_km_param hsm_param;

	bool found = false;

	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT, TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	if (params[1].memref.buffer == NULL) {
		EMSG("%s: in param error\n", __func__);
		return res;
	}
	memcpy((void *)&p_desc, params[1].memref.buffer, sizeof(hb_key_desc));

	hsm_param.part_id = params[0].value.a;
	hsm_param.pdesc = &p_desc;
	hsm_param.session_ptr = ctx;

	mutex_lock(&ctx->key_mutex);

	found = hobot_km_search_keyid_in_key_ctxes(&entry, ctx, &p_desc);
	if (!found) {
		EMSG("%s:key_ctxes not found\n", __func__);
		mutex_unlock(&ctx->key_mutex);
		return TEE_ERROR_ITEM_NOT_FOUND;
	}

	if(entry->key_type == TEE_TYPE_FDE_DERIVE_KEY) {
		hobot_km_key_destroy(&ctx->key_ctxes, entry);
		mutex_unlock(&ctx->key_mutex);
		return TEE_SUCCESS;
	}
	hsm_param.key_obj = &entry->key_obj;
	hsm_param.key_type = entry->key_type;
	hsm_param.key_workspace = entry->key_workspace;
	res = hsm_km_key_revoke(&hsm_param);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key_revoke fail(0x%x)\n", __func__, res);
		mutex_unlock(&ctx->key_mutex);
		return res;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (hb_km_check_448_type(entry->key_type) != TEE_SUCCESS && entry->key_workspace == 0) {
		mutex_lock(&g_ctx.keylist_mutex);
		hobot_km_keyid_list[(uint32_t)entry->optee_key_id - MAX_KEYID_SLOT] = NULL;
		mutex_unlock(&g_ctx.keylist_mutex);
	}
	hobot_km_key_destroy(&ctx->key_ctxes, entry);
	mutex_unlock(&ctx->key_mutex);

	return res;
}
/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief update key material
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hobot_km_update_key(struct hobot_km_ctx *ctx,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	hb_key_desc p_desc;
	struct hobot_km_entry *entry;
	struct hsm_km_param hsm_param;
	bool  found = false;
	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_NONE);
	uint8_t *key_addr;

	if (param_types != exp_pt) {
		EMSG("%s:param_types is 0x%x error\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	if (params[1].memref.buffer == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	memcpy((void *)&p_desc, params[1].memref.buffer, sizeof(hb_key_desc));

	hsm_param.part_id = params[0].value.a;
	hsm_param.pdesc = &p_desc;
	hsm_param.session_ptr = ctx;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	key_addr = malloc(params[2].memref.size);
	if (key_addr == NULL) {
		EMSG("%s:key_addr malloc failed!\n", __func__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	memcpy((void *)key_addr, params[2].memref.buffer, params[2].memref.size);

	hsm_param.data_addr = key_addr;
	hsm_param.data_len = params[2].memref.size;

	mutex_lock(&ctx->key_mutex);
	TAILQ_FOREACH(entry, &ctx->key_ctxes, link)
	{
		if (entry->optee_key_id != p_desc.srv.update_req.key_id ||
			(entry->key_type != p_desc.srv.update_req.key_type)||
			(entry->key_size != p_desc.srv.update_req.key_bit_len)) {
			continue;
		} else {
			p_desc.srv.update_req.key_id = entry->hsm_key_id;
			found = true;
			break;
		}
	}

	if (!found) {
		EMSG("%s:key_ctxes not found\n", __func__);
		mutex_unlock(&ctx->key_mutex);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key_addr);
		return TEE_ERROR_ITEM_NOT_FOUND;
	}
	mutex_unlock(&ctx->key_mutex);

	hsm_param.key_obj = &entry->key_obj;
	hsm_param.perm.key_flags = entry->perm.key_flags;
	hsm_param.perm.key_usage = entry->perm.key_usage;

	res = hsm_km_key_update(&hsm_param);

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(key_addr);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: %d fail(0x%x)\n", __func__, __LINE__, res);
		return res;
	}

	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief search key by keyname
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_search_key(struct hobot_km_ctx *ctx,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	struct hobot_km_entry *entry;
	hb_key_desc p_desc;
	hb_key_search_req *host_req;
	bool found = false;
	uint32_t   part_id = 0;
	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT, TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	part_id = params[0].value.a;

	if (params[1].memref.buffer == NULL) {
		EMSG("%s: in param error\n", __func__);
		return res;
	}
	memcpy((void *)&p_desc, params[1].memref.buffer, sizeof(hb_key_desc));

	host_req = &p_desc.srv.search_req;

	if(strlen(host_req->key_name) <= 0u)
	{
		EMSG("error key_name length %ld!!", strlen(host_req->key_name));
		return TEE_ERROR_BAD_PARAMETERS;
	}

	mutex_lock(&ctx->key_mutex);
	TAILQ_FOREACH(entry, &ctx->key_ctxes, link)
	{
		if (entry->part_id != part_id ||
			strlen((char *)entry->desc_str) != strlen(host_req->key_name) ||
			strncmp((char *)entry->desc_str, host_req->key_name, strlen((char *)entry->desc_str)) != 0) {
			continue;
		} else {
			found = true;
			break;
		}
	}

	if (!found) {
		IMSG("%s:key_ctxes not in entry\n", __func__);
		mutex_unlock(&ctx->key_mutex);
		return TEE_ERROR_ITEM_NOT_FOUND;
	}
	mutex_unlock(&ctx->key_mutex);

	params[0].value.a = (uint32_t)entry->optee_key_id;

	return res;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief search key by keyname
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_get_key_info(struct hobot_km_ctx *ctx,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	hb_key_desc p_desc;
	struct hsm_km_param hsm_param;
	struct hobot_km_entry *key_entry = NULL;
	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INOUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (params[1].memref.buffer == NULL) {
		EMSG("%s: in param error\n", __func__);
		return res;
	}
	memcpy((void *)&p_desc, params[1].memref.buffer, sizeof(hb_key_desc));

	hsm_param.part_id = params[0].value.a;
	hsm_param.pdesc = &p_desc;
	hsm_param.session_ptr = ctx;

	key_entry = hobot_km_get_entry(ctx, (uint32_t)p_desc.srv.export_req.key_id);
	if(key_entry != NULL) {
		p_desc.srv.export_req.key_type = key_entry->key_type;
		p_desc.srv.export_req.key_bit_len = key_entry->key_size;
		p_desc.srv.export_req.key_curve = key_entry->curve_type;
	} else {
		res = hsm_km_key_info_get(&hsm_param);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s: %d fail(0x%x)\n", __func__, __LINE__, res);
			return res;
		}
		res = hsm_km_key_hsm2tee(&p_desc.srv.export_req.key_type, p_desc.srv.export_req.key_type);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s: %d fail(0x%x)\n", __func__, __LINE__, res);
			return res;
		}
	}

	memcpy(params[1].memref.buffer, (void *)&p_desc, sizeof(hb_key_desc));
	return res;
}

static TEE_Result hobot_km_derive_fde_key(struct hobot_km_ctx *ctx, hb_pbkdf2_fde_scheme *fde_scheme)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t hash, iteration_count = 8;
	uint8_t *passwd, *salt;
	uint32_t passwd_len, salt_len, key_len;
	// struct hobot_km_entry *entry = NULL;
	uint8_t *out_data = NULL;

	if (fde_scheme == NULL || ctx == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	iteration_count = fde_scheme->interation;
	key_len = fde_scheme->key_len;
	if(key_len != HB_KDF_FDE_KEY_LEN) {
		EMSG("key_len invalid\n");
		res = TEE_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	passwd = fde_scheme->passwd;
	passwd_len = HB_KDF_MAX_PASSWD_LEN;

	salt = fde_scheme->salt;
	salt_len = HB_KDF_MAX_SALT_LEN;

	out_data = fde_scheme->fde_data;

	hash = TEE_ALG_GET_MAIN_ALG(TEE_ALG_HMAC_SHA256);

	res = tee_cryp_pbkdf2(hash, passwd,
			   passwd_len, salt,
			   salt_len, iteration_count,
			   out_data, key_len);
	if(res){
		EMSG("tee_cryp_pbkdf2 failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	res = hobot_km_crypt(TEE_MODE_ENCRYPT,
						 out_data, key_len, 
						 out_data, &ctx->kek);
	if(res){
		EMSG("hobot_km_crypt failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	// /* Add key to global list */
	// entry = malloc(sizeof(struct hobot_km_entry));
	// if (!entry) {
	// 	res = TEE_ERROR_OUT_OF_MEMORY;
	// 	EMSG("%s:malloc error\n", __func__);
	// 	goto _exit;
	// }
	// memset(entry, 0, sizeof(struct hobot_km_entry));
	// entry->key_id = (uint64_t)entry;
	// entry->key_size = key_len;
	// entry->key_type = TEE_TYPE_FDE_DERIVE_KEY;
	// entry->ref_count = 1;
	// entry->key_data  = key;
	// mutex_lock(&ctx->key_mutex);
	// TAILQ_INSERT_TAIL(&ctx->key_ctxes, entry, link);
	// mutex_unlock(&ctx->key_mutex);

	return TEE_SUCCESS;

_exit:
// 	if(entry != NULL)
// 		free(entry);

	return res;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result add_derive_key_to_entry(int32_t key_slot, struct hsm_km_param *hsm_param, hb_key_desc *p_desc, struct hobot_km_ctx *ctx, int64_t *keyid)
{
	TEE_Result res = TEE_SUCCESS;
	struct hobot_km_entry *entry = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	entry = malloc(sizeof(struct hobot_km_entry));
	if (entry == NULL) {
		EMSG("%s:malloc error\n", __func__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	memset(entry, 0, sizeof(struct hobot_km_entry));

	entry->hsm_key_id = (int64_t)hsm_param->key_id_target[key_slot];
	entry->ref_count = 1;
	entry->part_id = hsm_param->part_id;
	if (p_desc->srv.derive_req.kdf_type == (uint32_t)HB_KDF_ALGO_PBKDF2HMAC) {
		entry->key_size = (uint32_t)p_desc->srv.derive_req.Sch.pbkdf_scheme.dst_key_bytes * 8u;
		hsm_km_key_hsm2tee(&entry->key_type, (uint8_t)p_desc->srv.derive_req.Sch.pbkdf_scheme.dst_key_type);
	} else {
		entry->key_size = (uint32_t)p_desc->srv.derive_req.Sch.x963_scheme.dst_key_bytes[key_slot] * 8u;
		hsm_km_key_hsm2tee(&entry->key_type, (uint8_t)p_desc->srv.derive_req.Sch.x963_scheme.dst_key_type[key_slot]);
	}

	res = set_new_optee_keyid(entry);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: optee keyid is full(0x%x)\n", __func__, res);
		p_desc->srv.revoke_req.key_id = entry->hsm_key_id;
		res = hsm_km_key_revoke(hsm_param);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s: optee keyid revoke failed(0x%x)\n", __func__, res);
		}
		res = TEE_ERROR_STORAGE_NO_SPACE;
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(entry);
		return res;
	}

	*keyid = entry->optee_key_id;

	mutex_lock(&ctx->key_mutex);
	TAILQ_INSERT_TAIL(&ctx->key_ctxes, entry, link);
	mutex_unlock(&ctx->key_mutex);

	return res;
}

static TEE_Result hobot_km_derive_key_add_to_entry(hb_key_desc *p_desc, struct hsm_km_param *hsm_param, struct hobot_km_ctx *ctx, TEE_Param *params)
{
	int64_t keyid;
	TEE_Result res = TEE_SUCCESS;
	int i;

	if(p_desc->srv.derive_req.kdf_type == (uint32_t)HB_KDF_ALGO_PBKDF2HMAC || hsm_param->key_id_target[1] == (uint32_t)HSM_INVALID_KEY_SLOT) {
		res = add_derive_key_to_entry(0, hsm_param, p_desc, ctx, &keyid);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s: add_derive_key_to_entry HB_KDF_ALGO_PBKDF2HMAC fail(0x%x)\n", __func__, res);
			return res;
		}

		params[0].value.a = (uint32_t)(unsigned long)keyid;
	} else {
		for (i = 0; i < 2; ++i) {
			res = add_derive_key_to_entry(i, hsm_param, p_desc, ctx, &keyid);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s: add_derive_key_to_entry fail(0x%x)\n", __func__, res);
				p_desc->srv.revoke_req.key_id = (int64_t)hsm_param->key_id_target[1 - i];
				res = hsm_km_key_revoke(hsm_param);
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if (res != TEE_SUCCESS) {
					EMSG("%s: optee keyid revoke failed(0x%x)\n", __func__, res);
				}
				res = TEE_ERROR_STORAGE_NO_SPACE;
				break;
			}
			if (i == 0)
				params[0].value.a = (uint32_t)(unsigned long)keyid;
			else
				params[0].value.b = (uint32_t)(unsigned long)keyid;
		}

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS && i != 0) {
			mutex_lock(&ctx->key_mutex);
			mutex_lock(&g_ctx.keylist_mutex);
			hobot_km_keyid_list[params[0].value.a - MAX_KEYID_SLOT] = NULL;
			mutex_unlock(&g_ctx.keylist_mutex);
			hobot_km_key_destroy(&g_ctx.key_ctxes, hobot_km_keyid_list[params[0].value.a - MAX_KEYID_SLOT]);
			mutex_unlock(&ctx->key_mutex);
		}
	}
	return res;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief derive key material
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_derive_key(struct hobot_km_ctx *ctx, uint32_t param_types,
				 TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	hb_key_desc p_desc;
	struct hsm_km_param hsm_param;
	uint8_t *data_addr;

	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	  TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT, TEE_PARAM_TYPE_MEMREF_INOUT,
			  TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (params[1].memref.buffer == NULL) {
		EMSG("%s: in param error\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	memcpy((void *)&p_desc, params[1].memref.buffer, sizeof(hb_key_desc));
	if(p_desc.srv.derive_req.kdf_type == HB_KDF_ALGO_PBKDF2_FDE) {
		res = hobot_km_derive_fde_key(ctx, &p_desc.srv.derive_req.Sch.fde_schme);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s: hobot_km_derive_fde_key fail(0x%x)\n", __func__, res);
		}
		else {
			memcpy(params[1].memref.buffer, (void *)&p_desc, sizeof(hb_key_desc));
		}
		return res;
	}
	hsm_param.part_id = params[0].value.a;
	hsm_param.pdesc = &p_desc;
	hsm_param.session_ptr = ctx;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	data_addr = malloc(params[2].memref.size);
	if (data_addr == NULL) {
		EMSG("%s:data_addr malloc failed!\n", __func__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	memcpy((void *)data_addr, params[2].memref.buffer, params[2].memref.size);
	hsm_param.data_addr = data_addr;
	hsm_param.data_len = params[2].memref.size;

	res = hsm_km_key_derive(&hsm_param);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key_derive fail(0x%x)\n", __func__, res);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(data_addr);
		return res;
	}

	res = hobot_km_derive_key_add_to_entry(&p_desc, &hsm_param, ctx, params);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(data_addr);
		return res;
	}

	//IMSG("TEE derive key successful, token 0x%x\n", params[0].value.a);

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(data_addr);

	return res;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result import_key_check_entry(struct hobot_km_ctx *ctx, hb_key_desc *p_desc, uint32_t part_id)
{
	struct hobot_km_entry *entry;
	int32_t found = 0;

	mutex_lock(&ctx->key_mutex);
	TAILQ_FOREACH(entry, &ctx->key_ctxes, link)
	{
		if (p_desc->srv.import_req.key_perm.key_usage == HB_KEY_USAGE_IMPORT_KEY &&
		    entry->part_id == part_id &&
		    entry->perm.key_flags == p_desc->srv.import_req.key_perm.key_flags &&
		    entry->perm.key_usage == p_desc->srv.import_req.key_perm.key_usage) {
			found = 1;
			break;
		}
		if (entry->part_id != part_id ||
			strlen((char *)entry->desc_str) != strlen(p_desc->srv.import_req.key_name) ||
			strncmp((char *)entry->desc_str, p_desc->srv.import_req.key_name, strlen((char *)entry->desc_str)) != 0) {
			continue;
		} else {
			found = 1;
			break;
		}
	}

	if (found) {
		EMSG("%s:key_ctxes existed desc or same usage\n", __func__);
		mutex_unlock(&ctx->key_mutex);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	mutex_unlock(&ctx->key_mutex);
	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief import key material
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result hobot_km_import_key(struct hobot_km_ctx *ctx,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	hb_key_desc p_desc;
	struct hobot_km_entry *entry;
	struct hsm_km_param hsm_param;
	uint8_t *key_addr;
	uint32_t   part_id = 0;

	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
				TEE_PARAM_TYPE_MEMREF_INOUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types is 0x%x error\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (params[1].memref.buffer == NULL) {
		EMSG("%s: in param error\n", __func__);
		return res;
	}

	memcpy((void *)&p_desc, params[1].memref.buffer, sizeof(hb_key_desc));

	part_id = params[0].value.a;

	res = import_key_check_entry(ctx, &p_desc, part_id);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	key_addr = malloc(params[2].memref.size);
	if (key_addr == NULL) {
		EMSG("%s:key_addr malloc failed!\n", __func__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	memcpy((void *)key_addr, params[2].memref.buffer, params[2].memref.size);

	hsm_param.part_id = params[0].value.a;
	hsm_param.pdesc = &p_desc;
	hsm_param.session_ptr = ctx;
	hsm_param.data_addr = key_addr;
	hsm_param.data_len = params[2].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	entry = malloc(sizeof(struct hobot_km_entry));
	if (entry == NULL) {
		EMSG("%s:entry malloc failed!\n", __func__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key_addr);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	memset(entry,0,sizeof(struct hobot_km_entry));

	hsm_param.key_obj = &entry->key_obj;

	res = hsm_km_key_import(&hsm_param);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key_import fail(0x%x)\n", __func__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	entry->ref_count = 1;
	entry->hsm_key_id = (int64_t)hsm_param.key_id_target[0];
	entry->key_size = p_desc.srv.import_req.key_bit_len;
	entry->key_type = p_desc.srv.import_req.key_type;
	entry->curve_type = p_desc.srv.import_req.key_curve;
	entry->perm.key_flags = hsm_param.perm.key_flags;
	entry->perm.key_usage = hsm_param.perm.key_usage;
	entry->part_id = hsm_param.part_id;
	entry->key_workspace = p_desc.srv.import_req.key_workspace;
	res = set_new_optee_keyid(entry);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: optee keyid is full(0x%x)\n", __func__, res);
		p_desc.srv.revoke_req.key_id = entry->hsm_key_id;
		res = hsm_km_key_revoke(&hsm_param);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s: optee keyid revoke failed(0x%x)\n", __func__, res);
		}
		res = TEE_ERROR_STORAGE_NO_SPACE;
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(entry);
		return res;
	}

	if(strlen(p_desc.srv.import_req.key_name)>0u &&
	   strlen(p_desc.srv.import_req.key_name) < HB_MAX_PATH_LEN) {
		strncpy((char *)entry->desc_str,p_desc.srv.import_req.key_name,HB_MAX_PATH_LEN);
	}

	mutex_lock(&ctx->key_mutex);
	TAILQ_INSERT_TAIL(&ctx->key_ctxes, entry, link);
	mutex_unlock(&ctx->key_mutex);

	params[0].value.a = (uint32_t)entry->optee_key_id;

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(key_addr);

	return TEE_SUCCESS;

out:
	if(entry != NULL)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(entry);

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(key_addr);

	return res;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief export key material
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
static TEE_Result hobot_km_export_key(struct hobot_km_ctx *ctx,
					uint32_t param_types, TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result  res = TEE_SUCCESS;
	hb_key_desc p_desc;
	struct hsm_km_param hsm_param;
	struct hobot_km_entry *keyinfo = NULL;
	struct hsm_key_obj key_obj;

	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INOUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memset(&hsm_param, 0, sizeof(struct hsm_km_param));


	if (params[1].memref.buffer == NULL) {
		EMSG("%s: in param error\n", __func__);
		return res;
	}

	memcpy((void *)&p_desc, params[1].memref.buffer, sizeof(hb_key_desc));
	hsm_param.part_id = params[0].value.a;
	hsm_param.pdesc = &p_desc;
	hsm_param.session_ptr = ctx;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hsm_param.data_addr = params[2].memref.buffer;
	hsm_param.data_len = params[2].memref.size;

	keyinfo = hobot_km_get_entry(ctx, (uint32_t)p_desc.srv.export_req.key_id);
	if(keyinfo == NULL) {
		memset(&key_obj, 0, sizeof(struct hsm_key_obj));
		hsm_param.key_type =  0;
		hsm_param.key_curve = 0;
		hsm_param.key_bit_len = 0;
		hsm_param.key_obj = &key_obj;
	} else {
		hsm_param.key_obj = &keyinfo->key_obj;
		hsm_param.key_type =  keyinfo->key_type;
		hsm_param.key_curve = keyinfo->curve_type;
		hsm_param.key_bit_len = keyinfo->key_size;
		hsm_param.key_workspace = keyinfo->key_workspace;
		p_desc.srv.export_req.key_type = keyinfo->key_type;
		p_desc.srv.export_req.key_bit_len = keyinfo->key_size;
		p_desc.srv.export_req.key_curve = keyinfo->curve_type;
		p_desc.srv.export_req.key_id = keyinfo->hsm_key_id;
	}
	res = hsm_km_key_export(&hsm_param);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key_export fail(0x%x)\n", __func__, res);
		return res;
	}

	if (keyinfo != NULL) {
		p_desc.srv.export_req.key_id = keyinfo->optee_key_id;
	}
	memcpy(params[1].memref.buffer, (void *)&p_desc, sizeof(hb_key_desc));
	params[2].memref.size = hsm_param.data_len;

	return res;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief search key by perm
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_search_key_by_perm(struct hobot_km_ctx *ctx,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	struct hobot_km_entry *entry;
	uint32_t key_flags;
	uint32_t key_usage;
	bool found = false;
	uint32_t   part_id = 0;
	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT, TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	part_id = params[0].value.a;
	key_flags = params[1].value.a;
	key_usage = params[1].value.b;

	mutex_lock(&ctx->key_mutex);
	TAILQ_FOREACH(entry, &ctx->key_ctxes, link)
	{
		if (entry->part_id != part_id ||
			entry->perm.key_flags != key_flags ||
			entry->perm.key_usage != key_usage) {
			continue;
		} else {
			found = true;
			break;
		}
	}

	if (!found) {
		EMSG("%s:key_ctxes not found\n", __func__);
		mutex_unlock(&ctx->key_mutex);
		return TEE_ERROR_ITEM_NOT_FOUND;
	}
	mutex_unlock(&ctx->key_mutex);

	params[0].value.a = (uint32_t)entry->optee_key_id;

	return res;
}

static TEE_Result hobot_km_show_key(struct hobot_km_ctx *ctx,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	struct hobot_km_entry *entry;
	uint32_t key_count = 0;
	uint32_t list_size;
	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_OUTPUT, TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	list_size = params[0].memref.size;

	mutex_lock(&ctx->key_mutex);
	TAILQ_FOREACH(entry, &ctx->key_ctxes, link)
	{
		++key_count;
	}
	mutex_unlock(&ctx->key_mutex);

	if (key_count * HOBOT_KM_BASE_INFO_SIZE > list_size) {
		params[0].memref.size = (uint32_t)(key_count * HOBOT_KM_BASE_INFO_SIZE);
		EMSG("buffer is short");
		return TEE_ERROR_SHORT_BUFFER;
	}

	key_count = 0;

	mutex_lock(&ctx->key_mutex);
	TAILQ_FOREACH(entry, &ctx->key_ctxes, link)
	{
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy((uint8_t *)params[0].memref.buffer + key_count * HOBOT_KM_BASE_INFO_SIZE, (uint8_t *)entry, HOBOT_KM_BASE_INFO_SIZE);
		++key_count;
	}
	mutex_unlock(&ctx->key_mutex);

	params[0].memref.size = (uint32_t)(key_count * HOBOT_KM_BASE_INFO_SIZE);

	return TEE_SUCCESS;
}

static TEE_Result hobot_km_get_custom_sec_prikey(struct hobot_km_ctx *ctx __unused,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	struct hsm_km_param hsm_param = { 0 };
	TEE_Result ret = 0;
	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT, TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ret = hsm_km_key_id_get(HB_KF_FUNC_SIGN, HB_KEY_USAGE_IMPORT_KEY, &hsm_param);
	if (ret != 0U) {
		EMSG("get key id fail 0x%x", ret);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	params[0].value.a = hsm_param.key_id_target[0];

	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief search key by perm from hsm
 *
 * @param[in] ctx: hobot_km_ctx session
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_get_key_id_by_usage(struct hobot_km_ctx *ctx __unused,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	struct hsm_km_param hsm_param = { 0 };
	TEE_Result ret = 0;
	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT, TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ret = hsm_km_key_id_get(params[1].value.a, params[1].value.b, &hsm_param);
	if (ret != 0U) {
		EMSG("get key id fail 0x%x", ret);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	params[0].value.a = hsm_param.key_id_target[0];

	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C01I}
 * @ASIL{B}
 * @brief Request a new hobot_km_ctx
 *
 * @param[in] param_types: types of the four parameters
 * @param[in] params: pointer to an array of four parameters
 * @param[out] session: hobot_km_ctx
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_open_session(uint32_t param_types __unused,
			       TEE_Param params[TEE_NUM_PARAMS] __unused,
			       void **session)
{
	TEE_Result res = TEE_SUCCESS;

	/* Initialize session context */
	if(!g_ctx.is_open) {
		TAILQ_INIT(&g_ctx.key_ctxes);
		mutex_init(&g_ctx.key_mutex);
		mutex_init(&g_ctx.keylist_mutex);
	 	g_ctx.is_open = 1;
	}

	if (!g_kek.is_init) {
		/* Generate kek */
		res = hobot_km_kek_gen(&g_kek, 1);
		if (res) {
			EMSG("%s failed\n", __func__);
			return res;
		}
		g_kek.is_init = 1;
		g_ctx.kek = g_kek;
	}

	*session = &g_ctx;

	return res;
}

/**
 * @NO{S06E05C01I}
 * @brief TA close session entry point
 *
 * @param[in] session: using session
 *
 * @retval TEE_SUCCESS:open session success
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_km_close_session(void __unused *session)
{
	DMSG("%s %d:entry!!\n", __func__, __LINE__);
	return;
}

 /**
 * @NO{S06E05C01I}
 * @brief TA open session entry point
 *
 * @param[in] session: using session
 * @param[in] command: command id to deal
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *
 * @retval TEE_SUCCESS:success; others: fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_invoke_cmd(void *session, uint32_t cmd,
				      uint32_t param_types,
				      TEE_Param params[TEE_NUM_PARAMS])
{
	DMSG("%s %d %d", __func__, __LINE__, cmd);
	switch (cmd) {
	case HB_KM_PTA_CMD_GEN_KEY:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_gen_key(session, param_types, params);
	case HB_KM_PTA_CMD_IMPORT_KEY:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_import_key(session, param_types, params);
	case HB_KM_PTA_CMD_EXPORT_KEY:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_export_key(session, param_types, params);
	case HB_KM_PTA_CMD_DEL_KEY:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_delete_key(session, param_types, params);
	case HB_KM_PTA_CMD_UPDATE_KEY:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_update_key(session, param_types, params);
	case HB_KM_PTA_CMD_SEARCH_KEY:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_search_key(session, param_types, params);
	case HB_KM_PTA_CMD_GET_KEY_INFO:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_get_key_info(session, param_types, params);
	case HB_KM_PTA_CMD_DERIVE_KEY:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_derive_key(session, param_types, params);
	case HB_KM_PTA_CMD_GET_KEK_ID:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_get_kek_id(session, param_types, params);
	case HB_KM_PTA_CLEAR_ALL_KEY:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_clear_all(session, param_types, params);
	case HB_KM_PTA_CMD_RESET:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_reset_part(session, param_types, params);
	case HB_KM_PTA_CMD_SEARCH_KEY_BY_PERM:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_search_key_by_perm(session, param_types, params);
	case HB_KM_PTA_CMD_SHOW_KEY:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_show_key(session, param_types, params);
	case HB_KM_PTA_GET_CUSTOM_SEC_PRIKEY:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_get_custom_sec_prikey(session, param_types, params);
	case HB_KM_PTA_GET_KEYID_BY_USAGE:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return hobot_km_get_key_id_by_usage(session, param_types, params);
	default:
		EMSG("Command ID 0x%08x" PRIx32 " is not supported\n", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	// return TEE_SUCCESS;
}

pseudo_ta_register(.uuid = HB_KM_PTA_UUID, .name = "hobot_secure_key",
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
			    TA_FLAG_DEVICE_ENUM,
		   .open_session_entry_point = hobot_km_open_session,
		   .close_session_entry_point = hobot_km_close_session,
		   .invoke_command_entry_point = hobot_km_invoke_cmd);

static TEE_Result hb_km_get_448key_size(uint32_t key_type, uint16_t *sizeb_pub, uint16_t *sizeb_pri,
				 uint16_t *datasizeb_pub, uint16_t *datasizeb_pri)
{
	uint32_t RetVal = 0;

	switch(key_type) {
		case TEE_TYPE_X448_KEYPAIR:
		case TEE_TYPE_X448_PUBLIC_KEY:
			*sizeb_pub = X448_PUBLIC_KEY_WORD_LEN<<2;
			*sizeb_pri = X448_PRIVATE_KEY_WORD_LEN<<2;
			*datasizeb_pub = X448_PUBLIC_KEY_WORD_LEN<<2;
			*datasizeb_pri = X448_PRIVATE_KEY_WORD_LEN<<2;
			break;
		case TEE_TYPE_ED448_KEYPAIR:
		case TEE_TYPE_ED448_PUBLIC_KEY:
			*sizeb_pub = ED448_PUBLIC_KEY_WORD_LEN<<2;
			*sizeb_pri = ED448_PRIVATE_KEY_WORD_LEN<<2;
			*datasizeb_pub = ED448_PUBLIC_KEY_BYTE_LEN;
			*datasizeb_pri = ED448_PRIVATE_KEY_BYTE_LEN;
			break;

		default:
			RetVal = TEE_ERROR_BAD_PARAMETERS;
	}
	return RetVal;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEE_Result hobot_km_get_448_prikey(struct montgomery_keypair *key, uint32_t key_type)
{
	TEE_Result res = TEE_SUCCESS;
	struct hobot_km_entry *entry;
	bool found = false;
	uint16_t sizeb_pub, sizeb_pri, datasizeb_pub, datasizeb_pri;

	if(!g_ctx.is_open) {
		TAILQ_INIT(&g_ctx.key_ctxes);
		mutex_init(&g_ctx.key_mutex);
	 	g_ctx.is_open = 1;
	}

	if (key == NULL) {
		EMSG("%s: key is NULL\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	mutex_lock(&g_ctx.key_mutex);
	TAILQ_FOREACH(entry, &g_ctx.key_ctxes, link)
	{
		if (key->keyid != entry->optee_key_id) {
			continue;
		} else {
			found = true;
			break;
		}
	}

	if (!found) {
		EMSG("%s:key_ctxes not found\n", __func__);
		mutex_unlock(&g_ctx.key_mutex);
		return TEE_ERROR_ITEM_NOT_FOUND;
	}
	mutex_unlock(&g_ctx.key_mutex);

	if (entry->key_type != key_type) {
		EMSG("%s: bad key type\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hb_km_get_448key_size(entry->key_type, &sizeb_pub, &sizeb_pri, &datasizeb_pub, &datasizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: bad 448 curve type\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memcpy(key->pub, entry->key_obj.attr.edx448_pair.edx_key_buf.data, datasizeb_pub);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	memcpy(key->priv, entry->key_obj.attr.edx448_pair.edx_key_buf.data + sizeb_pub, datasizeb_pri);

	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEE_Result hobot_km_get_448_pubkey(struct montgomery_public_key *key, uint32_t key_type)
{
	TEE_Result res = TEE_SUCCESS;
	struct hobot_km_entry *entry;
	bool found = false;
	uint16_t sizeb_pub, sizeb_pri, datasizeb_pub, datasizeb_pri;

	if(!g_ctx.is_open) {
		TAILQ_INIT(&g_ctx.key_ctxes);
		mutex_init(&g_ctx.key_mutex);
	 	g_ctx.is_open = 1;
	}

	if (key == NULL) {
		EMSG("%s: key is NULL\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	mutex_lock(&g_ctx.key_mutex);
	TAILQ_FOREACH(entry, &g_ctx.key_ctxes, link)
	{
		if (key->keyid != entry->optee_key_id) {
			continue;
		} else {
			found = true;
			break;
		}
	}

	if (!found) {
		EMSG("%s:key_ctxes not found\n", __func__);
		mutex_unlock(&g_ctx.key_mutex);
		return TEE_ERROR_ITEM_NOT_FOUND;
	}
	mutex_unlock(&g_ctx.key_mutex);

	if ((entry->key_type | PRIV_MASK) != (key_type | PRIV_MASK)) {
		EMSG("%s: bad key type\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hb_km_get_448key_size(entry->key_type, &sizeb_pub, &sizeb_pri, &datasizeb_pub, &datasizeb_pri);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: bad 448 curve type\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memcpy(key->pub, entry->key_obj.attr.edx448_pair.edx_key_buf.data, datasizeb_pub);

	return res;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEE_Result hobot_km_add_key_entry_full(int64_t key_id, uint8_t *desc, uint32_t key_bit_len,
				  uint32_t key_type, uint32_t part_id, int64_t *optee_key_id, uint8_t key_workspace, struct hsm_key_obj *key_obj)
{
	struct hobot_km_entry *entry;
	int32_t found = 0;
	TEE_Result res;

	if(!g_ctx.is_open) {
		TAILQ_INIT(&g_ctx.key_ctxes);
		mutex_init(&g_ctx.key_mutex);
	 	g_ctx.is_open = 1;
	}

	mutex_lock(&g_ctx.key_mutex);
	TAILQ_FOREACH(entry, &g_ctx.key_ctxes, link)
	{
		if (entry->part_id != part_id ||
			strlen((char *)entry->desc_str) != strlen((char *)desc) ||
			strncmp((char *)entry->desc_str, (char *)desc, strlen((char *)entry->desc_str)) != 0) {
			continue;
		} else {
			found = 1;
			break;
		}
	}

	if (found) {
		EMSG("%s:key_ctxes existed desc\n", __func__);
		mutex_unlock(&g_ctx.key_mutex);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	mutex_unlock(&g_ctx.key_mutex);

	/* Add key to global list */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	entry = malloc(sizeof(struct hobot_km_entry));
	if (entry == NULL) {
		EMSG("%s:entry malloc failed!\n", __func__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	memset(entry,0,sizeof(struct hobot_km_entry));

	entry->hsm_key_id = key_id;
	entry->ref_count = 1;
	entry->key_size = key_bit_len;
	entry->key_type = key_type;
	entry->key_workspace = key_workspace;
	if (key_obj != NULL) {
		memcpy(&entry->key_obj, key_obj, sizeof(struct hsm_key_obj));
	}
	res = set_new_optee_keyid(entry);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: optee keyid is full(0x%x)\n", __func__, res);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(entry);
		return res;
	}
	//WAITTODO part_id
	entry->part_id = part_id;

	if(strlen((char *)desc)>0u &&
	   strlen((char *)desc) < HB_MAX_PATH_LEN) {
		strncpy((char *)entry->desc_str, (char *)desc, HB_MAX_PATH_LEN);
	}
	DMSG("before insert %s %d\n", __func__, __LINE__);
	mutex_lock(&g_ctx.key_mutex);
	TAILQ_INSERT_TAIL(&g_ctx.key_ctxes, entry, link);
	mutex_unlock(&g_ctx.key_mutex);
	DMSG("after insert %s %d\n", __func__, __LINE__);

	*optee_key_id = entry->optee_key_id;

	return TEE_SUCCESS;
}

TEE_Result hobot_km_add_key_entry(int64_t key_id, uint8_t *desc, uint32_t key_bit_len,
				  uint32_t key_type, uint32_t part_id, int64_t *optee_key_id)
{
	return hobot_km_add_key_entry_full(key_id, desc, key_bit_len, key_type, part_id, optee_key_id, 0, NULL);
}

/**
 * @NO{S06E07C02U}
 * @brief opteekeyid transform to hsmkeyid
 *
 * @param[in] optee_keyid: optee keyid
 *
 * @data_updated g_ctx: global ctx
 * @data_updated hobot_km_keyid_list: keyid list
 *
 * @retval val: hsm keyid
 * @callgraph
 * @callergraph
 * @design
 */
int64_t hobot_km_trans_opteekeyid2hsmkeyid(uint32_t optee_keyid)
{
	int64_t hsm_keyid = (int64_t)optee_keyid;
	if (optee_keyid >= MAX_KEYID_SLOT && optee_keyid < MAX_KEYID_SLOT + MAX_KEYID_SLOT) {
		if (thread_get_id_may_fail() != THREAD_ID_INVALID)
			mutex_lock(&g_ctx.keylist_mutex);
		if (hobot_km_keyid_list[optee_keyid - MAX_KEYID_SLOT] != NULL)
			hsm_keyid = hobot_km_keyid_list[optee_keyid - MAX_KEYID_SLOT]->hsm_key_id;
		if (thread_get_id_may_fail() != THREAD_ID_INVALID)
			mutex_unlock(&g_ctx.keylist_mutex);
	}
	return hsm_keyid;
}

/**
 * @NO{S06E07C02U}
 * @brief opteekeyid transform to hsmkeyid with check
 *
 * @param[in] optee_keyid: optee keyid
 *
 * @data_updated g_ctx: global ctx
 * @data_updated hobot_km_keyid_list: keyid list
 *
 * @retval val: hsm keyid
 * @callgraph
 * @callergraph
 * @design
 */
int64_t hobot_km_trans_opteekeyid2hsmkeyidwithmagic(uint32_t optee_keyid)
{
	int64_t hsm_keyid = hobot_km_trans_opteekeyid2hsmkeyid(optee_keyid);
	if (hsm_keyid > 2 * MAX_KEYID_SLOT && hsm_keyid < 3 * MAX_KEYID_SLOT) {
		hsm_keyid = hsm_keyid - 2 * MAX_KEYID_SLOT;
		if (g_kek.is_init && hsm_keyid == g_kek.key_id) {
			hsm_keyid = -1;
		}
	}
	return hsm_keyid;
}

/**
 * @NO{S06E07C02U}
 * @brief get buf size
 *
 * @param[in] entry: key entry
 * @param[out] length: key length
 *
 * @retval TEE_SUCCESS: get buf size success
 * @retval !=TEE_SUCCESS: get buf size failed
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hb_km_get_store_buf_size(struct hobot_km_entry *entry, uint32_t *length) {
	TEE_Result res;
	if ((entry->key_type & 0xA0000000) != 0u) {
		if (entry->key_type < TEE_TYPE_RSA_PUBLIC_KEY) {
			*length = (((entry->key_size + 8u) / 8u) + 32u) & (~31u);
			return TEE_SUCCESS;
		} else if (entry->key_type == TEE_TYPE_RSA_PUBLIC_KEY || entry->key_type == TEE_TYPE_RSA_KEYPAIR) {
			uint16_t sizeb_n, sizeb_e, sizeb_elm;
			res = hsm_km_get_rsakey_size(entry->key_size, &sizeb_n, &sizeb_e, &sizeb_elm);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s: hsm_km_key_add fail(0x%x)\n", __func__, res);
				return res;
			}
			*length = 2u * (uint32_t)sizeb_n + sizeb_e + sizeb_elm * 5u;
			return TEE_SUCCESS;
		} else {
			uint8_t hsm_key_type = 0;
			uint8_t hsm_key_curve = 0;
			uint16_t sizeb_pub, sizeb_pri;
			res = hsm_km_key_tee2hsm(&hsm_key_type, entry->key_type);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s: hsm_km_key_add fail(0x%x)\n", __func__, res);
				return res;
			}
			res = hsm_km_key2curve(&entry->curve_type, entry->key_type, entry->key_size);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s: hsm_km_key_add fail(0x%x)\n", __func__, res);
				return res;
			}
			res = hsm_km_curve_tee2hsm(&hsm_key_curve, entry->curve_type, entry->key_type);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s: hsm_km_key_add fail(0x%x)\n", __func__, res);
				return res;
			}
			res = hsm_km_get_ecckey_size(hsm_key_type, hsm_key_curve, &sizeb_pub, &sizeb_pri);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (res != TEE_SUCCESS) {
				EMSG("%s:%d,res=%d\n",__func__,__LINE__,res);
				return res;
			}
			*length = (uint32_t)sizeb_pub + sizeb_pri;
			return TEE_SUCCESS;
		}
	}
	return TEE_ERROR_BAD_PARAMETERS;
}

/**
 * @NO{S06E07C02U}
 * @brief fill entry
 *
 * @param[in] param: info source to fill
 * @param[out] entry: fill in entry
 *
 * @retval TEE_SUCCESS: get buf size success
 * @retval !=TEE_SUCCESS: get buf size failed
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEE_Result fill_hsm_km_param_with_hobot_km_entry(struct hsm_km_param *param, struct hobot_km_entry *entry)
{
	param->part_id = entry->part_id;
	param->key_type = entry->key_type;
	param->key_curve = entry->curve_type;
	param->key_bit_len = entry->key_size;
	param->key_id_target[0] = (uint32_t)entry->hsm_key_id;
	param->key_id_target[1] = 0;
	memcpy(&param->perm, &entry->perm, sizeof(hb_key_perm));
	param->key_obj = &entry->key_obj;
	param->data_addr = entry->key_data;
	param->data_len = entry->data_len;
	param->pdesc = NULL;

	return TEE_SUCCESS;
}

/**
 * @NO{S06E07C02U}
 * @brief key manager suspend
 *
 * @data_updated g_ctx: global ctx
 *
 * @retval TEE_SUCCESS: get buf size success
 * @retval !=TEE_SUCCESS: get buf size failed
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
TEE_Result hobot_km_suspend(void)
{
	struct hobot_km_entry *entry, *next;
	struct hsm_km_param param;
	TEE_Result RetVal = TEE_SUCCESS;
	hb_key_desc pdesc;
	hb_key_export_req *export_req;

	memset(&pdesc, 0, sizeof(hb_key_desc));
	memset(&param, 0, sizeof(struct hsm_km_param));

	TAILQ_FOREACH_SAFE(entry, &g_ctx.key_ctxes, link, next)
	{
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (hb_km_check_448_type(entry->key_type) == TEE_SUCCESS || entry->key_workspace == 1) {
			continue;
		}

		RetVal = hb_km_get_store_buf_size(entry, &entry->data_len);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (RetVal != TEE_SUCCESS) {
			EMSG("fill param failed %d %ld", RetVal, entry->optee_key_id);
			hobot_km_keyid_list[(uint32_t)entry->optee_key_id - MAX_KEYID_SLOT] = NULL;
			hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
			continue;
		}
		entry->data_len = (entry->data_len + 16u) & ~(15u);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		entry->key_data = malloc((size_t)entry->data_len + 16u);
		if (entry->key_data == NULL) {
			EMSG("Malloc fail %ld", entry->optee_key_id);
			hobot_km_keyid_list[(uint32_t)entry->optee_key_id - MAX_KEYID_SLOT] = NULL;
			hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
			continue;
		}
		RetVal = fill_hsm_km_param_with_hobot_km_entry(&param, entry);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (RetVal != TEE_SUCCESS) {
			EMSG("fill param failed %d %ld", RetVal, entry->optee_key_id);
			hobot_km_keyid_list[(uint32_t)entry->optee_key_id - MAX_KEYID_SLOT] = NULL;
			hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
			continue;
		}
		param.pdesc = &pdesc;
		pdesc.magic = HB_KM_HEAD_MAGIC;
		export_req = &pdesc.srv.export_req;
		export_req->key_id = (int64_t)param.key_id_target[0];
		export_req->key_type = param.key_type;
		export_req->key_bit_len = param.key_bit_len;
		export_req->key_curve = param.key_curve;
		RetVal = hsm_km_key_export_enc(&param, (int64_t)g_ctx.kek.key_id, entry->tag);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (RetVal != TEE_SUCCESS) {
			if (RetVal != TEE_ERROR_ACCESS_DENIED)
				EMSG("export failed %d %ld", RetVal, entry->optee_key_id);
			hobot_km_keyid_list[(uint32_t)entry->optee_key_id - MAX_KEYID_SLOT] = NULL;
			hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
			continue;
		}
		entry->data_len = param.data_len;
	}

	return TEE_SUCCESS;
}

/**
 * @NO{S06E07C02U}
 * @brief fill hsm info
 *
 * @param[out] hsm_key_type: hsm key type
 * @param[in] entry: info source to fill
 * @param[out] hsm_key_curve: hsm key cure
 *
 * @data_updated g_ctx: global ctx
 *
 * @retval TEE_SUCCESS: get buf size success
 * @retval !=TEE_SUCCESS: get buf size failed
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result trans_hsm_info(uint8_t *hsm_key_type, struct hobot_km_entry *entry, uint8_t *hsm_key_curve)
{
	TEE_Result res;
	res = hsm_km_key_tee2hsm(hsm_key_type, entry->key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key_tee2hsm fail(0x%x)\n", __func__, res);
		hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
		return res;
	}
	res = hsm_km_key2curve(&entry->curve_type, entry->key_type, entry->key_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_key2curve fail(0x%x)\n", __func__, res);
		hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
		return res;
	}
	res = hsm_km_curve_tee2hsm(hsm_key_curve, entry->curve_type, entry->key_type);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s: hsm_km_curve_tee2hsm fail(0x%x)\n", __func__, res);
		hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
		return res;
	}
	return TEE_SUCCESS;
}

/**
 * @NO{S06E07C02U}
 * @brief key manager resume
 *
 * @data_updated g_ctx: global ctx
 * @data_updated g_kek: global kek
 *
 * @retval TEE_SUCCESS: get buf size success
 * @retval !=TEE_SUCCESS: get buf size failed
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
TEE_Result hobot_km_resume(void)
{
	struct hobot_km_entry *entry;
	struct hsm_km_param param;
	TEE_Result RetVal = TEE_SUCCESS;
	uint8_t hsm_key_type = 0;
	uint8_t hsm_key_curve = 0;
	Hsm_KfPortType key_port_flag = 0;
	TEE_Result res;
	hb_key_desc pdesc;
	hb_key_import_req *import_req;

	memset(&pdesc, 0, sizeof(hb_key_desc));

	res = hobot_km_kek_gen(&g_kek, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s failed\n", __func__);
		return res;
	}
	g_kek.is_init = 1;
	g_ctx.kek = g_kek;

	TAILQ_FOREACH(entry, &g_ctx.key_ctxes, link)
	{
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (hb_km_check_448_type(entry->key_type) == TEE_SUCCESS || entry->key_workspace == 1) {
			continue;
		}

		if (entry->key_data == NULL) {
			EMSG("import failed %d %ld", RetVal, entry->optee_key_id);
			hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
			continue;
		}

		RetVal = fill_hsm_km_param_with_hobot_km_entry(&param, entry);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (RetVal != TEE_SUCCESS) {
			EMSG("fill param failed %d", RetVal);
			hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
			continue;
		}
		param.pdesc = &pdesc;
		pdesc.magic = HB_KM_HEAD_MAGIC;
		import_req = &pdesc.srv.import_req;
		import_req->key_type = param.key_type;
		import_req->key_bit_len = param.key_bit_len;
		import_req->key_curve = param.key_curve;
		memcpy(import_req->key_name, (char *)entry->desc_str, HB_MAX_PATH_LEN);
		memcpy(&import_req->key_perm, &param.perm, sizeof(hb_key_perm));

		res = trans_hsm_info(&hsm_key_type, entry, &hsm_key_curve);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s: trans_hsm_info fail(0x%x)\n", __func__, res);
			continue;
		}

		key_port_flag &= (~HSM_KF_PORT_KEYINFO);

		RetVal = hsm_km_key_import_enc(&param, hsm_key_type, hsm_key_curve, key_port_flag, (int64_t)g_ctx.kek.key_id, entry->tag);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (RetVal != TEE_SUCCESS) {
			EMSG("import failed %d %ld", RetVal, entry->optee_key_id);
			hobot_km_key_destroy(&g_ctx.key_ctxes, entry);
			continue;
		}
		entry->hsm_key_id = (int64_t)param.key_id_target[0];
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(entry->key_data);
		entry->data_len = 0;
		entry->key_data = NULL;
	}
	return RetVal;
}
