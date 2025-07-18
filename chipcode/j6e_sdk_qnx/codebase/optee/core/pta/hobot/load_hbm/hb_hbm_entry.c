/**
 * @file hb_hbm_entry.c
 *
 * @NO{S06E05C12}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <assert.h>
#include <pta_system.h>
#include <kernel/pseudo_ta.h>
#include <string.h>
#include <string_ext.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <util.h>
#include <kernel/thread_arch.h>
#include <mm/core_memprot.h>
#include "include/hb_hbm_parser.h"
#include "include/hb_load_hbm_pta.h"
#include "include/hb_fw.h"

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief load bpu and set firewall protect
 *
 * @param[inout] info: hbm info struct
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
static TEE_Result hobot_bpu_protect_entry(struct hbm_info *info) {

	TEE_Result res = TEE_SUCCESS;
	IMSG("%s %d:bl31 protect: paddr 0x%lx\n", __func__, __LINE__, info->hbm_start_addr);

	info->status =  bpu_hbm_parse(info);
	if (info->status != LOAD_STA_SUCCUESS) {
		return TEE_ERROR_BAD_STATE;
	}

	return res;
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief clear all hbm info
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
static TEE_Result hobot_bpu_protect_clear(void) {

	TEE_Result res = TEE_SUCCESS;
	IMSG("bl31 protect: clear protect\n");

	bpu_hbm_clear();

	return res;
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief launch bpu, dec&verify hbm, and set firewall protect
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
static TEE_Result hobot_protect_bpu_launch(uint32_t types, TEE_Param params[TEE_NUM_PARAMS])
{
	struct hbm_info *info;
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INOUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	/* Safely get the invocation parameters */
	if (types != exp_param_types) {
		EMSG("%s %d:entry type error, types 0x%x, param types 0x%x\n", __func__, __LINE__, types, exp_param_types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	info = params[0].memref.buffer;
	if (info == NULL || sizeof(*info) != params[0].memref.size) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return hobot_bpu_protect_entry(info);
}

/**
 * @NO{S06E05C12}
 * @ASIL{B}
 * @brief clear hbm info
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
static TEE_Result hobot_protect_bpu_clear(uint32_t types, TEE_Param params[TEE_NUM_PARAMS] __unused)
{
	const uint32_t exp_param_types =
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

	/* Safely get the invocation parameters */
	if (types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	return hobot_bpu_protect_clear();
}


/**
 * @NO{S06E05C12}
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
	IMSG(LOAD_HBM_TA_NAME" command %#"PRIx32" ptypes %#"PRIx32"\n", cmd, ptypes);

	switch (cmd) {
	case TA_LOAD_HBM_CMD_LAUNCH:
		return hobot_protect_bpu_launch(ptypes, params);
	case TA_LOAD_HBM_CMD_CLEAR:
		return hobot_protect_bpu_clear(ptypes, params);
	default:
		EMSG("Command ID %#"PRIx32" is not supported", cmd);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	return TEE_ERROR_NOT_IMPLEMENTED;
}

/**
 * @NO{S06E05C12}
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
 * @NO{S06E05C12}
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
 * @def register lifecycle pta interface
 */
pseudo_ta_register(.uuid = HB_LOAD_HBM_UUID, .name = LOAD_HBM_TA_NAME,
			.flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
				TA_FLAG_DEVICE_ENUM,
			.invoke_command_entry_point = invoke_command,
			.open_session_entry_point = open_session,
			.close_session_entry_point = close_session);
