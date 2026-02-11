/**
 * @file hb_lifecycle_pta.c
 *
 * @NO{S06E08C08}
 *
 * @ASIL{B}
 *
 */
#include <kernel/pseudo_ta.h>
#include <mm/core_mmu.h>
#include "hb_lifecycle_pta.h"
#include "hb_lifecycle_ipc.h"
#include <kernel/delay.h>
#include <kernel/thread.h>
#include <kernel/thread_private.h>
#include "hsm_ipc_service.h"

/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief get lifecycle state from hsm optee interface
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
static TEE_Result hobot_lifecycle_read(uint32_t types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t state;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = hsm_ipc_lifecycle_read(&state);
	if(res != (uint32_t)TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	params[0].value.a = state;
	return res;
}

static TEE_Result hobot_debugctrl_read(uint32_t types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	uint32_t *debugctrl_vaddr;
	TEE_Result res = TEE_SUCCESS;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {

		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	debugctrl_vaddr = core_mmu_add_mapping(MEM_AREA_IO_SEC, APB_REG_DEBUG_CTRL, 4);
	params[0].value.a = *debugctrl_vaddr;
	return res;
}

static uint32_t run_thread_count(void)
{
	int i = 0;
	uint32_t count = 0;

	for (i = 0; i < CFG_NUM_THREADS; i++) {
		if (threads[i].state != THREAD_STATE_FREE) {
			count++;
		}
	}

	return count;
}

static TEE_Result hobot_optee_stat_read(uint32_t types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	uint16_t   part_type = 0;
	uint16_t   part_id = 0;
	uint32_t   ret_val = TEE_SUCCESS;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {

		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ret_val = hsm_ipc_get_part(&part_type, &part_id);
	if(ret_val != 0U) {
		EMSG("get hsm ipc part ip failed .\n");
		return (TEE_Result)ret_val;
	}

	ret_val = hsm_ipc_pm_setlock(part_type, 1);
	if(ret_val != 0U) {
		EMSG("set hsm ipc failed .\n");
	}

	params[0].value.a = run_thread_count();

	return TEE_SUCCESS;
}

static TEE_Result hobot_optee_enable_ipc(uint32_t types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	uint16_t   part_type = 0;
	uint16_t   part_id = 0;
	uint32_t   ret_val = TEE_SUCCESS;

	(void) params;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {

		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ret_val = hsm_ipc_get_part(&part_type, &part_id);
	if(ret_val != 0U) {
		EMSG("get hsm ipc part ip failed .\n");
		return (TEE_Result)ret_val;
	}

	ret_val = hsm_ipc_pm_setlock(part_type, 0);
	if(ret_val != 0U) {
		EMSG("set hsm ipc failed .\n");
	}

	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C08}
 * @ASIL{B}
 * @brief write lifecycle state to hsm optee interface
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
static TEE_Result hobot_lifecycle_write(uint32_t types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t state;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("entry type error!! types %d\n", types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	state = params[0].value.a;
	res = hsm_ipc_lifecycle_write(state);
	if(res != (uint32_t)TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}
	return res;
}

static TEE_Result hobot_lifecycle_auth_write(uint32_t types,
					TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t state;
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
	state = params[0].value.a;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	nouce = params[1].memref.buffer;
	nouce_size = params[1].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	iv = params[2].memref.buffer;
	iv_size = params[2].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gmac = params[3].memref.buffer;
	gmac_size = params[3].memref.size;
	res = hsm_ipc_lifecycle_auth_write(state, nouce, nouce_size, iv, iv_size, gmac, gmac_size);
	if(res != (uint32_t)TEE_SUCCESS) {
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
	switch (cmd) {
	case TA_LIFECYCLE_CMD_READ:
		return hobot_lifecycle_read(ptypes, params);
	case TA_LIFECYCLE_CMD_WRITE:
		return hobot_lifecycle_write(ptypes, params);
	case TA_LIFECYCLE_CMD_AUTH_WRITE:
		return hobot_lifecycle_auth_write(ptypes, params);
	case TA_DEBUGCTRL_READ:
		return hobot_debugctrl_read(ptypes, params);
	case TA_OPTEE_STAT_READ:
		return hobot_optee_stat_read(ptypes, params);
	case TA_OPTEE_ENABLE_IPC:
		return hobot_optee_enable_ipc(ptypes, params);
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
	return;
}

/**
 * @def register lifecycle pta interface
 */
pseudo_ta_register(.uuid = HB_LIFECYCLE_UUID, .name = LIFECYCLE_PTA_NAME,
			.flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
				TA_FLAG_DEVICE_ENUM,
			.invoke_command_entry_point = invoke_command,
			.open_session_entry_point = open_session,
			.close_session_entry_point = close_session);
