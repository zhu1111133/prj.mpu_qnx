/**
 * @file hsm_fw_update_pta.c
 *
 * @NO{S06E08C11}
 *
 * @ASIL{B}
 *
 */

#include <string.h>
#include <kernel/pseudo_ta.h>
#include <crypto/crypto.h>
#include <crypto/crypto_impl.h>
#include "hsm_fw_update_pta.h"
#include "hsm_fw_update_ipc.h"

/**
 * @def PTR_CHECK
 * @brief check pointer is NULL
 */
#define PTR_CHECK(ptr)                                                         \
	{                                                                      \
		if (ptr == NULL) {                                               \
			EMSG("%s %d:input ptr is NULL\n", __func__, __LINE__); \
			return TEE_ERROR_BAD_PARAMETERS;                               \
		} \
	}

/**
 * @def RES_CHECK
 * @brief check res is success
 */
#define RES_CHECK(res)                                                       \
	{                                                                    \
		if (res != TEE_SUCCESS) {                                     \
			EMSG("%s %d:failed! res 0x%x\n", __func__, __LINE__, \
			     res);                                           \
			return res;                                                  \
		} \
	}

static TEE_Result hobot_hsm_fw_init(uint32_t types,
				    TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t fw_type;
	uint8_t *cert_addr;
	uint32_t cert_size;
	uint8_t *hsm_fw_addr;
	uint32_t hsm_fw_size;
	uint8_t *nouce_addr;
	uint32_t nouce_size;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				     TEE_PARAM_TYPE_MEMREF_INPUT,
				     TEE_PARAM_TYPE_MEMREF_INPUT,
				     TEE_PARAM_TYPE_MEMREF_OUTPUT)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	fw_type = params[0].value.a;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cert_addr = params[1].memref.buffer;
	cert_size = params[1].memref.size;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hsm_fw_addr = params[2].memref.buffer;
	hsm_fw_size = params[2].memref.size;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	nouce_addr = params[3].memref.buffer;
	nouce_size = params[3].memref.size;

	res = hsm_ipc_fw_update_init(fw_type, cert_addr, cert_size, hsm_fw_addr,
				     hsm_fw_size, nouce_addr, &nouce_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}
	return res;
}

static TEE_Result hobot_hsm_fw_auth(uint32_t types,
				    TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t fw_type;
	uint8_t *signature;
	uint32_t sig_size;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				     TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	fw_type =  params[0].value.a;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	signature = params[1].memref.buffer;
	sig_size = params[1].memref.size;

	res = hsm_ipc_fw_update_auth(fw_type, signature, sig_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}

	return res;
}


static TEE_Result hobot_hsm_fw_recrypt(uint32_t types,
				    TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t fw_type;
	uint8_t *fw_buf;
	uint32_t fw_size;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				     TEE_PARAM_TYPE_MEMREF_INOUT, TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	fw_type = params[0].value.a;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	fw_buf = params[1].memref.buffer;
	fw_size = params[1].memref.size;

	res = hsm_ipc_fw_update_recrypt(fw_type, fw_buf, fw_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}
	return res;
}

static TEE_Result hobot_hsm_fw_load_rca2hsm(uint32_t types,
				    TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t *header;
	uint32_t length;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_MEMREF_INPUT,
					TEE_PARAM_TYPE_NONE,
					TEE_PARAM_TYPE_NONE)) {
		EMSG("%s entry type error!! types %d\n", __func__, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	header = params[1].memref.buffer;
	length = params[1].memref.size;

	res = hsm_ipc_fw_update_load_rca2hsm(header, length);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
	}

	return res;
}

/**
 * @NO{S06E08C11}
 * @ASIL{B}
 * @brief Hsm firmware update pta invoke command interface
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
	case TA_FW_UPDATE_CMD_INIT:
		return hobot_hsm_fw_init(ptypes, params);
	case TA_FW_UPDATE_CMD_AUTH:
		return hobot_hsm_fw_auth(ptypes, params);
	case TA_FW_UPDATE_CMD_RECRYPT:
		return hobot_hsm_fw_recrypt(ptypes, params);
	case TA_FW_UPDATE_CMD_LOAD_RCA:
		return hobot_hsm_fw_load_rca2hsm(ptypes, params);
	default:
		EMSG("cmd not support!! cmd %d\n", cmd);
		break;
	}

	return TEE_ERROR_NOT_IMPLEMENTED;
}

/**
 * @NO{S06E08C11}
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
 * @NO{S06E08C11}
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
 * @def register hsm firmware update pta interface
 */
pseudo_ta_register(.uuid = HSM_FW_UPDATE_UUID, .name = HSM_FW_UPDATE_PTA_NAME,
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
			    TA_FLAG_DEVICE_ENUM,
		   .invoke_command_entry_point = invoke_command,
		   .open_session_entry_point = open_session,
		   .close_session_entry_point = close_session);
