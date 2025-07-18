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
#include <kernel/delay.h>
#include <kernel/thread.h>
#include <kernel/thread_private.h>

#if defined(PLATFORM_FLAVOR_j6p) || defined(PLATFORM_FLAVOR_j6e) || defined(PLATFORM_FLAVOR_j6b)
#define LIFECYCLE_ADDR (0xCD77F88U)
#endif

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
	uint32_t state;
	uint32_t *lifecycle_vaddr;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (types != (uint32_t)TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	lifecycle_vaddr = core_mmu_add_mapping(MEM_AREA_IO_SEC, LIFECYCLE_ADDR, 4);
	if(lifecycle_vaddr == NULL) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	state = *lifecycle_vaddr;
	params[0].value.a = state;
	return TEE_SUCCESS;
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
