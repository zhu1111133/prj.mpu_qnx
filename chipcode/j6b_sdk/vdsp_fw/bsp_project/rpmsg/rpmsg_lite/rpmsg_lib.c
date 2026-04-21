/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include <limits.h>
#include <string.h>
#include <xtensa/core-macros.h>
#include <xtensa/xos_timer.h>
#include <xtensa/xtutil.h>
#include "rpmsg_lite.h"
#include "rpmsg_lib_internal.h"
#include "rpmsg_queue.h"
#include "rpmsg_ns.h"
#include "hb_vdsp_log.h"
#include "hb_hardware_cfg.h"
#if defined OPEN_INLINE_ECC
#include <stdlib.h>
#include <xtensa/tie/xt_ivp32.h>
#endif

#define DEFAULT_BUFFER_SIZE (512U)
#define RPMSG_SERVER_MAX (10)
#define RPMSG_NAME_SIZE (32U)

#define MS_PER_INTERVAL (5U)
#define DATA_OFFSET     (2U)
#define CRC_VAL_SIZE    (2U)
#if defined OPEN_INLINE_ECC
#define ALIGN_8BYTE		(8)
#endif

struct rpmsg_handle_t {
	char server_name[RPMSG_NAME_SIZE];
	struct rpmsg_lite_endpoint *endpoint;
	uint32_t dst_addr;
	rpmsg_queue_handle endpoint_queue;
	int32_t ref_count;
	uint32_t flags;
	uint32_t timeout;
	char *write_buffer;
	LOCK *write_lock;
	char *read_buffer;
	LOCK *read_lock;
	uint32_t used;
	uint32_t connected;
};

struct rpmsg_handle_array {
	struct rpmsg_lite_instance *rpmsg_instance;
	rpmsg_ns_handle ns_handle;
	struct rpmsg_handle_t array[RPMSG_SERVER_MAX];
	LOCK *lock; // mutex between tasks
};

static struct rpmsg_handle_array rpmsg_handle_arr;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static unsigned short const crc16_table[256] = {
	0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, /*PRQA S 2850*/
	0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440, /*PRQA S 2850*/
	0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40, /*PRQA S 2850*/
	0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841, /*PRQA S 2850*/
	0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40, /*PRQA S 2850*/
	0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41, /*PRQA S 2850*/
	0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641, /*PRQA S 2850*/
	0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040, /*PRQA S 2850*/
	0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240, /*PRQA S 2850*/
	0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441, /*PRQA S 2850*/
	0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41, /*PRQA S 2850*/
	0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840, /*PRQA S 2850*/
	0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, /*PRQA S 2850*/
	0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40, /*PRQA S 2850*/
	0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640, /*PRQA S 2850*/
	0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041, /*PRQA S 2850*/
	0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240, /*PRQA S 2850*/
	0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441, /*PRQA S 2850*/
	0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, /*PRQA S 2850*/
	0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840, /*PRQA S 2850*/
	0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41, /*PRQA S 2850*/
	0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40, /*PRQA S 2850*/
	0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640, /*PRQA S 2850*/
	0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041, /*PRQA S 2850*/
	0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241, /*PRQA S 2850*/
	0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440, /*PRQA S 2850*/
	0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40, /*PRQA S 2850*/
	0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841, /*PRQA S 2850*/
	0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40, /*PRQA S 2850*/
	0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41, /*PRQA S 2850*/
	0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, /*PRQA S 2850*/
	0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040  /*PRQA S 2850*/
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char g_server_name[RPMSG_SERVER_MAX][RPMSG_NAME_SIZE] = {
	"dcore0_device_op",
	"dcore0_acore_diag_errcode",
	"dcore1_acore_heart",
	"dcore0_rpmsg_bpu",
	"dcore0_rpmsg_op",
	"dcore1_device_op",
	"dcore1_acore_diag_errcode",
	"dcore0_acore_heart",
	"dcore1_rpmsg_bpu",
	"dcore1_rpmsg_op"
};

/* rpmsg system internal function */
static int32_t rpmsg_handle_array_init(struct rpmsg_handle_array *handle_array)
{
	int32_t ret = 0;

	env_memset((void *)handle_array->array, 0, sizeof(handle_array->array));
	ret = env_create_mutex(&(handle_array->lock), 1);
	if (ret != 0){
		return RPMSG_ERR_INVALID_ARG;
	}

	return 0;
}

static void rpmsg_handle_array_deinit(struct rpmsg_handle_array *handle_array)
{
	env_memset((void *)handle_array->array, 0, sizeof(handle_array->array));
	env_delete_mutex(handle_array->lock);
}

static void ns_cb(uint32_t new_ept, const char *new_ept_name, uint32_t flags, void *user_data)//flag is rpmsg framework define,NOT be remoed
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct rpmsg_handle_array *handle_array = (struct rpmsg_handle_array *)user_data;
	struct rpmsg_handle_t *phandle = NULL;
	int32_t i = 0;

	//DSP_INT_OUT("ns_cb,ns_cb\n");
	for (i = 0; i < RPMSG_SERVER_MAX; ++i) {
		phandle = &(handle_array->array[i]);
		if (env_strncmp(phandle->server_name, new_ept_name, RPMSG_NAME_SIZE) == 0){
			break;
		}
	}

	if ((i < RPMSG_SERVER_MAX) && (phandle->used != 0U)) {
		phandle->dst_addr = new_ept;
		phandle->connected = 1;
	}
}

/* rpmsg system external function */
int32_t rpmsg_lib_init(void)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	rpmsg_handle_arr.rpmsg_instance = rpmsg_lite_remote_init((void *)VDSP_IPC_MEM_ADDR_VDSP,
		0, RL_NO_FLAGS);
	if (rpmsg_handle_arr.rpmsg_instance == NULL){
		return RPMSG_ERR_INVALID_ARG;
	}

	ret = rpmsg_handle_array_init(&rpmsg_handle_arr);
	if (ret < 0){
		(void)rpmsg_lite_deinit(rpmsg_handle_arr.rpmsg_instance);
		return RPMSG_ERR_INVALID_ARG;
	}

	rpmsg_handle_arr.ns_handle = rpmsg_ns_bind(rpmsg_handle_arr.rpmsg_instance,ns_cb, (void*)&rpmsg_handle_arr);
	if (rpmsg_handle_arr.ns_handle == NULL){
		rpmsg_handle_array_deinit(&rpmsg_handle_arr);
		(void)rpmsg_lite_deinit(rpmsg_handle_arr.rpmsg_instance);
		return RPMSG_ERR_INVALID_ARG;
	}

	return 0;
}

void rpmsg_lib_deinit(void)
{
	(void)rpmsg_ns_unbind(rpmsg_handle_arr.rpmsg_instance, rpmsg_handle_arr.ns_handle);
	rpmsg_handle_array_deinit(&rpmsg_handle_arr);
	(void)rpmsg_lite_deinit(rpmsg_handle_arr.rpmsg_instance);
}

void wait_link_up(void)
{
	int32_t ret = 0;

	for (;;) {
		ret = rpmsg_lite_is_link_up(rpmsg_handle_arr.rpmsg_instance);
		if (ret != 0){
			break;
		}
	}
}

/* rpmsg API internal function */
static struct rpmsg_handle_t *get_avail_handle(struct rpmsg_handle_array *handle_array)
{
	int32_t i = 0;
	struct rpmsg_handle_t *ret = NULL;

	env_lock_mutex(handle_array->lock);
	for (i = 0; i < RPMSG_SERVER_MAX; ++i) {
		if (handle_array->array[i].used == 0U){
			break;
		}
	}

	if (i < RPMSG_SERVER_MAX) {
		handle_array->array[i].used = 1;
		handle_array->array[i].connected = 0;

		ret = &(handle_array->array[i]);
	} else{
		ret = NULL;
	}
	env_unlock_mutex(handle_array->lock);

	return ret;
}

static void put_used_handle(const struct rpmsg_handle_array *handle_array, struct rpmsg_handle_t *handle)
{
	env_lock_mutex(handle_array->lock);
	handle->connected = 0;
	handle->used = 0;
	env_unlock_mutex(handle_array->lock);
}

static int server_is_connect(const struct rpmsg_handle_array *handle_array,const struct rpmsg_handle_t *handle)
{
	int32_t ret = 0;

	env_lock_mutex(handle_array->lock);
	if (handle->used == 0U){
		ret = RPMSG_ERR_INVALID_SERVER;
	}
	while (handle->connected == 0U)/*PRQA S 2872*/
	{
		xos_thread_sleep_usec(100);
	}
	env_unlock_mutex(handle_array->lock);

	return ret;
}

static int server_is_connect_nowhile(const struct rpmsg_handle_array *handle_array,const struct rpmsg_handle_t *handle)
{
	int32_t connect_state = 0;

	env_lock_mutex(handle_array->lock);
	connect_state = (int32_t)handle->connected;
	env_unlock_mutex(handle_array->lock);

	return connect_state;
}

/* rpmsg API external function */
static int32_t check_valid(const char *server_name, uint32_t flags,rl_ept_rx_cb_t rx_cb, uint32_t timeout)
{
	int32_t ret = 0, i = 0;
	//uint32_t block = flags & RPMSG_F_BLOCK;
	uint32_t queue = flags & RPMSG_F_QUEUE_RECV;

	if (strlen(server_name) > RPMSG_NAME_SIZE) {
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}

	for (i = 0; i < RPMSG_SERVER_MAX; i++) {
		if(0 == strcmp(g_server_name[i], server_name))
			break;
	}

	if (i >= RPMSG_SERVER_MAX) {
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}

	if ((queue == 0U) && (rx_cb == NULL)) {
		// callback recv mode but without callback function
		// callback function parameter can ben NULL, but user is responsible for
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}

	if (rpmsg_lite_is_link_up(rpmsg_handle_arr.rpmsg_instance) == 0) {
		ret = RPMSG_ERR_PATH_NOT_LINK;
		return ret;
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_rpmsg_start_server(const char *server_name_fmt, uint32_t flags, rl_ept_rx_cb_t rx_cb,
			void *rx_cb_data, uint32_t timeout, rpmsg_handle **handle)
{
	int32_t ret = 0;
	int32_t i;
	struct rpmsg_handle_array *handle_array = &rpmsg_handle_arr;
	//uin t32_t block = flags & RPMSG_F_ BLOCK
	uint32_t queue = flags & RPMSG_F_QUEUE_RECV;
	uint32_t crc_check = flags & RPMSG_F_CRC_CHECK;
	struct rpmsg_handle_t *phandle = NULL;
	char server_name[RPMSG_NAME_SIZE];

	// parameter check
	if ((server_name_fmt == NULL) || (handle == NULL)) {
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}

	(void)snprintf(server_name, sizeof(server_name), server_name_fmt, xthal_get_prid());

	env_lock_mutex(handle_array->lock);
	for(i = 0; i < RPMSG_SERVER_MAX; i++) {
		if(handle_array->array[i].used){
			if(0 == strcmp(handle_array->array[i].server_name, server_name))
				break;
		}
	}
	env_unlock_mutex(handle_array->lock);
	if(i < RPMSG_SERVER_MAX) {
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}

	// get & set rpmsg_handle
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	phandle = (struct rpmsg_handle_t *)(void*)get_avail_handle(&rpmsg_handle_arr);
	if (phandle == NULL) {
		ret = RPMSG_ERR_OUT_OF_RES;
		return ret;
	}

	ret = check_valid(server_name, flags,rx_cb,timeout);
	if(ret != 0) {
		return ret;
	}

	env_strncpy(phandle->server_name, server_name, RPMSG_NAME_SIZE);
	phandle->server_name[RPMSG_NAME_SIZE - 1U] = '\0';
	phandle->flags = flags;
	phandle->timeout = timeout;

	// malloc write & read buffer
	if (crc_check) {
#if defined OPEN_INLINE_ECC
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		phandle->write_buffer = (char*)aligned_alloc(ALIGN_8BYTE, ((DEFAULT_BUFFER_SIZE - 1) / ALIGN_8BYTE + 1) * ALIGN_8BYTE);
#else
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		phandle->write_buffer = (char*)env_allocate_memory(DEFAULT_BUFFER_SIZE);
#endif
		if (NULL == phandle->write_buffer) {
			ret = RPMSG_ERR_OUT_OF_RES;
			put_used_handle(&rpmsg_handle_arr, phandle);
			return ret;
		}
#if defined OPEN_INLINE_ECC
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		phandle->read_buffer = (char*)aligned_alloc(ALIGN_8BYTE, ((DEFAULT_BUFFER_SIZE - 1) / ALIGN_8BYTE + 1) * ALIGN_8BYTE);
#else
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		phandle->read_buffer = (char*)env_allocate_memory(DEFAULT_BUFFER_SIZE);
#endif
		if (NULL == phandle->read_buffer) {
			env_free_memory(phandle->write_buffer);
			ret = RPMSG_ERR_OUT_OF_RES;
			put_used_handle(&rpmsg_handle_arr, phandle);
			return ret;
		}

		ret = env_create_mutex(&(phandle->write_lock), 1);
		if (ret) {
			env_free_memory(phandle->write_buffer);
			env_free_memory(phandle->read_buffer);
			ret = RPMSG_ERR_OUT_OF_RES;
			put_used_handle(&rpmsg_handle_arr, phandle);
			return ret;
		}

		ret = env_create_mutex(&(phandle->read_lock), 1);
		if (ret) {
			env_free_memory(phandle->write_buffer);
			env_free_memory(phandle->read_buffer);
			env_delete_mutex(phandle->write_lock);
			ret = RPMSG_ERR_OUT_OF_RES;
			put_used_handle(&rpmsg_handle_arr, phandle);
			return ret;
		}
	}

	// create endpoint
	if (queue != 0U) {
		phandle->endpoint_queue = rpmsg_queue_create(rpmsg_handle_arr.rpmsg_instance);
		if (phandle->endpoint_queue == NULL) {
			ret = RPMSG_ERR_OUT_OF_RES;
			return ret;
		}
	}
	if (queue != 0U) {
		phandle->endpoint = rpmsg_lite_create_ept(rpmsg_handle_arr.rpmsg_instance,
			RL_ADDR_ANY, rpmsg_queue_rx_cb, phandle->endpoint_queue);
	}
	else{
		phandle->endpoint = rpmsg_lite_create_ept(rpmsg_handle_arr.rpmsg_instance,
			RL_ADDR_ANY, rx_cb, rx_cb_data);
	}
	if (phandle->endpoint == NULL) {
		if (queue != 0U) {
			(void)rpmsg_queue_destroy(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint_queue);
		}
		ret = RPMSG_ERR_OUT_OF_RES;
		put_used_handle(&rpmsg_handle_arr, phandle);
		return ret;
	}

	//DSP_DBG("create ept success,ept addr is 0x%x!!!\n",phandle->endpoint->addr);
	// send announce create message
	ret = rpmsg_ns_announce(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint,
			phandle->server_name, (uint32_t)RL_NS_CREATE);
	if (ret != RL_SUCCESS) {
		ret = RPMSG_ERR_TIMEOUT;
		(void)rpmsg_lite_destroy_ept(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint);
		put_used_handle(&rpmsg_handle_arr, phandle);
		return ret;
	}

	DSP_DBG("rpmsg_ns_announce server_is_connect,phandle->server_name is %s\n",phandle->server_name);
	do {
		ret = server_is_connect(&rpmsg_handle_arr, phandle);
	} while (ret < 0);

	DSP_DBG("rpmsg_ns_announce success,phandle->server_name is %s\n",phandle->server_name);
	*handle = phandle;

	return 0;
}

int32_t hb_rpmsg_stop_server(rpmsg_handle *handle)
{
	int32_t ret = 0, connect_state = 0;
	uint32_t queue;
	uint32_t crc_check;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct rpmsg_handle_t *phandle = handle;

	// parameter check
	if (phandle == NULL) {
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}

	queue = phandle->flags & RPMSG_F_QUEUE_RECV;
	crc_check = phandle->flags & RPMSG_F_CRC_CHECK;

	if (rpmsg_lite_is_link_up(rpmsg_handle_arr.rpmsg_instance) == 0) {
		ret = RPMSG_ERR_PATH_NOT_LINK;
		return ret;
	}

	connect_state = server_is_connect_nowhile(&rpmsg_handle_arr, phandle);
	if (connect_state != 1){
		return RPMSG_ERR_PATH_NOT_LINK;
	}

	// send announce destroy message
	ret = rpmsg_ns_announce(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint,
			phandle->server_name, (uint32_t)RL_NS_DESTROY);
	if (ret != RL_SUCCESS) {
		ret = RPMSG_ERR_TIMEOUT;
	}
	(void)rpmsg_lite_destroy_ept(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint);
	//put_used_handle(&rpmsg_handle_arr, handle);

	if (queue) {
		rpmsg_queue_destroy(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint_queue);
	}
	if (crc_check) {
		env_free_memory(phandle->write_buffer);
		env_free_memory(phandle->read_buffer);
		env_delete_mutex(phandle->write_lock);
		env_delete_mutex(phandle->read_lock);
	}
	put_used_handle(&rpmsg_handle_arr, phandle);

	return ret;
}

static uint16_t crc16(const uint8_t *data, int32_t length)
{
	uint16_t result = 0;
	uint16_t tableno = 0;
	int32_t i = 0;

	for (i = 0; i < length; i++) {
		tableno = ((result & 0xffu) ^ ((uint16_t)data[i] & 0xffu));
		result = ((result >> 8) & 0xffu) ^ (uint16_t)crc16_table[tableno];
	}

	return result;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_rpmsg_send(const rpmsg_handle *handle, char *buf, uint32_t len)
{
	int32_t ret = 0;
	uint32_t block;
	uint32_t sleep_count = 0;
	uint32_t crc_check;
	uint16_t crc_val = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	const struct rpmsg_handle_t *phandle = handle;

	// parameter check
	if ((phandle == NULL) || (buf == NULL) || (len == 0U)) {
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}
	block = phandle->flags & RPMSG_F_BLOCK;
	crc_check = phandle->flags & RPMSG_F_CRC_CHECK;

	if (crc_check) {
		if (len + CRC_VAL_SIZE > RL_BUFFER_PAYLOAD_SIZE) {
			ret = RPMSG_ERR_SEND_BUF_OVERSIZE;
			return ret;
		}
	} else {
		if (len > RL_BUFFER_PAYLOAD_SIZE) {
			ret = RPMSG_ERR_SEND_BUF_OVERSIZE;
			return ret;
		}
	}

	if (rpmsg_lite_is_link_up(rpmsg_handle_arr.rpmsg_instance) == 0) {
		ret = RPMSG_ERR_PATH_NOT_LINK;
		return ret;
	}

	ret = server_is_connect_nowhile(&rpmsg_handle_arr, phandle);
	if (ret != 1){
		return RPMSG_ERR_PATH_NOT_LINK;
	}

	if (crc_check) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		crc_val = crc16((const uint8_t *)buf,len);
		env_lock_mutex(phandle->write_lock);
		env_memcpy(phandle->write_buffer, &crc_val, CRC_VAL_SIZE);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		env_memcpy(phandle->write_buffer + DATA_OFFSET, buf, len);
	}

	if (block == 0U) {
		if (crc_check) {
			ret = rpmsg_lite_send(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint,
			phandle->dst_addr, phandle->write_buffer, len + CRC_VAL_SIZE, 0);
		} else {
			ret = rpmsg_lite_send(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint,
			phandle->dst_addr, buf, len, 0U);
		}

		if (ret != RL_SUCCESS) {
			if (crc_check)
				env_unlock_mutex(phandle->write_lock);
			ret = RPMSG_ERR_NO_MEM;
			return ret;
		}
	} else {
		while (1) {
			if (crc_check) {
				ret = rpmsg_lite_send(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint,
				phandle->dst_addr, phandle->write_buffer, len + CRC_VAL_SIZE, 0);
			} else {
				ret = rpmsg_lite_send(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint,
				phandle->dst_addr, buf, len, 0);
			}

			if (ret != RL_SUCCESS) {
				env_sleep_msec(MS_PER_INTERVAL);
				sleep_count += MS_PER_INTERVAL;
				if ((phandle->timeout != 0U) && (sleep_count >= phandle->timeout)) {
					if (crc_check)
						env_unlock_mutex(phandle->write_lock);
					ret = RPMSG_ERR_TIMEOUT;
					return ret;
				}
			} else{
				break;
			}
		}
	}

	if (crc_check) {
		env_unlock_mutex(phandle->write_lock);
	}

	return (int32_t)len;
}

static int32_t check_valid_recv(const struct rpmsg_handle_t *phandle, const char *buf, uint32_t len)
{
	int32_t ret = 0;
	int32_t connect_state = 0;
	uint32_t queue;

	if ((phandle == NULL) || (buf == NULL) || (len == 0U)) {
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}

	queue = (phandle->flags & RPMSG_F_QUEUE_RECV);
	if (phandle->endpoint_queue == NULL) {
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}
	if (rpmsg_lite_is_link_up(rpmsg_handle_arr.rpmsg_instance) == 0) {
		ret = RPMSG_ERR_PATH_NOT_LINK;
		return ret;
	}
	connect_state = server_is_connect_nowhile(&rpmsg_handle_arr, phandle);
	if (connect_state != 1){
		return RPMSG_ERR_PATH_NOT_LINK;
	} else {
		ret = 0;
	}

	if(queue == 0u){
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}

	return ret;
}

int32_t hb_rpmsg_recv(rpmsg_handle *handle, char *buf, uint32_t len)
{
	// must be in queue recv mode !!!
	int32_t ret = 0;
	uint32_t actual_len = 0;
	uint32_t block;
	const char * temp_buf = buf;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct rpmsg_handle_t *phandle = handle;
	uint32_t crc_check;
	uint16_t crc_val_expect = 0;
	uint16_t crc_val_cal = 0;

	ret = check_valid_recv(phandle, temp_buf, len);
	if(ret != 0) {
		return ret;
	}

	block = (phandle->flags & RPMSG_F_BLOCK);
	crc_check = phandle->flags & RPMSG_F_CRC_CHECK;

	if ((block != 0U) && (phandle->timeout == 0U)){
		phandle->timeout = UINT_MAX; // max wait for 48 days
	}

	if (block == 0U){
		phandle->timeout = 0U; // do not wait
	}

	if (crc_check) {
		env_lock_mutex(phandle->read_lock);
		ret = rpmsg_queue_recv(rpmsg_handle_arr.rpmsg_instance,
		phandle->endpoint_queue, NULL, phandle->read_buffer, DEFAULT_BUFFER_SIZE,
		&actual_len, phandle->timeout);
	} else {
		ret = rpmsg_queue_recv(rpmsg_handle_arr.rpmsg_instance,
		phandle->endpoint_queue, NULL, buf, len, &actual_len, phandle->timeout);
	}

	if (ret != RL_SUCCESS) {
		switch (ret) {
		case RL_ERR_BUFF_SIZE:
			ret = RPMSG_ERR_RECV_BUF_OVERFLOW;
			break;
		case RL_ERR_NO_BUFF:
			if (phandle->timeout != 0U){
				ret = RPMSG_ERR_TIMEOUT;
			} else{
				ret = RPMSG_ERR_NO_MEM;
			}
			break;
		default:
			DSP_DBG("ret is NOT a very useful type");
			break;
		}//end switch
		if (crc_check) {
			env_unlock_mutex(phandle->read_lock);
		}
		return ret;//end ret not success
	}

	if (crc_check) {
		env_memcpy(&crc_val_expect, phandle->read_buffer, CRC_VAL_SIZE);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		crc_val_cal = crc16((const uint8_t *)(phandle->read_buffer) + DATA_OFFSET, actual_len - CRC_VAL_SIZE);
		if (crc_val_cal != crc_val_expect) {
			ret = RPMSG_ERR_CRC_CHECK;
			env_unlock_mutex(phandle->read_lock);
			return ret;
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			env_memcpy(buf, phandle->read_buffer + DATA_OFFSET,actual_len -CRC_VAL_SIZE);
		}
	}

	if (crc_check) {
		env_unlock_mutex(phandle->read_lock);
		actual_len -= CRC_VAL_SIZE;
	}

	return (int32_t)actual_len;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_rpmsg_send_timeout(const rpmsg_handle* handle, char *buf, uint32_t len, uint32_t timeout)
{
	int32_t ret = 0, connect_state = 0;
	uint32_t block;
	uint32_t sleep_count = 0;
	uint32_t crc_check;
	uint16_t crc_val = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	const struct rpmsg_handle_t *phandle = handle;
	uint32_t timeout_send = timeout;

	// parameter check
	if ((phandle == NULL) || (buf == NULL) || (len == 0U)) {
		ret = RPMSG_ERR_INVALID_ARG;
		return ret;
	}

	block = phandle->flags & RPMSG_F_BLOCK;
	crc_check = phandle->flags & RPMSG_F_CRC_CHECK;

	if (crc_check) {
		if (len + CRC_VAL_SIZE > RL_BUFFER_PAYLOAD_SIZE) {
			ret = RPMSG_ERR_SEND_BUF_OVERSIZE;
			return ret;
		}
	} else {
		if (len > RL_BUFFER_PAYLOAD_SIZE) {
			ret = RPMSG_ERR_SEND_BUF_OVERSIZE;
			return ret;
		}
	}

	if (rpmsg_lite_is_link_up(rpmsg_handle_arr.rpmsg_instance) == 0) {
		ret = RPMSG_ERR_PATH_NOT_LINK;
		return ret;
	}

	connect_state = server_is_connect_nowhile(&rpmsg_handle_arr, phandle);
	if (connect_state != 1){
		return RPMSG_ERR_PATH_NOT_LINK;
	}

	if (crc_check) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		crc_val = crc16((const uint8_t *)buf,len);
		env_lock_mutex(phandle->write_lock);
		env_memcpy(phandle->write_buffer, &crc_val, CRC_VAL_SIZE);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		env_memcpy(phandle->write_buffer + DATA_OFFSET, buf, len);
	}

	if (block == 0U) {
		if (crc_check) {
			ret = rpmsg_lite_send(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint,
			phandle->dst_addr, phandle->write_buffer, len + CRC_VAL_SIZE, timeout_send);
		} else {
			ret = rpmsg_lite_send(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint,
			phandle->dst_addr, buf, len, timeout_send);
		}

		if (ret != RL_SUCCESS) {
			if (crc_check)
				env_unlock_mutex(phandle->write_lock);
			ret = RPMSG_ERR_NO_MEM;
			return ret;
		}
	} else {
		while (1) {
			if (crc_check) {
				ret = rpmsg_lite_send(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint,
				phandle->dst_addr, phandle->write_buffer, len + CRC_VAL_SIZE, timeout_send);
			} else {
				ret = rpmsg_lite_send(rpmsg_handle_arr.rpmsg_instance, phandle->endpoint,
				phandle->dst_addr, buf, len, timeout_send);
			}

			if (ret != RL_SUCCESS) {
				env_sleep_msec(MS_PER_INTERVAL);
				sleep_count += MS_PER_INTERVAL;
				if ((timeout_send != 0U) && (sleep_count >= timeout_send)) {
					if (crc_check)
						env_unlock_mutex(phandle->write_lock);
					ret = RPMSG_ERR_TIMEOUT;
					return ret;
				}
			} else{
				break;
			}
		}
	}

	if (crc_check) {
		env_unlock_mutex(phandle->write_lock);
	}

	return (int32_t)len;
}

int32_t hb_rpmsg_recv_timeout(rpmsg_handle* handle, char* buf, uint32_t len, uint32_t timeout)
{
	// must be in queue recv mode !!!
	int32_t ret = 0;
	uint32_t actual_len = 0;
	uint32_t block;
	const char * temp_buf = buf;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct rpmsg_handle_t *phandle = handle;
	uint32_t crc_check;
	uint16_t crc_val_expect = 0;
	uint16_t crc_val_cal = 0;
	uint32_t timeout_recv = timeout;

	ret = check_valid_recv(phandle, temp_buf, len);
	if(ret != 0) {
		return ret;
	}

	block = (phandle->flags & RPMSG_F_BLOCK);
	crc_check = phandle->flags & RPMSG_F_CRC_CHECK;

	if ((block != 0U) && (timeout_recv == 0U)){
		timeout_recv = UINT_MAX; // max wait for 48 days
	}

	if (block == 0U){
		timeout_recv = 0U; // do not wait
	}

	if (crc_check) {
		env_lock_mutex(phandle->read_lock);
		ret = rpmsg_queue_recv(rpmsg_handle_arr.rpmsg_instance,
		phandle->endpoint_queue, NULL, phandle->read_buffer, DEFAULT_BUFFER_SIZE,
		&actual_len, timeout_recv);
	} else {
		ret = rpmsg_queue_recv(rpmsg_handle_arr.rpmsg_instance,
		phandle->endpoint_queue, NULL, buf, len, &actual_len, timeout_recv);
	}

	if (ret != RL_SUCCESS) {
		switch (ret) {
		case RL_ERR_BUFF_SIZE:
			ret = RPMSG_ERR_RECV_BUF_OVERFLOW;
			break;
		case RL_ERR_NO_BUFF:
			if (timeout_recv != 0U){
				ret = RPMSG_ERR_TIMEOUT;
			} else{
				ret = RPMSG_ERR_NO_MEM;
			}
			break;
		default:
			DSP_DBG("ret is NOT a very useful type");
			break;
		}//end switch
		if (crc_check) {
			env_unlock_mutex(phandle->read_lock);
		}
		return ret;//end ret not success
	}

	if (crc_check) {
		env_memcpy(&crc_val_expect, phandle->read_buffer, CRC_VAL_SIZE);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		crc_val_cal = crc16((const uint8_t *)(phandle->read_buffer) + DATA_OFFSET, actual_len - CRC_VAL_SIZE);
		if (crc_val_cal != crc_val_expect) {
			ret = RPMSG_ERR_CRC_CHECK;
			env_unlock_mutex(phandle->read_lock);
			return ret;
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			env_memcpy(buf, phandle->read_buffer + DATA_OFFSET,actual_len -CRC_VAL_SIZE);
		}
	}

	if (crc_check) {
		env_unlock_mutex(phandle->read_lock);
		actual_len -= CRC_VAL_SIZE;
	}

	return (int32_t)actual_len;
}

#if defined OPEN_INLINE_ECC
void memcpy_64bit_ivp(void *dst, const void *src, uint32_t len)
{
	if (dst == NULL || src == NULL || len == 0u) {
		return;
	}

	if (((uintptr_t)dst % ALIGN_8BYTE == 0) && ((uintptr_t)src % ALIGN_8BYTE == 0)) {
		uint32_t num_64 = len / ALIGN_8BYTE;
		uint32_t remainder = len % ALIGN_8BYTE;
		int64_t *d = (int64_t *)dst;
		const int64_t *s = (const int64_t *)src;
		uint8_t *dst8 = (uint8_t *)dst + num_64 * ALIGN_8BYTE;
		const uint8_t *src8 = (uint8_t *)src + num_64 * ALIGN_8BYTE;

		for (uint32_t i = 0; i < num_64; i++) {
			xb_int64 v = IVP_LSN_4X64_I(&s[i], 0);
			IVP_SSN_4X64_I(v, &d[i], 0);
		}

		if (remainder != 0) {
			memcpy((void *)dst8, src8, remainder);
		}
	} else {
		memcpy(dst, src, len);
	}
}
#endif
