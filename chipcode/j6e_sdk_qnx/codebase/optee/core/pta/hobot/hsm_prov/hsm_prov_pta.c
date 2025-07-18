#include <string.h>
#include <kernel/pseudo_ta.h>
#include <crypto/crypto.h>
#include <crypto/crypto_impl.h>
#include "hsm_prov_pta.h"
#include "hsm_prov_ipc.h"

/**
 * @def PTR_CHECK
 * @brief check pointer is NULL
 */
#define PTR_CHECK(ptr)                                                         \
	{                                                                      \
		if (ptr == NULL) {                                              \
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

static TEE_Result hobot_hsm_prov_key(uint32_t types,
				   __unused TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hsm_ipc_prov_key();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}

	return res;
}

static TEE_Result hobot_hsm_prov_fw_finish(uint32_t types,
				   __unused TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hsm_ipc_prov_fw_finish();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}

	return res;
}

static TEE_Result hobot_hsm_prov_set_mode(uint32_t types,
				    TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t mode;
	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	mode = params[0].value.a;
	res = hsm_ipc_prov_set_mode(mode);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}

	return res;
}

static TEE_Result hobot_hsm_prov_disable_fakemode(uint32_t types,
				   __unused TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hsm_ipc_prov_disable_fakemode();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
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
	IMSG(HSM_PROV_PTA_NAME " command %#" PRIx32 " ptypes %#" PRIx32 "\n",
	     cmd, ptypes);

	switch (cmd) {
	case HSM_PROV_CMD_PROV_KEY:
		return hobot_hsm_prov_key(ptypes, params);
	case HSM_PROV_CMD_PROV_FW_FINISH:
		return hobot_hsm_prov_fw_finish(ptypes, params);
	case HSM_PROV_CMD_SET_MODE:
		return hobot_hsm_prov_set_mode(ptypes, params);
	case HSM_PROV_CMD_DIS_FAKEMODE:
		return hobot_hsm_prov_disable_fakemode(ptypes, params);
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
	IMSG("%s %d:entry!!\n", __func__, __LINE__);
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
	IMSG("%s %d:entry!!\n", __func__, __LINE__);
	return;
}

/**
 * @def register hsm firmware update pta interface
 */
pseudo_ta_register(.uuid = HSM_PROV_UUID, .name = HSM_PROV_PTA_NAME,
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
			    TA_FLAG_DEVICE_ENUM,
		   .invoke_command_entry_point = invoke_command,
		   .open_session_entry_point = open_session,
		   .close_session_entry_point = close_session);


