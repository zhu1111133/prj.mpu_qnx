/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <xtensa/xtutil.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "hb_rpmsg_interface.h"
#include <xtensa/xos.h>
#include "hb_vdsp_common.h"

#define TEST_SUCCESS        0x55U

#define RPMSG_SERVER_PARAM_INDEX	0U
#define PRMSG_SERVER_CORE0_OP		1U
#define RPMSG_SERVER_CORE0_BPU		2U

#define RPMSG_SERVER_DIRECTION_INDEX	0U
#define PRMSG_SERVER_CORE0_OP_DIR	1U
#define RPMSG_SERVER_CORE0_BPU_DIR	2U
#define RPMSG_THREAD_PRIO		8
#define MAX_THREAD_NUM			2
#define APP_START_TASK_STK_SIZE	(XOS_STACK_MIN_SIZE + 0x2000)

struct th_arg_t {
	rpmsg_handle *hd;
	bool Is_Enable;
	uint32_t data_len;
	uint32_t sleep_time;
	int32_t result;
	uint32_t flag;
};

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

static uint8_t rpmsg_loopback_stack[APP_START_TASK_STK_SIZE];
static int32_t rpmsg_loopback_thread(void *arg, int32_t wake_value)
{
	int32_t ret = 0;
	uint8_t rx_data[MAX_RPMASG_SIZE] = {0};
	struct th_arg_t *pth_arg = (struct th_arg_t *)arg;

	printf("rpmsg_loopback_thread start\n");
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", pth_arg->flag, NULL, NULL, 0, &pth_arg->hd);
	if (ret != 0) {
		pth_arg->result = -1;
		pth_arg->Is_Enable = false;
		return 0;
	}

	while (pth_arg->Is_Enable == true && hb_is_thread_stop() != 1) {
		ret = hb_rpmsg_recv(pth_arg->hd, (char *)rx_data, MAX_RPMASG_SIZE);
		if (ret < 0) {
			break;
		}
		ret = hb_rpmsg_send(pth_arg->hd, (char *)rx_data, ret);
		if (ret < 0) {
			break;
		}
		if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
			break;
		}
	}

	xos_thread_sleep_msec(100);
	(void)hb_rpmsg_stop_server(pth_arg->hd);
	if (ret < 0) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	printf("rpmsg_loopback_thread end\n");

	return 0;
}

static uint8_t rpmsg_tx_stack[APP_START_TASK_STK_SIZE];
static uint8_t rpmsg_rx_stack[APP_START_TASK_STK_SIZE];
static int32_t rpmsg_tx_thread(void *arg, int32_t wake_value)
{
	int32_t ret = 0;
	uint8_t tx_data[MAX_RPMASG_SIZE] = {0};
	struct th_arg_t *pth_arg = (struct th_arg_t *)arg;
	uint32_t tx_cnt = 0u;
	uint16_t crc_val = 0u;
	uint32_t tx_size = 0;

	printf("rpmsg_tx_thread start\n");
	while (pth_arg->Is_Enable == true && hb_is_thread_stop() != 1) {
		// count0 = (uint64_t)xos_get_system_cycles();
		tx_cnt++;
		tx_data[0] = (uint8_t)tx_cnt;
		if (pth_arg->flag > 0u) {
			crc_val = crc16(tx_data, pth_arg->data_len);
			tx_data[pth_arg->data_len] = (uint8_t)crc_val;
			tx_data[pth_arg->data_len + 1] =  (uint8_t)(crc_val >> 8u);
			tx_size = pth_arg->data_len + sizeof(uint16_t);
		} else {
			tx_size = pth_arg->data_len;
		}
		ret = hb_rpmsg_send(pth_arg->hd, (char *)tx_data, tx_size);
		if (ret < 0) {
			break;
		}
		xos_thread_sleep_msec(pth_arg->sleep_time);
	}

	if (ret < 0) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	printf("[VDSP]rpmsg_tx_thread end, tx_allcnt[%u]\n", tx_cnt);

	return 0;
}

static int32_t rpmsg_rx_thread(void *arg, int32_t wake_value)
{
	int32_t ret = 0;
	uint8_t rx_data[MAX_RPMASG_SIZE] = {0};
	struct th_arg_t *pth_arg = (struct th_arg_t *)arg;
	uint32_t rx_cnt = 0u;
	uint16_t crc_val = 0u;
	uint32_t rc_fail_cnt = 0u;
	uint32_t crc_fail_cnt = 0u;

	printf("rpmsg_rx_thread start\n");
	while (pth_arg->Is_Enable == true && hb_is_thread_stop() != 1) {
		ret = hb_rpmsg_recv(pth_arg->hd, (char *)rx_data, MAX_RPMASG_SIZE);
		if (ret < 0) {
			break;
		}
		if (strncmp("stop", (char *)rx_data, sizeof("stop")) == 0) {
			break;
		}
		rx_cnt++;
		if (rx_cnt == 1u) {
			rx_cnt = (uint32_t)rx_data[0];
		} else if (rx_data[0] != (uint8_t)rx_cnt) {
			rc_fail_cnt++;
			printf("rpmsg_rx_thread rollcount fail, expect[%u] != actual[%u], cnt[%u]\n",
				rx_cnt, rx_data[0], rc_fail_cnt);
			rx_cnt = (rx_cnt & 0xFFFFFF00) | rx_data[0];
		}
		if (pth_arg->flag > 0u) {
			crc_val = crc16(rx_data, ret - sizeof(uint16_t));
			if ((rx_data[ret - sizeof(uint16_t)] != (uint8_t)crc_val) ||
				(rx_data[ret - 1] != (uint8_t)(crc_val >> 8u))) {
				crc_fail_cnt++;
				printf("rpmsg_rx_thread crc_check fail, cnt[%u]\n",
					crc_fail_cnt);
			}
		}
	}
	if (ret < 0 || rc_fail_cnt > 0u || crc_fail_cnt > 0u) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	xos_thread_sleep_msec(100);
	printf("[VDSP]rpmsg_rx_thread end, rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n", rx_cnt, rc_fail_cnt, crc_fail_cnt);

	return 0;
}

static rpmsg_handle *tmout_hd;
static int32_t test_j6x_4646_timeout(int32_t *param)
{
	int32_t ret = 0;
	char rx_data[MAX_RPMASG_SIZE] = {0};
	int32_t i = 0;
	uint64_t test_start_time, test_cur_time;
	uint64_t freq = (uint64_t)xos_get_clock_freq();
	uint64_t sum_ts = 0lu;
	const uint64_t ts_100ms = 100llu, ts_1000ms = 1000llu;

	if (param[1] == 0) {
		//acore send_timeout_calltrace
		if (param[2] == 0) {
			ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &tmout_hd);
			if (ret != 0) {
				DSP_ERR("rpmst start server failed, ret = %d\n", ret);
				return -1;
			}
			return 0;
		} else if (param[2] == 1) {
			(void)hb_rpmsg_stop_server(tmout_hd);
			return 0;
		} else {
			return -1;
		}
	} else if (param[1] == 1) {
		//vdsp recv_timeout
		// non-block时timeout值无效
		if (param[2] == 0) {
			if (param[3] == 0) {
				ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &tmout_hd);
				if (ret != 0) {
					DSP_ERR("rpmst start server failed, ret = %d\n", ret);
					return -1;
				}
				DSP_INFO("vdsp recv_timeout, dcore*_acore_heart start ok\n");
				return 0;
			} else if (param[3] == 1) {
				(void)hb_rpmsg_stop_server(tmout_hd);
				return 0;
			} else if (param[3] == 2) {
				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv_timeout(tmout_hd, rx_data, MAX_RPMASG_SIZE, 1000);
				if (ret != RPMSG_ERR_NO_MEM) {
					DSP_ERR("rpmsthb_rpmsg_recv_timeout failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, 0llu, sum_ts, freq);
				if (sum_ts > ts_1000ms) {
					return -1;
				}

				return 0;
			}
		} else if (param[2] == 1) {//block时timeout值1000，connect默认值100
			if (param[3] == 0) {
				ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 100, &tmout_hd);
				if (ret != 0) {
					DSP_ERR("rpmst start server failed, ret = %d\n", ret);
					return -1;
				}
				DSP_INFO("vdsp recv_timeout, dcore*_acore_heart start ok\n");
				return 0;
			} else if (param[3] == 1) {
				(void)hb_rpmsg_stop_server(tmout_hd);
				return 0;
			} else if (param[3] == 2) {
				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv_timeout(tmout_hd, rx_data, MAX_RPMASG_SIZE, 1000);
				if (ret != RPMSG_ERR_TIMEOUT) {
					DSP_ERR("rpmsthb_rpmsg_recv_timeout failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, ts_1000ms, sum_ts, freq);
				if (sum_ts < ts_1000ms) {
					return -1;
				}

				return 0;
			}
		} else if (param[2] == 2) {//block时timeout值100，connect默认值1000
			if (param[3] == 0) {
				ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 1000, &tmout_hd);
				if (ret != 0) {
					DSP_ERR("rpmst start server failed, ret = %d\n", ret);
					return -1;
				}
				DSP_INFO("vdsp recv_timeout, dcore*_acore_heart start ok\n");
				return 0;
			} else if (param[3] == 1) {
				(void)hb_rpmsg_stop_server(tmout_hd);
				return 0;
			} else if (param[3] == 2) {
				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv_timeout(tmout_hd, rx_data, MAX_RPMASG_SIZE, 100);
				if (ret != RPMSG_ERR_TIMEOUT) {
					DSP_ERR("rpmst hb_rpmsg_recv_timeout failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, ts_100ms, sum_ts, freq);
				if (sum_ts >= ts_1000ms || sum_ts < ts_100ms) {
					return -1;
				}

				return 0;
			}
		} else if (param[2] == 3) {//block时recv/recv_timeout组合使用，timeout值1000，connect默认值100，循环2次
			if (param[3] == 0) {
				ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 100, &tmout_hd);
				if (ret != 0) {
					DSP_ERR("rpmst start server failed, ret = %d\n", ret);
					return -1;
				}
				DSP_INFO("vdsp recv_timeout, dcore*_acore_heart start ok\n");
				return 0;
			} else if (param[3] == 1) {
				(void)hb_rpmsg_stop_server(tmout_hd);
				return 0;
			} else if (param[3] == 2) {
				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv(tmout_hd, rx_data, MAX_RPMASG_SIZE);
				if (ret != RPMSG_ERR_TIMEOUT) {
					DSP_ERR("rpmst hb_rpmsg_recv failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, ts_100ms, sum_ts, freq);
				if (sum_ts >= ts_1000ms || sum_ts < ts_100ms) {
					return -1;
				}

				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv_timeout(tmout_hd, rx_data, MAX_RPMASG_SIZE, 1000);
				if (ret != RPMSG_ERR_TIMEOUT) {
					DSP_ERR("rpmsthb_rpmsg_recv_timeout failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, ts_1000ms, sum_ts, freq);
				if (sum_ts < ts_1000ms) {
					return -1;
				}

				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv(tmout_hd, rx_data, MAX_RPMASG_SIZE);
				if (ret != RPMSG_ERR_TIMEOUT) {
					DSP_ERR("rpmst hb_rpmsg_recv failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, ts_100ms, sum_ts, freq);
				if (sum_ts >= ts_1000ms || sum_ts < ts_100ms) {
					return -1;
				}

				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv_timeout(tmout_hd, rx_data, MAX_RPMASG_SIZE, 1000);
				if (ret != RPMSG_ERR_TIMEOUT) {
					DSP_ERR("rpmsthb_rpmsg_recv_timeout failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, ts_1000ms, sum_ts, freq);
				if (sum_ts < ts_1000ms) {
					return -1;
				}

				return 0;
			}
		} else if (param[2] == 4) {//block时recv/recv_timeout组合使用，timeout值100，connect默认值1000，循环2次
			if (param[3] == 0) {
				ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 1000, &tmout_hd);
				if (ret != 0) {
					DSP_ERR("rpmst start server failed, ret = %d\n", ret);
					return -1;
				}
				DSP_INFO("vdsp recv_timeout, dcore*_acore_heart start ok\n");
				return 0;
			} else if (param[3] == 1) {
				(void)hb_rpmsg_stop_server(tmout_hd);
				return 0;
			} else if (param[3] == 2) {
				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv(tmout_hd, rx_data, MAX_RPMASG_SIZE);
				if (ret != RPMSG_ERR_TIMEOUT) {
					DSP_ERR("rpmst hb_rpmsg_recv failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, ts_1000ms, sum_ts, freq);
				if (sum_ts < ts_1000ms) {
					return -1;
				}

				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv_timeout(tmout_hd, rx_data, MAX_RPMASG_SIZE, 100);
				if (ret != RPMSG_ERR_TIMEOUT) {
					DSP_ERR("rpmsthb_rpmsg_recv_timeout failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, ts_100ms, sum_ts, freq);
				if (sum_ts >= ts_1000ms || sum_ts < ts_100ms) {
					return -1;
				}

				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv(tmout_hd, rx_data, MAX_RPMASG_SIZE);
				if (ret != RPMSG_ERR_TIMEOUT) {
					DSP_ERR("rpmst hb_rpmsg_recv failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, ts_1000ms, sum_ts, freq);
				if (sum_ts < ts_1000ms) {
					return -1;
				}

				test_start_time = (uint64_t)xos_get_system_cycles();
				ret = hb_rpmsg_recv_timeout(tmout_hd, rx_data, MAX_RPMASG_SIZE, 100);
				if (ret != RPMSG_ERR_TIMEOUT) {
					DSP_ERR("rpmsthb_rpmsg_recv_timeout failed, ret = %d\n", ret);
					return -1;
				}
				test_cur_time = (uint64_t)xos_get_system_cycles();
				sum_ts = (test_cur_time - test_start_time) * 1000llu / freq;
				DSP_INFO("%s(%d) recv time: expect val: %lu ms, actual val: %llu ms %llu Hz\n", __func__, __LINE__, ts_100ms, sum_ts, freq);
				if (sum_ts >= ts_1000ms || sum_ts < ts_100ms) {
					return -1;
				}

				return 0;
			}
		} else {
			return -1;
		}
		return 0;
	} else if (param[1] == 2) {//vdsp send_timeout
		if (param[2] == 0) {//non-block
			if (param[3] == 0) {
				ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &tmout_hd);
				if (ret != 0) {
					DSP_ERR("rpmst start server failed, ret = %d\n", ret);
					return -1;
				}
				DSP_INFO("vdsp send_timeout non-block, dcore*_acore_heart start ok\n");
				return 0;
			} else if (param[3] == 1) {
				(void)hb_rpmsg_stop_server(tmout_hd);
				return 0;
			} else if (param[3] == 2) {
				ret = hb_rpmsg_send_timeout(tmout_hd, "test", sizeof("test"), 1000);
				if (ret < 0) {
					DSP_ERR("hb_rpmsg_send_timeout non-block failed, ret = %d\n", ret);
					return -1;
				}
				DSP_INFO("vdsp send_timeout non-block, hb_rpmsg_send_timeout ok\n");
				return 0;
			}
		} else if (param[2] == 1) {//block
			if (param[3] == 0) {
				ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &tmout_hd);
				if (ret != 0) {
					DSP_ERR("rpmst start server failed, ret = %d\n", ret);
					return -1;
				}
				DSP_INFO("vdsp send_timeout block, dcore*_acore_heart start ok\n");
				return 0;
			} else if (param[3] == 1) {
				(void)hb_rpmsg_stop_server(tmout_hd);
				return 0;
			} else if (param[3] == 2) {
				ret = hb_rpmsg_send_timeout(tmout_hd, "test", sizeof("test"), 1000);
				if (ret < 0) {
					DSP_ERR("hb_rpmsg_send_timeout block failed, ret = %d\n", ret);
					return -1;
				}
				DSP_INFO("vdsp send_timeout block, hb_rpmsg_send_timeout ok\n");
				return 0;
			}
		} else {
			return -1;
		}
		return 0;
	} else if (param[1] == 3) {
		//acore send_timeout
		if (param[2] == 0) {
			ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 100, &tmout_hd);
			if (ret != 0) {
				DSP_ERR("rpmst start server failed, ret = %d\n", ret);
				return -1;
			}
			DSP_INFO("acore send_timeout, dcore*_acore_heart start ok, sleep %d s\n", param[3]);
			xos_thread_sleep_msec(param[3] * 1000);
			while (ret >= 0) {
				ret = hb_rpmsg_recv(tmout_hd, (char *)rx_data, MAX_RPMASG_SIZE);
				i++;
			}
			DSP_INFO("acore send_timeout, ret = %d, count = %d\n", ret, i - 1);
			ret = 0;
			return 0;
		} else if (param[2] == 1) {
			(void)hb_rpmsg_stop_server(tmout_hd);
			return 0;
		} else {
			return -1;
		}
		return 0;
	} else {
		return -1;
	}
}

int32_t hb_mem_vdsp_acore_rpmsg_test1_func(rpmsg_handle *handle_test, int32_t *param)
{
	rpmsg_handle *handle_test_heart2 = NULL;
	int32_t ret = 0;
	uint8_t rx_data[MAX_RPMASG_SIZE] = {0};
	XosThread tid_loopback;
	struct th_arg_t loopback_arg = {.Is_Enable = true, .result = 0,};
	xos_thread_state_t thread_state;
	uint32_t crc_flag = 0u;
	XosThread tid_tx;
	XosThread tid_rx;

	if (param[0] == 2) {
		loopback_arg.flag = RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV;
	} else if (param[0] == 3) {//crc
		loopback_arg.flag = RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV | RPMSG_F_CRC_CHECK;
	}

	if (param[0] == 2 || param[0] == 3) {
		(void)hb_enable_stack_track(rpmsg_loopback_stack, sizeof(rpmsg_loopback_stack)/sizeof(rpmsg_loopback_stack[0]));
		ret = xos_thread_create(&tid_loopback, NULL,
					(XosThreadFunc *)rpmsg_loopback_thread, (void *)&loopback_arg,
					"rpmsg_loopback",
					rpmsg_loopback_stack,
					sizeof(rpmsg_loopback_stack)/sizeof(rpmsg_loopback_stack[0]),
					RPMSG_THREAD_PRIO, NULL, 0);
		if (ret < 0) {
			return -1;
		}
		while (loopback_arg.Is_Enable == true) {
			xos_thread_sleep_msec(1000);
		}

		xos_thread_sleep_msec(100);
		thread_state = xos_thread_get_state(&tid_loopback);
		if ((thread_state != XOS_THREAD_STATE_INVALID)
			&& (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_loopback, 0) == XOS_OK) {
				xos_thread_join(&tid_loopback, NULL);
				xos_thread_delete(&tid_loopback);
			}
		}
		return loopback_arg.result;
	}

	if (param[0] == 4) {//sing server external crc and rollcount
		if (param[1] == 0) {
			crc_flag = RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV;
		} else if (param[1] == 1) {
			crc_flag = RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV | RPMSG_F_CRC_CHECK;
		}
		loopback_arg.flag = param[2];
		loopback_arg.data_len = param[3];
		loopback_arg.sleep_time = param[4];
		ret = hb_rpmsg_start_server("dcore%d_acore_heart", crc_flag, NULL, NULL, 0, &loopback_arg.hd);
		if (ret != 0) {
			printf("rpmst start server failed, ret = %d\n", ret);
			return -1;
		}
		(void)hb_enable_stack_track(rpmsg_tx_stack, sizeof(rpmsg_tx_stack)/sizeof(rpmsg_tx_stack[0]));
		(void)hb_enable_stack_track(rpmsg_rx_stack, sizeof(rpmsg_rx_stack)/sizeof(rpmsg_rx_stack[0]));
		ret += xos_thread_create(&tid_rx, NULL,
					(XosThreadFunc *)rpmsg_rx_thread, (void *)&loopback_arg,
					"rpmsg_rx",
					rpmsg_rx_stack,
					sizeof(rpmsg_rx_stack)/sizeof(rpmsg_rx_stack[0]),
					RPMSG_THREAD_PRIO, NULL, 0);
		xos_thread_sleep_msec(10);
		ret = xos_thread_create(&tid_tx, NULL,
			(XosThreadFunc *)rpmsg_tx_thread, (void *)&loopback_arg,
			"rpmsg_tx",
			rpmsg_tx_stack,
			sizeof(rpmsg_tx_stack)/sizeof(rpmsg_tx_stack[0]),
			RPMSG_THREAD_PRIO, NULL, 0);
		if (ret < 0) {
			printf("rpmst create thread faile\n");
			return -1;
		}
		while (loopback_arg.Is_Enable == true) {
			xos_thread_sleep_msec(1000);
		}

		xos_thread_sleep_msec(100);
		thread_state = xos_thread_get_state(&tid_tx);
		if ((thread_state != XOS_THREAD_STATE_INVALID)
			&& (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_tx, 0) == XOS_OK) {
				xos_thread_join(&tid_tx, NULL);
				xos_thread_delete(&tid_tx);
			}
		}
		thread_state = xos_thread_get_state(&tid_rx);
		if ((thread_state != XOS_THREAD_STATE_INVALID)
			&& (thread_state != XOS_THREAD_STATE_EXITED)) {
			if (xos_thread_abort(&tid_rx, 0) == XOS_OK) {
				xos_thread_join(&tid_rx, NULL);
				xos_thread_delete(&tid_rx);
			}
		}
		(void)hb_rpmsg_stop_server(loopback_arg.hd);
		return loopback_arg.result;
	}

	if (param[0] == 5) {
		return test_j6x_4646_timeout(param);
	}

	return 0;
}

int32_t hb_mem_vdsp_acore_rpmsg_test2_func(rpmsg_handle *handle_test, int32_t *param)
{
	rpmsg_handle *handle_test_bpu = NULL;
	int8_t buffer_send[RPMASG_SIZE] = {};
	int32_t ret = 0;

	snprintf((char *)buffer_send, sizeof(buffer_send), "dcore%d_rpmsg_bpu_test", xthal_get_prid());
	ret = hb_rpmsg_start_server("dcore%d_rpmsg_bpu", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_bpu);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_start_server fail!!!!!!!!!!!!!!!!!\n");
		return -1;
	}

	ret = hb_rpmsg_send(handle_test_bpu, (char *)buffer_send, RPMASG_SIZE);
	if (ret < 0) {
		DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
		return -1;
	}

	ret = hb_rpmsg_recv(handle_test_bpu, (char *)buffer_send, RPMASG_SIZE);
	DSP_INFO("hb_mem_vdsp_acore_rpmsg_test2_func:hb_rpmsg_recv,cmd is %s\n", (char *)buffer_send);
	if (ret < 0) {
		DSP_ERR("[ERROR]hb_mem_vdsp_acore_rpmsg_test2_func:hb_rpmsg_recv,cmd is NULL\n");
		return -1;
	}

	if (0 == strcmp((char *)buffer_send, "success")) {
		DSP_INFO("TEST_CASE:hb_mem_vdsp_acore_rpmsg_test2_func PASS!\n");
		ret = 0;
	} else {
		DSP_INFO("TEST_CASE:hb_mem_vdsp_acore_rpmsg_test2_func FAILED!\n");
		ret = -1;
	}

	ret = hb_rpmsg_stop_server(handle_test_bpu);
	if (ret < 0) {
		DSP_ERR("[ERROR]hb_mem_vdsp_acore_rpmsg_test2_func:stop server failed\n");
		return -1;
	}

	return ret;
}

int32_t hb_mem_vdsp_acore_rpmsg_test3_func(rpmsg_handle *handle_test, int32_t *param)
{
	rpmsg_handle *handle_gtest = NULL;
	int8_t buffer_send[RPMASG_SIZE] = {};
	int8_t buffer_rev[MAX_RPMASG_SIZE] = {0};
	char rb_success_buf[RPMASG_SIZE] = "success";
	char rb_fail_buf[RPMASG_SIZE] = "failed";
	int32_t ret = 0;

	snprintf((char *)buffer_send, sizeof(buffer_send), "dcore%d_rpmsg_bpu_test", xthal_get_prid());
	DSP_INFO("hb_mem_vdsp_acore_rpmsg_test3_func: receive cmd, param0: %d, param1: %d", param[0], param[1]);

	if (param[0] == 1) {
		//test/autotest/hb_rpmsg_test.c
		if (param[1] == 1) {
			//接收来自Acore的指令
			return 0;
		} else if (param[1] == 2) {
			//持续向Acore发送信息

		} else {
			return -1;
		}
	} else if (param[0] == 2) {
		//接收到Acore的指令之后初始化
		ret = hb_rpmsg_start_server("dcore%d_rpmsg_bpu", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_gtest);
		if (ret != 0) {
			DSP_ERR("hb_rpmsg_start_server fail!!!!!!!!!!!!!!!!!\n");
			return -1;
		}

		if (param[1] == 1) {
			//接收来自Acore的指令
			while(1) {
				ret = hb_rpmsg_recv(handle_gtest, (char *)buffer_rev, MAX_RPMASG_SIZE);
				DSP_INFO("AUTOTEST_DSP:hb_rpmsg_recv,cmd is %s\n", (char *)buffer_rev);
				if (ret < 0) {
					DSP_ERR("[ERROR]AUTOTEST_DSP:hb_rpmsg_recv,cmd is NULL\n");
					break;
				}

				if (strcmp((char *)buffer_rev, "stop") == 0) {
					ret = hb_rpmsg_stop_server(handle_gtest);
					if (ret < 0) {
						DSP_ERR("[ERROR]hb_mem_vdsp_acore_rpmsg_test3_func:stop server failed\n");
						return -1;
					}
					return 0;
				} else if (strcmp((char *)buffer_rev, "Acorerpmsgtest3#2#1") == 0) {
					ret = hb_rpmsg_send(handle_gtest, (char *)rb_success_buf, RPMASG_SIZE);
					if (ret < 0) {
						DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
						return -1;
					}
				} else {
					ret = hb_rpmsg_send(handle_gtest, (char *)rb_fail_buf, RPMASG_SIZE);
					if (ret < 0) {
						DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
					}
					ret = hb_rpmsg_stop_server(handle_gtest);
					if (ret < 0) {
						DSP_ERR("[ERROR]hb_mem_vdsp_acore_rpmsg_test3_func:stop server failed\n");
						return -1;
					}
					return -1;
				}
			}
		} else if (param[1] == 2) {
			//持续向Acore发送信息
			while(1) {
				ret = hb_rpmsg_send(handle_gtest, (char *)buffer_send, RPMASG_SIZE);
				if (ret < 0) {
					DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
					return -1;
				}

				ret = hb_rpmsg_recv(handle_gtest, (char *)buffer_rev, MAX_RPMASG_SIZE);
				DSP_INFO("AUTOTEST_DSP:hb_rpmsg_recv,cmd is %s\n", (char *)buffer_rev);
				if (ret < 0) {
					DSP_ERR("[ERROR]AUTOTEST_DSP:hb_rpmsg_recv,cmd is NULL\n");
					break;
				}

				if (strcmp((char *)buffer_rev, "stop") == 0) {
					ret = hb_rpmsg_stop_server(handle_gtest);
					if (ret < 0) {
						DSP_ERR("[ERROR]hb_mem_vdsp_acore_rpmsg_test3_func:stop server failed\n");
						return -1;
					}
					return 0;
				} else if (strcmp((char *)buffer_rev, "success") == 0) {
					continue;
				} else {
					ret = hb_rpmsg_send(handle_gtest, (char *)rb_fail_buf, RPMASG_SIZE);
					if (ret < 0) {
						DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
						return -1;
					}
					ret = hb_rpmsg_stop_server(handle_gtest);
					if (ret < 0) {
						DSP_ERR("[ERROR]hb_mem_vdsp_acore_rpmsg_test3_func:stop server failed\n");
					}
					return -1;
				}
			}
		} else {
			return -1;
		}
	} else {
		return -1;
	}

	return 0;
}

int32_t hb_mem_vdsp_acore_rpmsg_test4_func(rpmsg_handle *handle_test, int32_t *param)
{
	int8_t buffer_send[RPMASG_SIZE] = {};
	int8_t buffer_send1[RPMASG_SIZE] = {};
	int8_t buffer_rev[MAX_RPMASG_SIZE] = {0};
	// char rb_success_buf[RPMASG_SIZE] = "success";
	char rb_fail_buf[RPMASG_SIZE] = "failed";
	int32_t ret = 0;

	snprintf((char *)buffer_send, sizeof(buffer_send), "dcore%d_rpmsg_bpu_test", xthal_get_prid());
	snprintf((char *)buffer_send1, sizeof(buffer_send1), "dcore%d_rpmsg_op_test", xthal_get_prid());

	DSP_INFO("hb_mem_vdsp_acore_rpmsg_test4_func: receive cmd, param0: %d, param1: %d\n", param[0], param[1]);

	//test/autotest/hb_rpmsg_test.c
	if (param[1] == 1) {
		//接收来自Acore的指令
		return 0;
	} else if (param[1] == 2) {
		//持续向Acore发送信息
		while(1) {
			if (param[0] == 1) {
				ret = hb_rpmsg_send(handle_test, (char *)buffer_send1, RPMASG_SIZE);
			} else if (param[0] == 2) {
				ret = hb_rpmsg_send(handle_test, (char *)buffer_send, RPMASG_SIZE);
			} else {
				DSP_ERR("rpmsg_param error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
				return -1;
			}
			if (ret < 0) {
				DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
				return -1;
			}

			ret = hb_rpmsg_recv(handle_test, (char *)buffer_rev, MAX_RPMASG_SIZE);
			DSP_INFO("AUTOTEST_DSP:hb_rpmsg_recv,cmd is %s\n", (char *)buffer_rev);
			if (ret < 0) {
				DSP_ERR("[ERROR]AUTOTEST_DSP:hb_rpmsg_recv,cmd is NULL\n");
				break;
			}

			if (strcmp((char *)buffer_rev, "stop") == 0) {
				return 0;
			} else if (strcmp((char *)buffer_rev, "success") == 0) {
				continue;
			} else {
				ret = hb_rpmsg_send(handle_test, (char *)rb_fail_buf, RPMASG_SIZE);
				if (ret < 0) {
					DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
				}
				return -1;
			}
		}
	} else {
		return -1;
	}

	return 0;
}
