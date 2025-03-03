/*************************************************************************
 *					 COPYRIGHT NOTICE
 *			Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *					All rights reserved.
 *************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos.h>
#include <xtensa/xos.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos_common.h>

#include "hb_vdsp_log.h"
#include "hb_ipcfhal_interface.h"
#include "ipcf_hal_errno.h"
#include "hb_rpmsg_interface.h"
#include "hb_auto_test.h"
#include "hb_vdsp_common.h"

#define FAIL(x) {fprintf(stderr, "%s:%d Failure\n", x, __LINE__); return -1;}
#define SUSS(x) {;}

#define ASSERT_EQ(f, a, b) \
	if ((a) == (b)) \
		SUSS(f) \
	else \
		FAIL(f)

#define ASSERT_LE(f, a, b) \
	if ((a) < (b)) \
		SUSS(f) \
	else \
		FAIL(f)

#define TEST_DATA_LEN		(4096)
#define TEST_COMMAND_LEN	(32)
#define TEST_CHAN_NUM		(32)
#define TEST_CHAN_ID0		(0)
#define TEST_CHAN_TX		(0)

#define IPCFHAL_NORMAL_COMMUNICATION_TEST	1
#define IPCFHAL_MULTI_THREAD_TEST1		2
#define IPCFHAL_LOOPBACK_TEST			3
#define IPCFHAL_MULTI_THREAD_CHAN1_TEST		4
#define IPCFHAL_MULTI_THREAD_CHAN2_TEST		5
#define IPCFHAL_MULTI_THREAD_FUNC_TEST		6
#define IPCFHAL_THREAD_PRIO    			8
#define CHAN_NAME_LEN    			32
#define TX_ID_IDX				(0u)
#define TX_ALLCNT_IDX				(4u)
#define TX_SUCCCNT_IDX				(8u)
#define TX_FAILCNT_IDX				(12u)
#define TEST_SLEEP_1US				(1u)//us
#define TEST_SLEEP_10US				(10u)//us
#define TEST_SLEEP_100US			(100u)//us
#define APP_START_TASK_STK_SIZE (XOS_STACK_MIN_SIZE + 0x2000)
#define TEST_SIZE  			(1024 * 1)
#define TEST_VAL_1			(0x66)
#define TEST_VAL_2			(0x55)

struct th_arg_t {
	ipcfhal_chan_t ch;
	bool Is_Enable;
	uint32_t data_len;
	uint32_t sleep_time;
	int32_t result;
	int32_t cmd;
};

ipcfhal_chan_t TEST_CHANNEL[TEST_CHAN_NUM];
const char *TEST_CH_NAME[TEST_CHAN_NUM] = {
	"cpu-vdsp-ins0ch0",
	"cpu-vdsp-ins1ch0",
	"cpu-vdsp-ins2ch0",
	"cpu-vdsp-ins0ch1",
	"cpu-vdsp-ins1ch1",
	"cpu-vdsp-ins2ch1",
	"cpu-vdsp-ins0ch2",
	"cpu-vdsp-ins1ch2",
	"cpu-vdsp-ins2ch2",
	"cpu-vdsp-ins0ch3",
	"cpu-vdsp-ins1ch3",
	"cpu-vdsp-ins2ch3",
	"cpu-vdsp-ins0ch4",
	"cpu-vdsp-ins1ch4",
	"cpu-vdsp-ins2ch4",
	"cpu-vdsp-ins0ch5",
	"cpu-vdsp-ins1ch5",
	"cpu-vdsp-ins2ch5",
	"cpu-vdsp-ins0ch6",
	"cpu-vdsp-ins1ch6",
	"cpu-vdsp-ins2ch6",
	"cpu-vdsp-ins0ch7",
	"cpu-vdsp-ins1ch7",
	"cpu-vdsp-ins2ch7"
};

const char *TEST_CFG_FILE = "ipcf_config.json";
static uint8_t data[TEST_DATA_LEN] = {0};
static uint8_t rx_data[TEST_DATA_LEN] = {0};
static XosThread ipc_thread_tcb;
static uint8_t ipc_tx_thread0_stack[APP_START_TASK_STK_SIZE];
static uint8_t ipc_tx_thread1_stack[APP_START_TASK_STK_SIZE];
static uint8_t ipc_tx_thread2_stack[APP_START_TASK_STK_SIZE];
static uint8_t ipc_rx_thread0_stack[APP_START_TASK_STK_SIZE];
static uint8_t ipc_rx_thread1_stack[APP_START_TASK_STK_SIZE];
static uint8_t ipc_rx_thread2_stack[APP_START_TASK_STK_SIZE];
static uint8_t ipc_tx_stacks[24][APP_START_TASK_STK_SIZE];
static uint8_t ipc_rx_stacks[24][APP_START_TASK_STK_SIZE];

extern rpmsg_handle *handle;

static uint16_t const crc16_table[256] = {
	0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, /* PRQA S 2850 */
	0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440, /* PRQA S 2850 */
	0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40, /* PRQA S 2850 */
	0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841, /* PRQA S 2850 */
	0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40, /* PRQA S 2850 */
	0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41, /* PRQA S 2850 */
	0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641, /* PRQA S 2850 */
	0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040, /* PRQA S 2850 */
	0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240, /* PRQA S 2850 */
	0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441, /* PRQA S 2850 */
	0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41, /* PRQA S 2850 */
	0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840, /* PRQA S 2850 */
	0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, /* PRQA S 2850 */
	0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40, /* PRQA S 2850 */
	0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640, /* PRQA S 2850 */
	0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041, /* PRQA S 2850 */
	0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240, /* PRQA S 2850 */
	0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441, /* PRQA S 2850 */
	0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, /* PRQA S 2850 */
	0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840, /* PRQA S 2850 */
	0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41, /* PRQA S 2850 */
	0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40, /* PRQA S 2850 */
	0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640, /* PRQA S 2850 */
	0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041, /* PRQA S 2850 */
	0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241, /* PRQA S 2850 */
	0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440, /* PRQA S 2850 */
	0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40, /* PRQA S 2850 */
	0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841, /* PRQA S 2850 */
	0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40, /* PRQA S 2850 */
	0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41, /* PRQA S 2850 */
	0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, /* PRQA S 2850 */
	0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040  /* PRQA S 2850 */
};

static uint16_t crc16(const uint8_t *data, int32_t length)
{
	uint16_t result = 0;
	uint16_t tableno = 0;
	int32_t i = 0;

	for (i = 0; i < length; i++) {
		tableno = ((result & 0xff) ^ (data[i] & 0xff)); /* PRQA S 1861, 4542, 4434, 4543, 4532, 1851 */
		result = ((result >> 8) & 0xff) ^ (uint16_t)crc16_table[tableno]; /* PRQA S 1861, 4542, 4434 */
	}

	return result;
}

static int32_t tx_thread(void *arg, int32_t wake_value)
{
	int32_t ret = 0;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	struct th_arg_t *pth_arg = (struct th_arg_t *)arg;
	uint32_t tx_cnt = 0u;
	uint16_t crc_val = 0u;
	pth_arg->result = 0;

	DSP_INFO("[VDSP]tx_thread start\n");
	while (pth_arg->Is_Enable == true && hb_is_thread_stop() != 1) {
		// count0 = (uint64_t)xos_get_system_cycles();
		tx_cnt++;
		tx_data[0] = (uint8_t)tx_cnt;
		crc_val = crc16(tx_data, pth_arg->data_len - 2u);
		tx_data[pth_arg->data_len - 2u] = (uint8_t)crc_val;
		tx_data[pth_arg->data_len - 1u] =  (uint8_t)(crc_val >> 8u);
		ret = hb_ipcfhal_send(tx_data, pth_arg->data_len, &pth_arg->ch);
		if (ret < 0) {
			DSP_INFO("[VDSP]tx_thread fail, ret = %d\n", ret);
			break;
		}
		xos_thread_sleep_usec(pth_arg->sleep_time);
	}

	if (ret < 0) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	DSP_INFO("[VDSP]tx_thread end, tx_result[%d] tx_allcnt[%u]\n", pth_arg->result, tx_cnt);

	return 0;
}


static int32_t rx_thread(void *arg, int32_t wake_value)
{
	int32_t ret = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct th_arg_t *pth_arg = (struct th_arg_t *)arg;
	uint32_t rx_cnt = 0u;
	uint16_t crc_val = 0u;
	uint32_t rc_fail_cnt = 0u;
	uint32_t crc_fail_cnt = 0u;
	int32_t timeout = 5000;
	pth_arg->result = 0;

	DSP_INFO("[VDSP]rx_thread start\n");
	while (pth_arg->Is_Enable == true && hb_is_thread_stop() != 1) {
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &pth_arg->ch);
		if (ret < 0 && ret != -IPCF_HAL_E_TIMEOUT) {
			DSP_INFO("[VDSP]rx_pthread fail, ret = %d\n", ret);
			break;
		} else if (ret == -IPCF_HAL_E_TIMEOUT) {
			DSP_INFO("[VDSP] notice: rx_pthread timeout occur\n");
			ret = 0;
			continue;
		}

		if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
			DSP_INFO("[VDSP]rx_thread stop signal\n");
			break;
		}

		rx_cnt++;
		if (rx_data[0] != (uint8_t)rx_cnt) {
			rc_fail_cnt++;
			DSP_INFO("[VDSP]rx_thread rollcount fail, expect[%u] != actual[%u], cnt[%u]\n",
				(uint8_t)rx_cnt, rx_data[0], rc_fail_cnt);
		}

		crc_val = crc16(rx_data, ret - 2u);
		if ((rx_data[ret - 2u] != (uint8_t)crc_val) ||
			(rx_data[ret - 1u] != (uint8_t)(crc_val >> 8u))) {
			crc_fail_cnt++;
			DSP_INFO("[VDSP]rx_thread crc_check fail, cnt[%u]\n", crc_fail_cnt);
		}
		xos_thread_sleep_usec(100);
	}
	if (ret < 0 || rc_fail_cnt > 0u || crc_fail_cnt > 0u) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	xos_thread_sleep_msec(100);
	DSP_INFO("[VDSP]rx_thread end, rx_result[%d] rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n",
		pth_arg->result, rx_cnt, rc_fail_cnt, crc_fail_cnt);

	return 0;
}


int32_t hb_libipchal_loopback_thread(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};

	DSP_INFO("hb_libipchal_loopback_thread start\n");
	timeout = -1;
	// DSP_INFO("TEST_CH_NAME= %s",TEST_CH_NAME[test_case_number]);

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	while (1) {
		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);

		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
		if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
			break;
		}
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	DSP_INFO("hb_libipchal_loopback_thread end\n");

	return 0;
}

int32_t test_ipcfhal_randomdata_and_randomlength_test(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	int32_t flag_link = 0;
	int32_t i = 0;
	int32_t test_size = TEST_SIZE;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	static int8_t _lmem_test_1[TEST_SIZE];
	static int8_t _lmem_test_2[TEST_SIZE];
	// static int8_t _lmem_test_1[TEST_SIZE] __attribute__((section(".dram1.data")));
	// static int8_t _lmem_test_2[TEST_SIZE] __attribute__((section(".dram1.data")));
	// static int8_t _lmem_test_1[TEST_SIZE] __attribute__((section(".noncached.data")));
	// static int8_t _lmem_test_2[TEST_SIZE] __attribute__((section(".noncached.data")));

	DSP_INFO("test_ipcfhal_randomdata_and_randomlength_test start\n");
	timeout = -1;
	if (test_case_number == -1)
	{
		test_case_number = 0;
		flag_link = -1;
		
	}
	for(i = 0; i < TEST_SIZE; i++) {
		_lmem_test_1[i] = TEST_VAL_1;
		_lmem_test_2[i] = TEST_VAL_2;
	}
	xthal_dcache_region_writeback_inv((void *)_lmem_test_1, test_size);
	xthal_dcache_region_writeback_inv((void *)_lmem_test_2, test_size);
	DSP_INFO("_lmem_test_1 = 0x%x[0x%x].\n", _lmem_test_1, _lmem_test_1[0]);
	DSP_INFO("_lmem_test_2 = 0x%x[0x%x].\n", _lmem_test_2, _lmem_test_2[0]);

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

    if (flag_link != -1)
	{
		for (int j = 0; j < 10; j++) {
			memset((void *)rx_data, 0, TEST_DATA_LEN);
			ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
			ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
		}
	}
	else
	{
		while (1)
		{
			for (int i = 0; i < 1000; i++) {
				memcpy(_lmem_test_2, _lmem_test_1, TEST_SIZE);  //ddr to ddr  for test
			}
			memset((void *)rx_data, 0, TEST_DATA_LEN);
			ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
			ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
			for(i = 0; i < TEST_SIZE; i++) {
				_lmem_test_1[i] = TEST_VAL_1;
				_lmem_test_2[i] = TEST_VAL_2;
			}
		}
	}
	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
		DSP_INFO("test ready end\n");
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	DSP_INFO("test_ipcfhal_randomdata_and_randomlength_test end\n");

	return 0;
}

int32_t test_ipcfhal_mixdata_normal_test(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_samll[1] = {0};

	DSP_INFO("test_ipcfhal_mixdata_normal_test start\n");
	timeout = -1;

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

	for (int j = 0; j < 10; j++) {
		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

		memset((void *)rx_data_samll, 0, 1);
		ret = hb_ipcfhal_recv(rx_data_samll, 1, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data_samll, ret, &TEST_CHANNEL[test_case_number]);
	}

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
		DSP_INFO("test ready end\n");
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	DSP_INFO("test_ipcfhal_mixdata_normal_test end\n");

	return 0;
}

int32_t test_ipcfhal_mixdata_only1bit_test(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_samll[1] = {0};

	DSP_INFO("test_ipcfhal_mixdata_only1bit_test start\n");
	timeout = -1;

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

	for (int j = 0; j < 10; j++) {
		memset((void *)rx_data_samll, 0, 1);
		ret = hb_ipcfhal_recv(rx_data_samll, 1, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data_samll, ret, &TEST_CHANNEL[test_case_number]);
	}

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
		DSP_INFO("test ready end\n");
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	DSP_INFO("test_ipcfhal_mixdata_only1bit_test end\n");

	return 0;
}

int32_t test_ipcfhal_mixdata_only1k_test(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};

	DSP_INFO("test_ipcfhal_mixdata_only1k_test start\n");
	timeout = -1;

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

	for (int j = 0; j < 10; j++) {
		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	}

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
		DSP_INFO("test ready end\n");
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	DSP_INFO("test_ipcfhal_mixdata_only1k_test end\n");

	return 0;
}

int32_t test_ipcfhal_mixdata_randomdata_test(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};

	DSP_INFO("test_ipcfhal_mixdata_randomdata_test start\n");
	timeout = -1;

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

	for (int j = 0; j < 10; j++) {
		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	}

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
		DSP_INFO("test ready end\n");
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	DSP_INFO("test_ipcfhal_mixdata_randomdata_test end\n");

	return 0;
}


int32_t test_ipcfhal_mixdata_error1_test(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_samll[1] = {0};

	DSP_INFO("test_ipcfhal_mixdata_error1_test start\n");
	timeout = -1;

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

	for (int j = 0; j < 10; j++) {
		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

		memset((void *)rx_data_samll, 0, 1);
		ret = hb_ipcfhal_recv(rx_data_samll, 1, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data_samll, ret, &TEST_CHANNEL[test_case_number]);
	}

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
		DSP_INFO("test ready end\n");
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	DSP_INFO("test_ipcfhal_mixdata_error1_test end\n");

	return 0;
}

int32_t test_ipcfhal_mixdata_error2_test(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_big[4096*10] = {0};

	DSP_INFO("test_ipcfhal_mixdata_error2_test start\n");
	timeout = 2;

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

	for (int j = 0; j < 10; j++) {
		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

		memset((void *)rx_data_big, 0, 4096*10);
		ret = hb_ipcfhal_recv(rx_data_big, 4096*10, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data_big, ret, &TEST_CHANNEL[test_case_number]);
		if (ret < 0) {
            DSP_INFO("test_ipcfhal_mixdata_error2_test hb_ipcfhal_send too big\n");
            return 0;
        }
	}

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
		DSP_INFO("test ready end\n");
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	DSP_INFO("test_ipcfhal_mixdata_error2_test end\n");

	return 0;
}

int32_t test_ipcfhal_rxtx_error_test(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 2;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_samll[1] = {0};

	DSP_INFO("test_ipcfhal_rxtx_error_test start\n");

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

	for (int j = 0; j < 10; j++) {
		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, 1, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	}

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
		DSP_INFO("test ready end\n");
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	DSP_INFO("test_ipcfhal_rxtx_error_test end\n");

	return 0;
}

int32_t test_ipcfhal_rxtx_error1_test(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 2;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_samll[1] = {0};

	DSP_INFO("test_ipcfhal_rxtx_error1_test start\n");

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

	for (int j = 0; j < 10; j++) {
		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, 1, timeout, &TEST_CHANNEL[test_case_number]);
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);

		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
        for (int i = 0; i < 4096; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                rx_data[i] = 'A' + random_ascii;
            } else {
                rx_data[i] = 'a' + (random_ascii - 26);
            }
        }
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	}

	memset((void *)rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[test_case_number]);
	if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
		DSP_INFO("test ready end\n");
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	DSP_INFO("test_ipcfhal_rxtx_error1_test end\n");

	return 0;
}


int32_t test_ipcfhal_performance()
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};

	DSP_INFO("test_ipcfhal_performance start\n");
	timeout = -1;

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[0], &TEST_CHANNEL[TEST_CHAN_TX], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[TEST_CHAN_TX]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[TEST_CHAN_TX]);
    memset((void *)rx_data, 0, TEST_DATA_LEN);
	while (1) {
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[TEST_CHAN_TX]);
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[TEST_CHAN_TX]);
		// DSP_INFO("hb_ipcfhal_recv success, vdsp recv is %s\n", rx_data);
		if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
			break;
		}
	}

	ret = hb_ipcfhal_deinit(&TEST_CHANNEL[TEST_CHAN_TX]);
	DSP_INFO("test_ipcfhal_performance end\n");

	return 0;
}

int32_t hb_libipchal_two_thread_single(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	char ch_name[CHAN_NAME_LEN] = {0};
	struct th_arg_t tx_arg0;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_rx0;
	XosThread tid_rx1;
	xos_thread_state_t thread_state;

	DSP_INFO("hb_libipchal_multi_thread_chan1 start\n");
	switch(test_case_number) {
		case 0:
			memcpy(ch_name, "cpu-vdsp-ins0ch0", sizeof("cpu-vdsp-ins0ch0"));
			break;
		case 1:
			memcpy(ch_name, "cpu-vdsp-ins1ch0", sizeof("cpu-vdsp-ins1ch0"));
			break;
		case 2:
			memcpy(ch_name, "cpu-vdsp-ins2ch0", sizeof("cpu-vdsp-ins2ch0"));
			break;
		default:
		    DSP_ERR("hb_libipchal_two_thread_single error input\n");
			return -1;
	}

	ret = hb_ipcfhal_getchan_byjson(ch_name, &tx_arg0.ch, TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&tx_arg0.ch);
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	tx_arg0.data_len = 1 * 4096u;
	tx_arg0.sleep_time = 10 * 1000u;
	tx_arg0.Is_Enable = true;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread0_stack, sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]));
	ret = xos_thread_create(&tid_tx0, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg0,
							"ipcfhal_tx0",
							ipc_tx_thread0_stack,
							sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_rx0, NULL, 
							(XosThreadFunc *)rx_thread, (void *)&tx_arg0,
							"ipcfhal_rx0",
							ipc_rx_thread0_stack,
							sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);

	while (tx_arg0.Is_Enable == true) {
		xos_thread_sleep_msec(1000);
	}

	xos_thread_sleep_msec(1000);

    // Wait for thread all to finish
			thread_state = xos_thread_get_state(&tid_tx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx0, 0) == XOS_OK) {
			xos_thread_join(&tid_tx0, NULL);
			xos_thread_delete(&tid_tx0);
		}
	}

	thread_state = xos_thread_get_state(&tid_rx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx0, 0) == XOS_OK) {
			xos_thread_join(&tid_rx0, NULL);
			xos_thread_delete(&tid_rx0);
		}
	}

	ret = hb_ipcfhal_deinit(&tx_arg0.ch);
	DSP_INFO("hb_libipchal_multi_thread_chan1 end\n");

	return 0;
}

int32_t hb_libipchal_four_thread_single(void)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	char ch_name[CHAN_NAME_LEN] = {0};
	struct th_arg_t tx_arg0;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_rx0;
	XosThread tid_rx1;
	xos_thread_state_t thread_state;

	DSP_INFO("hb_libipchal_multi_thread_chan1 start\n");
	memcpy(ch_name, "cpu-vdsp-ins0ch0", sizeof("cpu-vdsp-ins0ch0"));

	ret = hb_ipcfhal_getchan_byjson(ch_name, &tx_arg0.ch, TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&tx_arg0.ch);
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	tx_arg0.data_len = 1 * 4096u;
	tx_arg0.sleep_time = 10 * 1000u;
	tx_arg0.Is_Enable = true;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread1_stack, sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread0_stack, sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread1_stack, sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]));
	ret = xos_thread_create(&tid_tx0, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg0,
							"ipcfhal_tx0",
							ipc_tx_thread0_stack,
							sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_tx1, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg0,
							"ipcfhal_tx1",
							ipc_tx_thread1_stack,
							sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_rx0, NULL, 
							(XosThreadFunc *)rx_thread, (void *)&tx_arg0,
							"ipcfhal_rx0",
							ipc_rx_thread0_stack,
							sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_rx1, NULL, 
							(XosThreadFunc *)rx_thread, (void *)&tx_arg0,
							"ipcfhal_rx1",
							ipc_rx_thread1_stack,
							sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	while (tx_arg0.Is_Enable == true) {
		xos_thread_sleep_msec(1000);
	}

	xos_thread_sleep_msec(1000);
    // Wait for thread all to finish
		thread_state = xos_thread_get_state(&tid_tx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx0, 0) == XOS_OK) {
			xos_thread_join(&tid_tx0, NULL);
			xos_thread_delete(&tid_tx0);
		}
	}

	thread_state = xos_thread_get_state(&tid_tx1);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx1, 0) == XOS_OK) {
			xos_thread_join(&tid_tx1, NULL);
			xos_thread_delete(&tid_tx1);
		}
	}

	thread_state = xos_thread_get_state(&tid_rx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx0, 0) == XOS_OK) {
			xos_thread_join(&tid_rx0, NULL);
			xos_thread_delete(&tid_rx0);
		}
	}

	thread_state = xos_thread_get_state(&tid_rx1);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx1, 0) == XOS_OK) {
			xos_thread_join(&tid_rx1, NULL);
			xos_thread_delete(&tid_rx1);
		}
	}

	xos_thread_delete(&tid_tx0);
	xos_thread_delete(&tid_tx1);
	xos_thread_delete(&tid_rx0);
    xos_thread_delete(&tid_rx1);


	ret = hb_ipcfhal_deinit(&tx_arg0.ch);

	return 0;
}

int32_t hb_libipchal_two_thread_two_instance(void)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	struct th_arg_t tx_arg0, tx_arg1;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_rx0;
	XosThread tid_rx1;
	xos_thread_state_t thread_state;

	DSP_INFO("hb_libipchal_multi_thread_chan2 start\n");
	ret = hb_ipcfhal_getchan_byjson("cpu-vdsp-ins0ch0", &tx_arg0.ch, TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&tx_arg0.ch);
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	ret = hb_ipcfhal_getchan_byjson("cpu-vdsp-ins1ch0", &tx_arg1.ch, TEST_CFG_FILE);
	ret =  hb_ipcfhal_init(&tx_arg1.ch);
	ret = hb_ipcfhal_config(&tx_arg1.ch);

	tx_arg0.data_len = 1 * 4096u;
	tx_arg0.sleep_time = 10 * 1000u;
	tx_arg0.Is_Enable = true;
	tx_arg1.data_len = 1 * 4096u;
	tx_arg1.sleep_time = 10 * 1000u;
	tx_arg1.Is_Enable = true;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread1_stack, sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread0_stack, sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread1_stack, sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]));
	ret = xos_thread_create(&tid_tx0, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg0,
							"ipcfhal_tx0",
							ipc_tx_thread0_stack,
							sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_tx1, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg1,
							"ipcfhal_tx1",
							ipc_tx_thread1_stack,
							sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_rx0, NULL, 
							(XosThreadFunc *)rx_thread, (void *)&tx_arg0,
							"ipcfhal_rx0",
							ipc_rx_thread0_stack,
							sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_rx1, NULL, 
							(XosThreadFunc *)rx_thread, (void *)&tx_arg1,
							"ipcfhal_rx1",
							ipc_rx_thread1_stack,
							sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	while ((tx_arg0.Is_Enable == true) && (tx_arg1.Is_Enable == true)) {
		xos_thread_sleep_msec(1000);
	}

	xos_thread_sleep_msec(2000);
	thread_state = xos_thread_get_state(&tid_tx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx0, 0) == XOS_OK) {
			xos_thread_join(&tid_tx0, NULL);
			xos_thread_delete(&tid_tx0);
		}
	}

	thread_state = xos_thread_get_state(&tid_tx1);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx1, 0) == XOS_OK) {
			xos_thread_join(&tid_tx1, NULL);
			xos_thread_delete(&tid_tx1);
		}
	}

	thread_state = xos_thread_get_state(&tid_rx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx0, 0) == XOS_OK) {
			xos_thread_join(&tid_rx0, NULL);
			xos_thread_delete(&tid_rx0);
		}
	}

	thread_state = xos_thread_get_state(&tid_rx1);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx1, 0) == XOS_OK) {
			xos_thread_join(&tid_rx1, NULL);
			xos_thread_delete(&tid_rx1);
		}
	}

	ret = hb_ipcfhal_deinit(&tx_arg0.ch);
	ret = hb_ipcfhal_deinit(&tx_arg1.ch);
	DSP_INFO("hb_libipchal_multi_thread_chan2 end\n");

	return 0;
}

int32_t hb_libipchal_two_thread_three_instance(void)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	struct th_arg_t tx_arg0, tx_arg1, tx_arg2;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_tx2;
	XosThread tid_rx0;
	XosThread tid_rx1;
	XosThread tid_rx2;
	xos_thread_state_t thread_state;

	DSP_INFO("hb_libipchal_multi_thread_chan2 start\n");
	ret = hb_ipcfhal_getchan_byjson("cpu-vdsp-ins0ch0", &tx_arg0.ch, TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&tx_arg0.ch);
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	ret = hb_ipcfhal_getchan_byjson("cpu-vdsp-ins1ch0", &tx_arg1.ch, TEST_CFG_FILE);
	ret =  hb_ipcfhal_init(&tx_arg1.ch);
	ret = hb_ipcfhal_config(&tx_arg1.ch);
	ret = hb_ipcfhal_getchan_byjson("cpu-vdsp-ins2ch0", &tx_arg2.ch, TEST_CFG_FILE);
	ret =  hb_ipcfhal_init(&tx_arg2.ch);
	ret = hb_ipcfhal_config(&tx_arg2.ch);

	tx_arg0.data_len = 1 * 4096u;
	tx_arg0.sleep_time = 10 * 1000u;
	tx_arg0.Is_Enable = true;
	tx_arg1.data_len = 1 * 4096u;
	tx_arg1.sleep_time = 10 * 1000u;
	tx_arg1.Is_Enable = true;
	tx_arg2.data_len = 1 * 4096u;
	tx_arg2.sleep_time = 10 * 1000u;
	tx_arg2.Is_Enable = true;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread1_stack, sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread2_stack, sizeof(ipc_tx_thread2_stack)/sizeof(ipc_tx_thread2_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread0_stack, sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread1_stack, sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread2_stack, sizeof(ipc_rx_thread2_stack)/sizeof(ipc_rx_thread2_stack[0]));
	ret = xos_thread_create(&tid_tx0, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg0,
							"ipcfhal_tx0",
							ipc_tx_thread0_stack,
							sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_tx1, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg1,
							"ipcfhal_tx1",
							ipc_tx_thread1_stack,
							sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_tx2, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg2,
							"ipcfhal_tx2",
							ipc_tx_thread2_stack,
							sizeof(ipc_tx_thread2_stack)/sizeof(ipc_tx_thread2_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);

	ret = xos_thread_create(&tid_rx0, NULL, 
							(XosThreadFunc *)rx_thread, (void *)&tx_arg0,
							"ipcfhal_rx0",
							ipc_rx_thread0_stack,
							sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_rx1, NULL, 
							(XosThreadFunc *)rx_thread, (void *)&tx_arg1,
							"ipcfhal_rx1",
							ipc_rx_thread1_stack,
							sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_rx2, NULL, 
							(XosThreadFunc *)rx_thread, (void *)&tx_arg2,
							"ipcfhal_rx2",
							ipc_rx_thread2_stack,
							sizeof(ipc_rx_thread2_stack)/sizeof(ipc_rx_thread2_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	while ((tx_arg0.Is_Enable == true) && (tx_arg1.Is_Enable == true)) {
		xos_thread_sleep_msec(1000);
	}

	xos_thread_sleep_msec(2000);
	thread_state = xos_thread_get_state(&tid_tx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx0, 0) == XOS_OK) {
			xos_thread_join(&tid_tx0, NULL);
			xos_thread_delete(&tid_tx0);
		}
	}

	thread_state = xos_thread_get_state(&tid_tx1);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx1, 0) == XOS_OK) {
			xos_thread_join(&tid_tx1, NULL);
			xos_thread_delete(&tid_tx1);
		}
	}

	thread_state = xos_thread_get_state(&tid_tx2);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx2, 0) == XOS_OK) {
			xos_thread_join(&tid_tx2, NULL);
			xos_thread_delete(&tid_tx2);
		}
	}

	thread_state = xos_thread_get_state(&tid_rx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx0, 0) == XOS_OK) {
			xos_thread_join(&tid_rx0, NULL);
			xos_thread_delete(&tid_rx0);
		}
	}

	thread_state = xos_thread_get_state(&tid_rx1);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx1, 0) == XOS_OK) {
			xos_thread_join(&tid_rx1, NULL);
			xos_thread_delete(&tid_rx1);
		}
	}

	thread_state = xos_thread_get_state(&tid_rx2);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx2, 0) == XOS_OK) {
			xos_thread_join(&tid_rx2, NULL);
			xos_thread_delete(&tid_rx2);
		}
	}


	ret = hb_ipcfhal_deinit(&tx_arg0.ch);
	ret = hb_ipcfhal_deinit(&tx_arg1.ch);
	ret = hb_ipcfhal_deinit(&tx_arg2.ch);
	DSP_INFO("hb_libipchal_multi_thread_chan2 end\n");

	return 0;
}

int32_t hb_libipchal_three_ins_more_channel_more_thread(void)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	XosThread tid_tx[24] = {0};
	XosThread tid_rx[24] = {0};
	struct th_arg_t  tx_args[24];
	xos_thread_state_t thread_state;
	char tx_name[32];
	char rx_name[32];
	char channel_name[32];
	int  j = 0;

	DSP_INFO("hb_libipchal_multi_thread_chan2 start\n");
	for (int i = 0; i < 24; i += 3) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins0ch%d", j);
		DSP_INFO("channel_name=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, TEST_CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins1ch%d", j);
		DSP_INFO("channel_name1=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+1].ch, TEST_CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins2ch%d", j);
		DSP_INFO("channel_name2=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+2].ch, TEST_CFG_FILE);
		j += 1;
		DSP_INFO("i = %d ; j = %d\n", i, j);
	}

    for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
	    ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].data_len = 1 * 4096u;
		tx_args[i].sleep_time = 10 * 1000u;
		tx_args[i].Is_Enable = true;
		(void)hb_enable_stack_track(ipc_tx_stacks[i], sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]));
		(void)hb_enable_stack_track(ipc_rx_stacks[i], sizeof(ipc_rx_stacks[i]) / sizeof(ipc_rx_stacks[i][0]));
		snprintf(tx_name, sizeof(tx_name), "ipcfhal_tx%d", i);
		ret = xos_thread_create(&tid_tx[i], NULL,
								(XosThreadFunc *)tx_thread, (void *)&tx_args[i],
								tx_name,
								ipc_tx_stacks[i],
								sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]),
								IPCFHAL_THREAD_PRIO, NULL, 0);
		snprintf(rx_name, sizeof(rx_name), "ipcfhal_rx%d", i);
		ret = xos_thread_create(&tid_rx[i], NULL,
								(XosThreadFunc *)rx_thread, (void *)&tx_args[i],
								rx_name,
								ipc_rx_stacks[i],
								sizeof(ipc_rx_stacks[i]) / sizeof(ipc_rx_stacks[i][0]),
								IPCFHAL_THREAD_PRIO, NULL, 0);
	}

	for (int i = 0; i < 24; i++) {
		while (tx_args[i].Is_Enable == true) {
			xos_thread_sleep_msec(1000);
		}
	}

	xos_thread_sleep_msec(2000);
	for (int i = 0; i < 24; i++) {
		thread_state = xos_thread_get_state(&tid_tx[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID) && (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_tx[i], 0) == XOS_OK) {
				xos_thread_join(&tid_tx[i], NULL);
				xos_thread_delete(&tid_tx[i]);
			}
		}

		thread_state = xos_thread_get_state(&tid_rx[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID) && (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_rx[i], 0) == XOS_OK) {
				xos_thread_join(&tid_rx[i], NULL);
				xos_thread_delete(&tid_rx[i]);
			}
		}
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}
	DSP_INFO("hb_libipchal_multi_thread_chan2 end\n");
	return 0;
}

int32_t hb_libipchal_one_ins_more_channel_more_thread(void)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	XosThread tid_tx[24] = {0};
	XosThread tid_rx[24] = {0};
	struct th_arg_t  tx_args[24];
	xos_thread_state_t thread_state;
	char tx_name[32];
	char rx_name[32];
	char channel_name[32];

	DSP_INFO("hb_libipchal_multi_thread_chan2 start\n");
	for (int i = 0; i < 8; i ++) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins0ch%d", i);
		DSP_INFO("channel_name=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, TEST_CFG_FILE);
	}

    for (int i = 0; i < 8; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
	    ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].data_len = 1 * 4096u;
		tx_args[i].sleep_time = 10 * 1000u;
		tx_args[i].Is_Enable = true;
		(void)hb_enable_stack_track(ipc_tx_stacks[i], sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]));
		(void)hb_enable_stack_track(ipc_rx_stacks[i], sizeof(ipc_rx_stacks[i]) / sizeof(ipc_rx_stacks[i][0]));
		snprintf(tx_name, sizeof(tx_name), "ipcfhal_tx%d", i);
		ret = xos_thread_create(&tid_tx[i], NULL,
								(XosThreadFunc *)tx_thread, (void *)&tx_args[i],
								tx_name,
								ipc_tx_stacks[i],
								sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]),
								IPCFHAL_THREAD_PRIO, NULL, 0);
		snprintf(rx_name, sizeof(rx_name), "ipcfhal_rx%d", i);
		ret = xos_thread_create(&tid_rx[i], NULL,
								(XosThreadFunc *)rx_thread, (void *)&tx_args[i],
								rx_name,
								ipc_rx_stacks[i],
								sizeof(ipc_rx_stacks[i]) / sizeof(ipc_rx_stacks[i][0]),
								IPCFHAL_THREAD_PRIO, NULL, 0);
	}

	for (int i = 0; i < 8; i++) {
		while (tx_args[i].Is_Enable == true) {
			xos_thread_sleep_msec(1000);
		}
	}

	xos_thread_sleep_msec(2000);
	for (int i = 0; i < 8; i++) {
		thread_state = xos_thread_get_state(&tid_tx[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID) && (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_tx[i], 0) == XOS_OK) {
				xos_thread_join(&tid_tx[i], NULL);
				xos_thread_delete(&tid_tx[i]);
			}
		}

		thread_state = xos_thread_get_state(&tid_rx[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID) && (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_rx[i], 0) == XOS_OK) {
				xos_thread_join(&tid_rx[i], NULL);
				xos_thread_delete(&tid_rx[i]);
			}
		}
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}
	DSP_INFO("hb_libipchal_multi_thread_chan2 end\n");
	return 0;
}


int32_t hb_libipchal_two_process()
{
	int32_t ret = 0;
	int32_t timeout = 0;
	struct th_arg_t tx_arg0, tx_arg1;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_rx0;
	XosThread tid_rx1;
	xos_thread_state_t thread_state;

	DSP_INFO("hb_libipchal_multi_thread_chan2 start\n");
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins0ch0", &tx_arg0.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins1ch0", &tx_arg1.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg1.ch));
	tx_arg0.data_len = 1 * 4096u;
	tx_arg0.sleep_time = 10 * 1000u;
	tx_arg0.Is_Enable = true;
	tx_arg1.data_len = 1 * 4096u;
	tx_arg1.sleep_time = 10 * 1000u;
	tx_arg1.Is_Enable = true;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread1_stack, sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread0_stack, sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread1_stack, sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]));
	ASSERT_EQ(__FUNCTION__, XOS_OK, xos_thread_create(&tid_tx0, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg0,
							"ipcfhal_tx0",
							ipc_tx_thread0_stack,
							sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0));
	ASSERT_EQ(__FUNCTION__, XOS_OK, xos_thread_create(&tid_tx1, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg1,
							"ipcfhal_tx1",
							ipc_tx_thread1_stack,
							sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0));
	ASSERT_EQ(__FUNCTION__, XOS_OK, xos_thread_create(&tid_rx0, NULL, 
							(XosThreadFunc *)rx_thread, (void *)&tx_arg0,
							"ipcfhal_rx0",
							ipc_rx_thread0_stack,
							sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0));
	ASSERT_EQ(__FUNCTION__, XOS_OK, xos_thread_create(&tid_rx1, NULL, 
							(XosThreadFunc *)rx_thread, (void *)&tx_arg1,
							"ipcfhal_rx1",
							ipc_rx_thread1_stack,
							sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0));
	while ((tx_arg0.Is_Enable == true) && (tx_arg1.Is_Enable == true)) {
		xos_thread_sleep_msec(1000);
	}

	xos_thread_sleep_msec(2000);
	thread_state = xos_thread_get_state(&tid_tx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		/*
		* thread abortion is not guaranteed to be immediate after this
		* call, so join the thread until we make sure is exited to
		* delete it and free up all its resources
		*/
		if (xos_thread_abort(&tid_tx0, 0) == XOS_OK) {
			xos_thread_join(&tid_tx0, NULL);
			xos_thread_delete(&tid_tx0);
		}
	}

	thread_state = xos_thread_get_state(&tid_tx1);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx1, 0) == XOS_OK) {
			xos_thread_join(&tid_tx1, NULL);
			xos_thread_delete(&tid_tx1);
		}
	}

	thread_state = xos_thread_get_state(&tid_rx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx0, 0) == XOS_OK) {
			xos_thread_join(&tid_rx0, NULL);
			xos_thread_delete(&tid_rx0);
		}
	}

	thread_state = xos_thread_get_state(&tid_rx1);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx1, 0) == XOS_OK) {
			xos_thread_join(&tid_rx1, NULL);
			xos_thread_delete(&tid_rx1);
		}
	}

	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&tx_arg1.ch));
	DSP_INFO("hb_libipchal_multi_thread_chan2 end\n");

	return 0;
}


static void test_ipcfhal_callback_loopback(uint8_t *userdata, int32_t instance, int32_t chan_id,
			  uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;
	struct th_arg_t *parg = (struct th_arg_t *)userdata;

	ret = hb_ipcfhal_send(buf, size, &parg->ch);
	if (ret < 0) {
		DSP_ERR("hb_ipcfhal_send fail\n");
		parg->result = -1;
		parg->Is_Enable = false;
	} else if (strncmp("stop", (char *)buf, sizeof("stop")) == 0) {
		parg->Is_Enable = false;
	}
}

int32_t test_ipcfhal_mixdata_only1bit_callback_test(int test_case_number)
{
	int32_t ret = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_samll[1] = {0};
	struct th_arg_t userdata;

	DSP_INFO("test_ipcfhal_mixdata_only1bit_test start\n");

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	userdata.Is_Enable = true;
	userdata.result = 0;
	userdata.ch = TEST_CHANNEL[test_case_number];
	hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch);
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

    ret = hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch);
	ret += hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	if (userdata.result < 0 && ret < 0)
	{
		DSP_ERR("test_ipcfhal_mixdata_only1bit_test error\n");
	}
	DSP_INFO("test_ipcfhal_mixdata_only1bit_test end\n");

	return ret;
}

int32_t test_ipcfhal_mixdata_only1k_callback_test(int test_case_number)
{
	int32_t ret = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct th_arg_t userdata;

	DSP_INFO("test_ipcfhal_mixdata_only1k_test start\n");

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	userdata.Is_Enable = true;
	userdata.result = 0;
	userdata.ch = TEST_CHANNEL[test_case_number];

	hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch);
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

	ret = hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch);
	ret += hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	if (userdata.result < 0 && ret < 0)
	{
		DSP_ERR("test_ipcfhal_mixdata_only1k_callback_test error\n");
	}
	DSP_INFO("test_ipcfhal_mixdata_only1k_callback_test end\n");

	return ret;
}


int32_t test_ipcfhal_mixdata_randomdata_callback_test(int test_case_number)
{
	int32_t ret = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct th_arg_t userdata;

	DSP_INFO("test_ipcfhal_mixdata_randomdata_test start\n");

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	userdata.Is_Enable = true;
	userdata.result = 0;
	userdata.ch = TEST_CHANNEL[test_case_number];

	hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch);
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

	ret = hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch);
	ret += hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	if (userdata.result < 0 && ret < 0)
	{
		DSP_ERR("test_ipcfhal_mixdata_randomdata_callback_test error\n");
	}
	DSP_INFO("test_ipcfhal_mixdata_randomdata_callback_test end\n");

	return ret;
}

int32_t test_ipcfhal_mixdata_error1_callback_test(int test_case_number)
{
	int32_t ret = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_samll[1] = {0};
	struct th_arg_t userdata;

	DSP_INFO("test_ipcfhal_mixdata_error1_test start\n");
	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	userdata.Is_Enable = true;
	userdata.result = 0;
	userdata.ch = TEST_CHANNEL[test_case_number];

	hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch);
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

	ret = hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch);
	ret += hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	if (userdata.result < 0 && ret < 0)
	{
		DSP_ERR("test_ipcfhal_mixdata_error1_callback_test error\n");
	}
	DSP_INFO("test_ipcfhal_mixdata_error1_callback_test end\n");

	return ret;
}

int32_t test_ipcfhal_mixdata_error2_callback_test(int test_case_number)
{
	int32_t ret = 0;
	struct th_arg_t userdata;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_big[4096*10] = {0};

	DSP_INFO("test_ipcfhal_mixdata_error2_test start\n");

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	userdata.Is_Enable = true;
	userdata.result = 0;
	userdata.ch = TEST_CHANNEL[test_case_number];

	hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch);
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

	ret = hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch);
	ret += hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	if (userdata.result < 0 && ret < 0)
	{
		DSP_ERR("test_ipcfhal_mixdata_error2_callback_test error\n");
	}
	DSP_INFO("test_ipcfhal_mixdata_error2_callback_test end\n");

	return ret;
}

int32_t test_ipcfhal_rxtx_error_callback_test(int test_case_number)
{
	int32_t ret = 0;
	struct th_arg_t userdata;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_samll[1] = {0};

	DSP_INFO("test_ipcfhal_rxtx_error_callback_test start\n");

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	userdata.Is_Enable = true;
	userdata.result = 0;
	userdata.ch = TEST_CHANNEL[test_case_number];

	hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch);
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

	ret = hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch);
	ret += hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	if (userdata.result < 0 && ret < 0)
	{
		DSP_ERR("test_ipcfhal_rxtx_error_callback_test error\n");
	}
	DSP_INFO("test_ipcfhal_rxtx_error_callback_test end\n");

	return ret;
}

int32_t test_ipcfhal_rxtx_error1_callback_test(int test_case_number)
{
	int32_t ret = 0;
	struct th_arg_t userdata;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_samll[1] = {0};

	DSP_INFO("test_ipcfhal_rxtx_error1_callback_test start\n");

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	userdata.Is_Enable = true;
	userdata.result = 0;
	userdata.ch = TEST_CHANNEL[test_case_number];

	hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch);
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

	ret = hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch);
	ret += hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	if (userdata.result < 0 && ret < 0)
	{
		DSP_ERR("test_ipcfhal_rxtx_error1_callback_test error\n");
	}
	DSP_INFO("test_ipcfhal_rxtx_error1_callback_test end\n");

	return ret;
}

static uint32_t cb_cnt0 = 0u, cb_cnt1 = 0u, rc_fail_cnt = 0u, crc_fail_cnt = 0u;
struct cb_cnt_t {
	uint32_t rx_cnt;
	uint32_t rc_fail_cnt;
	uint32_t crc_fail_cnt;
};
static struct cb_cnt_t g_cb_cnt[8][8] = {
	{{.rx_cnt = 0u, .rc_fail_cnt = 0, .crc_fail_cnt = 0,},},
	{{.rx_cnt = 0u, .rc_fail_cnt = 0, .crc_fail_cnt = 0,},},
};

static void test_ipcfhal_callback_multh(uint8_t *userdata, int32_t instance, int32_t chan_id,
			  uint8_t *buf, uint64_t size)
{
	struct th_arg_t *pth_arg = (struct th_arg_t *)userdata;
	uint16_t crc_val = 0u;
	pth_arg->result = 0;

	if (strncmp("stop", (char *)buf, sizeof("stop")) == 0) {
		DSP_INFO("[VDSP]callback_multh stop signal\n");
		pth_arg->Is_Enable = false;
		return;
	}

	g_cb_cnt[instance][chan_id].rx_cnt++;
	if (buf[0] != (uint8_t)g_cb_cnt[instance][chan_id].rx_cnt) {
		g_cb_cnt[instance][chan_id].rc_fail_cnt++;
		DSP_INFO("[VDSP]callback_multh rollcount fail, expect[%u] != actual[%u], cnt[%u]\n",
			(uint8_t)g_cb_cnt[instance][chan_id].rx_cnt, buf[0], g_cb_cnt[instance][chan_id].rc_fail_cnt);
	}

	crc_val = crc16(buf, size - 2u);
	if ((buf[size - 2u] != (uint8_t)crc_val) ||
		(buf[size - 1u] != (uint8_t)(crc_val >> 8u))) {
		g_cb_cnt[instance][chan_id].crc_fail_cnt++;
		DSP_INFO("[VDSP]callback_multh crc_check fail, cnt[%u]\n", g_cb_cnt[instance][chan_id].crc_fail_cnt);
	}
	if (g_cb_cnt[instance][chan_id].rc_fail_cnt > 0u || g_cb_cnt[instance][chan_id].crc_fail_cnt > 0u) {
		pth_arg->result = -1;
	}
}

int32_t hb_libipchal_one_ins_more_channel_more_thread_callback(void)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	XosThread tid_tx[24] = {0};
	XosThread tid_rx[24] = {0};
	struct th_arg_t  tx_args[24];
	xos_thread_state_t thread_state;
	char tx_name[32];
	char rx_name[32];
	char channel_name[32];

	DSP_INFO("hb_libipchal_multi_thread_chan2 start\n");
	for (int i = 0; i < 8; i ++) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins0ch%d", i);
		DSP_INFO("channel_name=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, TEST_CFG_FILE);
	}

    for (int i = 0; i < 8; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
	    ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].data_len = 1 * 4096u;
		tx_args[i].sleep_time = 10 * 1000u;
		tx_args[i].Is_Enable = true;
		hb_ipcfhal_register_callback((uint8_t *)&tx_args[i], test_ipcfhal_callback_multh, &tx_args[i].ch);

		(void)hb_enable_stack_track(ipc_tx_stacks[i], sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]));
		snprintf(tx_name, sizeof(tx_name), "ipcfhal_tx%d", i);
		ret = xos_thread_create(&tid_tx[i], NULL,
								(XosThreadFunc *)tx_thread, (void *)&tx_args[i],
								tx_name,
								ipc_tx_stacks[i],
								sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]),
								IPCFHAL_THREAD_PRIO, NULL, 0);
	}

	for (int i = 0; i < 8; i++) {
		while (tx_args[i].Is_Enable == true) {
			xos_thread_sleep_msec(1000);
		}
	}

	xos_thread_sleep_msec(2000);
	for (int i = 0; i < 8; i++) {
		thread_state = xos_thread_get_state(&tid_tx[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID) && (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_tx[i], 0) == XOS_OK) {
				xos_thread_join(&tid_tx[i], NULL);
				xos_thread_delete(&tid_tx[i]);
			}
		}

		thread_state = xos_thread_get_state(&tid_rx[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID) && (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_rx[i], 0) == XOS_OK) {
				xos_thread_join(&tid_rx[i], NULL);
				xos_thread_delete(&tid_rx[i]);
			}
		}
		ret = hb_ipcfhal_register_callback(NULL, NULL, &tx_args[i].ch);
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}
	DSP_INFO("hb_libipchal_multi_thread_chan2 end\n");
	return 0;
}

int32_t hb_libipchal_three_ins_more_channel_more_thread_callback(void)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	XosThread tid_tx[24] = {0};
	XosThread tid_rx[24] = {0};
	struct th_arg_t  tx_args[24];
	xos_thread_state_t thread_state;
	char tx_name[32];
	char rx_name[32];
	char channel_name[32];
	int  j = 0;

	DSP_INFO("hb_libipchal_multi_thread_chan2 start\n");
	for (int i = 0; i < 24; i += 3) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins0ch%d", j);
		DSP_INFO("channel_name=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, TEST_CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins1ch%d", j);
		DSP_INFO("channel_name1=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+1].ch, TEST_CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins2ch%d", j);
		DSP_INFO("channel_name2=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+2].ch, TEST_CFG_FILE);
		j += 1;
		DSP_INFO("i = %d ; j = %d\n", i, j);
	}

    for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
	    ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].data_len = 1 * 4096u;
		tx_args[i].sleep_time = 10 * 1000u;
		tx_args[i].Is_Enable = true;
		hb_ipcfhal_register_callback((uint8_t *)&tx_args[i], test_ipcfhal_callback_multh, &tx_args[i].ch);

		(void)hb_enable_stack_track(ipc_tx_stacks[i], sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]));
		snprintf(tx_name, sizeof(tx_name), "ipcfhal_tx%d", i);
		ret = xos_thread_create(&tid_tx[i], NULL,
								(XosThreadFunc *)tx_thread, (void *)&tx_args[i],
								tx_name,
								ipc_tx_stacks[i],
								sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]),
								IPCFHAL_THREAD_PRIO, NULL, 0);
	}

	for (int i = 0; i < 24; i++) {
		while (tx_args[i].Is_Enable == true) {
			xos_thread_sleep_msec(1000);
		}
	}

	xos_thread_sleep_msec(2000);
	for (int i = 0; i < 24; i++) {
		thread_state = xos_thread_get_state(&tid_tx[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID) && (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_tx[i], 0) == XOS_OK) {
				xos_thread_join(&tid_tx[i], NULL);
				xos_thread_delete(&tid_tx[i]);
			}
		}

		thread_state = xos_thread_get_state(&tid_rx[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID) && (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_rx[i], 0) == XOS_OK) {
				xos_thread_join(&tid_rx[i], NULL);
				xos_thread_delete(&tid_rx[i]);
			}
		}
		ret = hb_ipcfhal_register_callback(NULL, NULL, &tx_args[i].ch);
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}
	DSP_INFO("hb_libipchal_multi_thread_chan2 end\n");
	return 0;
}

int32_t test_ipcfhal_mixdata_normal_callback_test(int test_case_number)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data_samll[1] = {0};
	struct th_arg_t userdata;

	DSP_INFO("test_ipcfhal_mixdata_normal_callback_test start\n");
	timeout = -1;

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	userdata.Is_Enable = true;
	userdata.result = 0;
	userdata.ch = TEST_CHANNEL[test_case_number];

	hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch);
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

	ret = hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch);
	ret += hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	if (userdata.result < 0 && ret < 0)
	{
		DSP_ERR("test_ipcfhal_rxtx_error_callback_test error\n");
	}
	DSP_INFO("test_ipcfhal_rxtx_error_callback_test end\n");

	return ret;
}

int32_t test_ipcfhal_rxtx_counterror_callback_test(void)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	struct th_arg_t tx_arg0, tx_arg1, tx_arg2;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_tx2;
	XosThread tid_rx0;
	XosThread tid_rx1;
	XosThread tid_rx2;
	xos_thread_state_t thread_state;

	DSP_INFO("test_ipcfhal_rxtx_counterror_callback_test start\n");
	ret = hb_ipcfhal_getchan_byjson("cpu-vdsp-ins0ch0", &tx_arg0.ch, TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&tx_arg0.ch);
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	ret = hb_ipcfhal_getchan_byjson("cpu-vdsp-ins1ch0", &tx_arg1.ch, TEST_CFG_FILE);
	ret =  hb_ipcfhal_init(&tx_arg1.ch);
	ret = hb_ipcfhal_config(&tx_arg1.ch);
	ret = hb_ipcfhal_getchan_byjson("cpu-vdsp-ins2ch0", &tx_arg2.ch, TEST_CFG_FILE);
	ret =  hb_ipcfhal_init(&tx_arg2.ch);
	ret = hb_ipcfhal_config(&tx_arg2.ch);

	tx_arg0.data_len = 1 * 4096u;
	tx_arg0.sleep_time = 10 * 1000u;
	tx_arg0.Is_Enable = true;
	tx_arg1.data_len = 1 * 4096u;
	tx_arg1.sleep_time = 20 * 1000u;
	tx_arg1.Is_Enable = true;
	tx_arg2.data_len = 1 * 4096u;
	tx_arg2.sleep_time = 30 * 1000u;
	tx_arg2.Is_Enable = true;
	hb_ipcfhal_register_callback((uint8_t *)&tx_arg0, test_ipcfhal_callback_multh, &tx_arg0.ch);
	hb_ipcfhal_register_callback((uint8_t *)&tx_arg1, test_ipcfhal_callback_multh, &tx_arg1.ch);
	hb_ipcfhal_register_callback((uint8_t *)&tx_arg2, test_ipcfhal_callback_multh, &tx_arg2.ch);
	
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread1_stack, sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread2_stack, sizeof(ipc_tx_thread2_stack)/sizeof(ipc_tx_thread2_stack[0]));
	ret = xos_thread_create(&tid_tx0, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg0,
							"ipcfhal_tx0",
							ipc_tx_thread0_stack,
							sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_tx1, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg1,
							"ipcfhal_tx1",
							ipc_tx_thread1_stack,
							sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	ret = xos_thread_create(&tid_tx2, NULL, 
							(XosThreadFunc *)tx_thread, (void *)&tx_arg2,
							"ipcfhal_tx2",
							ipc_tx_thread2_stack,
							sizeof(ipc_tx_thread2_stack)/sizeof(ipc_tx_thread2_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0);
	while ((tx_arg0.Is_Enable == true) && (tx_arg1.Is_Enable == true)) {
		xos_thread_sleep_msec(1000);
	}

	xos_thread_sleep_msec(2000);
	thread_state = xos_thread_get_state(&tid_tx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx0, 0) == XOS_OK) {
			xos_thread_join(&tid_tx0, NULL);
			xos_thread_delete(&tid_tx0);
		}
	}

	thread_state = xos_thread_get_state(&tid_tx1);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx1, 0) == XOS_OK) {
			xos_thread_join(&tid_tx1, NULL);
			xos_thread_delete(&tid_tx1);
		}
	}

	thread_state = xos_thread_get_state(&tid_tx2);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_tx2, 0) == XOS_OK) {
			xos_thread_join(&tid_tx2, NULL);
			xos_thread_delete(&tid_tx2);
		}
	}
	ret = hb_ipcfhal_register_callback(NULL, NULL, &tx_arg0.ch);
	ret = hb_ipcfhal_register_callback(NULL, NULL, &tx_arg1.ch);
	ret = hb_ipcfhal_register_callback(NULL, NULL, &tx_arg2.ch);

	ret = hb_ipcfhal_deinit(&tx_arg0.ch);
	ret = hb_ipcfhal_deinit(&tx_arg1.ch);
	ret = hb_ipcfhal_deinit(&tx_arg2.ch);
	DSP_INFO("test_ipcfhal_rxtx_counterror_callback_test end\n");

	return 0;
}


int32_t test_ipcfhal_callback_performance()
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct th_arg_t userdata;

	DSP_INFO("test_ipcfhal_performance start\n");
	timeout = -1;

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[TEST_CHAN_TX], &TEST_CHANNEL[TEST_CHAN_TX], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[TEST_CHAN_TX]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[TEST_CHAN_TX]);
	userdata.Is_Enable = true;
	userdata.result = 0;
	userdata.ch = TEST_CHANNEL[TEST_CHAN_TX];

	hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch);
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

	ret = hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch);
	ret += hb_ipcfhal_deinit(&TEST_CHANNEL[TEST_CHAN_TX]);
	if (userdata.result < 0 && ret < 0)
	{
		DSP_ERR("test_ipcfhal_callback_performance error\n");
	}
	DSP_INFO("test_ipcfhal_callback_performance end\n");

	return ret;
}


int32_t test_ipcfhal_bandwidth_callback_test()
{
	int32_t ret = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct th_arg_t userdata;
	int test_case_number = 0;

	DSP_INFO("test_ipcfhal_bandwidth_callback_test start\n");

	ret = hb_ipcfhal_getchan_byjson(TEST_CH_NAME[test_case_number], &TEST_CHANNEL[test_case_number], TEST_CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CHANNEL[test_case_number]);
	ret = hb_ipcfhal_config(&TEST_CHANNEL[test_case_number]);

	userdata.Is_Enable = true;
	userdata.result = 0;
	userdata.ch = TEST_CHANNEL[test_case_number];

	hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch);
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

	ret = hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch);
	ret += hb_ipcfhal_deinit(&TEST_CHANNEL[test_case_number]);
	if (userdata.result < 0 && ret < 0)
	{
		DSP_ERR("test_ipcfhal_mixdata_randomdata_callback_test error\n");
	}
	DSP_INFO("test_ipcfhal_mixdata_randomdata_callback_test end\n");

	return ret;
}

int32_t hb_libipchal_three_ins_more_channel_more_thread_half_callback(void)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	XosThread tid_tx[24] = {0};
	XosThread tid_rx[24] = {0};
	struct th_arg_t  tx_args[24];
	xos_thread_state_t thread_state;
	char tx_name[32];
	char rx_name[32];
	char channel_name[32];
	int  j = 0;

	DSP_INFO("hb_libipchal_multi_thread_chan2 start\n");
	for (int i = 0; i < 24; i += 3) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins0ch%d", j);
		DSP_INFO("channel_name=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, TEST_CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins1ch%d", j);
		DSP_INFO("channel_name1=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+1].ch, TEST_CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins2ch%d", j);
		DSP_INFO("channel_name2=%s\n",channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+2].ch, TEST_CFG_FILE);
		j += 1;
		DSP_INFO("i = %d ; j = %d\n", i, j);
	}

    for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
	    ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].data_len = 1 * 4096u;
		tx_args[i].sleep_time = 10 * 1000u;
		tx_args[i].Is_Enable = true;
		if (i < 12 )
		{
			hb_ipcfhal_register_callback((uint8_t *)&tx_args[i], test_ipcfhal_callback_multh, &tx_args[i].ch);
			(void)hb_enable_stack_track(ipc_tx_stacks[i], sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]));
			snprintf(tx_name, sizeof(tx_name), "ipcfhal_tx%d", i);
			ret = xos_thread_create(&tid_tx[i], NULL,
									(XosThreadFunc *)tx_thread, (void *)&tx_args[i],
									tx_name,
									ipc_tx_stacks[i],
									sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]),
									IPCFHAL_THREAD_PRIO, NULL, 0);
		}
		else
		{
			(void)hb_enable_stack_track(ipc_tx_stacks[i], sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]));
			(void)hb_enable_stack_track(ipc_rx_stacks[i], sizeof(ipc_rx_stacks[i]) / sizeof(ipc_rx_stacks[i][0]));
			snprintf(tx_name, sizeof(tx_name), "ipcfhal_tx%d", i);
			ret = xos_thread_create(&tid_tx[i], NULL,
									(XosThreadFunc *)tx_thread, (void *)&tx_args[i],
									tx_name,
									ipc_tx_stacks[i],
									sizeof(ipc_tx_stacks[i]) / sizeof(ipc_tx_stacks[i][0]),
									IPCFHAL_THREAD_PRIO, NULL, 0);
			snprintf(rx_name, sizeof(rx_name), "ipcfhal_rx%d", i);
			ret = xos_thread_create(&tid_rx[i], NULL,
									(XosThreadFunc *)rx_thread, (void *)&tx_args[i],
									rx_name,
									ipc_rx_stacks[i],
									sizeof(ipc_rx_stacks[i]) / sizeof(ipc_rx_stacks[i][0]),
									IPCFHAL_THREAD_PRIO, NULL, 0);
		}
	}

	for (int i = 0; i < 24; i++) {
		while (tx_args[i].Is_Enable == true) {
			xos_thread_sleep_msec(1000);
		}
		if ( i < 12 )
		{
			ret = hb_ipcfhal_register_callback(NULL, NULL, &tx_args[i].ch);
		}
	}

	xos_thread_sleep_msec(2000);
	for (int i = 0; i < 24; i++) {
		thread_state = xos_thread_get_state(&tid_tx[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID) && (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_tx[i], 0) == XOS_OK) {
				xos_thread_join(&tid_tx[i], NULL);
				xos_thread_delete(&tid_tx[i]);
			}
		}

		thread_state = xos_thread_get_state(&tid_rx[i]);
		if ((thread_state != XOS_THREAD_STATE_INVALID) && (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_rx[i], 0) == XOS_OK) {
				xos_thread_join(&tid_rx[i], NULL);
				xos_thread_delete(&tid_rx[i]);
			}
		}
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}
	DSP_INFO("hb_libipchal_multi_thread_chan2 end\n");
	return 0;
}
