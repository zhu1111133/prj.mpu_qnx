#include <string.h>
#include <kernel/pseudo_ta.h>
#include <crypto/crypto.h>
#include <crypto/crypto_impl.h>
#include "host_prov_pta.h"
#include "host_prov_ipc.h"
#include "tee_api_defines.h"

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

static TEE_Result hobot_host_prov_efusemap(uint32_t types,
				   __unused TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t* efusemap_buf;
	uint32_t efusemap_bufsize;
	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	efusemap_buf = params[0].memref.buffer;
	efusemap_bufsize = params[0].memref.size;
	res = host_ipc_prov_efusemap(efusemap_buf, efusemap_bufsize);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}

	return res;
}

static TEE_Result hobot_host_prov_finish(uint32_t types,
				   __unused TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint8_t* efusemap;
	uint32_t efusemap_size;
	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	efusemap = params[0].memref.buffer;
	efusemap_size = params[0].memref.size;
	res = host_ipc_prov_finish(efusemap, efusemap_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}

	return res;
}

static TEE_Result hobot_host_prov_set_mode(uint32_t types,
				    TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t mode;
	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	mode = params[0].value.a;
	res = host_ipc_prov_set_mode(mode);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}

	return res;
}

static TEE_Result hobot_host_prov_get_chipmode(uint32_t types,
				    TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t mode;
	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = host_ipc_prov_get_chipmode(&mode);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}
	params[0].value.a = mode;
	return res;
}

static TEE_Result hobot_host_prov_get_provsta(uint32_t types,
				    TEE_Param params[TEE_NUM_PARAMS])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t provsta;
	IMSG("%s %d:entry\n", __func__, __LINE__);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE,
				     TEE_PARAM_TYPE_NONE)) {
		EMSG("%s %d:entry type error!! types %d\n", __func__, __LINE__,
		     types);
		return TEE_ERROR_BAD_PARAMETERS;
	}
	res = host_ipc_prov_get_provsta(&provsta);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("%s %d:ERROR\n", __func__, __LINE__);
		return res;
	}
	params[0].value.a = provsta;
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
	IMSG(HOST_PROV_PTA_NAME " command %#" PRIx32 " ptypes %#" PRIx32 "\n",
	     cmd, ptypes);

	switch (cmd) {
	case HOST_PROV_CMD_PROV_EFUSEMAP:
		return hobot_host_prov_efusemap(ptypes, params);
	case HOST_PROV_CMD_PROV_FINISH:
		return hobot_host_prov_finish(ptypes, params);
	case HOST_PROV_CMD_SET_MODE:
		return hobot_host_prov_set_mode(ptypes, params);
	case HOST_PROV_CMD_GET_CHIPMODE:
		return hobot_host_prov_get_chipmode(ptypes, params);
	case HOST_PROV_CMD_GET_PROVSTA:
		return hobot_host_prov_get_provsta(ptypes, params);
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
pseudo_ta_register(.uuid = HOST_PROV_UUID, .name = HOST_PROV_PTA_NAME,
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
			    TA_FLAG_DEVICE_ENUM,
		   .invoke_command_entry_point = invoke_command,
		   .open_session_entry_point = open_session,
		   .close_session_entry_point = close_session);


