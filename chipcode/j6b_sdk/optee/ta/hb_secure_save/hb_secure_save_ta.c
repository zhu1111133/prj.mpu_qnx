/**
 * @file hb_secure_save_ta.c
 *
 * @NO{S21E05C03}
 * @ASIL{B}
 */
#include <inttypes.h>
#include <hb_secure_save_ta.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <util.h>
#include <string.h>

#include "crypto_ta_api.h"
#include "akcipher_ta.h"
#include "hb_km_pta.h"
#include "md_ta.h"
#include "skcipher_ta.h"

#include "hobot_customer_key.h"
#include "hb_km_format.h"

// #define SECURE_STORAGE_TEST

#define TEE_ENC_BY_HB_KEK_MASK			0x01u
#define TEE_ENC_BY_SERVICE_PRI_MASK		0x02u
#define TEE_ENC_BY_CUSTOM_KEK_MASK		0x04u
#define TEE_SIGN_BY_SERVICE_PUB_MASK		0x08u
#define TEE_SIGN_BY_ROOT_PUB_MASK		0x10u
#define TEE_SECSAVE_ENC_MASK			(TEE_ENC_BY_HB_KEK_MASK | TEE_ENC_BY_SERVICE_PRI_MASK | TEE_ENC_BY_CUSTOM_KEK_MASK)
#define TEE_SECSAVE_SIGN_MASK			(TEE_SIGN_BY_SERVICE_PUB_MASK | TEE_SIGN_BY_ROOT_PUB_MASK)
#define TEE_SHA256_HASH_SIZE	32u
#define AES_CRYPT_ALIGN 16u
#define HOBOT_KM_KEK_IV_SIZE 16u


// static struct custom_key s_custom_root_pubkey;

static struct custom_key s_custom_serpubkey;
static struct custom_key s_custom_kek;
// static struct custom_key s_custom_cloud_pubkey;

/**
 * @NO{S21E05C03I}
 * @brief generate key
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			params[0] (in) (value) a: key type or IMP_ENCKEY_MAGIC
 * 			params[1] (in) (memref) update key data
 *			params[2] (in) (value) a: target keyid
 *
 * @retval TEE_SUCCESS: import success
 * @retval !=TEE_SUCCESS: import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_generate_key(void __unused *session,
					  uint32_t param_types,
					  TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	uint32_t ret_orig = 0;
	TEE_TASessionHandle km_session;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_GEN_KEY, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_GEN_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
	}

	TEE_CloseTASession(km_session);

	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief delete key
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			params[0] (in) (value) a: key type or IMP_ENCKEY_MAGIC
 * 			params[1] (in) (memref) update key data
 *			params[2] (in) (value) a: target keyid
 *
 * @retval TEE_SUCCESS: import success
 * @retval !=TEE_SUCCESS: import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_delete_key(void __unused *session,
					  uint32_t param_types,
					  TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	uint32_t ret_orig = 0;
	TEE_TASessionHandle km_session;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_DEL_KEY, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_DEL_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
	}

	TEE_CloseTASession(km_session);

	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief generate key
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			params[0] (in) (value) a: key type or IMP_ENCKEY_MAGIC
 * 			params[1] (in) (memref) update key data
 *			params[2] (in) (value) a: target keyid
 *
 * @retval TEE_SUCCESS: import success
 * @retval !=TEE_SUCCESS: import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_search_key(void __unused *session,
					  uint32_t param_types,
					  TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	uint32_t ret_orig = 0;
	TEE_TASessionHandle km_session;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_SEARCH_KEY, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		IMSG("%s %d:HB_KM_PTA_CMD_SEARCH_KEY. ret 0x%x\n", __func__, __LINE__, res);
	}

	TEE_CloseTASession(km_session);

	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief generate key
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			params[0] (in) (value) a: key type or IMP_ENCKEY_MAGIC
 * 			params[1] (in) (memref) update key data
 *			params[2] (in) (value) a: target keyid
 *
 * @retval TEE_SUCCESS: import success
 * @retval !=TEE_SUCCESS: import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_get_keyinfo(void __unused *session,
					  uint32_t param_types,
					  TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	uint32_t ret_orig = 0;
	TEE_TASessionHandle km_session;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_GET_KEY_INFO, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_GET_KEY_INFO failed! ret 0x%x\n", __func__, __LINE__, res);
	}

	TEE_CloseTASession(km_session);

	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief generate key
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			params[0] (in) (value) a: key type or IMP_ENCKEY_MAGIC
 * 			params[1] (in) (memref) update key data
 *			params[2] (in) (value) a: target keyid
 *
 * @retval TEE_SUCCESS: import success
 * @retval !=TEE_SUCCESS: import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_derive_key(void __unused *session,
					  uint32_t param_types,
					  TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	uint32_t ret_orig = 0;
	TEE_TASessionHandle km_session;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_DERIVE_KEY, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_DERIVE_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
	}

	TEE_CloseTASession(km_session);

	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief delete all keys
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			params[0] (in) (value) a: key type or IMP_ENCKEY_MAGIC
 * 			params[1] (in) (memref) update key data
 *			params[2] (in) (value) a: target keyid
 *
 * @retval TEE_SUCCESS: import success
 * @retval !=TEE_SUCCESS: import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_clear_all_key(void __unused *session,
					  uint32_t param_types,
					  TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	uint32_t ret_orig = 0;
	TEE_TASessionHandle km_session;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CLEAR_ALL_KEY, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CLEAR_ALL_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
	}

	TEE_CloseTASession(km_session);

	return res;
}

static TEE_Result hobot_km_get_custom_sec_prikey(int64_t *keyid)
{
	TEE_Result res = TEE_SUCCESS;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	uint32_t ret_orig = 0;
	TEE_TASessionHandle km_session;
	TEE_Param params[TEE_NUM_PARAMS];
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	uint32_t param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_GET_CUSTOM_SEC_PRIKEY, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_GET_CUSTOM_SEC_PRIKEY failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(km_session);
		return res;
	}

	TEE_CloseTASession(km_session);

	*keyid = (int64_t)params[0].value.a;

	return res;
}

/**
 * @NO{S21E05C03U}
 * @brief use hb keymaster to import raw key
 *
 * @param[in] key_data_addr: key address
 * @param[in] key_data_len: key address size
 * @param[in] key_type: key type
 * @param[in] key_bit_len: key size
 * @param[in] description: the key name
 * @param[out] keyid: import keyid
 *
 * @retval TEE_SUCCESS:import success
 * @retval !=TEE_SUCCESS:import fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static TEE_Result hb_km_import_key_raw(uint8_t *key_data_addr, uint32_t key_data_len,
				       uint32_t key_type, uint32_t key_bit_len, uint32_t key_st_type,
				       const char *description, int64_t *keyid, hb_key_meta_data *key_meta_data)
{
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
	hb_key_desc *desc = NULL;
	uint32_t ret_orig = 0;
	uint8_t *out_buf = NULL;
	uint32_t out_len = HSM_KEY_SIZE_MAX;

	if (strlen(description) >= HB_MAX_PATH_LEN) {
		EMSG("%s %d:description too long!\n", __func__, __LINE__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	desc = TEE_Malloc((uint32_t)sizeof(hb_key_desc), TEE_MALLOC_FILL_ZERO);
	if (desc == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	desc->magic = HB_KM_HEAD_MAGIC;
	desc->srv.import_req.key_data_addr = key_data_addr;
	desc->srv.import_req.key_data_len = key_data_len;
	desc->srv.import_req.key_type = key_type;
	desc->srv.import_req.key_bit_len = key_bit_len;
	desc->srv.import_req.key_workspace = key_meta_data == NULL ? 0u : key_meta_data->key_workspace;
	if ((key_st_type & TEE_SIGN_BY_ROOT_PUB_MASK) != 0u &&
	    (key_type == TEE_TYPE_RSA_PUBLIC_KEY ||
	     key_type == TEE_TYPE_RSA_KEYPAIR)) {
		desc->srv.import_req.key_perm.key_flags |= HB_KF_FUNC_VERIFY | HB_KF_ACCESS_EXPORTABLE;
		desc->srv.import_req.key_perm.key_usage |= HB_KEY_USAGE_IMPORT_KEY;
	}
	if ((key_st_type & TEE_ENC_BY_SERVICE_PRI_MASK) != 0u &&
	    (key_type == TEE_TYPE_AES)) {
		desc->srv.import_req.key_perm.key_flags |= HB_KF_FUNC_DECRYPT | HB_KF_ACCESS_EXPORTABLE;
		desc->srv.import_req.key_perm.key_usage |= HB_KEY_USAGE_IMPORT_KEY;
	}
	TEE_MemMove(desc->srv.import_req.key_name, description, HB_MAX_PATH_LEN);

	res = hb_km_decode_key(&desc->srv.import_req, &out_buf, &out_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:failed! ret 0x%x\n", __func__, __LINE__, res);
		if(out_buf != NULL) {
			TEE_Free(out_buf);
		}
		TEE_Free(desc);
		return res;
	}

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		if(out_buf != NULL) {
			TEE_Free(out_buf);
		}
		TEE_Free(desc);
		return res;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
				TEE_PARAM_TYPE_MEMREF_INOUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_NONE);
	params[0].value.a = part_id;
	params[1].memref.buffer = desc;
	params[1].memref.size = (uint32_t)sizeof(hb_key_desc);
	params[2].memref.buffer = desc->srv.import_req.key_data_addr;
	params[2].memref.size = desc->srv.import_req.key_data_len;
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_IMPORT_KEY, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_IMPORT_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(session);
		if(out_buf != NULL) {
			TEE_Free(out_buf);
		}
		TEE_Free(desc);
		return res;
	}
	*keyid = (int64_t)params[0].value.a;
	TEE_CloseTASession(session);

	if(out_buf != NULL) {
		TEE_Free(out_buf);
	}
	TEE_Free(desc);
	return res;
}

/**
 * @NO{S21E05C03U}
 * @brief use hb keymaster to update raw key
 *
 * @param[in] key_data_addr: key address
 * @param[in] key_data_len: key address size
 * @param[in] key_type: key type
 * @param[in] key_bit_len: key size
 * @param[in] keyid: update keyid
 *
 * @retval TEE_SUCCESS:update success
 * @retval !=TEE_SUCCESS:update fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hb_km_key_update(uint8_t *key_data_addr, uint32_t key_data_len,
				   uint32_t key_type, uint32_t key_bit_len, int64_t keyid)
{
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
	hb_key_desc *desc = NULL;
	uint32_t ret_orig = 0;
	uint8_t *out_buf = NULL;
	uint32_t out_len = HSM_KEY_SIZE_MAX;
	hb_key_import_req *import_req;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	desc = TEE_Malloc((uint32_t)sizeof(hb_key_desc), TEE_MALLOC_FILL_ZERO);
	if (desc == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	import_req = TEE_Malloc((uint32_t)sizeof(hb_key_import_req), TEE_MALLOC_FILL_ZERO);
	if (import_req == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		TEE_Free(desc);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	desc->magic = HB_KM_HEAD_MAGIC;
	desc->srv.update_req.key_id = keyid;
	desc->srv.update_req.key_type = key_type;
	desc->srv.update_req.key_bit_len = key_bit_len;
	import_req->key_type = key_type;
	import_req->key_curve = desc->srv.update_req.key_curve;
	import_req->key_bit_len = key_bit_len;
	import_req->key_data_addr = key_data_addr;
	import_req->key_data_len = key_data_len;

	res = hb_km_decode_key(import_req, &out_buf, &out_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_Free(desc);
		TEE_Free(import_req);
		return res;
	}

	desc->srv.update_req.key_data_addr = import_req->key_data_addr;
	desc->srv.update_req.key_data_len = import_req->key_data_len;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		if(out_buf != NULL) {
			TEE_Free(out_buf);
		}
		TEE_Free(desc);
		TEE_Free(import_req);
		return res;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_NONE);
	params[0].value.a = part_id;
	params[1].memref.buffer = desc;
	params[1].memref.size = (uint32_t)sizeof(hb_key_desc);
	params[2].memref.buffer = import_req->key_data_addr;
	params[2].memref.size = import_req->key_data_len;
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_UPDATE_KEY, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_UPDATE_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
	}
	TEE_CloseTASession(session);

	if(out_buf != NULL) {
		TEE_Free(out_buf);
	}
	TEE_Free(desc);
	TEE_Free(import_req);
	return res;
}

/**
 * @NO{S21E05C03U}
 * @brief use hb akcipher to akcipher
 *
 * @param[in] algo: akcipher algorithm
 * @param[in] mode: akcipher mode
 * @param[in] key: akcipher key
 * @param[in] keysize: akcipher key size
 * @param[in] src: akcipher source
 * @param[in] srclen: akcipher source length
 * @param[out] dst: akcipher dst
 * @param[out] dstlen: akcipher dst length
 * @param[in] prehash: akcipher prehash
 *
 * @retval TEE_SUCCESS: akcipher success
 * @retval !=TEE_SUCCESS: akcipher fail
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef SECURE_STORAGE_TEST
static TEE_Result hb_akcipher_crypt(uint32_t __unused algo, uint32_t __unused mode, uint8_t __unused *key, uint32_t __unused keysize,
				    uint8_t __unused *src, uint32_t __unused srclen, uint8_t __unused *dst, uint32_t __unused *dstlen,
				    uint32_t __unused prehash)
{
	EMSG("%s %d\n", __func__, __LINE__);
	return TEE_SUCCESS;
}
#else
//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static TEE_Result hb_akcipher_crypt(uint32_t algo, uint32_t mode, uint8_t *key, uint32_t keysize,
				    uint8_t *src, uint32_t srclen, uint8_t *dst, uint32_t *dstlen,
				    uint32_t prehash)
{
	const TEE_UUID ak_uuid = TA_AKCIPHER_UUID;
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;

	res = TEE_OpenTASession(&ak_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	params[0].value.a = (uint32_t)algo;
	params[0].value.b = (uint32_t)mode;
	params[1].memref.buffer = key;
	params[1].memref.size = keysize;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					 TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_NONE,
					 TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_INIT, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_AKCIPHER_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	params[0].memref.buffer = src;
	params[0].memref.size = srclen;
	params[1].memref.buffer = dst;
	params[1].memref.size = *dstlen;
	params[2].value.a = prehash;
	switch (mode) {
	case EN_MODE_ENCRYPT:
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_MEMREF_OUTPUT,
					 TEE_PARAM_TYPE_NONE,
					 TEE_PARAM_TYPE_NONE);
		res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_ENC, param_types, params, NULL);
		break;
	case EN_MODE_DECRYPT:
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_MEMREF_OUTPUT,
					 TEE_PARAM_TYPE_NONE,
					 TEE_PARAM_TYPE_NONE);
		res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_DEC, param_types, params, NULL);
		break;
	case EN_MODE_SIGN:
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_MEMREF_OUTPUT,
					 TEE_PARAM_TYPE_NONE,
					 TEE_PARAM_TYPE_NONE);
		res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_SIGN, param_types, params, NULL);
		break;
	case EN_MODE_VERIFY:
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_MEMREF_INPUT,
					 TEE_PARAM_TYPE_NONE,
					 TEE_PARAM_TYPE_NONE);
		res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_AKCIPHER_CMD_VERIFY, param_types, params, NULL);
		break;
	default:
		EMSG("Invalid mode %u", mode);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:crypt failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	*dstlen = params[1].memref.size;
_exit:
	TEE_CloseTASession(session);

	return res;
}
#endif

/**
 * @NO{S21E05C03U}
 * @brief use hb md to get digest
 *
 * @param[in] algo: md algorithm
 * @param[in] buffer: source buffer
 * @param[in] len: source buffer length
 * @param[out] digest: digest output
 * @param[out] digest_len: digest output length
 *
 * @retval TEE_SUCCESS: get digest success
 * @retval !=TEE_SUCCESS: get digest fail
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef SECURE_STORAGE_TEST
static TEE_Result hb_md_digest(uint32_t __unused algo, uint8_t __unused *buffer, uint32_t __unused *len, uint8_t __unused *digest, uint32_t __unused *digest_len)
{
	EMSG("%s %d\n", __func__, __LINE__);
	return TEE_SUCCESS;
}
#else
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static TEE_Result hb_md_digest(uint32_t algo, uint8_t *buffer, uint32_t *len, uint8_t *digest, uint32_t *digest_len)
{
	const TEE_UUID md_uuid = TA_MD_UUID;
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	res = TEE_OpenTASession(&md_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	params[0].value.a = (uint32_t)algo;
	params[1].memref.buffer = NULL;
	params[1].memref.size = 0;
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_MD_CMD_INIT, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_MD_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	params[0].memref.buffer = buffer;
	params[0].memref.size = (*len & ~63u);
	if (params[0].memref.size != 0u) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
		res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_MD_CMD_UPDATE, param_types, params, NULL);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (TEE_SUCCESS != res) {
			EMSG("%s %d:TA_MD_CMD_UPDATE failed! ret 0x%x\n", __func__, __LINE__, res);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto _exit;
		}
	}
	if (*len - (*len & ~63u) == 0u)
		params[0].memref.buffer = NULL;
	else
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		params[0].memref.buffer = buffer + (*len & ~63u);
	params[0].memref.size = (*len - (*len & ~63u));
	params[1].memref.buffer = digest;
	params[1].memref.size = *digest_len;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_MD_CMD_FINAL, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_MD_CMD_FINAL failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	*digest_len = params[1].memref.size;
_exit:
	TEE_CloseTASession(session);

	return res;
}
#endif

/**
 * @NO{S21E05C03U}
 * @brief use hb skcipher to crypt
 *
 * @param[in] algo: skcipher algorithm
 * @param[in] mode: skcipher mode
 * @param[in] key: skcipher key
 * @param[in] keysize: skcipher key size
 * @param[in] iv: skciper iv
 * @param[in] ivlen: skciper iv length
 * @param[in] src: skciper source
 * @param[in] srclen: skciper source length
 * @param[out] dst: skciper dst
 * @param[out] dstlen: skciper dst length
 *
 * @retval TEE_SUCCESS: skciper success
 * @retval !=TEE_SUCCESS: skciper fail
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef SECURE_STORAGE_TEST
static TEE_Result hb_skcipher_crypt(uint32_t __unused algo, uint32_t mode, uint8_t __unused *key, uint32_t __unused keysize,
				    uint8_t __unused *iv, uint32_t __unused ivlen, uint8_t *src, uint32_t srclen, uint8_t *dst, uint32_t *dstlen)
{
	EMSG("%s %d\n", __func__, __LINE__);
	// return TEE_SUCCESS;
	if (mode == TEE_MODE_DECRYPT) {
		TEE_MemMove(dst, src, srclen - *(src + srclen - 1));
		*dstlen = srclen - *(src + srclen - 1);
		return TEE_SUCCESS;
	} else if (mode == EN_MODE_ENCRYPT) {
		if(srclen % 16 != 0) {
			*dstlen = ROUNDUP(srclen, 16);
		} else {
			*dstlen = srclen + 16;
		}
		TEE_MemMove(dst, src, srclen);
		for (uint32_t i = srclen; i < *dstlen; ++i) {
			*(dst + i) = *dstlen - srclen;
		}
		return TEE_SUCCESS;
	} else {
		EMSG("ERROR mode\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}
}
#else
//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static TEE_Result hb_skcipher_crypt(uint32_t algo, uint32_t mode, uint8_t *key, uint32_t keysize,
				    uint8_t *iv, uint32_t ivlen, uint8_t *src, uint32_t srclen, uint8_t *dst, uint32_t *dstlen)
{
	const TEE_UUID sk_uuid = TA_SKCIPHER_UUID;
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	uint32_t midlen;
	uint32_t padding_val;

	if (mode == EN_MODE_ENCRYPT) {
		midlen = (srclen + 16u) & (~15u);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		TEE_MemFill(src + srclen, midlen - srclen, midlen - srclen);
		srclen = midlen;
	}

	res = TEE_OpenTASession(&sk_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		return res;
	}
	params[0].value.a = algo;
	params[0].value.b = mode;
	params[1].memref.buffer = key;
	params[1].memref.size = keysize;
	params[2].memref.buffer = iv;
	params[2].memref.size = ivlen;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SKCIPHER_CMD_INIT, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_SKCIPHER_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	params[0].memref.buffer = src;
	params[0].memref.size = srclen;
	params[1].memref.buffer = dst;
	params[1].memref.size = *dstlen;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SKCIPHER_CMD_UPDATE, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_SKCIPHER_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	*dstlen = params[1].memref.size;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	params[0].memref.buffer = NULL;
	params[0].memref.size = 0;
	params[1].memref.buffer = NULL;
	params[1].memref.size = 0;
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, TA_SKCIPHER_CMD_FINAL, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TA_SKCIPHER_CMD_INIT failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	*dstlen += params[1].memref.size;
	if (mode == EN_MODE_DECRYPT) {
		padding_val = (uint32_t)dst[*dstlen - 1u];
		if (padding_val == 0u || padding_val > 16u || *dstlen < padding_val) {
			EMSG("Decrypt failed");
			res = TEE_ERROR_NO_DATA;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto _exit;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		*dstlen = *dstlen - padding_val;
	}
_exit:
	TEE_CloseTASession(session);

	return res;
}
#endif

/**
 * @NO{S21E05C03U}
 * @brief use hb kek crypt cbc
 *
 * @param[in] mode: kek mode
 * @param[in] src: kek source data
 * @param[in] srclen: kek source data length
 * @param[out] dst: kek dst data
 * @param[out] dst_len: kek dst data length
 *
 * @retval TEE_SUCCESS: kek success
 * @retval !=TEE_SUCCESS: kek fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hb_kek_crypt_cbc(uint32_t mode, uint8_t *src, uint32_t srclen, uint8_t *dst, uint32_t *dst_len)
{
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	uint8_t iv[HOBOT_KM_KEK_IV_SIZE] = {0};
	int64_t keyid;


	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		return res;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_GET_KEK_ID, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_GET_KEK_ID failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	keyid = (int64_t)params[0].value.a;
	res = hb_skcipher_crypt(TA_ALGO_AES_CBC, mode, (uint8_t *)&keyid, (uint32_t)sizeof(int64_t), iv, HOBOT_KM_KEK_IV_SIZE,
				src, srclen, dst, dst_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:crypt failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

_exit:
	TEE_CloseTASession(session);
	return res;
}

/**
 * @NO{S21E05C03U}
 * @brief update encryped key
 *
 * @param[in] buffer: encrypted data
 * @param[in] buf_size: encrypted data length
 * @param[in] keyid: update keyid
 *
 * @retval TEE_SUCCESS: update success
 * @retval !=TEE_SUCCESS: update fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_sk_update_key_enc(uint8_t *buffer,
					  uint32_t buf_size, int64_t keyid)
{
	TEE_Result res = TEE_SUCCESS;
	struct key_header_t *key_header;
	uint8_t *out;
	uint32_t outlen = buf_size;

	if(buf_size % AES_CRYPT_ALIGN != 0u) {
		EMSG("%s %d:buf_size should be aligned 16! buf_size %d\n",
			__func__, __LINE__, buf_size);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	out = TEE_Malloc(outlen, TEE_MALLOC_FILL_ZERO);
	if(out == NULL) {
		EMSG("%s %d:malloc failed!\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	res = hb_kek_crypt_cbc(EN_MODE_DECRYPT, buffer, buf_size, out, &outlen);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_header = (struct key_header_t*)(void *)out;
	if(key_header->magic != EXPORT_KEY_MAGIC) {
		EMSG("%s %d:header format Error!\n", __func__, __LINE__);
		res = TEE_ERROR_BAD_FORMAT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
	res = hb_km_key_update(key_header->keydata, key_header->keydata_len,
				      key_header->keytype, key_header->keysize, keyid);
	if (res) {
		EMSG("%s %d:hb_km_key_update failed, res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
out:
	TEE_Free(out);
	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief update key
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			params[0] (in) (value) a: key type or IMP_ENCKEY_MAGIC
 * 			params[1] (in) (memref) update key data
 *			params[2] (in) (value) a: target keyid
 *
 * @retval TEE_SUCCESS: import success
 * @retval !=TEE_SUCCESS: import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_sk_update_key(void __unused *session,
					  uint32_t param_types,
					  TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t *src;
	uint32_t size;
	int64_t keyid;
	uint32_t enc, keytype, keysize;

	const uint32_t exp_pt =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_VALUE_INPUT, TEE_PARAM_TYPE_NONE);
	if (param_types != exp_pt) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if(params[0].value.a != IMP_ENCKEY_MAGIC) {
		keytype = params[0].value.a;
		keysize = params[0].value.b;
		enc = 0;
	} else {
		enc = 1;
	}
	keyid = (int64_t)params[2].value.a;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = params[1].memref.buffer;
	size = params[1].memref.size;
	if (src == NULL || size == 0u) {
		EMSG("%s Invalid input parameter\n", __func__);
		params[0].value.a = 0;
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (enc) {
		res = hobot_sk_update_key_enc(src, size, keyid);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s encrypted key import failed\n", __func__);
			params[0].value.a = 0;
			return res;
		}
	} else {
		res = hb_km_key_update(src, size, keytype, keysize, keyid);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s raw key import failed", __func__);
			params[0].value.a = 0;
			return res;
		}
	}

	return TEE_SUCCESS;
}

/**
 * @NO{S21E05C03U}
 * @brief Count the number val and val_mask have 1 in same bit
 *
 * @param[in] val: the val need to count
 * @param[in] val_mask: the val_mask need to count
 *
 * @return The number val and val_mask have 1 in same bit
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hobot_secsave_bits_count(uint32_t val, uint32_t val_mask)
{
	uint32_t i;
	uint32_t count = 0;
	if((val & val_mask) <= 1u)
		return val & val_mask;
	for(i = 0u; i < sizeof(val_mask) - 1u; i++) {
		if(val_mask & 0x01u) {
			if(val & 0x01u) {
				count++;
			}
		}
		val_mask = val_mask >> 1;
		val = val >> 1;
	}
	return count;
}

/**
 * @NO{S21E05C03U}
 * @brief Check param key_st_type if is legal
 *
 * @param[in] key_meta_data: the struct have key_st_type
 *
 * @retval TEE_SUCCESS: the key_st_type is legal
 * @retval !=TEE_SUCCESS: the key_st_type is illegal
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_secsave_check_param(hb_key_meta_data *key_meta_data)
{
	/*whether crypted by aes or rsa are aligned 16*/
	if(key_meta_data->key_st_type & TEE_SECSAVE_ENC_MASK) {
		if(key_meta_data->keydata_len % AES_CRYPT_ALIGN != 0u) {
			EMSG("%s %d:keydata_len should be aligned 16! keydata_len %d\n",
				__func__, __LINE__, key_meta_data->keydata_len);
			return TEE_ERROR_BAD_PARAMETERS;
		}
	}
	if(hobot_secsave_bits_count(key_meta_data->key_st_type, TEE_SECSAVE_ENC_MASK) > 1u) {
		EMSG("%s %d:key_st_type enc type conflit error! key_st_type 0x%x\n",
			__func__, __LINE__, key_meta_data->key_st_type);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	if(hobot_secsave_bits_count(key_meta_data->key_st_type, TEE_SECSAVE_SIGN_MASK) > 1u) {
		EMSG("%s %d:key_st_type sign type conflit error! key_st_type 0x%x\n",
			__func__, __LINE__, key_meta_data->key_st_type);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	return TEE_SUCCESS;
}

static TEE_Result hb_search_key(const char *description, int64_t *keyid)
{
	hb_key_desc *key_info;
	uint32_t param_types;
	TEE_Param params[4];
	TEE_TASessionHandle km_session;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
	TEE_Result res;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	uint32_t ret_orig = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	key_info = TEE_Malloc((uint32_t)sizeof(hb_key_desc), TEE_MALLOC_FILL_ZERO);
	if (key_info == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	strncpy(key_info->srv.search_req.key_name, description, strlen(description));

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
					TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	params[0].value.a = part_id;
	params[1].memref.buffer = key_info;
	params[1].memref.size = (uint32_t)sizeof(hb_key_desc);

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_SEARCH_KEY, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		IMSG("%s %d:HB_KM_PTA_CMD_SEARCH_KEY return ret 0x%x\n", __func__, __LINE__, res);
	}
	else {
		*keyid = (int64_t)params[0].value.a;
	}

	TEE_CloseTASession(km_session);

	return res;
}

/**
 * @NO{S21E05C03U}
 * @brief use perm to get keyid
 *
 * @param[in] key_flags: need key flag
 * @param[in] key_usage: need key usage
 * @param[out] keyid: get keyid
 *
 * @retval TEE_SUCCESS: get keyid success
 * @retval !=TEE_SUCCESS: kek fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_secsave_getkeyid_byperm(uint32_t key_flags, uint32_t key_usage, int64_t *keyid)
{
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_Param params[4];
	TEE_Result res;
	TEE_TASessionHandle session;
	uint32_t param_types;
	uint32_t ret_orig = 0;
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;


	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		return res;
	}
	params[0].value.a = part_id;
	params[1].value.a = key_flags;
	params[1].value.b = key_usage;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
				TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_SEARCH_KEY_BY_PERM, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_SEARCH_KEY_BY_PERM failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	*keyid = (int64_t)params[0].value.a;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:crypt failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

_exit:
	TEE_CloseTASession(session);
	return res;
}

static TEE_Result delete_imported_key(int64_t keyid)
{
	hb_key_desc *key_info;
	TEE_Param params[4];
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_Result res;
	uint32_t ret_orig = 0;
	TEE_TASessionHandle session_in;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	uint32_t params_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT, TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	key_info = TEE_Malloc((uint32_t)sizeof(hb_key_desc), TEE_MALLOC_FILL_ZERO);
	if (key_info == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	key_info->magic = HB_KM_HEAD_MAGIC;
	key_info->srv.revoke_req.key_id = keyid;

	params[0].value.a = HSM_CORE_TYPE_MAIN_A78;
	params[1].memref.buffer = key_info;
	params[1].memref.size = (uint32_t)sizeof(hb_key_desc);

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session_in, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_Free(key_info);
		return res;
	}
	res = TEE_InvokeTACommand(session_in, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_DEL_KEY, params_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_DEL_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(session_in);
		TEE_Free(key_info);
		return res;
	}

	TEE_CloseTASession(session_in);
	TEE_Free(key_info);
	return res;
}

static TEE_Result custom_root_pubkey_import(int64_t *keyid)
{
	uint8_t* key_data;
	uint32_t keydata_len;
	uint32_t key_type;
	uint32_t key_size;
	TEE_Result res;

	res = hb_search_key("custom_root_pubkey", keyid);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		res = hobot_customer_get_root_pub_key(&key_data, &keydata_len, &key_type, &key_size);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s %d:s_custom_root_pubkey get failed\n", __func__, __LINE__);
			return res;
		}
		res = hb_km_import_key_raw(key_data, keydata_len, key_type, key_size, 0, "custom_root_pubkey", keyid, NULL);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s %d:s_custom_root_pubkey import failed\n", __func__, __LINE__);
			return res;
		}
	}
	return res;
}

static TEE_Result hobot_secsave_key_decrypt(hb_key_meta_data *key_meta_data, uint8_t* payload,
					uint8_t* outbuf, uint32_t *outlen)
{
	TEE_Result res = TEE_SUCCESS;
	int64_t keyid;
	uint8_t iv[HOBOT_KM_KEK_IV_SIZE] = {0};
	static struct custom_key s_custom_sec_prikey;

	/*st_type 为0的时候，表示明文传入*/
	if(key_meta_data->key_st_type & TEE_ENC_BY_HB_KEK_MASK) {
		res = hb_kek_crypt_cbc(EN_MODE_DECRYPT, payload, key_meta_data->keydata_len,
					outbuf, outlen);
	} else if (key_meta_data->key_st_type & TEE_ENC_BY_SERVICE_PRI_MASK) {
		if(s_custom_sec_prikey.is_inited == 0) {
			res = hobot_km_get_custom_sec_prikey(&s_custom_sec_prikey.keyid);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if(res != TEE_SUCCESS) {
				s_custom_sec_prikey.keyid = 0;
				EMSG("%s %d:s_custom_sec_prikey not loaded!\n", __func__, __LINE__);
				return TEE_ERROR_NO_DATA;
			}
			s_custom_kek.is_inited = 1;
		}
		res = hb_akcipher_crypt(TA_ALGO_RSAES_PKCS1_V1_5, EN_MODE_DECRYPT, (uint8_t *)&s_custom_sec_prikey.keyid, (uint32_t)sizeof(uint64_t),
					payload, key_meta_data->keydata_len, outbuf, outlen, 0);
	} else if (key_meta_data->key_st_type & TEE_ENC_BY_CUSTOM_KEK_MASK) {
		if(s_custom_kek.is_inited == 0) {
			res = hobot_secsave_getkeyid_byperm(HB_KF_FUNC_DECRYPT | HB_KF_ACCESS_EXPORTABLE, HB_KEY_USAGE_IMPORT_KEY, &keyid);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if(res != TEE_SUCCESS) {
				EMSG("%s %d:s_custom_kek not loaded!\n", __func__, __LINE__);
				return TEE_ERROR_NO_DATA;
			}
			s_custom_kek.is_inited = 1;
			s_custom_kek.keyid = keyid;
		}
		res = hb_skcipher_crypt(TA_ALGO_AES_CBC , EN_MODE_DECRYPT, (uint8_t *)&s_custom_kek.keyid, (uint32_t)sizeof(uint64_t),
					iv, HOBOT_KM_KEK_IV_SIZE, payload, key_meta_data->keydata_len, outbuf, outlen);
	} else if ((key_meta_data->key_st_type & TEE_SECSAVE_ENC_MASK) == 0u) {
		/*plain text*/
		TEE_MemMove(outbuf, payload, key_meta_data->keydata_len);
		*outlen = key_meta_data->keydata_len;
	} else {
		EMSG("%s %d:enc type error! key_meta_data->key_st_type 0x%x\n",
			__func__, __LINE__, key_meta_data->key_st_type);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s %d:payload dec failed! st_type 0x%x ret 0x%x\n",
			__func__, __LINE__, key_meta_data->key_st_type, res);
		return res;
	}
	return TEE_SUCCESS;
}

/**
 * @NO{S21E05C03U}
 * @brief decrypt payload and verify the decrypted data
 *
 * @param[in] session: the session need to use
 * @param[in] key_meta_data: the key infomation
 * @param[in] payload: the data need to decrypt
 * @param[in] payload_len: the data len need to decrypt
 * @param[out] outbuf: the decrypted data
 * @param[out] outlen: the decrypted data len
 *
 * @data_read s_custom_root_pubkey: custom root pubkey
 * @data_read s_custom_sec_prikey: custom secure private key
 * @data_read s_custom_serpubkey: custom serpubkey
 * @data_read s_custom_kek: custom kek
 *
 * @retval TEE_SUCCESS: decrypt success
 * @retval !=TEE_SUCCESS: decrypt fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static TEE_Result hobot_secsave_load_dec_and_verify(void __unused *session,
						hb_key_meta_data *key_meta_data,
						uint8_t* payload, uint32_t __unused payload_len,
						uint8_t* outbuf, uint32_t *outlen)
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t* signload = NULL;
	uint32_t signload_len = 0;
	uint32_t size = TEE_SHA256_HASH_SIZE;
	uint8_t sha256_buf[TEE_SHA256_HASH_SIZE];
	/*Todo get custom iv*/
	// uint8_t iv[HOBOT_KM_KEK_IV_SIZE] = {0};
	int64_t keyid;

	if(key_meta_data == NULL || outbuf == NULL) {
		EMSG("%s %d:param error!\n", __func__, __LINE__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hobot_secsave_key_decrypt(key_meta_data, payload, outbuf, outlen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s %d:payload dec failed! st_type 0x%x ret 0x%x\n",
			__func__, __LINE__, key_meta_data->key_st_type, res);
		return res;
	}

	if(key_meta_data->key_st_type & TEE_SECSAVE_SIGN_MASK) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		signload = payload + key_meta_data->keydata_len;
		signload_len = (uint32_t)key_meta_data->digest_len;
		res = hb_md_digest(TA_ALGO_SHA256, outbuf, outlen, sha256_buf, &size);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(res != TEE_SUCCESS) {
			EMSG("%s %d:payload digest failed! ret 0x%x\n", __func__, __LINE__, res);
			return res;
		}
		if(key_meta_data->key_st_type & TEE_SIGN_BY_SERVICE_PUB_MASK) {
			if(s_custom_serpubkey.is_inited == 0) {
				res = hobot_secsave_getkeyid_byperm(HB_KF_FUNC_VERIFY | HB_KF_ACCESS_EXPORTABLE, HB_KEY_USAGE_IMPORT_KEY, &keyid);
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if(res != TEE_SUCCESS) {
					EMSG("%s %d:s_custom_serpubkey not loaded!\n", __func__, __LINE__);
					return TEE_ERROR_NO_DATA;
				}
				s_custom_serpubkey.is_inited = 1;
				s_custom_serpubkey.keyid = keyid;
			}
			res = hb_akcipher_crypt(TA_ALGO_RSASSA_PKCS1_V1_5_SHA256, EN_MODE_VERIFY, (uint8_t *)&s_custom_serpubkey.keyid, (uint32_t)sizeof(uint64_t),
					sha256_buf, TEE_SHA256_HASH_SIZE, signload, &signload_len, 0);
		} else {
			if (key_meta_data->key_st_type & TEE_SIGN_BY_ROOT_PUB_MASK) {
				res = custom_root_pubkey_import(&keyid);
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if(res != TEE_SUCCESS) {
					EMSG("%s %d:custom_root_pubkey_import failed! ret 0x%x\n", __func__, __LINE__, res);
					return res;
				}
				res = hb_akcipher_crypt(TA_ALGO_RSASSA_PKCS1_V1_5_SHA256, EN_MODE_VERIFY, (uint8_t *)&keyid, (uint32_t)sizeof(uint64_t),
						sha256_buf, TEE_SHA256_HASH_SIZE, signload, &signload_len, 0);
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if(res != TEE_SUCCESS) {
					EMSG("%s %d:payload signature verify failed! ret 0x%x\n", __func__, __LINE__, res);
					return res;
				}
				res = delete_imported_key(keyid);
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if(res != TEE_SUCCESS) {
					EMSG("%s %d:delete_imported_key failed! ret 0x%x\n", __func__, __LINE__, res);
					return res;
				}
			}
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(res != TEE_SUCCESS) {
			EMSG("%s %d:payload signature verify failed! ret 0x%x\n", __func__, __LINE__, res);
			return res;
		}
	}
	return res;
}

static TEE_Result hobot_secsave_import_hbkey_check(hb_key_meta_data *key_meta_data,
												uint8_t *plaintext, uint32_t plaintextlen)
{
	struct key_header_t *imp_header;
	if(plaintextlen < sizeof(struct key_header_t)) {
		EMSG("%s %d:imp header error!len %d\n", __func__, __LINE__, plaintextlen);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	imp_header = (struct key_header_t *)(void *)plaintext;
	if(imp_header->magic != EXPORT_KEY_MAGIC ||
		imp_header->keytype != key_meta_data->key_type ||
		imp_header->keysize != key_meta_data->keysize) {
			EMSG("%s %d:imp header not consistent with key_meta_data!\n", __func__, __LINE__);
			return TEE_ERROR_BAD_PARAMETERS;
		}
	return TEE_SUCCESS;
}

static void load_custom_key(hb_key_meta_data *key_meta_data, int64_t keyid)
{
	if(key_meta_data->key_st_type & TEE_SIGN_BY_ROOT_PUB_MASK) {
		if (key_meta_data->key_type == TEE_TYPE_RSA_PUBLIC_KEY ||
		    key_meta_data->key_type == TEE_TYPE_RSA_KEYPAIR) {
			if(s_custom_serpubkey.is_inited) {
				IMSG("%s %d:s_custom_serpubkey reloadded!\n", __func__, __LINE__);
			} else {
				IMSG("%s %d:s_custom_serpubkey loadded!\n", __func__, __LINE__);
				s_custom_serpubkey.is_inited = 1;
			}
			s_custom_serpubkey.keyid = keyid;
		} else {
			IMSG("key type %x can't become custom serpubkey, it should be RSA key\n",
			     key_meta_data->key_type);
		}
	}
	if(key_meta_data->key_st_type & TEE_ENC_BY_SERVICE_PRI_MASK) {
		if (key_meta_data->key_type == TEE_TYPE_AES) {
			if(s_custom_kek.is_inited) {
				IMSG("%s %d:s_custom_kek reloadded!\n", __func__, __LINE__);
			} else {
				IMSG("%s %d:s_custom_kek loadded!\n", __func__, __LINE__);
				s_custom_kek.is_inited = 1;
			}
			s_custom_kek.keyid = keyid;
		} else {
			IMSG("key type %x can't become custom kek, it should be AES key\n",
			     key_meta_data->key_type);
		}
	}
}

/**
 * @NO{S21E05C03U}
 * @brief import key from data
 *
 * @param[in] session: the session need to use
 * @param[in] key_meta_data: the key infomation
 * @param[in] payload: the data need to import
 * @param[in] payload_len: the data len need to import
 * @param[in] description: the key name
 * @param[out] keyid: the import keyid
 *
 * @data_updated s_custom_serpubkey: custom serpubkey
 * @data_updated s_custom_kek: custom kek
 *
 * @retval TEE_SUCCESS:import success
 * @retval !=TEE_SUCCESS:import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_secsave_import(void *session, hb_key_meta_data *key_meta_data,
							uint8_t* payload, uint32_t payload_len, char *description, int64_t *keyid)
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t *plaintext, *plainbuf;
	uint32_t plaintextlen;
	uint32_t keytype, keysize, key_st_type;

	if(key_meta_data == NULL || payload == NULL || payload_len == 0u) {
		EMSG("%s %d:param error!key_meta_data %p, payload %p, payload_len %d\n",
			__func__, __LINE__, key_meta_data, payload, payload_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hobot_secsave_check_param(key_meta_data);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s %d:hobot_secsave_check_param error! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	plaintextlen = key_meta_data->keydata_len;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	plainbuf = TEE_Malloc(plaintextlen, TEE_MALLOC_FILL_ZERO);
	plaintext = plainbuf;
	if(plaintext == NULL) {
		EMSG("%s %d:TEE_Malloc failed!\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	res = hobot_secsave_load_dec_and_verify(session, key_meta_data, payload, payload_len,
						plaintext, &plaintextlen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s %d:payload_dec_and_verify error! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	if(key_meta_data->key_st_type & TEE_ENC_BY_HB_KEK_MASK) {
		/*check header consist of key_meta_data header*/
		res = hobot_secsave_import_hbkey_check(key_meta_data, plaintext, plaintextlen);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(res != TEE_SUCCESS) {
			EMSG("%s %d:payload_dec_and_verify error! ret 0x%x\n", __func__, __LINE__, res);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto _exit;
		}
		/*offser header*/
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		plaintext = plaintext + sizeof(struct key_header_t);
		plaintextlen = plaintextlen - (uint32_t)sizeof(struct key_header_t);
	}
	keytype = key_meta_data->key_type;
	keysize = key_meta_data->keysize;
	key_st_type = key_meta_data->key_st_type;
	res = hb_km_import_key_raw(plaintext, plaintextlen, keytype, keysize, key_st_type, description, keyid, key_meta_data);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s %d:key_import_raw failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	load_custom_key(key_meta_data, *keyid);

_exit:
	TEE_Free(plainbuf);
	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief import key from raw data
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			 	params[0] (in) (memref) the key infomation
 * 			 	params[1] (in) (memref) the data need to import
 *				params[2] (in) (memref) the key name
 * @param[out] params: output params
 *				params[3] (out) (value) a: keyid b: unused
 *
 * @retval TEE_SUCCESS:import success
 * @retval !=TEE_SUCCESS:import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_secsave_import_raw(void *session,
					  uint32_t param_types,
					  TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_VALUE_OUTPUT);
	hb_key_meta_data *key_meta_data;
	char *description;
	uint8_t *payload;
	uint32_t payload_len, size, description_len;
	int64_t keyid;
	TEE_Result res;

	if (param_types != exp_param_types) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_meta_data = params[0].memref.buffer;
	size = params[0].memref.size;

	if (key_meta_data == NULL || size < sizeof(hb_key_meta_data)) {
		EMSG("%s Invalid input parameter\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	payload = params[1].memref.buffer;
	payload_len = params[1].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	description = params[2].memref.buffer;
	description_len = params[2].memref.size;
	if (payload == NULL || payload_len == 0u || description == NULL || description_len >= HB_MAX_PATH_LEN) {
		EMSG("%s Invalid input parameter %p %d %p %d\n", __func__, payload, payload_len, description, description_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hobot_secsave_import(session, key_meta_data, payload, payload_len, description, &keyid);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:secsave import failed!\n", __func__, __LINE__);
		return res;
	}
	params[3].value.a = (uint32_t)keyid;

	return TEE_SUCCESS;
}

/**
 * @NO{S21E05C03U}
 * @brief key hash check
 *
 * @param[in] payload_plain: the data need to check hash
 * @param[in] payload_plain_len: the data len need to check hash
 *
 * @retval TEE_SUCCESS: hash check success
 * @retval !=TEE_SUCCESS: hash check fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hb_secsave_hash_check(uint8_t *payload_plain, uint32_t payload_plain_len)
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t shaout[TEE_SHA256_HASH_SIZE] = {0};
	uint32_t cmp;
	uint32_t len = payload_plain_len-TEE_SHA256_HASH_SIZE;
	uint32_t size = TEE_SHA256_HASH_SIZE;
	if(payload_plain == NULL || payload_plain_len <= TEE_SHA256_HASH_SIZE) {
		EMSG("%s %d: input error! payload %p, len %d\n", __func__, __LINE__,
								payload_plain, payload_plain_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = hb_md_digest(TA_ALGO_SHA256, payload_plain, &len, shaout, &size);
	if(res) {
		EMSG("%s %d: sha256 failed! res 0x%x\n", __func__, __LINE__, res);
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	cmp = (uint32_t)memcmp(shaout, payload_plain + payload_plain_len-TEE_SHA256_HASH_SIZE, TEE_SHA256_HASH_SIZE);
	if(cmp) {
		res = TEE_ERROR_MAC_INVALID;
		EMSG("%s %d: hash check failed\n", __func__, __LINE__);
	}
	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief import key from encrypted data
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *		params[0] (in) (memref) the key infomation
 *		params[1] (in) (memref) the key name
 * @param[out] params: output params
 * 		params[2] (out) (value) a: key_type, b: key_size
 *		params[3] (out) (value) a: keyid b: unused
 *
 * @retval TEE_SUCCESS: import success
 * @retval !=TEE_SUCCESS: import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_secsave_import_enc(void *session,
					  uint32_t param_types,
					  TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_VALUE_OUTPUT);
	TEE_Result res;
	hb_key_meta_data *key_meta_data;
	hb_key_meta_data *key_meta_data_base;
	uint8_t *src, *secload, *payload;
	char *description;
	uint32_t srclen, secload_len, payload_len, description_len;
	int64_t keyid;
	if (param_types != exp_param_types) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = params[0].memref.buffer;
	srclen = params[0].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	description = params[1].memref.buffer;
	description_len = params[1].memref.size;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_meta_data_base = params[2].memref.buffer;
	if (src == NULL || srclen < sizeof(hb_key_meta_data) || description == NULL ||
	description_len >= HB_MAX_PATH_LEN || key_meta_data_base == NULL || params[2].memref.size != sizeof(hb_key_meta_data)) {
		EMSG("%s Invalid input parameter\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if(srclen % 16u != 0u) {
		EMSG("%s %d:cipher text should be aligned 16!\n", __func__, __LINE__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	secload_len = srclen;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	secload = TEE_Malloc(secload_len, TEE_MALLOC_FILL_ZERO);
	if(secload == NULL) {
		EMSG("%s %d:TEE_Malloc failed!\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	/*kek解密整个数据结构，拿到整个解密后的数据块*/
	res = hb_kek_crypt_cbc(EN_MODE_DECRYPT, src, srclen, secload, &secload_len);
	if(res) {
		EMSG("%s %d:kek decrypt failed! res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	res = hb_secsave_hash_check(secload, secload_len);
	if(res) {
		EMSG("%s %d:kek decrypt failed! res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_meta_data = (hb_key_meta_data *)(void *)secload;

	payload = key_meta_data->payload;
	payload_len = key_meta_data->keydata_len + (uint32_t)key_meta_data->digest_len;
	key_meta_data->key_workspace = key_meta_data_base->key_workspace;
	res = hobot_secsave_import(session, key_meta_data, payload, payload_len, description, &keyid);
	if(res) {
		EMSG("%s %d:secsave_import failed! res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	params[2].value.a = key_meta_data->key_type;
	params[2].value.b = key_meta_data->keysize;
	params[3].value.a = (uint32_t)keyid;

_exit:
	TEE_Free(secload);
	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief inquire key infomation
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			  params[0] (in) (memref) input key data
 * @param[out] params: output params
 * 			  params[1] (out) (memref) the key infomation
 *
 * @retval TEE_SUCCESS: inquire success
 * @retval !=TEE_SUCCESS: inquire fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_secsave_info_inquire(void __unused *session,
					  uint32_t param_types,
					  TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	TEE_Result res = TEE_SUCCESS;
	hb_key_meta_data *key_meta_data;
	uint8_t *src, *dst, *secload;
	uint32_t srclen, dstlen, secload_len;
	if (param_types != exp_param_types) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = params[0].memref.buffer;
	srclen = params[0].memref.size;
	if (src == NULL || srclen < sizeof(key_meta_data)) {
		EMSG("%s Invalid input parameter\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if(srclen % 16u != 0u) {
		EMSG("%s %d:cipher text should be aligned 16!\n", __func__, __LINE__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = params[1].memref.buffer;
	dstlen = params[1].memref.size;
	if (dst == NULL) {
		EMSG("%s Invalid input parameter\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	if(dstlen < sizeof(hb_key_meta_data)) {
		EMSG("%s %d:dstlen should be bigger than sizeof hb_key_meta_data!\n", __func__, __LINE__);
		return TEE_ERROR_SHORT_BUFFER;
	}

	secload_len = srclen;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	secload = TEE_Malloc(secload_len, TEE_MALLOC_FILL_ZERO);
	if(secload == NULL) {
		EMSG("%s %d:TEE_Malloc failed!\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	/*kek解密整个数据结构，拿到整个解密后的数据块*/
	res = hb_kek_crypt_cbc(EN_MODE_DECRYPT, src, srclen, secload, &secload_len);
	if(res) {
		EMSG("%s %d:kek decrypt failed! res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	res = hb_secsave_hash_check(secload, secload_len);
	if(res) {
		EMSG("%s %d:secsave_hash_check failed! res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_meta_data = (hb_key_meta_data *)(void *)secload;

	TEE_MemMove(dst, key_meta_data, (uint32_t)sizeof(hb_key_meta_data));
	params[1].memref.size = (uint32_t)sizeof(hb_key_meta_data);

_exit:
	TEE_Free(secload);
	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief encrypt data
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			  params[0] (in) (memref) input data
 * @param[out] params: output params
 * 			  params[1] (out) (memref) encrypted data
 *
 * @retval TEE_SUCCESS:import success
 * @retval !=TEE_SUCCESS:import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_secsave_store(void __unused *session,
					  uint32_t param_types,
					  TEE_Param params[4])
{
	uint32_t size = TEE_SHA256_HASH_SIZE;
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	TEE_Result res = TEE_SUCCESS;
	uint8_t *src, *dst, *plaload;
	uint32_t srclen, dstlen, plaload_len;
	if (param_types != exp_param_types) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = params[0].memref.buffer;
	srclen = params[0].memref.size;
	if (src == NULL || srclen == 0u) {
		EMSG("%s Invalid input parameter\n", __func__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	dst = params[1].memref.buffer;
	dstlen = params[1].memref.size;
	if (dst == NULL || dstlen == 0u) {
		EMSG("%s %d Invalid input parameter\n", __func__, __LINE__);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	/*needlen shoud include cbc padding and sha256 hash*/
	if(srclen % 16u != 0u) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		plaload_len = ROUNDUP(srclen + TEE_SHA256_HASH_SIZE, 16u);
	} else {
		plaload_len = srclen + TEE_SHA256_HASH_SIZE + 16u;
	}

	if(dstlen < plaload_len) {
		EMSG("%s %d: dstlen should lager than %d\n", __func__, __LINE__, plaload_len);
		return TEE_ERROR_SHORT_BUFFER;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	plaload = TEE_Malloc(plaload_len, TEE_MALLOC_FILL_ZERO);
	if(plaload == NULL) {
		EMSG("%s %d:TEE_Malloc failed!\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	TEE_MemMove(plaload, src, srclen);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	res = hb_md_digest(TA_ALGO_SHA256, src, &srclen, plaload + srclen, &size);
	if(res) {
		EMSG("%s %d:sha256 failed! res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	res = hb_kek_crypt_cbc(EN_MODE_ENCRYPT, plaload, srclen + TEE_SHA256_HASH_SIZE, dst, &dstlen);
	if(res) {
		EMSG("%s %d:kek decrypt failed! res 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	params[1].memref.size = dstlen;

_exit:
	TEE_Free(plaload);
	return res;
}

/**
 * @NO{S21E05C03U}
 * @brief check key is sym key type
 *
 * @param[in] keytype: key type need to check
 *
 * @retval TEE_SUCCESS: export success
 * @retval !=TEE_SUCCESS: export fail
 * @callgraph
 * @callergraph
 * @design
 */
static bool hobot_secsave_issymkeytype(uint32_t keytype)
{
	bool bret;
	switch (keytype) {
		case TEE_TYPE_AES:
		case TEE_TYPE_DES:
		case TEE_TYPE_DES3:
		case TEE_TYPE_SM4:
		case TEE_TYPE_HMAC_MD5:
		case TEE_TYPE_HMAC_SHA1:
		case TEE_TYPE_HMAC_SHA224:
		case TEE_TYPE_HMAC_SHA256:
		case TEE_TYPE_HMAC_SHA384:
		case TEE_TYPE_HMAC_SHA512:
		case TEE_TYPE_HMAC_SM3:
		case TEE_TYPE_GENERIC_SECRET:
		case TEE_TYPE_HMAC_SHA3_224:
		case TEE_TYPE_HMAC_SHA3_256:
		case TEE_TYPE_HMAC_SHA3_384:
		case TEE_TYPE_HMAC_SHA3_512:
			bret = true;
			break;
		default:
			bret = false;
			break;
	}
	return bret;
}

static TEE_Result hobot_km_export_encrypt_data(struct key_header_t *key_head,
	hb_key_desc *desc, hb_key_desc *p_desc, uint32_t keydata_len,
	TEE_Param *params, uint8_t *encode_buf, uint8_t *outbuf, uint32_t *outlen)
{
	uint32_t crypt_len, needlen;
	TEE_Result res = TEE_SUCCESS;

	key_head->magic = EXPORT_KEY_MAGIC;
	key_head->keycurve = desc->srv.export_req.key_curve;
	key_head->keytype = desc->srv.export_req.key_type;
	key_head->keysize = desc->srv.export_req.key_bit_len;
	key_head->keydata_len = keydata_len;

	if((p_desc->srv.export_req.key_export_flag & HB_KF_PORT_PUBKEY) == 0u)
	{
		crypt_len = keydata_len + (uint32_t)sizeof(struct key_header_t);

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		needlen = ROUNDUP(crypt_len + 1u, 16u);

		if(*outlen < needlen) {
			res = TEE_ERROR_SHORT_BUFFER;
			params[1].memref.size = needlen;
			return res;
		}
		res = hb_kek_crypt_cbc(EN_MODE_ENCRYPT, encode_buf, crypt_len, outbuf, outlen);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s %d:hb_kek_crypt_cbc failed! ret 0x%x\n", __func__, __LINE__, res);
			return res;
		}
	} else {
		*outlen = keydata_len;
		TEE_MemMove(outbuf, key_head->keydata, keydata_len);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		TEE_MemFill(outbuf + keydata_len, 0, (uint32_t)sizeof(struct key_header_t));
	}
	params[2].memref.size = *outlen;
	return TEE_SUCCESS;
}

static TEE_Result hobot_secsave_get_export_key_from_pta(TEE_Param *params,
	hb_key_desc *p_desc, hb_key_desc *desc,
	uint8_t *rawbuf, uint32_t *rawbufsize)
{
	TEE_Result res;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_TASessionHandle session_in;
	uint32_t ret_orig = 0;
	uint32_t params_types_in;
	TEE_Param params_in[4];
	hb_key_export_req *p_desc_export_req;
	hb_key_export_req *desc_export_req = &desc->srv.export_req;
	hb_key_info_req *desc_info_req = &desc->srv.info_req;
	void  **params_in1_memref_buffer = &params_in[1].memref.buffer;
	uint32_t *params_in1_memref_size = &params_in[1].memref.size;
	void  **params_in2_memref_buffer = &params_in[2].memref.buffer;
	uint32_t *params_in2_memref_size = &params_in[2].memref.size;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session_in, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, res, ret_orig);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	p_desc_export_req = &p_desc->srv.export_req;

	desc_info_req->key_id = p_desc_export_req->key_id;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	params_types_in = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_MEMREF_INOUT,
					TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	params_in[0].value.a = params[0].value.a;
	*params_in1_memref_buffer = desc;
	desc->magic = HB_KM_HEAD_MAGIC;
	*params_in1_memref_size = (uint32_t)sizeof(hb_key_desc);
	res = TEE_InvokeTACommand(session_in, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_GET_KEY_INFO, params_types_in, params_in, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_GET_KEY_INFO failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(session_in);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	desc_export_req->key_curve = desc_info_req->key_curve;
	desc_export_req->key_type = desc_info_req->key_type;
	desc_export_req->key_bit_len = desc_info_req->key_bit_len;
	desc->magic = HB_KM_HEAD_MAGIC;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	params_types_in = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_MEMREF_INOUT,
					TEE_PARAM_TYPE_MEMREF_OUTPUT, TEE_PARAM_TYPE_NONE);
	desc_export_req->key_id = p_desc_export_req->key_id;
	desc_export_req->key_format = HB_KEY_ENC_TYPE_PEM;
	if(p_desc_export_req->key_export_flag & HB_KF_PORT_PUBKEY){
		desc_export_req->key_export_flag |= HB_KF_PORT_PUBKEY;
	} else {
		desc_export_req->key_export_flag &= (~HB_KF_PORT_PUBKEY);
	}
	*params_in2_memref_buffer = rawbuf;
	*params_in2_memref_size = *rawbufsize;
	params_in[0].value.a = params[0].value.a;
	*params_in1_memref_buffer = desc;
	*params_in1_memref_size = (uint32_t)sizeof(hb_key_desc);
	res = TEE_InvokeTACommand(session_in, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_EXPORT_KEY, params_types_in, params_in, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d: failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(session_in);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	*rawbufsize = *params_in2_memref_size;
	TEE_CloseTASession(session_in);
_exit:
	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief export raw key
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			  params[0] (in) (value) part id
 * @param[out] params: output params
 * 			  params[1] (inout) (memref) desc struct
 *
 * @retval TEE_SUCCESS:import success
 * @retval !=TEE_SUCCESS:import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_export_raw(void __unused *session,
					    uint32_t param_types,
					    TEE_Param params[4])
{
	TEE_Result res;
	uint8_t *outbuf, *rawbuf = NULL,*encode_buf = NULL;
	uint32_t outlen, rawbufsize, keydata_len, encode_len;
	hb_key_desc *desc = NULL;
	hb_key_desc *p_desc = NULL;
	struct key_header_t *key_head = NULL;
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INOUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT, TEE_PARAM_TYPE_NONE);

	if (exp_param_types != param_types) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	desc = TEE_Malloc((uint32_t)sizeof(hb_key_desc), TEE_MALLOC_FILL_ZERO);
	if (desc == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	/*take the maximum symkey len*/
	rawbufsize = HSM_KEY_SIZE_MAX;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	rawbuf = TEE_Malloc(rawbufsize*3u, TEE_MALLOC_FILL_ZERO);
	if (rawbuf == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		TEE_Free(desc);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	encode_buf = rawbuf + HSM_KEY_SIZE_MAX;
	encode_len = HSM_KEY_SIZE_MAX*2u;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_desc = (hb_key_desc *)params[1].memref.buffer;
	res = hobot_secsave_get_export_key_from_pta(params, p_desc, desc, rawbuf, &rawbufsize);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01

	if (res != TEE_SUCCESS) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	outbuf = params[2].memref.buffer;
	outlen = params[2].memref.size;
	if(outlen < (rawbufsize + sizeof(struct key_header_t))) {
		res = TEE_ERROR_SHORT_BUFFER;
		EMSG("%s %d: failed! ret 0x%x outlen %d needlen %ld\n", __func__, __LINE__, res, outlen, (rawbufsize + sizeof(struct key_header_t)));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	if(p_desc->srv.export_req.key_export_flag & HB_KF_PORT_PUBKEY) {
		encode_buf = outbuf;
		encode_len = outlen;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_head = (struct key_header_t *)(void *)encode_buf;
	keydata_len = encode_len - (uint32_t)sizeof(struct key_header_t);

	res = hb_km_encode_key(&desc->srv.export_req, rawbuf, rawbufsize, key_head->keydata, &keydata_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d: failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	res = hobot_km_export_encrypt_data(key_head, desc, p_desc, keydata_len,
		params, encode_buf, outbuf, &outlen);

_exit:
	TEE_Free(rawbuf);
	TEE_Free(desc);
	return res;
}

static TEE_Result custom_cloud_pubkey_import(int64_t *keyid)
{
	uint8_t* key_data;
	uint32_t keydata_len;
	uint32_t key_type;
	uint32_t key_size;
	TEE_Result res;

	res = hb_search_key("cloud_pub_key", keyid);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		res = hobot_customer_get_cloud_pub_key(&key_data, &keydata_len, &key_type, &key_size);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s %d:cloud_pub_key get failed\n", __func__, __LINE__);
			return res;
		}
		res = hb_km_import_key_raw(key_data, keydata_len, key_type, key_size, 0, "cloud_pub_key", keyid, NULL);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("%s %d:cloud_pub_key import failed\n", __func__, __LINE__);
			return res;
		}
	}
	return res;
}

#define MIN_OUTPUT_LEN 256u

static TEE_Result hobot_secsave_get_specexport_key_from_pta(TEE_Param *params, hb_key_info_req *desc_info,
	hb_key_desc *desc, hb_key_export_req *desc_export,
	uint8_t *rawbuf, uint32_t *rawbufsize)
{
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	TEE_TASessionHandle session_in;
	uint32_t ret_orig = 0;
	TEE_Result res;
	uint32_t params_types_in;
	TEE_Param params_in[4];
	uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &session_in, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x ret_orig 0x%x\n", __func__, __LINE__, res, ret_orig);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	desc_info->key_id = (key_serial_t)params[0].value.a;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	params_types_in = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_MEMREF_INOUT,
					TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
	params_in[0].value.a = part_id;
	params_in[1].memref.buffer = desc;
	params_in[1].memref.size = (uint32_t)sizeof(hb_key_desc);
	res = TEE_InvokeTACommand(session_in, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_GET_KEY_INFO, params_types_in, params_in, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_GET_KEY_INFO failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(session_in);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	if(!hobot_secsave_issymkeytype(desc_info->key_type)) {
		EMSG("%s %d:spec read only support Symmetric key type, keytype 0x%x\n",
			__func__, __LINE__, params_in[1].value.a);
		TEE_CloseTASession(session_in);
		res = TEE_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	params_types_in = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_MEMREF_INOUT,
					TEE_PARAM_TYPE_MEMREF_OUTPUT, TEE_PARAM_TYPE_NONE);
	memset(desc, 0, sizeof(hb_key_desc));
	memset(params_in, 0, sizeof(TEE_Param) * 4u);
	desc_export->key_id = (key_serial_t)params[0].value.a;
	desc->magic = HB_KM_HEAD_MAGIC;
	params_in[2].memref.buffer = rawbuf;
	params_in[2].memref.size = *rawbufsize;
	params_in[0].value.a = part_id;
	params_in[1].memref.buffer = desc;
	params_in[1].memref.size = (uint32_t)sizeof(hb_key_desc);
	res = TEE_InvokeTACommand(session_in, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_EXPORT_KEY, params_types_in, params_in, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CMD_EXPORT_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
		TEE_CloseTASession(session_in);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	*rawbufsize = params_in[2].memref.size;
	TEE_CloseTASession(session_in);

_exit:
	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief special export key
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			  params[0] (in) (value) key_id
 * @param[out] params: output params
 * 			  params[1] (out) (memref) export key data
 *
 * @data_read s_custom_cloud_pubkey: custom cloud pubkey
 *
 * @retval TEE_SUCCESS: export success
 * @retval !=TEE_SUCCESS: export fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_secsave_export_spec(void __unused *session,
					    uint32_t param_types,
					    TEE_Param params[4])
{
	TEE_Result res;
	int64_t keyid;
	uint8_t *outbuf, *rawbuf = NULL;
	uint32_t outlen, rawbufsize;
	hb_key_desc *desc = NULL;
	hb_key_info_req *desc_info;
	hb_key_export_req *desc_export;
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	if (exp_param_types != param_types) {
		EMSG("%s:param_types error!param_types is 0x%x\n", __func__, param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	desc = TEE_Malloc((uint32_t)sizeof(hb_key_desc), TEE_MALLOC_FILL_ZERO);
	if (desc == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	desc_info = &desc->srv.info_req;
	desc_export = &desc->srv.export_req;
	/*take the maximum symkey len*/
	rawbufsize = 1024 / 8;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rawbuf = TEE_Malloc(rawbufsize, TEE_MALLOC_FILL_ZERO);
	if (rawbuf == NULL) {
		EMSG("%s %d:malloc failed\n", __func__, __LINE__);
		TEE_Free(desc);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	res = hobot_secsave_get_specexport_key_from_pta(params, desc_info, desc, desc_export, rawbuf, &rawbufsize);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:hobot_secsave_get_specexport_key_from_pta 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	outbuf = params[1].memref.buffer;
	outlen = params[1].memref.size;
	if (outlen < MIN_OUTPUT_LEN) {
		EMSG("outlen less than 256");
		res = TEE_ERROR_SHORT_BUFFER;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	res = custom_cloud_pubkey_import(&keyid);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:custom_cloud_pubkey_import 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	res = hb_akcipher_crypt(TA_ALGO_RSAES_PKCS1_V1_5, EN_MODE_ENCRYPT, (uint8_t *)&keyid, (uint32_t)sizeof(uint64_t),
				rawbuf, rawbufsize, outbuf, &outlen, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:hb_akcipher_crypt failed! ret 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	res = delete_imported_key(keyid);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:delete_imported_key 0x%x\n", __func__, __LINE__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto _exit;
	}
	params[1].memref.size = outlen;

_exit:
	TEE_Free(rawbuf);
	TEE_Free(desc);
	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief show key list
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			params[0] (in) (value) a: key type or IMP_ENCKEY_MAGIC
 * 			params[1] (in) (memref) update key data
 *			params[2] (in) (value) a: target keyid
 *
 * @retval TEE_SUCCESS: import success
 * @retval !=TEE_SUCCESS: import fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_km_show_key(void __unused *session,
					  uint32_t param_types,
					  TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	const TEE_UUID km_uuid = HB_KM_PTA_UUID;
	uint32_t ret_orig = 0;
	TEE_TASessionHandle km_session;

	res = TEE_OpenTASession(&km_uuid, TEE_TIMEOUT_INFINITE, 0, params, &km_session, &ret_orig);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:TEE_OpenTASession failed! ret 0x%x\n", __func__, __LINE__, res);
		return res;
	}

	res = TEE_InvokeTACommand(km_session, TEE_TIMEOUT_INFINITE, HB_KM_PTA_CMD_SHOW_KEY, param_types, params, NULL);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("%s %d:HB_KM_PTA_CLEAR_ALL_KEY failed! ret 0x%x\n", __func__, __LINE__, res);
	}

	TEE_CloseTASession(km_session);

	return res;
}

/**
 * @NO{S21E05C03I}
 * @brief TA create entry point
 *
 * @retval TEE_SUCCESS: create success
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
TEE_Result TA_CreateEntryPoint(void)
{
	// uint8_t* key_data;
	// uint32_t keydata_len;
	// uint32_t key_type;
	// uint32_t key_size;
	// int64_t keyid;
	// TEE_Result res;

	// if (s_custom_sec_prikey.is_inited == 0) {
	// 	res = hb_search_key("custom_sec_prikey", &keyid);
	// 	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	// 	if (res != TEE_SUCCESS) {
	// 		res = hobot_customer_get_security_pri_key(&key_data, &keydata_len, &key_type, &key_size);
	// 		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	// 		if (res != TEE_SUCCESS) {
	// 			EMSG("%s %d:s_custom_sec_prikey get failed\n", __func__, __LINE__);
	// 			return res;
	// 		}
	// 		res = hb_km_import_key_raw(key_data, keydata_len, key_type, key_size, 0, "custom_sec_prikey", &keyid);
	// 		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	// 		if (res != TEE_SUCCESS) {
	// 			EMSG("%s %d:s_custom_sec_prikey import failed\n", __func__, __LINE__);
	// 			return res;
	// 		}
	// 	}
	// 	s_custom_sec_prikey.keyid = keyid;
	// 	s_custom_sec_prikey.is_inited = 1;
	// }
	// DMSG("%s %s %d finish", __FILE__, __func__, __LINE__);
	return TEE_SUCCESS;
}

/**
 * @NO{S21E05C03I}
 * @brief TA destroy entry point
 *
 * @retval none
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
void TA_DestroyEntryPoint(void)
{
	return;
}

/**
 * @NO{S21E05C03I}
 * @brief open session
 *
 * @param[in] param_types: using param types
 * @param[in] params: using params
 * @param[in] session: using session
 *
 * @retval TEE_SUCCESS: open session success
 * @retval !=TEE_SUCCESS: open session fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
TEE_Result TA_OpenSessionEntryPoint(uint32_t __unused param_types,
					TEE_Param __unused params[4],
					void __unused **session)
{
	return TEE_SUCCESS;
}

/**
 * @NO{S21E05C03I}
 * @brief close session
 *
 * @param[in] session: using session
 *
 * @retval TEE_SUCCESS: hash check success
 * @retval !=TEE_SUCCESS: hash check fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
void TA_CloseSessionEntryPoint(void __unused *session)
{
}

/**
 * @NO{S21E05C03I}
 * @brief session command entry
 *
 * @param[in] session: using session
 * @param[in] command: using command
 * @param[in] param_types: using param_types
 * @param[in] params: using params
 *
 * @retval TEE_SUCCESS: command success
 * @retval !=TEE_SUCCESS:command fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
TEE_Result TA_InvokeCommandEntryPoint(void *session, uint32_t command,
				      uint32_t param_types, TEE_Param params[4])
{
	switch (command) {
	case HOBOT_KM_CMD_GEN_KEY:
		return hobot_km_generate_key(session, param_types, params);
	case HOBOT_KM_CMD_DEL_KEY:
		return hobot_km_delete_key(session, param_types, params);
	case HOBOT_KM_CMD_SEARCH_KEY:
		return hobot_km_search_key(session, param_types, params);
	case HOBOT_KM_CMD_GET_INFO:
		return hobot_km_get_keyinfo(session, param_types, params);
	case HOBOT_KM_CMD_DERIVE_KEY:
		return hobot_km_derive_key(session, param_types, params);
	case HOBOT_KM_CMD_CLEAR_ALL:
		return hobot_km_clear_all_key(session, param_types, params);
	case HOBOT_KM_CMD_EXPORT_KEY:
		return hobot_km_export_raw(session, param_types, params);
	case HOBOT_SECSAVE_CMD_UPDATE:
		return hobot_sk_update_key(session, param_types, params);
	case HOBOT_SECSAVE_CMD_IMPORT_RAW:
		return hobot_secsave_import_raw(session, param_types, params);
	case HOBOT_SECSAVE_CMD_IMPORT_ENC:
		return hobot_secsave_import_enc(session, param_types, params);
	case HOBOT_SECSAVE_CMD_INFO_INQ:
		return hobot_secsave_info_inquire(session, param_types, params);
	case HOBOT_SECSAVE_CMD_STORE:
		return hobot_secsave_store(session, param_types, params);
	case HOBOT_SECSAVE_CMD_EXPORT_KEY_SPEC:
		return hobot_secsave_export_spec(session, param_types, params);
	case HOBOT_SECSAVE_CMD_SHOW_KEY:
		return hobot_km_show_key(session, param_types, params);
	default:
		EMSG("Command ID 0x%x is not supported", command);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}
