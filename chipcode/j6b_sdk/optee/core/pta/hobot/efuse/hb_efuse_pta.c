/**
 * @file hb_efuse_pta.c
 *
 * @NO{S06E08C09}
 *
 * @ASIL{B}
 *
 */

#include <kernel/pseudo_ta.h>

#include "hb_efuse_pta.h"
#include "hb_efuse_ipc.h"

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Read  efuse interface for optee invokecmd
 *
 * @param[in] types: optee param types
 * @param[inout] params: optee params
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_efuse_read(uint32_t types,
				   TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t bank;
	uint32_t val;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				     TEE_PARAM_TYPE_VALUE_OUTPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	bank = params[0].value.a;
	res = hsm_ipc_efuse_read(bank, &val);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	} else {
		params[1].value.a = val;
	}
	return res;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief write efuse interface for optee invokecmd
 *
 * @param[in] types: optee param types
 * @param[in] params: optee params
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_efuse_write(uint32_t types,
				   TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t bank;
	uint32_t val;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	bank = params[0].value.a;
	val = params[0].value.b;

	res = hsm_ipc_efuse_write(bank, val);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	return res;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief lock efuse interface for optee invokecmd
 *
 * @param[in] types: optee param types
 * @param[in] params: optee params
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_efuse_lock(uint32_t types,
				   TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t bank;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	bank = params[0].value.a;

	res = hsm_ipc_efuse_lock(bank);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	return res;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief get efuse permissions interface for optee invokecmd
 *
 * @param[in] types: optee param types
 * @param[inout] params: optee params
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_efuse_get_perm(uint32_t types,
				   TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t bank;
	uint32_t perm;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				     TEE_PARAM_TYPE_VALUE_OUTPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	bank = params[0].value.a;

	res = hsm_ipc_efuse_get_perm(bank, &perm);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	} else {
		params[1].value.a = perm;
	}

	return res;
}


/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief get efuse lock status interface for optee invokecmd
 *
 * @param[in] types: optee param types
 * @param[inout] params: optee params
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hobot_efuse_get_lock_status(uint32_t types,
				   TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t bank;
	uint32_t islocked;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				     TEE_PARAM_TYPE_VALUE_OUTPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	bank = params[0].value.a;

	res = hsm_ipc_efuse_get_lock_status(bank, &islocked);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	} else {
		params[1].value.a = islocked;
	}

	return res;
}


static TEE_Result hobot_efuse_destroy_key(uint32_t types,
				   TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t *nouce;
	uint32_t nouce_size;
	uint8_t *iv;
	uint32_t iv_size;
	uint8_t *gmac;
	uint32_t gmac_size;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_MEMREF_INPUT)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	nouce = (uint8_t *)params[1].memref.buffer;
	nouce_size = params[1].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	iv = (uint8_t *)params[2].memref.buffer;
	iv_size = params[2].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gmac = (uint8_t *)params[3].memref.buffer;
	gmac_size = params[3].memref.size;
	res = hsm_ipc_efuse_destroy_key(nouce, nouce_size, iv, iv_size, gmac, gmac_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	return res;
}

static TEE_Result hobot_efuse_host_anti_write(uint32_t types,
				   TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t anti_num;
	uint8_t *nouce;
	uint32_t nouce_size;
	uint8_t *iv;
	uint32_t iv_size;
	uint8_t *gmac;
	uint32_t gmac_size;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_MEMREF_INPUT)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	anti_num = params[0].value.a;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	nouce = params[1].memref.buffer;
	nouce_size = params[1].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	iv = params[2].memref.buffer;
	iv_size = params[2].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gmac = params[3].memref.buffer;
	gmac_size = params[3].memref.size;
	res = hsm_ipc_efuse_host_anti_write(anti_num, nouce, nouce_size, iv, iv_size, gmac, gmac_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	return res;
}

static TEE_Result hobot_efuse_host_anti_read(uint32_t types,
				TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t anti_num;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = hsm_ipc_efuse_host_anti_read(&anti_num);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	} else {
		params[0].value.a = anti_num;
	}
	return res;
}

static TEE_Result hobot_efuse_hsm_anti_update(uint32_t types,
				TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t *header;
	uint32_t length;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	header = params[1].memref.buffer;
	length = params[1].memref.size;

	res = hsm_ipc_efuse_hsm_anti_update(header, length);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}

	return res;
}

static TEE_Result hobot_efuse_hsm_anti_read_fw(uint32_t types,
				TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t anti_num;
	uint8_t *header;
	uint32_t length;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
					TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("%s entry type error!! types %d\n", __func__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	header = params[1].memref.buffer;
	length = params[1].memref.size;

	res = hsm_ipc_efuse_hsm_anti_read(&anti_num, header, length, false);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	} else {
		params[0].value.a = anti_num;
	}
	return res;
}

static TEE_Result hobot_efuse_hsm_anti_read(uint32_t types,
				TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t anti_num;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("%s entry type error!! types %d\n", __func__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = hsm_ipc_efuse_hsm_anti_read(&anti_num, NULL, 0, true);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	} else {
		params[0].value.a = anti_num;
	}
	return res;
}

static TEE_Result hobot_efuse_set_autodebug(uint32_t types,
				   __unused TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = hsm_ipc_efuse_set_autodebug();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	return res;
}

static TEE_Result hobot_efuse_set_normal(uint32_t types,
				   __unused TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = hsm_ipc_efuse_set_normal();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	return res;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief optee command distribute function
 *
 * @param[in] session: optee connect sessions
 * @param[in] cmd: optee cmd id
 * @param[in] ptypes: optee param types
 * @param[inout] params: optee params
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result invoke_command(void *session __unused,
				 uint32_t cmd, uint32_t ptypes,
				 TEE_Param params[TEE_NUM_PARAMS])
{
	switch (cmd) {
	case TA_EFUSE_CMD_READ:
		return hobot_efuse_read(ptypes, params);
	case TA_EFUSE_CMD_WRITE:
		return hobot_efuse_write(ptypes, params);
	case TA_EFUSE_CMD_LOCK:
		return hobot_efuse_lock(ptypes, params);
	case TA_EFUSE_CMD_GET_PERM:
		return hobot_efuse_get_perm(ptypes, params);
	case TA_EFUSE_CMD_GET_LOCK_STATUS:
		return hobot_efuse_get_lock_status(ptypes, params);
	case TA_EFUSE_CMD_DESTROY_KEY:
		return hobot_efuse_destroy_key(ptypes, params);
	case TA_EFUSE_CMD_HOST_ANTI_WRITE:
		return hobot_efuse_host_anti_write(ptypes, params);
	case TA_EFUSE_CMD_HOST_ANTI_READ:
		return hobot_efuse_host_anti_read(ptypes, params);
	case TA_EFUSE_CMD_SET_AUTODEBUG:
		return hobot_efuse_set_autodebug(ptypes, params);
	case TA_EFUSE_CMD_SET_NORMAL:
		return hobot_efuse_set_normal(ptypes, params);
	case TA_EFUSE_CMD_HSM_ANTI_UPDATE:
		return hobot_efuse_hsm_anti_update(ptypes, params);
	case TA_EFUSE_CMD_HSM_ANTI_READ:
		return hobot_efuse_hsm_anti_read(ptypes, params);
	case TA_EFUSE_CMD_HSM_ANTI_READ_FW:
		return hobot_efuse_hsm_anti_read_fw(ptypes, params);
	default:
		EMSG("cmd not support!! cmd %d\n", cmd);
		break;
	}
	return TEE_ERROR_NOT_IMPLEMENTED;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief optee ta open session interface
 *
 * @param[in] ptypes: optee param types, not used
 * @param[in] par: optee params, not used
 * @param[in] session: optee connect session, not used
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result open_session(uint32_t ptypes __unused,
			       TEE_Param par[TEE_NUM_PARAMS] __unused,
			       void **session __unused)
{
	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief optee ta close session interface
 *
 * @param[in] pSessionContext: optee connect session, not used
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void close_session(void *pSessionContext __unused)
{
	return;
}

/**
 * @def register efuse pta interface
 */
pseudo_ta_register(.uuid = HB_EFUSE_UUID, .name = EFUSE_PTA_NAME,
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
			    TA_FLAG_DEVICE_ENUM,
		   .invoke_command_entry_point = invoke_command,
		   .open_session_entry_point = open_session,
		   .close_session_entry_point = close_session);
