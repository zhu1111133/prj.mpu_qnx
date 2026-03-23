/**
 * @file hb_autosense_pta.c
 *
 * @NO{S06E08C09}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <kernel/pseudo_ta.h>

#include "hb_autosense_pta.h"
#include "hb_autosense_ipc.h"

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief Read  autosense interface for optee invokecmd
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
static TEE_Result hobot_autosense_read(uint32_t types,
				       TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t bank;
	uint32_t val;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	bank = params[0].value.a;
	res = hsm_ipc_autosense_read(bank, &val);
	if (res != (uint32_t)TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
	} else {
		params[0].value.a = val;
	}
	return res;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief write autosense interface for optee invokecmd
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
static TEE_Result hobot_autosense_write(uint32_t types,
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
	res = hsm_ipc_autosense_write(bank, val);
	if (res != (uint32_t)TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
	}
	return res;
}

/**
 * @NO{S06E08C09}
 * @ASIL{B}
 * @brief make autosense modify take effect interface for optee invokecmd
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
static TEE_Result
hobot_autosense_keep_reset(uint32_t types,
			  TEE_Param params[TEE_NUM_PARAMS] __unused)
{
	TEE_Result res = TEE_SUCCESS;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hsm_ipc_autosense_keep_reset();
	if (res != (uint32_t)TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
	}
	return res;
}

static TEE_Result
hobot_autosense_flush_reset(uint32_t types,
			  TEE_Param params[TEE_NUM_PARAMS] __unused)
{
	TEE_Result res = TEE_SUCCESS;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hsm_ipc_autosense_flush_reset();
	if (res != (uint32_t)TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
	}
	return res;
}

static TEE_Result hobot_autosense_clear(uint32_t types,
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

	res = hsm_ipc_autosense_clear();
	if (res != (uint32_t)TEE_SUCCESS) {
		EMSG("%s %d:ERROR, ret 0x%x\n", __func__, __LINE__, res);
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
static TEE_Result invoke_command(void *session __unused, uint32_t cmd,
				 uint32_t ptypes,
				 TEE_Param params[TEE_NUM_PARAMS])
{
	switch (cmd) {
	case TA_AUTOSENSE_CMD_READ:
		return hobot_autosense_read(ptypes, params);
	case TA_AUTOSENSE_CMD_KEEP_RESET:
		return hobot_autosense_keep_reset(ptypes, params);
	case TA_AUTOSENSE_CMD_FLUSH_RESET:
		return hobot_autosense_flush_reset(ptypes, params);
	case TA_AUTOSENSE_CMD_DEBUG_WRITE:
		return hobot_autosense_write(ptypes, params);
	case TA_AUTOSENSE_CMD_DEBUG_CLEAR:
		return hobot_autosense_clear(ptypes, params);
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
 * @def register autosense pta interface
 */
pseudo_ta_register(.uuid = HB_AUTOSENSE_UUID, .name = AUTOSENSE_PTA_NAME,
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
			    TA_FLAG_DEVICE_ENUM,
		   .invoke_command_entry_point = invoke_command,
		   .open_session_entry_point = open_session,
		   .close_session_entry_point = close_session);
