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
#include "hb_time_sync.h"

#define FAIL(x) {DSP_INFO("%s:%d Failure\n", x, __LINE__); return -1;}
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
#define TEST_CHAN_NUM		(2)
#define TEST_CHAN_ID0		(0)
#define TEST_CHAN_TX		(0)

#define IPCFHAL_NORMAL_COMMUNICATION_TEST	1
#define IPCFHAL_MULTI_THREAD_TEST1		2
#define IPCFHAL_LOOPBACK_TEST			3
#define IPCFHAL_MULTI_THREAD_CHAN1_TEST		4
#define IPCFHAL_MULTI_THREAD_CHAN2_TEST		5
#define IPCFHAL_MULTI_THREAD_FUNC_TEST		6
#define IPCFHAL_LOOPBACK_PRIO_TEST		7
#define IPCFHAL_MULTI_CHAN2_TEST		8
#define IPCFHAL_CALLBACK_FUNC_TEST		9
#define IPCFHAL_CALLBACK_LOOPBACK_TEST		10
#define IPCFHAL_CALLBACK_MULTH_TEST		11
#define IPCFHAL_CALLBACK_INS1CH2_TEST		12
#define IPCFHAL_BPU_VDSP_FUNC_TEST		13
#define IPCFHAL_BPU_VDSP_CRC_TEST		14
#define IPCFHAL_BPU_VDSP_TIME_TEST		15
#define IPCFHAL_BPU_VDSP_BANDWIDTH_TEST		16
#define IPCFHAL_REQUESTCHAN_LOOPBACK_TEST	17
#define IPCFHAL_TIMESYNC_TEST			18
#define IPCFHAL_TIMESTAMP_TEST			19
#define IPCFHAL_THREAD_PRIO    			8
#define CHAN_NAME_LEN    			32
#define TX_ID_IDX				(0u)
#define TX_ALLCNT_IDX				(4u)
#define TX_SUCCCNT_IDX				(8u)
#define TX_FAILCNT_IDX				(12u)
#define TEST_SLEEP_1US				(1u)//us
#define TEST_SLEEP_10US				(10u)//us
#define TEST_SLEEP_100US			(100u)//us
#define TEST_S_TO_NS				(1000000000llu)
#define TEST_S_TO_US				(1000000llu)
#define TEST_S_TO_MS				(1000llu)
#define TEST_200US				(200000llu)
#define APP_START_TASK_STK_SIZE (XOS_STACK_MIN_SIZE + 0x2000)
#define REQUEST_CHAN_TOVDSP_NUM			(16)
#define test_info(fmt, ...)	DSP_INFO("vdsp-ipcfhal-test: %s()[%d] info: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#define test_err(fmt, ...)	DSP_ERR("vdsp-ipcfhal-test: %s()[%d] err: "fmt, __func__, __LINE__, ##__VA_ARGS__)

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
	"cpu-vdsp-ins1ch0"
};
const char *TEST_CFG_FILE = "ipcf_config.json";
static uint8_t data[TEST_DATA_LEN] = {0};
static uint8_t rx_data[TEST_DATA_LEN] = {0};
static XosThread ipc_thread_tcb;
static uint8_t ipc_tx_thread0_stack[APP_START_TASK_STK_SIZE];
static uint8_t ipc_tx_thread1_stack[APP_START_TASK_STK_SIZE];
static uint8_t ipc_rx_thread0_stack[APP_START_TASK_STK_SIZE];
static uint8_t ipc_rx_thread1_stack[APP_START_TASK_STK_SIZE];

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

	test_info("[VDSP]tx_thread start\n");
	while (pth_arg->Is_Enable == true && hb_is_thread_stop() != 1) {
		// count0 = (uint64_t)xos_get_system_cycles();
		tx_cnt++;
		tx_data[0] = (uint8_t)tx_cnt;
		crc_val = crc16(tx_data, pth_arg->data_len - 2u);
		tx_data[pth_arg->data_len - 2u] = (uint8_t)crc_val;
		tx_data[pth_arg->data_len - 1u] =  (uint8_t)(crc_val >> 8u);
		ret = hb_ipcfhal_send(tx_data, pth_arg->data_len, &pth_arg->ch);
		if (ret < 0) {
			test_info("[VDSP]tx_thread fail, ret = %d\n", ret);
			break;
		}
		xos_thread_sleep_usec(pth_arg->sleep_time);
	}

	if (ret < 0) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	test_info("[VDSP]tx_thread end, tx_result[%d] tx_allcnt[%u]\n", pth_arg->result, tx_cnt);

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

	test_info("[VDSP]rx_thread start\n");
	while (pth_arg->Is_Enable == true && hb_is_thread_stop() != 1) {
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &pth_arg->ch);
		if (ret < 0 && ret != -IPCF_HAL_E_TIMEOUT) {
			test_info("[VDSP]rx_pthread fail, ret = %d\n", ret);
			break;
		} else if (ret == -IPCF_HAL_E_TIMEOUT) {
			test_info("[VDSP] notice: rx_pthread timeout occur\n");
			ret = 0;
			continue;
		}

		if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
			test_info("[VDSP]rx_thread stop signal\n");
			break;
		}

		rx_cnt++;
		if (rx_cnt == 1u) {
			rx_cnt = (uint32_t)rx_data[0];
		} else if (rx_data[0] != (uint8_t)rx_cnt) {
			rc_fail_cnt++;
			test_info("[VDSP]rx_thread rollcount fail, expect[%u] != actual[%u], cnt[%u]\n",
				(uint8_t)rx_cnt, rx_data[0], rc_fail_cnt);
			rx_cnt = (rx_cnt & 0xFFFFFF00) | rx_data[0];
		}

		crc_val = crc16(rx_data, ret - 2u);
		if ((rx_data[ret - 2u] != (uint8_t)crc_val) ||
			(rx_data[ret - 1u] != (uint8_t)(crc_val >> 8u))) {
			crc_fail_cnt++;
			test_info("[VDSP]rx_thread crc_check fail, cnt[%u]\n", crc_fail_cnt);
		}
		xos_thread_sleep_usec(100);
	}
	if (ret < 0 || rc_fail_cnt > 0u || crc_fail_cnt > 0u) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	xos_thread_sleep_msec(100);
	test_info("[VDSP]rx_thread end, rx_result[%d] rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n",
		pth_arg->result, rx_cnt, rc_fail_cnt, crc_fail_cnt);

	return 0;
}

static int32_t ipcfhal_loopback_thread(void *arg, int32_t wake_value)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint32_t p_s = 0u, p_us = 0u, p_flag = (uint32_t)TIMESTAMP_RTC;
	struct th_arg_t *pth_arg = (struct th_arg_t *)arg;

	test_info("ipcfhal_loopback_thread start\n");
	timeout = -1;
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(TEST_CH_NAME[TEST_CHAN_TX], &TEST_CHANNEL[TEST_CHAN_TX], TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CHANNEL[TEST_CHAN_TX]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CHANNEL[TEST_CHAN_TX]));

	while (hb_is_thread_stop() != 1) {
		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[TEST_CHAN_TX]);
		if (ret < 0) {
			break;
		}
		(void)hb_get_timestamp_us(&p_s, &p_us, p_flag);
		if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
			ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[TEST_CHAN_TX]);
			break;
		}
		if (pth_arg->cmd == 1) {
			memcpy(rx_data, (uint8_t *)&p_s, sizeof(uint32_t));
			memcpy(rx_data + sizeof(uint32_t), (uint8_t *)&p_us, sizeof(uint32_t));
		}
		ret = hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[TEST_CHAN_TX]);
		if (ret < 0) {
			break;
		}
	}

	(void)hb_ipcfhal_deinit(&TEST_CHANNEL[TEST_CHAN_TX]);
	if (ret < 0) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	test_info("ipcfhal_loopback_thread end\n");

	return 0;
}

static int32_t hb_libipchal_normal_communication_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	char rb_success_buf[RPMASG_SIZE] = "success";
	char rb_fail_buf[RPMASG_SIZE] = "failed";
	uint8_t tmp_value = 0x55;
	uint8_t tx_value = 0xAA;

	timeout = -1;
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(TEST_CH_NAME[TEST_CHAN_TX], &TEST_CHANNEL[TEST_CHAN_TX], TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CHANNEL[TEST_CHAN_TX]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CHANNEL[TEST_CHAN_TX]));

	ret = hb_rpmsg_send(handle_test, (char *)rb_success_buf, RPMASG_SIZE);
	if (ret < 0) {
		ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CHANNEL[TEST_CHAN_TX]));
		DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
		return -1;
	}
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN,
			hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[TEST_CHAN_TX]));

	for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
		ASSERT_EQ(__FUNCTION__, tmp_value, rx_data[i]);
	}
	memset((void *)data, tx_value, TEST_DATA_LEN);
	ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CHANNEL[TEST_CHAN_TX]));
	xos_thread_sleep_msec(1000);
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CHANNEL[TEST_CHAN_TX]));

	return 0;
}

static int32_t hb_libipchal_multi_thread1(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	char rb_success_buf[RPMASG_SIZE] = "success";
	char rb_fail_buf[RPMASG_SIZE] = "failed";
	uint8_t data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tmp_value = 0x55;
	uint8_t tx_value = 0xAA;

	timeout = -1;
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(TEST_CH_NAME[TEST_CHAN_TX], &TEST_CHANNEL[TEST_CHAN_TX], TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CHANNEL[TEST_CHAN_TX]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CHANNEL[TEST_CHAN_TX]));

	ret = hb_rpmsg_send(handle_test, (char *)rb_success_buf, RPMASG_SIZE);
	if (ret < 0) {
		ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CHANNEL[TEST_CHAN_TX]));
		DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
		return -1;
	}

	while(1) {
		ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN,
			hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[TEST_CHAN_TX]));
		if (rx_data[0] == tx_value) {
			ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CHANNEL[TEST_CHAN_TX]));
			return 0;
		} else {
			for (int32_t i = 0; i < TEST_DATA_LEN; i++) {
				ASSERT_EQ(__FUNCTION__, tmp_value, rx_data[i]);
			}
		}
		memset((void *)data, tx_value, TEST_DATA_LEN);
		ASSERT_EQ(__FUNCTION__, TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &TEST_CHANNEL[TEST_CHAN_TX]));
	}
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CHANNEL[TEST_CHAN_TX]));

	return ret;
}

static int32_t hb_libipchal_loopback_thread(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};

	test_info("hb_libipchal_loopback_thread start\n");
	timeout = -1;
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(TEST_CH_NAME[TEST_CHAN_TX], &TEST_CHANNEL[TEST_CHAN_TX], TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CHANNEL[TEST_CHAN_TX]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CHANNEL[TEST_CHAN_TX]));

	while (1) {
		memset((void *)rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CHANNEL[TEST_CHAN_TX]);
		ASSERT_LE(__FUNCTION__, 0, ret);

		ASSERT_EQ(__FUNCTION__, ret, hb_ipcfhal_send(rx_data, ret, &TEST_CHANNEL[TEST_CHAN_TX]));
		if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
			break;
		}
	}

	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CHANNEL[TEST_CHAN_TX]));
	test_info("hb_libipchal_loopback_thread end\n");

	return 0;
}

static int32_t hb_libipchal_multi_thread_chan1(rpmsg_handle *handle_test, int32_t *param)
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

	test_info("hb_libipchal_multi_thread_chan1 start\n");
	switch(param[1]) {
		case 0:
			memcpy(ch_name, "cpu-vdsp-ins0ch0", sizeof("cpu-vdsp-ins0ch0"));
			break;
		case 1:
			memcpy(ch_name, "cpu-vdsp-ins1ch0", sizeof("cpu-vdsp-ins1ch0"));
			break;
		default:
			fprintf(stderr, "%s:%d instance id invalid parameter: %d\n", __FUNCTION__, __LINE__, param[1]);
			return -1;
	}

	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(ch_name, &tx_arg0.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg0.ch));
	ASSERT_LE(__FUNCTION__, 0, param[2]);
	ASSERT_LE(__FUNCTION__, 0, param[3]);
	tx_arg0.data_len = param[2] * 1024u;
	tx_arg0.sleep_time = param[3] * 1000u;
	tx_arg0.Is_Enable = true;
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
							(XosThreadFunc *)tx_thread, (void *)&tx_arg0,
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
							(XosThreadFunc *)rx_thread, (void *)&tx_arg0,
							"ipcfhal_rx1",
							ipc_rx_thread1_stack,
							sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0));
	while (tx_arg0.Is_Enable == true) {
		xos_thread_sleep_msec(1000);
	}

	xos_thread_sleep_msec(1000);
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
	test_info("hb_libipchal_multi_thread_chan1 end\n");

	return 0;
}

static int32_t hb_libipchal_multi_thread_chan2(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	struct th_arg_t tx_arg0, tx_arg1;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_rx0;
	XosThread tid_rx1;
	xos_thread_state_t thread_state;

	test_info("hb_libipchal_multi_thread_chan2 start\n");
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins0ch0", &tx_arg0.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins1ch0", &tx_arg1.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg1.ch));
	ASSERT_LE(__FUNCTION__, 0, param[2]);
	ASSERT_LE(__FUNCTION__, 0, param[3]);
	tx_arg0.data_len = param[2] * 1024u;
	tx_arg0.sleep_time = param[3] * 1000u;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	tx_arg1.data_len = param[2] * 1024u;
	tx_arg1.sleep_time = param[3] * 1000u;
	tx_arg1.Is_Enable = true;
	tx_arg1.result = 0;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread1_stack, sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread0_stack, sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread1_stack, sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]));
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
	xos_thread_sleep_msec(100);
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
	while ((tx_arg0.Is_Enable == true) && (tx_arg1.Is_Enable == true)) {
		xos_thread_sleep_msec(1000);
	}
	xos_thread_sleep_msec(10);
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	ASSERT_EQ(__FUNCTION__, 0, tx_arg0.result);
	ASSERT_EQ(__FUNCTION__, 0, tx_arg1.result);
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
	test_info("hb_libipchal_multi_thread_chan2 end\n");

	return 0;
}

static int32_t hb_libipchal_multi_chan2(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	struct th_arg_t tx_arg0, tx_arg1;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_rx0;
	XosThread tid_rx1;
	xos_thread_state_t thread_state;

	test_info("hb_libipchal_multi_chan2 start\n");
	ASSERT_EQ(__FUNCTION__, 1,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins2ch1", &tx_arg0.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 2,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins2ch2", &tx_arg1.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg1.ch));
	ASSERT_LE(__FUNCTION__, 0, param[2]);
	ASSERT_LE(__FUNCTION__, 0, param[3]);
	tx_arg0.data_len = param[2] * 1024u;
	tx_arg0.sleep_time = param[3] * 1000u;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	tx_arg1.data_len = param[2] * 1024u;
	tx_arg1.sleep_time = param[3] * 1000u;
	tx_arg1.Is_Enable = true;
	tx_arg1.result = 0;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread1_stack, sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread0_stack, sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread1_stack, sizeof(ipc_rx_thread1_stack)/sizeof(ipc_rx_thread1_stack[0]));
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
	xos_thread_sleep_msec(100);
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
	while ((tx_arg0.Is_Enable == true) && (tx_arg1.Is_Enable == true)) {
		xos_thread_sleep_msec(1000);
	}
	xos_thread_sleep_msec(10);
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	ASSERT_EQ(__FUNCTION__, 0, tx_arg0.result);
	ASSERT_EQ(__FUNCTION__, 0, tx_arg1.result);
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
	test_info("hb_libipchal_multi_chan2 end\n");

	return 0;
}

static int32_t hb_libipchal_multi_thread_func(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	struct th_arg_t tx_arg0, tx_arg1;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_rx0;
	XosThread tid_rx1;
	xos_thread_state_t thread_state;

	test_info("hb_libipchal_multi_thread_func start\n");
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins0ch0", &tx_arg0.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg0.ch));
	ASSERT_LE(__FUNCTION__, 0, param[2]);
	ASSERT_LE(__FUNCTION__, 0, param[3]);
	tx_arg0.data_len = param[2] * 1024u;
	tx_arg0.sleep_time = param[3] * 1000u;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_rx_thread0_stack, sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]));
	ASSERT_EQ(__FUNCTION__, XOS_OK, xos_thread_create(&tid_rx0, NULL,
							(XosThreadFunc *)rx_thread, (void *)&tx_arg0,
							"ipcfhal_rx0",
							ipc_rx_thread0_stack,
							sizeof(ipc_rx_thread0_stack)/sizeof(ipc_rx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0));
	xos_thread_sleep_msec(100);
	ASSERT_EQ(__FUNCTION__, XOS_OK, xos_thread_create(&tid_tx0, NULL,
							(XosThreadFunc *)tx_thread, (void *)&tx_arg0,
							"ipcfhal_tx0",
							ipc_tx_thread0_stack,
							sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0));
	while (tx_arg0.Is_Enable == true) {
		xos_thread_sleep_msec(1000);
	}
	xos_thread_sleep_msec(10);
	tx_arg0.Is_Enable = false;
	ASSERT_EQ(__FUNCTION__, 0, tx_arg0.result);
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

	thread_state = xos_thread_get_state(&tid_rx0);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		if (xos_thread_abort(&tid_rx0, 0) == XOS_OK) {
			xos_thread_join(&tid_rx0, NULL);
			xos_thread_delete(&tid_rx0);
		}
	}

	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&tx_arg0.ch));
	test_info("hb_libipchal_multi_thread_func end\n");

	return 0;
}

static int32_t hb_libipchal_loopback_priority(rpmsg_handle *handle_test, int32_t *param)
{
	XosThread tid_loopback;
	struct th_arg_t loopback_arg = {.Is_Enable = true, .result = 0, .cmd = param[1]};
	xos_thread_state_t thread_state;

	test_info("hb_libipchal_loopback_priority start\n");
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	ASSERT_EQ(__FUNCTION__, XOS_OK, xos_thread_create(&tid_loopback, NULL,
							(XosThreadFunc *)ipcfhal_loopback_thread, (void *)&loopback_arg,
							"ipcfhal_loppback",
							ipc_tx_thread0_stack,
							sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]),
							IPCFHAL_THREAD_PRIO, NULL, 0));
	while (loopback_arg.Is_Enable == true) {
		xos_thread_sleep_msec(1000);
	}
	xos_thread_sleep_msec(100);
	thread_state = xos_thread_get_state(&tid_loopback);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		/*
		* thread abortion is not guaranteed to be immediate after this
		* call, so join the thread until we make sure is exited to
		* delete it and free up all its resources
		*/
		if (xos_thread_abort(&tid_loopback, 0) == XOS_OK) {
			xos_thread_join(&tid_loopback, NULL);
			xos_thread_delete(&tid_loopback);
		}
	}
	test_info("hb_libipchal_loopback_priority end\n");

	return loopback_arg.result;
}

static void test_ipcfhal_callback_func(uint8_t *userdata, int32_t instance, int32_t chan_id,
			  uint8_t *buf, uint64_t size)
{
	test_info("userdata[0x%llx] ins[%d] ch[%d] buf[0x%llx] size[%llu]\n",
		(uint64_t)userdata, instance, chan_id, (uint64_t)buf, size);
	*userdata = 1u;
}

static int32_t hb_libipchal_register_callback_func(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	uint8_t user_flag = 0;
	uint32_t cnt = 100u;
	uint8_t rx_data[TEST_DATA_LEN];

	test_info("hb_libipchal_register_callback_func start\n");
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(TEST_CH_NAME[TEST_CHAN_TX], &TEST_CHANNEL[TEST_CHAN_TX], TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&TEST_CHANNEL[TEST_CHAN_TX]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&TEST_CHANNEL[TEST_CHAN_TX]));
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(&user_flag, test_ipcfhal_callback_func, &TEST_CHANNEL[TEST_CHAN_TX]));

	while ((user_flag == 0) && (cnt--) ) {
		xos_thread_sleep_msec(100);
		ASSERT_EQ(__FUNCTION__, -IPCF_HAL_E_CHANNEL_INVALID,
			hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, 0, &TEST_CHANNEL[TEST_CHAN_TX]));
	}

	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(NULL, NULL, &TEST_CHANNEL[TEST_CHAN_TX]));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&TEST_CHANNEL[TEST_CHAN_TX]));
	ASSERT_LE(__FUNCTION__, 0, cnt);
	test_info("hb_libipchal_register_callback_func end\n");

	return 0;
}

static void test_ipcfhal_callback_loopback(uint8_t *userdata, int32_t instance, int32_t chan_id,
			  uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;
	struct th_arg_t *parg = (struct th_arg_t *)userdata;

	ret = hb_ipcfhal_send(buf, size, &parg->ch);
	if (ret < 0) {
		parg->result = -1;
		parg->Is_Enable = false;
	} else if (strncmp("stop", (char *)buf, sizeof("stop")) == 0) {
		parg->Is_Enable = false;
	}
}

static int32_t hb_libipchal_register_callback_loopback(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	uint32_t cnt = 100u;
	struct th_arg_t userdata;

	test_info("hb_libipchal_register_callback_loopback start\n");
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(TEST_CH_NAME[TEST_CHAN_TX], &userdata.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&userdata.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&userdata.ch));
	userdata.Is_Enable = true;
	userdata.result = 0;
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback((uint8_t *)&userdata, test_ipcfhal_callback_loopback, &userdata.ch));
	while (userdata.Is_Enable == true) {
		xos_thread_sleep_msec(100);
	}

	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(NULL, NULL, &userdata.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&userdata.ch));
	ASSERT_EQ(__FUNCTION__, 0, userdata.result);
	test_info("hb_libipchal_register_callback_loopback end\n");

	return 0;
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

	if (strncmp("stop", (char *)buf, sizeof("stop")) == 0) {
		test_info("[VDSP]callback_multh stop signal\n");
		pth_arg->Is_Enable = false;
		return;
	}

	g_cb_cnt[instance][chan_id].rx_cnt++;
	if (buf[0] != (uint8_t)g_cb_cnt[instance][chan_id].rx_cnt) {
		g_cb_cnt[instance][chan_id].rc_fail_cnt++;
		test_info("[VDSP]callback_multh rollcount fail, expect[%u] != actual[%u], cnt[%u]\n",
			(uint8_t)g_cb_cnt[instance][chan_id].rx_cnt, buf[0], g_cb_cnt[instance][chan_id].rc_fail_cnt);
	}

	crc_val = crc16(buf, size - 2u);
	if ((buf[size - 2u] != (uint8_t)crc_val) ||
		(buf[size - 1u] != (uint8_t)(crc_val >> 8u))) {
		g_cb_cnt[instance][chan_id].crc_fail_cnt++;
		test_info("[VDSP]callback_multh crc_check fail, cnt[%u]\n", g_cb_cnt[instance][chan_id].crc_fail_cnt);
	}
	if (g_cb_cnt[instance][chan_id].rc_fail_cnt > 0u || g_cb_cnt[instance][chan_id].crc_fail_cnt > 0u) {
		pth_arg->result = -1;
	}
}

static int32_t hb_libipchal_register_callback_multh(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	struct th_arg_t tx_arg0, tx_arg1;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_rx0;
	XosThread tid_rx1;
	xos_thread_state_t thread_state;
	uint8_t tx_data[TEST_DATA_LEN] = {"stop"};

	test_info("hb_libipchal_register_callback_multh start\n");
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins0ch0", &tx_arg0.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, 
		hb_ipcfhal_register_callback((uint8_t *)&tx_arg0, test_ipcfhal_callback_multh, &tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins1ch0", &tx_arg1.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0, 
		hb_ipcfhal_register_callback((uint8_t *)&tx_arg1, test_ipcfhal_callback_multh, &tx_arg1.ch));
	ASSERT_LE(__FUNCTION__, 0, param[2]);
	ASSERT_LE(__FUNCTION__, 0, param[3]);
	tx_arg0.data_len = param[2] * 1024u;
	tx_arg0.sleep_time = param[3] * 1000u;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	tx_arg1.data_len = param[2] * 1024u;
	tx_arg1.sleep_time = param[3] * 1000u;
	tx_arg1.Is_Enable = true;
	tx_arg1.result = 0;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread1_stack, sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]));
	xos_thread_sleep_msec(100);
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
	while ((tx_arg0.Is_Enable == true) && (tx_arg1.Is_Enable == true)) {
		xos_thread_sleep_msec(1000);
	}
	xos_thread_sleep_msec(10);
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	ASSERT_EQ(__FUNCTION__, 0, tx_arg0.result);
	ASSERT_EQ(__FUNCTION__, 0, tx_arg1.result);
	test_info("[VDSP]callback end, ins[0]ch[0] rx_result[%d] rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n",
		tx_arg0.result, g_cb_cnt[0][0].rx_cnt, g_cb_cnt[0][0].rc_fail_cnt, g_cb_cnt[0][0].crc_fail_cnt);
	test_info("[VDSP]callback end, ins[1]ch[0] rx_result[%d] rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n",
		tx_arg0.result, g_cb_cnt[1][0].rx_cnt, g_cb_cnt[1][0].rc_fail_cnt, g_cb_cnt[1][0].crc_fail_cnt);
	ASSERT_LE(__FUNCTION__, 0, hb_ipcfhal_send(tx_data, sizeof("stop"), &tx_arg0.ch));
	ASSERT_LE(__FUNCTION__, 0, hb_ipcfhal_send(tx_data, sizeof("stop"), &tx_arg1.ch));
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

	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(NULL, NULL, &tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(NULL, NULL, &tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&tx_arg1.ch));
	test_info("hb_libipchal_register_callback_multh end\n");

	return 0;
}

static int32_t hb_libipchal_register_callback_ins1chan2(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	struct th_arg_t tx_arg0, tx_arg1;
	XosThread tid_tx0;
	XosThread tid_tx1;
	XosThread tid_rx0;
	XosThread tid_rx1;
	xos_thread_state_t thread_state;
	uint8_t tx_data[TEST_DATA_LEN] = {"stop"};

	test_info("hb_libipchal_register_callback_ins1chan2 start\n");
	ASSERT_EQ(__FUNCTION__, 1,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins2ch1", &tx_arg0.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback((uint8_t *)&tx_arg0, test_ipcfhal_callback_multh, &tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 2,
		hb_ipcfhal_getchan_byjson("cpu-vdsp-ins2ch2", &tx_arg1.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback((uint8_t *)&tx_arg1, test_ipcfhal_callback_multh, &tx_arg1.ch));
	ASSERT_LE(__FUNCTION__, 0, param[2]);
	ASSERT_LE(__FUNCTION__, 0, param[3]);
	tx_arg0.data_len = param[2] * 1024u;
	tx_arg0.sleep_time = param[3] * 1000u;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	tx_arg1.data_len = param[2] * 1024u;
	tx_arg1.sleep_time = param[3] * 1000u;
	tx_arg1.Is_Enable = true;
	tx_arg1.result = 0;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread1_stack, sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]));
	xos_thread_sleep_msec(100);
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
	while ((tx_arg0.Is_Enable == true) && (tx_arg1.Is_Enable == true)) {
		xos_thread_sleep_msec(1000);
	}
	xos_thread_sleep_msec(10);
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	ASSERT_EQ(__FUNCTION__, 0, tx_arg0.result);
	ASSERT_EQ(__FUNCTION__, 0, tx_arg1.result);
	test_info("[VDSP]callback end, ins[0]ch[0] rx_result[%d] rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n",
		tx_arg0.result, g_cb_cnt[0][0].rx_cnt, g_cb_cnt[0][0].rc_fail_cnt, g_cb_cnt[0][0].crc_fail_cnt);
	test_info("[VDSP]callback end, ins[1]ch[0] rx_result[%d] rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n",
		tx_arg0.result, g_cb_cnt[1][0].rx_cnt, g_cb_cnt[1][0].rc_fail_cnt, g_cb_cnt[1][0].crc_fail_cnt);
	ASSERT_LE(__FUNCTION__, 0, hb_ipcfhal_send(tx_data, sizeof("stop"), &tx_arg0.ch));
	ASSERT_LE(__FUNCTION__, 0, hb_ipcfhal_send(tx_data, sizeof("stop"), &tx_arg1.ch));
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

	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(NULL, NULL, &tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(NULL, NULL, &tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&tx_arg1.ch));
	test_info("hb_libipchal_register_callback_ins1chan2 end\n");

	return 0;
}

static int32_t hb_libipchal_bpu_vdsp_func(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	uint8_t user_flag = 0;
	uint32_t cnt = 100u;
	uint8_t tx_data[TEST_DATA_LEN]={0xa5, 0xb4, 0xc9};
	ipcfhal_chan_t ch;
	const char *name = "bpu-vdsp-ins3ch6";

	test_info("hb_libipchal_bpu_vdsp_func start\n");
	ASSERT_LE(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(name, &ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&ch));
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(&user_flag, test_ipcfhal_callback_func, &ch));

	while ((user_flag == 0) && (cnt--) ) {
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &ch);
		if (ret < 0) {
			test_info("[VDSP]hb_ipcfhal_send fail, ret = %d\n", ret);
			break;
		}
		xos_thread_sleep_msec(1000);
	}

	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(NULL, NULL, &ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&ch));
	ASSERT_LE(__FUNCTION__, 0, cnt);
	test_info("hb_libipchal_bpu_vdsp_func end\n");

	return 0;
}

static int32_t hb_libipchal_bpu_vdsp_crc(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t timeout = 0;
	struct th_arg_t tx_arg0, tx_arg1;
	XosThread tid_tx0;
	XosThread tid_tx1;
	xos_thread_state_t thread_state;
	uint8_t tx_data[TEST_DATA_LEN] = {"stop"};
	uint64_t runtime = (uint64_t)param[1] * TEST_S_TO_NS;
	uint64_t count0;
	uint64_t freq = (uint64_t)xos_get_clock_freq();
	uint64_t curtime = 0llu;
	int32_t ins = 0, ch = 0;

	test_info("hb_libipchal_bpu_vdsp_crc start\n");
	ASSERT_LE(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson("bpu-vdsp-ins3ch6", &tx_arg0.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback((uint8_t *)&tx_arg0, test_ipcfhal_callback_multh, &tx_arg0.ch));
	ASSERT_LE(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson("bpu-vdsp-ins3ch7", &tx_arg1.ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback((uint8_t *)&tx_arg1, test_ipcfhal_callback_multh, &tx_arg1.ch));
	ASSERT_LE(__FUNCTION__, 0, param[2]);
	ASSERT_LE(__FUNCTION__, 0, param[3]);
	tx_arg0.data_len = param[2];
	tx_arg0.sleep_time = param[3] * 1000u;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	tx_arg1.data_len = param[2];
	tx_arg1.sleep_time = param[3] * 1000u;
	tx_arg1.Is_Enable = true;
	tx_arg1.result = 0;
	(void)hb_enable_stack_track(ipc_tx_thread0_stack, sizeof(ipc_tx_thread0_stack)/sizeof(ipc_tx_thread0_stack[0]));
	(void)hb_enable_stack_track(ipc_tx_thread1_stack, sizeof(ipc_tx_thread1_stack)/sizeof(ipc_tx_thread1_stack[0]));
	xos_thread_sleep_msec(100);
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
	count0 = (uint64_t)xos_get_system_cycles();
	while ((tx_arg0.Is_Enable == true) && (tx_arg1.Is_Enable == true) && curtime < runtime) {
		xos_thread_sleep_msec(1000);
		curtime = ((((uint64_t)xos_get_system_cycles() - count0) * TEST_S_TO_MS / freq) * TEST_S_TO_US);
	}
	xos_thread_sleep_msec(10);
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	xos_thread_sleep_msec(2000);
	ASSERT_EQ(__FUNCTION__, 0, tx_arg0.result);
	ASSERT_EQ(__FUNCTION__, 0, tx_arg1.result);
	ins = tx_arg0.ch.instance;
	ch = tx_arg0.ch.id;
	test_info("[VDSP] crc_rc end, ins[%d]ch[%d] rx_result[%d] rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n", ins, ch,
		tx_arg0.result, g_cb_cnt[ins][ch].rx_cnt, g_cb_cnt[ins][ch].rc_fail_cnt, g_cb_cnt[ins][ch].crc_fail_cnt);
	ins = tx_arg1.ch.instance;
	ch = tx_arg1.ch.id;
	test_info("[VDSP] crc_rc end, ins[%d]ch[%d] rx_result[%d] rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n", ins, ch,
		tx_arg1.result, g_cb_cnt[ins][ch].rx_cnt, g_cb_cnt[ins][ch].rc_fail_cnt, g_cb_cnt[ins][ch].crc_fail_cnt);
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

	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(NULL, NULL, &tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(NULL, NULL, &tx_arg1.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&tx_arg0.ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&tx_arg1.ch));
	test_info("hb_libipchal_bpu_vdsp_crc end\n");

	return 0;
}

static int32_t hb_libipchal_bpu_vdsp_time(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	uint8_t tx_data[TEST_DATA_LEN]={0xa5, 0xb4, 0xc9};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	ipcfhal_chan_t ch;
	const char *name = "bpu-vdsp-ins3ch6";
	uint64_t runtime = (uint64_t)param[1] * TEST_S_TO_NS;
	uint64_t count0;
	uint64_t freq = (uint64_t)xos_get_clock_freq();
	uint64_t curtime = 0llu;
	int32_t data_len = param[2];
	int32_t sleep_time = param[3];
	int32_t timeout = 5000;
	uint64_t min_ts = 0, max_ts = 0, avg_ts = 0;
	uint64_t tmp_ts = 0;
	uint32_t rx_cnt = 0;
	uint64_t tx_count0 = 0llu, tx_count1 = 0llu;

	test_info("hb_libipchal_bpu_vdsp_time start\n");
	ASSERT_LE(__FUNCTION__, data_len, TEST_DATA_LEN + 1);
	ASSERT_LE(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(name, &ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&ch));

	count0 = (uint64_t)xos_get_system_cycles();
	while (curtime < runtime) {
		tx_count0 = (uint64_t)xos_get_system_cycles();
		ret = hb_ipcfhal_send(tx_data, data_len, &ch);
		if (ret < 0) {
			test_info("[VDSP]hb_ipcfhal_send fail, ret = %d\n", ret);
			break;
		}
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &ch);
		if (ret < 0) {
			test_info("[VDSP]hb_ipcfhal_recv fail, ret = %d\n", ret);
			break;
		}
		tx_count1 = (uint64_t)xos_get_system_cycles();
		tmp_ts =  ((tx_count1 - tx_count0) * TEST_S_TO_US / freq) * TEST_S_TO_MS;
		rx_cnt++;
		if (min_ts == 0 && max_ts == 0 && avg_ts == 0) {
			min_ts = tmp_ts;
			max_ts = tmp_ts;
			avg_ts = tmp_ts;
		} else {
			min_ts = (tmp_ts < min_ts) ? tmp_ts : min_ts;
			max_ts = (tmp_ts < max_ts) ? max_ts : tmp_ts;
			avg_ts = (avg_ts * (rx_cnt - 1u) + tmp_ts) / (rx_cnt);
		}
		if (rx_cnt % 1000u == 10) {/*1000count log*/
			test_info("[VDSP]min_ts[%llu]\tmax_ts[%llu]\tavg_ts[%llu]\n",
				min_ts, max_ts, avg_ts);
		}
		xos_thread_sleep_msec(sleep_time);
		curtime = ((((uint64_t)xos_get_system_cycles() - count0) * TEST_S_TO_MS / freq) * TEST_S_TO_US);
	}

	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&ch));
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_LE(__FUNCTION__, max_ts, TEST_200US);
	test_info("[VDSP] Total: min_ts[%llu]\tmax_ts[%llu]\tavg_ts[%llu]\n", min_ts, max_ts, avg_ts);
	test_info("hb_libipchal_bpu_vdsp_time end\n");

	return 0;
}

static int32_t hb_libipchal_bpu_vdsp_bandwidth(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	uint8_t user_flag = 0;
	uint32_t cnt = 100u;
	uint8_t tx_data[TEST_DATA_LEN]={0xa5, 0xb4, 0xc9};
	ipcfhal_chan_t ch;
	const char *name = "bpu-vdsp-ins3ch6";

	test_info("hb_libipchal_bpu_vdsp_bandwidth start\n");
	ASSERT_LE(__FUNCTION__, TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(name, &ch, TEST_CFG_FILE));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&ch));
	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(&user_flag, test_ipcfhal_callback_func, &ch));

	while ((user_flag == 0) && (cnt--) ) {
		xos_thread_sleep_msec(1000);
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &ch);
		if (ret < 0) {
			test_info("[VDSP]tx_thread fail, ret = %d\n", ret);
			break;
		}
	}

	ASSERT_EQ(__FUNCTION__, 0,
		hb_ipcfhal_register_callback(NULL, NULL, &ch));
	ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&ch));
	ASSERT_LE(__FUNCTION__, 0, cnt);
	test_info("hb_libipchal_bpu_vdsp_bandwidth end\n");

	return 0;
}

struct th_arg_t qc_userdata[REQUEST_CHAN_TOVDSP_NUM];
static bool is_all_enable(void)
{
	bool ret = true;
	for (int32_t i = 0; i < REQUEST_CHAN_TOVDSP_NUM - 1; i++) {
		ret = (ret && qc_userdata[i].Is_Enable);
	}
	return ret;
}

static int32_t hb_libipchal_request_channel_loopback(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	uint32_t cnt = 100u;
	int32_t ins_id, ch_id;
	char ch_name[64];

	test_info("start\n");
	for (int32_t i = 0; i < REQUEST_CHAN_TOVDSP_NUM; i++) {
		ins_id = i / 8;
		ch_id = i % 8;
		(void)snprintf(ch_name, sizeof(ch_name), "cpu-vdsp-ins%dch%d", ins_id, ch_id);
		ASSERT_EQ(__FUNCTION__, ch_id,
			hb_ipcfhal_getchan_byjson(ch_name, &qc_userdata[i].ch, TEST_CFG_FILE));
		ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&qc_userdata[i].ch));
		ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&qc_userdata[i].ch));
		qc_userdata[i].Is_Enable = true;
		qc_userdata[i].result = 0;
		ASSERT_EQ(__FUNCTION__, 0,
			hb_ipcfhal_register_callback((uint8_t *)&qc_userdata[i], test_ipcfhal_callback_loopback, &qc_userdata[i].ch));
	}
	while (is_all_enable()) {
		xos_thread_sleep_msec(100);
	}

	for (int32_t i = 0; i < REQUEST_CHAN_TOVDSP_NUM; i++) {
		ASSERT_EQ(__FUNCTION__, 0,
			hb_ipcfhal_register_callback(NULL, NULL, &qc_userdata[i].ch));
		ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&qc_userdata[i].ch));
		ASSERT_EQ(__FUNCTION__, 0, qc_userdata[i].result);
	}
	test_info("end\n");

	return 0;
}

static uint32_t g_rx_cnt[2][8] = {0,}, g_err_cnt[2][8] = {0,};
static void test_ipcfhal_callback_timesync(uint8_t *userdata, int32_t instance, int32_t chan_id,
			  uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;
	struct th_arg_t *parg = (struct th_arg_t *)userdata;
	uint32_t time_s = 0u, time_us = 0u;
	static uint32_t time_diff_min = 100u;
	uint8_t tx_data[TEST_DATA_LEN]={0,};
	struct dsp_time {
		uint32_t ts_sec;
		uint32_t ts_usec;
	} vdsp_ts, rx_ts;

	(void)hb_get_timestamp_us(&time_s, &time_us, (uint32_t)TIMESTAMP_REMOTE_BOOTTIME);
	if (strncmp("stop", (char *)buf, sizeof("stop")) == 0) {
		ret = hb_ipcfhal_send(buf, size, &parg->ch);
		if (ret < 0) parg->result = -1;
		parg->Is_Enable = false;
		test_info("timesync result: err_cnt[%u]/all_cnt[%u]\n", g_err_cnt[instance][chan_id], g_rx_cnt[instance][chan_id]);
	} else {
		memcpy((void *)&rx_ts, buf, sizeof(struct dsp_time));
		if (rx_ts.ts_sec > time_s) {
			g_err_cnt[instance][chan_id]++;
			test_err("rx_ts.ts_sec[%6u] > vdsp_ts.ts_sec[%6u]\n", rx_ts.ts_sec, time_s);
			parg->result = -1;
		} else if (time_s == rx_ts.ts_sec && rx_ts.ts_usec > time_us) {
			g_err_cnt[instance][chan_id]++;
			test_err("rx_ts.ts_usec[%6u] > vdsp_ts.ts_usec[%6u]\n", rx_ts.ts_usec, time_us);
			parg->result = -1;
		} else if (time_s == rx_ts.ts_sec && rx_ts.ts_usec <= time_us) {
			time_diff_min = (time_diff_min <= time_us - rx_ts.ts_usec) ? time_diff_min : (time_us - rx_ts.ts_usec);
			if (g_rx_cnt[instance][chan_id] % 1000u == 5u) {
				test_info("vdsp-acore_diff[%2u] time_diff_min[%2u] err_cnt[%u]/all_cnt[%u]\n",
					time_us - rx_ts.ts_usec, time_diff_min, g_err_cnt[instance][chan_id], g_rx_cnt[instance][chan_id]);
			}
		}

		g_rx_cnt[instance][chan_id]++;
		(void)hb_get_timestamp_us(&time_s, &time_us, (uint32_t)TIMESTAMP_REMOTE_BOOTTIME);
		vdsp_ts.ts_sec = time_s;
		vdsp_ts.ts_usec = time_us;
		memcpy((void *)tx_data, (void *)&vdsp_ts, sizeof(struct dsp_time));
		ret = hb_ipcfhal_send(tx_data, sizeof(struct dsp_time), &parg->ch);
		if (ret < 0) {
			parg->result = -1;
			parg->Is_Enable = false;
		}
	}
}

static int32_t hb_libipchal_timesync(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	uint32_t cnt = 100u;
	int32_t ins_id, ch_id;
	char ch_name[64];

	test_info("start\n");
	for (int32_t i = 0; i < REQUEST_CHAN_TOVDSP_NUM; i++) {
		ins_id = i / 8;
		ch_id = i % 8;
		(void)snprintf(ch_name, sizeof(ch_name), "cpu-vdsp-ins%dch%d", ins_id, ch_id);
		ASSERT_EQ(__FUNCTION__, ch_id,
			hb_ipcfhal_getchan_byjson(ch_name, &qc_userdata[i].ch, TEST_CFG_FILE));
		ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_init(&qc_userdata[i].ch));
		ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_config(&qc_userdata[i].ch));
		qc_userdata[i].Is_Enable = true;
		qc_userdata[i].result = 0;
		ASSERT_EQ(__FUNCTION__, 0,
			hb_ipcfhal_register_callback((uint8_t *)&qc_userdata[i], test_ipcfhal_callback_timesync, &qc_userdata[i].ch));
	}
	while (is_all_enable()) {
		xos_thread_sleep_msec(100);
	}

	for (int32_t i = 0; i < REQUEST_CHAN_TOVDSP_NUM; i++) {
		ASSERT_EQ(__FUNCTION__, 0,
			hb_ipcfhal_register_callback(NULL, NULL, &qc_userdata[i].ch));
		ASSERT_EQ(__FUNCTION__, 0, hb_ipcfhal_deinit(&qc_userdata[i].ch));
		ASSERT_EQ(__FUNCTION__, 0, qc_userdata[i].result);
	}
	test_info("end\n");

	return 0;
}

static int32_t hb_libipchal_timestamp(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t runtime = param[1];
	uint32_t time_s = 0u, time_us = 0u;
	uint32_t rtc_cur_s = 0u, rtc_cur_us = 0U;
	uint64_t rtc_ts = 0llu, mon_ts = 0llu, diff_ts = 0llu, offset_ts = 0llu;
	bool offset_flag = true, diff_flag = true;

	test_info("start\n");

	for (int i = 0; i < runtime; i++) {
		(void)hb_get_timestamp_us(&rtc_cur_s, &rtc_cur_us, (uint32_t)TIMESTAMP_RTC);
		(void)hb_get_timestamp_us(&time_s, &time_us, (uint32_t)TIMESTAMP_REMOTE_BOOTTIME);
		rtc_ts = rtc_cur_s * 1000000llu + rtc_cur_us;
		mon_ts = time_s * 1000000llu + time_us;
		if ( i == 0) {
			offset_ts = mon_ts >= rtc_ts? mon_ts - rtc_ts:rtc_ts - mon_ts;
			offset_flag = mon_ts >= rtc_ts?true:false;
			test_info("[%6u.%06u] offset_ts[%c%llu us]\n",
				time_s, time_us,
				offset_flag?' ':'-',
				offset_ts
			);
		} else {
			if (offset_flag == true) {
				if (mon_ts >= rtc_ts + offset_ts) {
					diff_flag = true;
					diff_ts = mon_ts - offset_ts - rtc_ts;
				} else {
					diff_flag = false;
					diff_ts = rtc_ts + offset_ts - mon_ts;
				}
			} else {
				if (mon_ts + offset_ts >= rtc_ts) {
					diff_flag = true;
					diff_ts = mon_ts + offset_ts - rtc_ts;
				} else {
					diff_flag = false;
					diff_ts = rtc_ts - offset_ts - mon_ts;
				}
			}

			test_info("[%6u.%06u] mon-rtc_diff[%c%llu us]\n",
				time_s, time_us,
				diff_flag?' ':'-',
				diff_ts
			);
		}
		xos_thread_sleep_msec(1000);
	}

	test_info("end\n");

	return 0;
}

int32_t hb_libipcfhal_multi_thread_test_func(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	switch(param[0]) {
		case IPCFHAL_NORMAL_COMMUNICATION_TEST:
			ret = hb_libipchal_normal_communication_test(handle_test, param);
			break;
		case IPCFHAL_MULTI_THREAD_TEST1:
			ret = hb_libipchal_multi_thread1(handle_test, param);
			break;
		case IPCFHAL_LOOPBACK_TEST:
			ret = hb_libipchal_loopback_thread(handle_test, param);
			break;
		case IPCFHAL_MULTI_THREAD_CHAN1_TEST:
			ret = hb_libipchal_multi_thread_chan1(handle_test, param);
			break;
		case IPCFHAL_MULTI_THREAD_CHAN2_TEST:
			ret = hb_libipchal_multi_thread_chan2(handle_test, param);
			break;
		case IPCFHAL_MULTI_THREAD_FUNC_TEST:
			ret = hb_libipchal_multi_thread_func(handle_test, param);
			break;
		case IPCFHAL_LOOPBACK_PRIO_TEST:
			ret = hb_libipchal_loopback_priority(handle_test, param);
			break;
		case IPCFHAL_MULTI_CHAN2_TEST:
			ret = hb_libipchal_multi_chan2(handle_test, param);
			break;
		case IPCFHAL_CALLBACK_FUNC_TEST:
			ret = hb_libipchal_register_callback_func(handle_test, param);
			break;
		case IPCFHAL_CALLBACK_LOOPBACK_TEST:
			ret = hb_libipchal_register_callback_loopback(handle_test, param);
			break;
		case IPCFHAL_CALLBACK_MULTH_TEST:
			ret = hb_libipchal_register_callback_multh(handle_test, param);
			break;
		case IPCFHAL_CALLBACK_INS1CH2_TEST:
			ret = hb_libipchal_register_callback_ins1chan2(handle_test, param);
			break;
		case IPCFHAL_BPU_VDSP_FUNC_TEST:
			ret = hb_libipchal_bpu_vdsp_func(handle_test, param);
			break;
		case IPCFHAL_BPU_VDSP_CRC_TEST:
			ret = hb_libipchal_bpu_vdsp_crc(handle_test, param);
			break;
		case IPCFHAL_BPU_VDSP_TIME_TEST:
			ret = hb_libipchal_bpu_vdsp_time(handle_test, param);
			break;
		case IPCFHAL_BPU_VDSP_BANDWIDTH_TEST:
			ret = hb_libipchal_bpu_vdsp_bandwidth(handle_test, param);
			break;
		case IPCFHAL_REQUESTCHAN_LOOPBACK_TEST:
			ret = hb_libipchal_request_channel_loopback(handle_test, param);
			break;
		case IPCFHAL_TIMESYNC_TEST:
			ret = hb_libipchal_timesync(handle_test, param);
			break;
		case IPCFHAL_TIMESTAMP_TEST:
			ret = hb_libipchal_timestamp(handle_test, param);
			break;
		default:
			fprintf(stderr, "%s:%d invalid parameter: %d\n", __FUNCTION__, __LINE__, param[0]);
		break;
	}

	return ret;
}