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
#include <hsm_ipc_service.h>

#include "hsm_log_ta.h"

#define HSM_LOG_TAG			(0x3133c1b7U)	//"hsmlog" crc32
#define HSM_INIT_CMD_LOG_INITED      (uint32)1U
#define HSM_INIT_CMD_LOG_TOSRAM      (uint32)2U
#define HSM_INIT_CMD_LOG_TODDR       (uint32)3U
#define BUF_SIZE				0x100U
#define AES_KEY_SIZE 16  // AES-128
#define AES_BLOCK_SIZE 16

struct hobot_log_handle {
    volatile uint32_t rp;
    volatile uint32_t wp;
    char log_buf[0];
} __attribute__((aligned(4)));

struct hsm_log_dev {
	uint32_t log_buf_len;
	uint32_t buf_len;
	enum teecore_memtypes map_flags;
	uint8_t *data;
	struct hobot_log_handle *handle;
};

static struct hsm_log_dev g_hsm_log_dev;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03

static void * pmemcpy(void * dest, const void *src, uint32_t n)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	char *d = (char *)dest;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	const char * s = (const char *)src;
	uint32_t i = 0;

	for (i = 0; i < n; i++) {
		d[i] = s[i];
	}

	return dest;
}

static TEE_Result hsm_log_buf_init(struct hsm_log_dev *dev)
{
	paddr_t buf_base = (paddr_t)HSM_LOG_BUF_BASE;
	uint32_t buf_size = HSM_LOG_BUF_SIZE;
	enum teecore_memtypes map_flags = MEM_AREA_IO_SEC;

	if (NULL == dev) {
		EMSG("invalid parameter .\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	dev->map_flags = map_flags;
	dev->buf_len = buf_size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	dev->handle = (struct hobot_log_handle *)phys_to_virt(buf_base, map_flags, (size_t)buf_size);
	dev->log_buf_len = buf_size - (uint32_t)sizeof(struct hobot_log_handle);
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (*(uint32_t *)(void *)(dev->handle->log_buf + dev->log_buf_len - sizeof(uint32_t)) == HSM_LOG_TAG) {
		dev->log_buf_len = dev->log_buf_len - (uint32_t)sizeof(uint32_t);
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		dev->handle = (struct hobot_log_handle *)phys_to_virt(HSM_LOG_V1_BUF_BASE, map_flags, (size_t)HSM_LOG_V1_BUF_SIZE);
		dev->log_buf_len = HSM_LOG_V1_BUF_SIZE - (uint32_t)sizeof(struct hobot_log_handle);
	}

	return TEE_SUCCESS;
}

static TEE_Result hsm_log_dev_init(struct hsm_log_dev *dev)
{
	TEE_Result res = TEE_SUCCESS;

	if (NULL == dev) {
		EMSG("invalid parameter .\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	dev->data = (uint8_t *)malloc(BUF_SIZE);
	if (NULL == dev->data) {
		EMSG("alloc data failed .\n");
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	res = hsm_log_buf_init(dev);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("hsm log buf init failed .\n");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->data);
		dev->data = NULL;
		return res;
	}

	return TEE_SUCCESS;
}

static void hsm_log_dev_deinit(struct hsm_log_dev *dev)
{
	if (NULL != dev->data) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->data);
		dev->data = NULL;
	}
}

static TEE_Result hsm_log_buf_check(struct hsm_log_dev *dev, uint32_t *wp, uint32_t *rp)
{
	*wp = dev->handle->wp;
	*rp = dev->handle->rp;
	dsb();

	if (*wp >= dev->log_buf_len || *rp >= dev->log_buf_len) {
		EMSG("log buf handle is invalid .\n");
		return TEE_ERROR_BAD_STATE;
	}

	return TEE_SUCCESS;
}

static TEE_Result get_log_size(struct hsm_log_dev *dev, uint32_t wp, uint32_t rp_pos, uint32_t *log_size)
{
	if (NULL == dev || NULL == log_size) {
		EMSG("invalid parameter .\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (wp == rp_pos) {  ///< empty
		*log_size = 0;
		return TEE_SUCCESS;
	}
	if (wp > rp_pos) {
		*log_size = wp - rp_pos;
	} else {
		*log_size = dev->log_buf_len + wp - rp_pos;
	}

	return TEE_SUCCESS;
}

static TEE_Result hsm_log_mov(struct hsm_log_dev *dev, uint8_t *buf, uint32_t read_size, uint32_t rp_pos)
{
	size_t log_buf_len;
	if (NULL == dev || NULL == buf) {
		EMSG("invalid parameter .\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (0U == read_size) {
		return TEE_SUCCESS;
	}

	log_buf_len = (size_t)dev->log_buf_len;

	if (read_size + rp_pos >= dev->log_buf_len) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pmemcpy((void *)buf, (void *)(dev->handle->log_buf + rp_pos), (uint32_t)(log_buf_len - (size_t)rp_pos));
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pmemcpy((void *)(buf + dev->log_buf_len - rp_pos), (void *)dev->handle->log_buf, (uint32_t)((size_t)read_size + (size_t)rp_pos - log_buf_len));
	} else {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pmemcpy((void *)buf, (void *)(dev->handle->log_buf + rp_pos), read_size);
	}

	return TEE_SUCCESS;
}

static TEE_Result hsm_log_read(struct hsm_log_dev *dev, uint8_t *buf, uint32_t buf_size, uint32_t *read_size)
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t wp, rp, log_size, rp_pos;

	if (NULL == dev || NULL == buf || NULL == read_size) {
		EMSG("invalid parameter .\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hsm_log_buf_check(dev, &wp, &rp);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("hsm log buf check failed .\n");
		return res;
	}

	rp_pos = (rp + 1U) % dev->log_buf_len;
	res = get_log_size(dev, wp, rp_pos, &log_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("hsm log get size failed .\n");
		return res;
	}

	if (0U == log_size) {
		return TEE_SUCCESS;
	}

	if (log_size < buf_size) {
		*read_size = log_size;
	} else {
		*read_size = buf_size;
	}

	hsm_log_mov(dev, buf, *read_size, rp_pos);
	dev->handle->rp = (rp + *read_size) % dev->log_buf_len;
	dsb();

	return TEE_SUCCESS;
}

static TEE_Result TA_hsmlog_read(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	TEE_Result res = TEE_SUCCESS;
	uint32_t out_size = 0, read_size = 0;
	void *out = NULL;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_OUTPUT,
							TEE_PARAM_TYPE_NONE,
							TEE_PARAM_TYPE_NONE,
							TEE_PARAM_TYPE_NONE);

	if (exp_param_types != param_types) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	out_size = params[0].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	out = (void *)params[0].memref.buffer;

	if (out_size < BUF_SIZE) {
		EMSG("buf is too small .\n");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = hsm_log_read(&g_hsm_log_dev, g_hsm_log_dev.data, BUF_SIZE - 1U, &read_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	if (0U == read_size) {
		params[0].memref.size = 0;
		return res;
	}

	g_hsm_log_dev.data[read_size] = (uint8_t)('\0');
	memcpy(out, (const void *)g_hsm_log_dev.data, read_size);
	params[0].memref.size = read_size;

	return res;
}

static TEE_Result OpenSessionEntryPoint(uint32_t __unused param_types,
				    TEE_Param __unused params[4],
				    void __unused **session)
{
	TEE_Result res = TEE_SUCCESS;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
							TEE_PARAM_TYPE_NONE,
							TEE_PARAM_TYPE_NONE,
							TEE_PARAM_TYPE_NONE);

	if (exp_param_types != param_types) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memset(&g_hsm_log_dev, 0, sizeof(struct hsm_log_dev));

	res = hsm_log_dev_init(&g_hsm_log_dev);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	return TEE_SUCCESS;
}

static void CloseSessionEntryPoint(void __unused *session)
{
	hsm_log_dev_deinit(&g_hsm_log_dev);
}

static TEE_Result InvokeCommandEntryPoint(void *session,
				      uint32_t command,
				      uint32_t param_types,
				      TEE_Param params[4])
{
	switch (command) {
	case TA_HSMLOG_READ:
		return TA_hsmlog_read(session, param_types, params);
	default:
		EMSG("Command ID 0x%x is not supported", command);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}

pseudo_ta_register(.uuid = PTA_HSMLOG_UUID, .name = HSM_HSM_LOG_PTA_NAME,
		   .flags = PTA_DEFAULT_FLAGS | TA_FLAG_CONCURRENT |
			    TA_FLAG_DEVICE_ENUM,
		   .invoke_command_entry_point = InvokeCommandEntryPoint,
		   .open_session_entry_point = OpenSessionEntryPoint,
		   .close_session_entry_point = CloseSessionEntryPoint);
