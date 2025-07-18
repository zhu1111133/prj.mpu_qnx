/**
 * @file hb_secure_storage_ta.c
 *
 * @NO{S06E05C10}
 * @ASIL{B}
 */
#include <inttypes.h>
#include <tee_api.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <kernel/pseudo_ta.h>
#include <string.h>
#include <malloc.h>
#include <crypto/crypto.h>

#include "optee_log_pta.h"
#include "optee_log.h"

static struct hobot_opee_log_handle *pta_log_handle[2] = {NULL, NULL};
static uint32_t pta_log_buf_len = 0;

static TEE_Result TA_opteelog_read(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t rp, wp;
	uint32_t readsize, datalen;
	char *readaddr;
	uint32_t data_ops;
	uint32_t pos;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_OUTPUT,
						   TEE_PARAM_TYPE_VALUE_INPUT,
							TEE_PARAM_TYPE_NONE,
							TEE_PARAM_TYPE_NONE);

	if (exp_param_types != param_types) {
		EMSG("bad para");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	readsize = params[0].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	readaddr = params[0].memref.buffer;
	pos = params[1].value.a;

	res = hobot_log_handle_get_wprp_check(pta_log_handle[pos], &rp, &wp, pta_log_buf_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("Check fail res %x", res);
		return res;
	}

	if ((rp + 1U) % pta_log_buf_len == wp) {
		params[0].memref.size = 0;
		return TEE_SUCCESS;
	}

	if (rp < wp) {
		datalen = wp - rp - 1U;
	} else {
		datalen = pta_log_buf_len - rp - 1U + wp;
	}

	if (datalen < readsize)
		readsize = datalen;

	data_ops = (rp + 1U) % pta_log_buf_len;

	if (data_ops + readsize >= pta_log_buf_len) {
		memcpy(readaddr, &pta_log_handle[pos]->log_buf[data_ops],
			(size_t)pta_log_buf_len - data_ops);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(readaddr + pta_log_buf_len - data_ops, &pta_log_handle[pos]->log_buf[0],
			(size_t)readsize + data_ops - pta_log_buf_len);
	} else {
		memcpy(readaddr, &pta_log_handle[pos]->log_buf[data_ops], readsize);
	}

	pta_log_handle[pos]->rp = (rp + readsize) % pta_log_buf_len;

	params[0].memref.size = readsize;

	return res;
}

static TEE_Result OpenSessionEntryPoint(uint32_t __unused param_types,
				    TEE_Param __unused params[4],
				    void __unused **session)
{
	pta_log_handle[0] = opteelog_get_currenthandle();
	if (pta_log_handle[0] == NULL)
		return TEE_ERROR_BAD_STATE;

	pta_log_handle[1] = opteelog_get_pasthandle();
	pta_log_buf_len = opteelog_getlen();
	return TEE_SUCCESS;
}

static void CloseSessionEntryPoint(void __unused *session)
{
	return;
}

static TEE_Result InvokeCommandEntryPoint(void *session,
				      uint32_t command,
				      uint32_t param_types,
				      TEE_Param params[4])
{
	switch (command) {
	case TA_OPTEELOG_READ:
		return TA_opteelog_read(session, param_types, params);
	default:
		EMSG("Command ID 0x%x is not supported", command);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}

pseudo_ta_register(.uuid = PTA_OPTEELOG_UUID, .name = OPTEE_LOG_PTA_NAME,
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
			    TA_FLAG_DEVICE_ENUM,
		   .invoke_command_entry_point = InvokeCommandEntryPoint,
		   .open_session_entry_point = OpenSessionEntryPoint,
		   .close_session_entry_point = CloseSessionEntryPoint);
