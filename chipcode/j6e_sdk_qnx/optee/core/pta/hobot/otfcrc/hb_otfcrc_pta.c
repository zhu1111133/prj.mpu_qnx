/**
 * @file hb_otfcrc_pta.c
 *
 * @NO{S06E08C08}
 *
 * @ASIL{B}
 *
 */
#include <kernel/pseudo_ta.h>
#include "hb_otfcrc_pta.h"
#include "hb_otfcrc_ipc.h"

/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief
 *
 * @param[in] types: optee param types
 * @param[inout] params: optee params
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hb_otfcrc_init(uint32_t types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t input_reflect;
	uint32_t result_reflect;
	uint32_t poly_mode;
	uint32_t ini_val;
	uint32_t xor_outval;
	uint32_t data_len;
	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	input_reflect = params[0].value.a;
	result_reflect = params[0].value.b;
	poly_mode = params[1].value.a;
	ini_val = params[1].value.b;
	xor_outval = params[2].value.a;
	data_len = params[2].value.b;
	res = hb_ipc_otfcrc_init(input_reflect, result_reflect, poly_mode, ini_val, xor_outval, data_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	return res;
}

/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief
 *
 * @param[in] types: optee param types
 * @param[inout] params: optee params
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hb_otfcrc_fini_getcrc(uint32_t types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t otfcrc;

	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = hb_ipc_otfcrc_fini_getcrc(&otfcrc);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	params[0].value.a = otfcrc;
	return res;
}

/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief
 *
 * @param[in] types: optee param types
 * @param[inout] params: optee params
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hb_otfcrc_fini_checkcrc(uint32_t types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t otfcrc;

	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	otfcrc = params[0].value.a;
	res = hb_ipc_otfcrc_fini_checkcrc(otfcrc);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	return res;
}

/**
 * @NO{S06E08C08}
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
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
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
	IMSG(OTFCRC_PTA_NAME" command %#"PRIx32" ptypes %#"PRIx32"\n", cmd, ptypes);

	switch (cmd) {
	case TA_OTFCRC_CMD_INIT:
		return hb_otfcrc_init(ptypes, params);
	case TA_OTFCRC_CMD_GETCRC:
		return hb_otfcrc_fini_getcrc(ptypes, params);
	case TA_OTFCRC_CMD_CHECKCRC:
		return hb_otfcrc_fini_checkcrc(ptypes, params);
	default:
		EMSG("%s %d:cmd not support!! cmd %d\n", __func__, __LINE__, cmd);
		break;
	}

	return TEE_ERROR_NOT_IMPLEMENTED;
}

/**
 * @NO{S06E08C08}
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
	IMSG("%s %d:entry!!\n", __func__, __LINE__);

	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief optee ta close session interface
 *
 * @param[in] pSessionContext: optee connect session, not used
 *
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
	IMSG("%s %d:entry!!\n", __func__, __LINE__);
	return;
}

/**
 * @def register otfcrc pta interface
 */
pseudo_ta_register(.uuid = HB_OTFCRC_UUID, .name = OTFCRC_PTA_NAME,
			.flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
				TA_FLAG_DEVICE_ENUM,
			.invoke_command_entry_point = invoke_command,
			.open_session_entry_point = open_session,
			.close_session_entry_point = close_session);
