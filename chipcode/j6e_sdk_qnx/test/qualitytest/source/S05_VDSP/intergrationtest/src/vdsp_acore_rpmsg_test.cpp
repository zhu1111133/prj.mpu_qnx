/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
//#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <sys/mman.h>
#include <pthread.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>

#include "hb_rpmsg_interface.h"
#include "include/common.h"

#define TAG "[VdspAcoreRpmsgTest]"

/*param info*/
#define DEBUG
#define PERF_RPMSG_TIME		(200000L)//ns, 200us
#define TIME_SEC_TO_NS		(1000000000L)//seconds convert to nanoseconds
#define test_err(fmt, ...)	printf("librpmsg-test: %s() [%d] error :" fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define test_dbg(fmt, ...)	printf("librpmsg-test: %s() [%d] info :" fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define test_dbg(fmt, ...)
#endif /*DEBUG*/
#define TEST_MAJOR		(1U)
#define TEST_MINOR		(0U)
#define TEST_PATCH		(0U)
#define ERRCODE_INVALID		(1)
#define ERRCODE_MAX		(-13)
#define TEST_SV_NUM		(13)
#define INPUT_CONFIG_PATH_LEN	(256u)
#define TEST_DATA_240B		(240)
#define TEST_DATA_240B_CRC	(238)
#define TEST_DATA_INVALID_LEN	(512)
#define TEST_DATA_MIN_LEN	(0)
#define TEST_DATA_OVERFLOW_LEN	(1)
#define TEST_TIMEOUT_INVAL	(-1)
//#define TEST_TIMEOUT_VAL	(1000)
#define TEST_SV			(0)
#define TEST_32B_LEN		(32)
#define TEST_256B_LEN		(256)
#define TEST_512B_LEN		(512)
#define TEST_1KB_LEN		(1024)
#define TEST_16KB_LEN		(0x4000)
#define TEST_SLEEP		(1)//s
#define TEST_SLEEP3		(3)//s
#define TEST_USLEEP		(100000)//s
#define TEST_USLEEP10		(10000)//us
#define TEST_MSLEEP		(3000)//ms
#define DEV_README_BUFSIZE	(2048u)
#define DEV_DUMP_BUFSIZE	(128u)

#define VALID_TEST_NO_MIN	(1)
#define VALID_TEST_NO_MAX	(20)
#define INVALID_SERVER_NAME	"invalid_server_name"
#define VALID_SERVER_NAME	"dcore0_rpmsg_op"
#define NOTSTART_SERVER_NAME	"dcore0_acore_diag_errcode"
#define MUL_SERVER_NAME		"dcore0_rpmsg_bpu"
#define HEART_SERVER_NAME	"dcore0_acore_heart"
#define RECV_NOBLOCK_FLAGS	'r'
#define RECV_BLOCK_FLAGS	'b'
#define RECV_240BYTES_FLAGS	'l'
#define OP_STATISTIC_PATH	"/proc/rpmsg_server/dcore0_rpmsg_op/statistics"
#define BPU_STATISTIC_PATH	"/proc/rpmsg_server/dcore0_rpmsg_bpu/statistics"
#define HEART_STATISTIC_PATH	"/proc/rpmsg_server/dcore0_acore_heart//statistics"
#define DIAG_STATISTIC_PATH	"/proc/rpmsg_server/dcore0_acore_diag_errcode/statistics"
#define DEVOP_STATISTIC_PATH	"/proc/rpmsg_server/dcore0_device_op/statistics"
#define TEST_INVALID_TIMEOUT	(-1)
#define TEST_SCHED_PRIORITY	(50)

enum test_type_e
{
	API_TEST = 1,
	FUNCTION_TEST,
	PERFORMANCE_TEST,
	SCENARIO_TEST,
	RELIABILITY_TEST,
	TESTABILITY_TEST
};

#define RPMSG_NAME_SIZE (32)

typedef struct RPMSGTestContext {
	char *server_name;
	int32_t start;		/*1: enable*/
	int32_t quit;		/*1: enable*/
	int32_t direction;	/*1: Acore->vdsp; 2: vdsp->Acore*/
	int32_t result;		/*thread result*/
} RPMSGTestContext;

struct th_arg_t {
	struct rpmsg_handle *hd;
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

static char core0_op_server_name[RPMSG_NAME_SIZE] = {"dcore0_rpmsg_op"};
static char core0_bpu_server_name[RPMSG_NAME_SIZE] = {"dcore0_rpmsg_bpu"};
static char rb_success_buf[RPMSG_SIZE] = "success";
static char rb_fail_buf[RPMSG_SIZE] = "failed";

using namespace ::testing;

namespace vdspAcoreRpmsg {
namespace test {

typedef struct vdspAcoreRpmsgTestContext {
} vdspAcoreRpmsgTestContext;

class VdspAcoreRpmsgTest:public testing::Test {
protected:
static void SetUpTestCase() {
	int32_t status = 0;
	std::cout<<"Setup vdspAcoreRpmsgTest test case"<<std::endl;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
}

static void TearDownTestCase() {
	std::cout<<"Tear down vdspAcoreRpmsgTest test case"<<std::endl;

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

/******************************************************************************/
/*-----------------------------------assistant function-----------------------*/
/******************************************************************************/
static void tx_pthread_multi_server2(void *argv)
{
	int32_t ret = 0;
	struct rpmsg_handle *handle1 = NULL;
	char tx_data_acore_send0[RPMSG_SIZE] = {"Acorerpmsgtest4#1#1"};
	char tx_data_vdsp_send0[RPMSG_SIZE] = {"Acorerpmsgtest4#1#2"};
	char tx_data_acore_send1[RPMSG_SIZE] = {"Acorerpmsgtest4#2#1"};
	char tx_data_vdsp_send1[RPMSG_SIZE] = {"Acorerpmsgtest4#2#2"};
	char tx_data_stop[RPMSG_SIZE] = {"stop"};

	char tx_data[RPMSG_SIZE] = {0};
	char rx_data[RPMSG_SIZE] = {0};
	RPMSGTestContext *ctx = (RPMSGTestContext *)argv;
	int32_t core0_op_flag = 0, core0_bpu_flag = 0;
	int32_t sleep_time = mGlobalSleepTime;

	if (strcmp(ctx->server_name, VALID_SERVER_NAME) == 0) {
		core0_op_flag = 1;
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle1));
		if (ctx->direction == 1) {
			strncpy(tx_data, tx_data_acore_send0, RPMSG_SIZE);
		} else if (ctx->direction == 2) {
			strncpy(tx_data, tx_data_vdsp_send0, RPMSG_SIZE);
			EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle1, tx_data, RPMSG_SIZE));
		} else {
			EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle1));
			printf("[%d:%ld]ERROR: invalid direction paramters\n", getpid(), gettid());
			ctx->result = -1;
			return;
		}
	} else if (strcmp(ctx->server_name, MUL_SERVER_NAME) == 0) {
		core0_bpu_flag = 1;
		ASSERT_EQ(0, hb_rpmsg_connect_server(MUL_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle1));
		if (ctx->direction == 1) {
			strncpy(tx_data, tx_data_acore_send1, RPMSG_SIZE);
		} else if (ctx->direction == 2) {
			strncpy(tx_data, tx_data_vdsp_send1, RPMSG_SIZE);
			EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle1, tx_data, RPMSG_SIZE));
		} else {
			EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle1));
			printf("[%d:%ld]ERROR: invalid direction paramters\n", getpid(), gettid());
			ctx->result = -1;
			return;
		}
	} else {
		test_err("invalid server name: %s\n", ctx->server_name);
		ctx->result = -1;
		return;
	}

	while (ctx->quit != 1) {
		if (ctx->direction == 1) {
			//direction: Acore->vdsp
			EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle1, tx_data, RPMSG_SIZE));
			sleep(sleep_time);
			EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_recv(handle1, rx_data, RPMSG_SIZE));
			printf("%s [%d:%ld]hb_rpmsg_recv buf data: %s\n", TAG, getpid(), gettid(), rx_data);
			EXPECT_EQ(strcmp(rx_data, "success"), 0);
			memset((void *)rx_data, 0, RPMSG_SIZE);
		} else if (ctx->direction == 2) {
			//direction: vdsp->Acore
			sleep(sleep_time);
			EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_recv(handle1, rx_data, RPMSG_SIZE));
			printf("%s [%d:%ld]hb_rpmsg_recv buf data: %s\n", TAG, getpid(), gettid(), rx_data);
			if (core0_op_flag == 1) {
				EXPECT_EQ(ret = strcmp(rx_data, "dcore0_rpmsg_op_test"), 0);
			} else if (core0_bpu_flag == 1) {
				EXPECT_EQ(ret = strcmp(rx_data, "dcore0_rpmsg_bpu_test"), 0);
			}
			memset((void *)rx_data, 0, RPMSG_SIZE);
			if (ret != 0) {
				strncpy(tx_data, rb_fail_buf, RPMSG_SIZE);
				EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle1, tx_data, RPMSG_SIZE));
				break;
			} else {
				strncpy(tx_data, rb_success_buf, RPMSG_SIZE);
				EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle1, tx_data, RPMSG_SIZE));
			}
		}
	}

	if (ctx->direction == 2) {
		sleep(sleep_time);
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_recv(handle1, rx_data, RPMSG_SIZE));
		memset((void *)rx_data, 0, RPMSG_SIZE);
		strncpy(tx_data, tx_data_stop, RPMSG_SIZE);
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle1, tx_data, RPMSG_SIZE));
		sleep(sleep_time);
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_recv(handle1, rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
	}

	if (ret != 0) {
		ctx->result = -1;
	} else {
		ctx->result = 1;
	}

	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle1));
}

static void *rpmsg_tx_thread(void *arg)
{
	int32_t ret = 0;
	uint8_t tx_data[TEST_DATA_240B] = {0};
	struct th_arg_t *pth_arg = (struct th_arg_t *)arg;
	uint32_t tx_cnt = 0u;
	uint16_t crc_val = 0u;
	uint32_t tx_size = 0;
	struct timespec test_start_time, test_cur_time;

	test_dbg("rpmsg_tx_thread start\n");
	while (pth_arg->Is_Enable == true) {
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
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
		usleep(pth_arg->sleep_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	if (ret < 0) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	test_dbg("rpmsg_tx_thread end, tx_allcnt[%u]\n", tx_cnt);

	return NULL;
}

static void *rpmsg_rx_thread(void *arg)
{
	int32_t ret = 0;
	uint8_t rx_data[TEST_DATA_240B] = {0};
	struct th_arg_t *pth_arg = (struct th_arg_t *)arg;
	uint32_t rx_cnt = 0u;
	uint16_t crc_val = 0u;
	uint32_t rc_fail_cnt = 0u;
	uint32_t crc_fail_cnt = 0u;

	test_dbg("rpmsg_rx_thread start\n");
	while (pth_arg->Is_Enable == true) {
		ret = hb_rpmsg_recv(pth_arg->hd, (char *)rx_data, TEST_DATA_240B);
		if (ret < 0) {
			break;
		}
		rx_cnt++;
		if (rx_data[0] != (uint8_t)rx_cnt) {
			rc_fail_cnt++;
			test_err("rpmsg_rx_thread rollcount fail, expect[%u] != actual[%u], cnt[%u]\n",
				rx_cnt, rx_data[0], rc_fail_cnt);
		}
		if (pth_arg->flag > 0u) {
			crc_val = crc16(rx_data, ret - sizeof(uint16_t));
			if ((rx_data[ret - sizeof(uint16_t)] != (uint8_t)crc_val) ||
				(rx_data[ret - 1] != (uint8_t)(crc_val >> 8u))) {
				crc_fail_cnt++;
				test_err("rpmsg_rx_thread crc_check fail, cnt[%u]\n",
					crc_fail_cnt);
			}
		}
	}
	if (ret < 0 || rc_fail_cnt > 0u || crc_fail_cnt > 0u) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	test_dbg("rpmsg_rx_thread end, rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n", rx_cnt, rc_fail_cnt, crc_fail_cnt);

	return NULL;
}

/******************************************************************************/
/*----------------------------------api testing-------------------------------*/
/******************************************************************************/
/*library ipcfhal single api case*/
TEST_F(VdspAcoreRpmsgTest, test_api_param_version) {
	uint32_t major, minor, patch;

	// get version by valid paramter
	EXPECT_EQ(0, hb_rpmsg_get_version(&major, &minor, &patch));
	EXPECT_EQ(major, TEST_MAJOR);
	EXPECT_EQ(minor, TEST_MINOR);
	EXPECT_EQ(patch, TEST_PATCH);

	// get version by invalid paramter
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_get_version(NULL, &minor, &patch));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_get_version(&major, NULL, &patch));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_get_version(&major, &minor, NULL));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_get_version(NULL, NULL, NULL));
}

TEST_F(VdspAcoreRpmsgTest, test_api_param_strerror) {
	int32_t err_code;

	// error code to string description by valid parameter
	err_code = RPMSG_ERR_INVALID_ARG;
	EXPECT_STREQ("invalid arguments", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_INVALID_SERVER;
	EXPECT_STREQ("server not support", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_OUT_OF_RES;
	EXPECT_STREQ("local resource allocate fail", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_KER_USR_TRANS;
	EXPECT_STREQ("kernel & userspace data transfer error", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_SEND_BUF_OVERSIZE;
	EXPECT_STREQ("send message is too big", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_NO_MEM;
	EXPECT_STREQ("no comminication buffer available", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_TIMEOUT;
	EXPECT_STREQ("transfer block timeout", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_SIGNAL_STOP;
	EXPECT_STREQ("operation stopped by signal", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_RECV_BUF_OVERFLOW;
	EXPECT_STREQ("receive buffer in not enough", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_NOT_START_SERVER;
	EXPECT_STREQ("server not start", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_CRC_CHECK;
	EXPECT_STREQ("crc check error", hb_rpmsg_error_message(err_code));

	err_code = RPMSG_ERR_DRV_VERSION;
	EXPECT_STREQ("check version error", hb_rpmsg_error_message(err_code));

	err_code = ERRCODE_MAX;
	EXPECT_STREQ("unkown error", hb_rpmsg_error_message(err_code));

	// error code to string description by invalid error code: min
	err_code = ERRCODE_INVALID;
	EXPECT_STREQ("invalid error code", hb_rpmsg_error_message(err_code));

	// error code to string description by invalid error code: max
	err_code = ERRCODE_MAX - 1;
	EXPECT_STREQ("invalid error code", hb_rpmsg_error_message(err_code));
}

TEST_F(VdspAcoreRpmsgTest, test_api_hb_rpmsg_connect_multi_server) {
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle *handle_bpu = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	ASSERT_EQ(0, hb_rpmsg_connect_server(MUL_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle_bpu));

	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle_bpu, tx_data, RPMSG_SIZE));

	sleep(sleep_time);
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_recv(handle_bpu, rx_data, RPMSG_SIZE));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);


	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle_bpu));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspAcoreRpmsgTest, test_api_hb_rpmsg_connect_server) {
	struct rpmsg_handle *handle = NULL;

	//当server_name=NULL时，connect_server
	ASSERT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_connect_server(NULL, RPMSG_F_BLOCK, 0, &handle));

	//当server_name=非dts含特殊字符时，connect_server
	ASSERT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_connect_server("*abc_$", RPMSG_F_BLOCK, 0, &handle));

	//当server_name=非dts长字符时，connect_server
	ASSERT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_connect_server("dcore0_rpmsg_bpu_aaaaaaaaaaa",
			RPMSG_F_BLOCK, 0, &handle));

	//建立non_block的连接,当timeout等于0，建立连接
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	//建立block的连接
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//建立non_crc_check的连接
	//建立crc_check的连接
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME,
			RPMSG_F_BLOCK | RPMSG_F_CRC_CHECK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME,
			RPMSG_F_NONBLOCK | RPMSG_F_CRC_CHECK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当flags超出取值范围的随机数，建立连接
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, -1, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当timeout等于1，建立连接
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 1, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当timeout等于-1，建立连接
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, -1, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当timeout等于100，建立连接
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 100, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当timeout等于-1，flags=block建立连接(无法跳出阻塞状态)
	ASSERT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, -1, &handle));
	//EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//handle=NULL时，建立连接
	ASSERT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 100, NULL));

	//handle=正常句柄结构体时，建立连接
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//handle=指向NULL的指针时，建立连接
	handle = NULL;
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//多次调用建立同一个连接（需要确认是否可以多次建立同一个连接）
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspAcoreRpmsgTest, test_api_hb_rpmsg_disconnect_server) {
	struct rpmsg_handle *handle = NULL;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	//当handle=NULL时断开连接
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_disconnect_server(NULL));

	//当handle=已启动的server句柄时断开连接
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当handle=已停止的server句柄时断开连接
	EXPECT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_disconnect_server(handle));

}

TEST_F(VdspAcoreRpmsgTest, test_api_hb_rpmsg_send) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char tx_240data[TEST_DATA_240B] = {"Acorerpmsgtest1#1"};
	char tx_256data[TEST_256B_LEN] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	//当handle=NULL时发送数据
	printf("handle = NULL\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(NULL, tx_data, sizeof(tx_data)));

	//不建立连接，直接发送
	printf("no connect\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(handle, tx_data, sizeof(tx_data)));

	//当handle=已启动的server句柄时发送数据, len=buf大小，发送数据
	printf("connected\n");
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 10, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, sizeof(tx_data)));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=单字符，发送数据
	printf("single handle\n");
	EXPECT_EQ((int32_t)sizeof("a"), hb_rpmsg_send(handle, "a", sizeof("a")));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=随机长度，发送数据
	printf("random handle\n");
	EXPECT_EQ((int32_t)sizeof("adadasdas"), hb_rpmsg_send(handle, "adadasdas", sizeof("adadasdas")));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=240字节字符，发送数据
	printf("buffer len = 240\n");
	EXPECT_EQ((int32_t)sizeof(tx_240data), hb_rpmsg_send(handle, tx_240data, sizeof(tx_240data)));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=NULL，发送数据
	printf("buffer = NULL\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(handle, NULL, sizeof(tx_data)));

	//buf=空字符，发送数据
	printf("buffer block\n");
	EXPECT_EQ((int32_t)sizeof(""), hb_rpmsg_send(handle, "", sizeof("")));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf>240字节字符，发送数据
	printf("buffer len(256) > 240\n");
	EXPECT_EQ(RPMSG_ERR_SEND_BUF_OVERSIZE, hb_rpmsg_send(handle, tx_256data, sizeof(tx_256data)));

	//len=0，发送数据
	printf("len = 0\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(handle, tx_data, 0));

	//len=1，发送数据
	printf("len = 1\n");
	EXPECT_EQ(1, hb_rpmsg_send(handle, tx_data, 1));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=240字节长度，len=240，发送数据
	printf("len = 240\n");
	EXPECT_EQ((int32_t)sizeof(tx_240data), hb_rpmsg_send(handle, tx_240data, sizeof(tx_240data)));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));
}

TEST_F(VdspAcoreRpmsgTest, test_api_hb_rpmsg_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	char rx_240data[TEST_DATA_240B] = {};
	int32_t sleep_time = mGlobalSleepTime;

	//当handle=NULL时接收数据
	printf("handle = NULL\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(NULL, rx_data, RPMSG_SIZE));

	//不建立连接，直接接收
	printf("no connect\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));

	//不发送数据，直接接收
	printf("no send\n");
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 10, &handle));
	EXPECT_EQ(RPMSG_ERR_TIMEOUT, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));

	//当handle=已启动的server句柄时接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);

	//当buf=NULL时接收数据
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(handle, NULL, RPMSG_SIZE));

	//len=0，接收数据
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(handle, rx_data, 0));

	//len=1，接收数据
	EXPECT_EQ(RPMSG_ERR_RECV_BUF_OVERFLOW, hb_rpmsg_recv(handle, rx_data, 1));

	//len=buf大小，接收数据
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//buf=240字节长度，len=240，接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_240data, TEST_DATA_240B));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_240data);
	EXPECT_EQ(strcmp(rx_240data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//len=241,接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_240data, TEST_DATA_240B + 1));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_240data);
	EXPECT_EQ(strcmp(rx_240data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//len=buf字符长度+1,接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE + 1));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//发送一次，多次接收
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);
	EXPECT_LE(RPMSG_ERR_TIMEOUT, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));

	//当handle=已停止的server句柄时接收数据, 断开连接后接收
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));

}

TEST_F(VdspAcoreRpmsgTest, test_api_hb_rpmsg_send_timeout) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char tx_240data[TEST_DATA_240B] = {"Acorerpmsgtest1#1"};
	char tx_256data[TEST_256B_LEN] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t timeout = mGlobalTimeOut;
	int32_t sleep_time = mGlobalSleepTime;

	//当handle=NULL时发送数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(NULL, tx_data, sizeof(tx_data), timeout));

	//不建立连接，直接发送，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), timeout));

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	//当handle=已启动的server句柄时发送数据，带timeout
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), timeout));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=单字符，发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof("a"), hb_rpmsg_send_timeout(handle, "a", sizeof("a"), timeout));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=随机长度，发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof("asdfgsdfg"), hb_rpmsg_send_timeout(handle, "asdfgsdfg", sizeof("asdfgsdfg"), timeout));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=240字节字符，发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_240data), hb_rpmsg_send_timeout(handle, tx_240data, sizeof(tx_240data), timeout));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=NULL，发送数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, NULL, sizeof(tx_data), timeout));

	//buf=空字符，发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(""), hb_rpmsg_send_timeout(handle, "", sizeof(""), timeout));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf>240字节字符，发送数据，带timeout
	EXPECT_EQ(RPMSG_ERR_SEND_BUF_OVERSIZE, hb_rpmsg_send_timeout(handle, tx_256data, sizeof(tx_256data), timeout));

	//len=0，发送数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, tx_data, 0, timeout));

	//len=1，发送数据，带timeout
	EXPECT_EQ(1, hb_rpmsg_send_timeout(handle, tx_data, 1, timeout));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//len=buf大小，发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), timeout));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=240字节长度，len=240，发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_240data), hb_rpmsg_send_timeout(handle, tx_240data, sizeof(tx_240data), timeout));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//timeout=0,发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), 0));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//timeout=1,发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), 1));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//timeout=根据发送数据量预计的时间,发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), timeout));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//timeout=-1,发送数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), -1));

	//timeout=1000 远大于发送数据量实际发送的时间,发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), 1000));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));
}

TEST_F(VdspAcoreRpmsgTest, test_api_hb_rpmsg_recv_timeout) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	char rx_240data[TEST_DATA_240B] = {};
	int32_t timeout = mGlobalTimeOut;
	int32_t sleep_time = mGlobalSleepTime;

	//当handle=NULL时接收数据
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(NULL, rx_data, RPMSG_SIZE, timeout));

	//不建立连接，直接接收，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));

	//不发送数据，直接接收，带timeout
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_TIMEOUT, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));

	//当handle=已启动的server句柄时接收数据，带timeout, len=buf大小，接收数据，带timeout
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//当handle=非法句柄接收数据，带timeout
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);

	//当buf=NULL时接收数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, NULL, RPMSG_SIZE, timeout));

	//len=0，接收数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, rx_data, 0, timeout));

	//len=1，接收数据，带timeout
	EXPECT_LE(RPMSG_ERR_RECV_BUF_OVERFLOW, hb_rpmsg_recv_timeout(handle, rx_data, 1, timeout));

	//buf=240字节长度，len=240，接收数据，带timeout
	EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_240data, TEST_DATA_240B, timeout));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_240data);
	EXPECT_EQ(strcmp(rx_240data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//len=241,接收数据，带timeout
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_240data, TEST_DATA_240B + 1, timeout));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_240data);
	EXPECT_EQ(strcmp(rx_240data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//len=buf字符长度+1,接收数据，带timeout
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE + 1, timeout));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//发送一次，多次接收，带timeout
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);
	EXPECT_EQ(RPMSG_ERR_TIMEOUT, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));

	//timeout=0,接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, 0));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//timeout=1,接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, 1));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//timeout=根据接收数据量预计的时间
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, 10));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//timeout=-1,接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, -1));

	//timeout=1000 远大于接收数据量实际接收的时间
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, 1000));
	printf("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//当handle=已停止的server句柄时接收数据，带timeout, 断开连接后接收，带timeout
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));

}

/************************************************************************************************/
/*library connect repeated call test*/
TEST_F(VdspAcoreRpmsgTest, test_api_single_connect_repeat) {
	/*repeat*/
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle *repeat_handle = NULL;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &repeat_handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(repeat_handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api series test: normal*/
TEST_F(VdspAcoreRpmsgTest, test_api_series_normal) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api paired loop test: connect-->disconnect*/
TEST_F(VdspAcoreRpmsgTest, test_api_loop_connect_disconnect) {
	struct rpmsg_handle *handle = NULL;
	int32_t times = mGlobalLoopTimes;

	printf("Loop times: %d\n", times);
	while (times--) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	}
}

/*library api paired loop test: send-->recv*/
TEST_F(VdspAcoreRpmsgTest, test_api_loop_send_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t times = mGlobalLoopTimes;
	int32_t sleep_time = mGlobalSleepTime;

	printf("Loop times: %d\n", times);
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (times--) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		memset((void *)rx_data, 0, RPMSG_SIZE);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api paired loop test: send timeout-->recv*/
TEST_F(VdspAcoreRpmsgTest, test_api_loop_send_timeout_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t times = mGlobalLoopTimes;
	int32_t timeout = mGlobalTimeOut;
	int32_t sleep_time = mGlobalSleepTime;

	printf("Loop times: %d\n", times);
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (times--) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, RPMSG_SIZE, timeout));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		memset((void *)rx_data, 0, RPMSG_SIZE);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api paired loop test: send-->recv timeout*/
TEST_F(VdspAcoreRpmsgTest, test_api_loop_send_recv_timeout) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t times = mGlobalLoopTimes;
	int32_t timeout = mGlobalTimeOut;
	int32_t sleep_time = mGlobalSleepTime;

	printf("Loop times: %d\n", times);
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (times--) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		memset((void *)rx_data, 0, RPMSG_SIZE);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api paired loop test: send timeout-->recv timeout*/
TEST_F(VdspAcoreRpmsgTest, test_api_loop_send_timeout_recv_timeout) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t times = mGlobalLoopTimes;
	int32_t timeout = mGlobalTimeOut;
	int32_t sleep_time = mGlobalSleepTime;

	printf("Loop times: %d\n", times);
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (times--) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, RPMSG_SIZE, timeout));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		memset((void *)rx_data, 0, RPMSG_SIZE);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api paired loop test: connect-->send-->recv-->disconnect*/
TEST_F(VdspAcoreRpmsgTest, test_api_loop_connect_send_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t times = mGlobalLoopTimes;
	int32_t sleep_time = mGlobalSleepTime;

	printf("Loop times: %d\n", times);
	while (times--) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
		memset((void *)rx_data, 0, RPMSG_SIZE);
	}
}

/*library api paired loop test: connect-->send timeout-->recv-->disconnect*/
TEST_F(VdspAcoreRpmsgTest, test_api_loop_connect_send_timeout_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t times = mGlobalLoopTimes;
	int32_t timeout = mGlobalTimeOut;
	int32_t sleep_time = mGlobalSleepTime;

	printf("Loop times: %d\n", times);
	while (times--) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, RPMSG_SIZE, timeout));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
		memset((void *)rx_data, 0, RPMSG_SIZE);
	}
}

/*library api paired loop test: connect-->send-->recv timeout-->disconnect*/
TEST_F(VdspAcoreRpmsgTest, test_api_loop_connect_send_recv_timeout) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t times = mGlobalLoopTimes;
	int32_t timeout = mGlobalTimeOut;
	int32_t sleep_time = mGlobalSleepTime;

	printf("Loop times: %d\n", times);
	while (times--) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
		memset((void *)rx_data, 0, RPMSG_SIZE);
	}
}

/*library api paired loop test: connect-->send timeout-->recv timeout-->disconnect*/
TEST_F(VdspAcoreRpmsgTest, test_api_loop_connect_send_timeout_recv_timeout) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t times = mGlobalLoopTimes;
	int32_t timeout = mGlobalTimeOut;
	int32_t sleep_time = mGlobalSleepTime;

	printf("Loop times: %d\n", times);
	while (times--) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, RPMSG_SIZE, timeout));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
		memset((void *)rx_data, 0, RPMSG_SIZE);
	}
}

/******************************************************************************/
/*----------------------------------function testing--------------------------*/
/******************************************************************************/
/*library functin test all case*/
/*library functin test: connect and disconnect server*/
TEST_F(VdspAcoreRpmsgTest, test_func_connect) {
	struct rpmsg_handle *handle = NULL;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: block recv*/
TEST_F(VdspAcoreRpmsgTest, test_func_block_send_and_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	int32_t sleep_time = mGlobalSleepTime;

	EXPECT_EQ(hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_rpmsg_send(handle, tx_data, RPMSG_SIZE), (int32_t)RPMSG_SIZE);

	sleep(sleep_time);

	EXPECT_EQ(hb_rpmsg_recv(handle, tx_data, RPMSG_SIZE), (int32_t)RPMSG_SIZE);
	printf("%s hb_rpmsg_recv tx_data data: %s\n", TAG, tx_data);
	EXPECT_EQ(strcmp(tx_data, "success"), 0);

	EXPECT_EQ(hb_rpmsg_disconnect_server(handle), (int32_t)HB_VDSP_OK);
}

/*library functin test: noblock recv*/
TEST_F(VdspAcoreRpmsgTest, test_func_noblock_send_and_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t ret = RPMSG_ERR_NO_MEM;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	while (ret == RPMSG_ERR_NO_MEM) {
		ret = hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE);
	}
	EXPECT_LE(0, ret);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: recv nomem*/
TEST_F(VdspAcoreRpmsgTest, test_func_recv_nomem) {
	struct rpmsg_handle *handle = NULL;
	char rx_data[RPMSG_SIZE] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_NO_MEM, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: crc send*/
TEST_F(VdspAcoreRpmsgTest, test_func_crc_send_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK | RPMSG_F_CRC_CHECK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);

	EXPECT_EQ(hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE), (int32_t)RPMSG_SIZE);
	printf("%s hb_rpmsg_recv rx_data data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}
/******************************************************************************/
/*----------------------------------performance testing-----------------------*/
/******************************************************************************/
/*library performance test case*/
/*library performance test: 32bytes*/
TEST_F(VdspAcoreRpmsgTest, test_perf_32b) {
	int32_t i = mGlobalLoopTimes;
	struct timespec test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	while (i--) {
		//test_dbg("send before cnt: %d\n", i);
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		//test_dbg("send after cnt: %d\n", i);
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		//test_dbg("recv after cnt: %d\n", i);
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		memset((void *)rx_data, 0, RPMSG_SIZE);
	}
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	test_dbg("performance time: %ld[ns]\n",
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)));
	EXPECT_GT(PERF_RPMSG_TIME,
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

// /*library performance test: 240bytes*/
TEST_F(VdspAcoreRpmsgTest, test_perf_240b) {
	int32_t i = mGlobalLoopTimes;
	struct timespec test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_240B] = {"Acorerpmsgtest1#2"};
	char rx_data[TEST_DATA_240B] = {0};
	struct rpmsg_handle *test_hd = NULL;
	char test_data[TEST_DATA_240B] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 3000, &handle));
	EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(handle, tx_data, TEST_DATA_240B));
	sleep(3);
	EXPECT_EQ(0, hb_rpmsg_connect_server(HEART_SERVER_NAME, RPMSG_F_BLOCK, 3000, &test_hd));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	while (i--) {
		EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B));
		EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B));
	}
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B));
	EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B));
	EXPECT_EQ(strcmp(test_data, "stop"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(test_hd));
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_240B));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	test_dbg("performance time: %ld[ns]\n",
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) / mGlobalLoopTimes);
	EXPECT_GT(PERF_RPMSG_TIME,
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) / mGlobalLoopTimes);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

// /*library performance test: 240bytes crc*/
TEST_F(VdspAcoreRpmsgTest, test_perf_240b_crc) {
	int32_t i = mGlobalLoopTimes;
	struct timespec test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_240B_CRC] = {"Acorerpmsgtest1#3"};
	char rx_data[TEST_DATA_240B_CRC] = {0};
	struct rpmsg_handle *test_hd = NULL;
	char test_data[TEST_DATA_240B_CRC] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 3000, &handle));
	EXPECT_EQ(TEST_DATA_240B_CRC, hb_rpmsg_send(handle, tx_data, TEST_DATA_240B_CRC));
	sleep(3);
	EXPECT_EQ(0, hb_rpmsg_connect_server(HEART_SERVER_NAME, RPMSG_F_BLOCK | RPMSG_F_CRC_CHECK, 3000, &test_hd));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	while (i--) {
		EXPECT_EQ(TEST_DATA_240B_CRC, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B_CRC));
		EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B_CRC));
	}
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_240B_CRC, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B_CRC));
	EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B_CRC));
	EXPECT_EQ(strcmp(test_data, "stop"), 0);
	(void)hb_rpmsg_disconnect_server(test_hd);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_240B_CRC));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	test_dbg("performance time: %ld[ns]\n",
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) / mGlobalLoopTimes);
	EXPECT_GT(PERF_RPMSG_TIME,
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) / mGlobalLoopTimes);
	(void)hb_rpmsg_disconnect_server(handle);
}

// /*library performance test: 240bytes-max*/
TEST_F(VdspAcoreRpmsgTest, test_perf_240b_max) {
	int32_t i = mGlobalLoopTimes;
	struct timespec test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_240B] = {"Acorerpmsgtest1#2"};
	char rx_data[TEST_DATA_240B] = {0};
	struct rpmsg_handle *test_hd = NULL;
	char test_data[TEST_DATA_240B] = {0};
	uint64_t min_ts = 0, max_ts = 0, avg_ts = 0;
	uint64_t tmp_ts = 0;
	uint64_t sum_ts = 0;
	uint32_t rx_cnt = 0;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 3000, &handle));
	EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(handle, tx_data, TEST_DATA_240B));
	sleep(3);
	EXPECT_EQ(0, hb_rpmsg_connect_server(HEART_SERVER_NAME, RPMSG_F_BLOCK, 3000, &test_hd));
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	while (i--) {
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B));
		EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B));
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		tmp_ts = (test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
			(test_cur_time.tv_nsec - test_start_time.tv_nsec);
		rx_cnt++;
		if (min_ts == 0 && max_ts == 0 && avg_ts == 0) {
			min_ts = tmp_ts;
			max_ts = tmp_ts;
			sum_ts = tmp_ts;
			avg_ts = tmp_ts;
		} else {
			min_ts = (tmp_ts < min_ts) ? tmp_ts : min_ts;
			max_ts = (tmp_ts < max_ts) ? max_ts : tmp_ts;
			sum_ts += tmp_ts;
			avg_ts = sum_ts / rx_cnt;
		}

		if (rx_cnt % 1000u == 10) {/*1000count log*/
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
			test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
				test_cur_time.tv_sec, test_cur_time.tv_nsec,
				min_ts, max_ts, avg_ts);
		}

		usleep(10000u);
	}
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B));
	EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B));
	EXPECT_EQ(strcmp(test_data, "stop"), 0);
	(void)hb_rpmsg_disconnect_server(test_hd);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_240B));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
		test_cur_time.tv_sec, test_cur_time.tv_nsec,
		min_ts, max_ts, avg_ts);
	EXPECT_GT(PERF_RPMSG_TIME, (const long int)max_ts);
	(void)hb_rpmsg_disconnect_server(handle);
}

// /*library performance test: 240bytes-crc-max*/
TEST_F(VdspAcoreRpmsgTest, test_perf_240b_crc_max) {
	int32_t i = mGlobalLoopTimes;
	struct timespec test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_240B_CRC] = {"Acorerpmsgtest1#3"};
	char rx_data[TEST_DATA_240B_CRC] = {0};
	struct rpmsg_handle *test_hd = NULL;
	char test_data[TEST_DATA_240B_CRC] = {0};
	uint64_t min_ts = 0, max_ts = 0, avg_ts = 0;
	uint64_t tmp_ts = 0;
	uint64_t sum_ts = 0;
	uint32_t rx_cnt = 0;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 3000, &handle));
	EXPECT_EQ(TEST_DATA_240B_CRC, hb_rpmsg_send(handle, tx_data, TEST_DATA_240B_CRC));
	sleep(3);
	EXPECT_EQ(0, hb_rpmsg_connect_server(HEART_SERVER_NAME, RPMSG_F_BLOCK | RPMSG_F_CRC_CHECK, 3000, &test_hd));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	while (i--) {
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		EXPECT_EQ(TEST_DATA_240B_CRC, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B_CRC));
		EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B_CRC));
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		tmp_ts = (test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
			(test_cur_time.tv_nsec - test_start_time.tv_nsec);
		rx_cnt++;
		if (min_ts == 0 && max_ts == 0 && avg_ts == 0) {
			min_ts = tmp_ts;
			max_ts = tmp_ts;
			sum_ts = tmp_ts;
			avg_ts = tmp_ts;
		} else {
			min_ts = (tmp_ts < min_ts) ? tmp_ts : min_ts;
			max_ts = (tmp_ts < max_ts) ? max_ts : tmp_ts;
			sum_ts += tmp_ts;
			avg_ts = sum_ts / rx_cnt;
		}

		if (rx_cnt % 1000u == 10) {/*1000count log*/
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
			test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
				test_cur_time.tv_sec, test_cur_time.tv_nsec,
				min_ts, max_ts, avg_ts);
		}

		usleep(10000u);
	}
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_240B_CRC, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B_CRC));
	EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B_CRC));
	EXPECT_EQ(strcmp(test_data, "stop"), 0);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_240B_CRC));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	(void)hb_rpmsg_disconnect_server(test_hd);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
		test_cur_time.tv_sec, test_cur_time.tv_nsec,
		min_ts, max_ts, avg_ts);
	EXPECT_GT(PERF_RPMSG_TIME, (const long int)max_ts);
	(void)hb_rpmsg_disconnect_server(handle);
}

/******************************************************************************/
/*----------------------------------scenario testing--------------------------*/
/******************************************************************************/
/*library cpu and os scenario test case*/
/*library scenario test all case*/
TEST_F(VdspAcoreRpmsgTest, test_scen_all) {
	;
}

/******************************************************************************/
/*----------------------------------reliability testing--------------------------*/
/******************************************************************************/
/*library cpu and vdsp reliability test case*/
/*library reliability test:
	dcore0_rpmsg_op: cpu->vdsp
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_cpu2vdsp_dcore0_op_thread) {
	pthread_t thread_id;
	RPMSGTestContext *ctx;
	void* retVal;
	struct timespec test_start_time, test_cur_time;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;

	ctx = (RPMSGTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ctx->server_name = core0_op_server_name;
	ctx->direction = 1;

	pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, ctx);

	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
		sleep(sleep_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	ctx->quit = 1;

	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	ASSERT_EQ(ctx->result, 1);
	free(ctx);
}

/*library reliability test:
	dcore0_rpmsg_op: vdsp->cpu
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_vdsp2cpu_dcore0_op_thread) {
	pthread_t thread_id;
	RPMSGTestContext *ctx;
	void* retVal;
	struct timespec test_start_time, test_cur_time;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;

	ctx = (RPMSGTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ctx->server_name = core0_op_server_name;
	ctx->direction = 2;

	pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, ctx);

	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
		sleep(sleep_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	ctx->quit = 1;

	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	ASSERT_EQ(ctx->result, 1);
	free(ctx);
}

/*library reliability test:
	dcore0_rpmsg_bpu: cpu->vdsp
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_cpu2vdsp_dcore0_bpu_thread) {
	pthread_t thread_id;
	RPMSGTestContext *ctx;
	void* retVal;
	struct timespec test_start_time, test_cur_time;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;

	ctx = (RPMSGTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ctx->server_name = core0_bpu_server_name;
	ctx->direction = 1;

	pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, ctx);

	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
		sleep(sleep_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	ctx->quit = 1;

	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	ASSERT_EQ(ctx->result, 1);
	free(ctx);
}

/*library reliability test:
	dcore0_rpmsg_bpu: vdsp->cpu
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_vdsp2bpu_dcore0_bpu_thread) {
	pthread_t thread_id;
	RPMSGTestContext *ctx;
	void* retVal;
	struct timespec test_start_time, test_cur_time;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;

	ctx = (RPMSGTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ctx->server_name = core0_bpu_server_name;
	ctx->direction = 2;

	pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, ctx);

	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
		sleep(sleep_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	ctx->quit = 1;

	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	ASSERT_EQ(ctx->result, 1);
	free(ctx);
}

/*library reliability test:
	thread:
	dcore0_rpmsg_op: cpu->vdsp
	dcore0_rpmsg_bpu: cpu->vdsp
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_double_cpu2vdsp_multi_thread) {
	pthread_t *thread_id = NULL;
	RPMSGTestContext *ctx = NULL;
	void* retVal;
	struct timespec test_start_time, test_cur_time;
	int32_t thread_num = mGlobalThreadNum;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;
	int32_t j;

	ASSERT_EQ(thread_num, 2);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (RPMSGTestContext *)malloc(thread_num * sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, thread_num * sizeof(*ctx));

	ctx[0].server_name = core0_op_server_name;
	ctx[0].direction = 1;
	ctx[1].server_name = core0_bpu_server_name;
	ctx[1].direction = 1;

	for (j = 0; j < thread_num; j++) {
		pthread_create(&thread_id[j], NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx[j]);
	}

	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
		sleep(sleep_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	for (j = 0; j < thread_num; j++) {
		ctx[j].quit = 1;
	}

	for (j = 0; j < thread_num; j++) {
		pthread_join(thread_id[j], &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}

	for (j = 0; j < thread_num; j++) {
		ASSERT_EQ(ctx[j].result, 1);
	}

	free(ctx);
	free(thread_id);
}

/*library reliability test:
	thread:
	dcore0_rpmsg_op: cpu->vdsp
	dcore0_rpmsg_bpu: vdsp->cpu
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_cpu2vdsp_vdsp2cpu_multi_thread) {
	pthread_t *thread_id = NULL;
	RPMSGTestContext *ctx = NULL;
	void* retVal;
	struct timespec test_start_time, test_cur_time;
	int32_t thread_num = mGlobalThreadNum;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;
	int32_t j;

	ASSERT_EQ(thread_num, 2);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (RPMSGTestContext *)malloc(thread_num * sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, thread_num * sizeof(*ctx));

	ctx[0].server_name = core0_op_server_name;
	ctx[0].direction = 1;
	ctx[1].server_name = core0_bpu_server_name;
	ctx[1].direction = 2;

	for (j = 0; j < thread_num; j++) {
		pthread_create(&thread_id[j], NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx[j]);
	}

	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
		sleep(sleep_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	for (j = 0; j < thread_num; j++) {
		ctx[j].quit = 1;
	}

	for (j = 0; j < thread_num; j++) {
		pthread_join(thread_id[j], &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}

	for (j = 0; j < thread_num; j++) {
		ASSERT_EQ(ctx[j].result, 1);
	}

	free(ctx);
	free(thread_id);
}

/*library reliability test:
	thread:
	dcore0_rpmsg_op: vdsp->cpu
	dcore0_rpmsg_bpu: vdsp->cpu
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_double_vdsp2cpu_multi_thread) {
	pthread_t *thread_id = NULL;
	RPMSGTestContext *ctx = NULL;
	void* retVal;
	struct timespec test_start_time, test_cur_time;
	int32_t thread_num = mGlobalThreadNum;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;
	int32_t j;

	ASSERT_EQ(thread_num, 2);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (RPMSGTestContext *)malloc(thread_num * sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, thread_num * sizeof(*ctx));

	ctx[0].server_name = core0_op_server_name;
	ctx[0].direction = 2;
	ctx[1].server_name = core0_bpu_server_name;
	ctx[1].direction = 2;

	for (j = 0; j < thread_num; j++) {
		pthread_create(&thread_id[j], NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx[j]);
	}

	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
		sleep(sleep_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	for (j = 0; j < thread_num; j++) {
		ctx[j].quit = 1;
	}

	for (j = 0; j < thread_num; j++) {
		pthread_join(thread_id[j], &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}

	for (j = 0; j < thread_num; j++) {
		ASSERT_EQ(ctx[j].result, 1);
	}

	free(ctx);
	free(thread_id);
}

/*library reliability test:
	thread:
	dcore0_rpmsg_op: vdsp->cpu
	dcore0_rpmsg_bpu: cpu->vdsp
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_vdsp2cpu_cpu2vdsp_multi_thread) {
	pthread_t *thread_id = NULL;
	RPMSGTestContext *ctx = NULL;
	void* retVal;
	struct timespec test_start_time, test_cur_time;
	int32_t thread_num = mGlobalThreadNum;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;
	int32_t j;

	ASSERT_EQ(thread_num, 2);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (RPMSGTestContext *)malloc(thread_num * sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, thread_num * sizeof(*ctx));

	ctx[0].server_name = core0_op_server_name;
	ctx[0].direction = 2;
	ctx[1].server_name = core0_bpu_server_name;
	ctx[1].direction = 1;

	for (j = 0; j < thread_num; j++) {
		pthread_create(&thread_id[j], NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx[j]);
	}

	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
		sleep(sleep_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	for (j = 0; j < thread_num; j++) {
		ctx[j].quit = 1;
	}

	for (j = 0; j < thread_num; j++) {
		pthread_join(thread_id[j], &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}

	for (j = 0; j < thread_num; j++) {
		ASSERT_EQ(ctx[j].result, 1);
	}

	free(ctx);
	free(thread_id);
}

/*library reliability test:
	fork:
	dcore0_rpmsg_op: cpu->vdsp
	dcore0_rpmsg_bpu: cpu->vdsp
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_double_cpu2vdsp_multi_fork) {
	pid_t child;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;

	child = fork();
	if (child < 0) {
		printf("%s [%d:%d] Fail to create child process!\n",
			TAG, getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		//child
		struct timespec test_start_time, test_cur_time;
		void* retVal;
		pthread_t thread_id;
		RPMSGTestContext ctx = {0,};

		ctx.server_name = core0_op_server_name;
		ctx.direction = 1;
		pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx);

		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
			sleep(sleep_time);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}

		ctx.quit = 1;
		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		ASSERT_EQ(ctx.result, 1);
		exit(0);

	} else {
		//parent
		struct timespec test_start_time, test_cur_time;
		void* retVal;
		pthread_t thread_id;
		RPMSGTestContext ctx = {0,};

		ctx.server_name = core0_bpu_server_name;
		ctx.direction = 1;

		pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx);
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
			sleep(sleep_time);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}

		ctx.quit = 1;
		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		ASSERT_EQ(ctx.result, 1);
	}
	sleep(sleep_time);
}

/*library reliability test:
	thread:
	dcore0_rpmsg_op: cpu->vdsp
	dcore0_rpmsg_bpu: vdsp->cpu
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_cpu2vdsp_vdsp2cpu_multi_fork) {
	pid_t child;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;

	child = fork();
	if (child < 0) {
		printf("%s [%d:%d] Fail to create child process!\n",
			TAG, getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		//child
		struct timespec test_start_time, test_cur_time;
		void* retVal;
		pthread_t thread_id;
		RPMSGTestContext ctx = {0,};

		ctx.server_name = core0_op_server_name;
		ctx.direction = 1;
		pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx);

		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
			sleep(sleep_time);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}

		ctx.quit = 1;
		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		ASSERT_EQ(ctx.result, 1);
		exit(0);

	} else {
		//parent
		struct timespec test_start_time, test_cur_time;
		void* retVal;
		pthread_t thread_id;
		RPMSGTestContext ctx = {0,};

		ctx.server_name = core0_bpu_server_name;
		ctx.direction = 2;

		pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx);
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
			sleep(sleep_time);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}

		ctx.quit = 1;
		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		ASSERT_EQ(ctx.result, 1);
	}
	sleep(sleep_time);
}

/*library reliability test:
	thread:
	dcore0_rpmsg_op: vdsp->cpu
	dcore0_rpmsg_bpu: vdsp->cpu
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_double_vdsp2cpu_multi_fork) {
	pid_t child;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;

	child = fork();
	if (child < 0) {
		printf("%s [%d:%d] Fail to create child process!\n",
			TAG, getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		//child
		struct timespec test_start_time, test_cur_time;
		void* retVal;
		pthread_t thread_id;
		RPMSGTestContext ctx = {0,};

		ctx.server_name = core0_op_server_name;
		ctx.direction = 2;
		pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx);

		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
			sleep(sleep_time);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}

		ctx.quit = 1;
		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		ASSERT_EQ(ctx.result, 1);
		exit(0);

	} else {
		//parent
		struct timespec test_start_time, test_cur_time;
		void* retVal;
		pthread_t thread_id;
		RPMSGTestContext ctx = {0,};

		ctx.server_name = core0_bpu_server_name;
		ctx.direction = 2;

		pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx);
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
			sleep(sleep_time);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}

		ctx.quit = 1;
		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		ASSERT_EQ(ctx.result, 1);
	}
	sleep(sleep_time);
}

/*library reliability test:
	thread:
	dcore0_rpmsg_op: vdsp->cpu
	dcore0_rpmsg_bpu: cpu->vdsp
*/
TEST_F(VdspAcoreRpmsgTest, test_rely_vdsp2cpu_cpu2vdsp_multi_fork) {
	pid_t child;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;

	child = fork();
	if (child < 0) {
		printf("%s [%d:%d] Fail to create child process!\n",
			TAG, getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		//child
		struct timespec test_start_time, test_cur_time;
		void* retVal;
		pthread_t thread_id;
		RPMSGTestContext ctx = {0,};

		ctx.server_name = core0_op_server_name;
		ctx.direction = 2;
		pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx);

		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
			sleep(sleep_time);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}

		ctx.quit = 1;
		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		ASSERT_EQ(ctx.result, 1);
		exit(0);

	} else {
		//parent
		struct timespec test_start_time, test_cur_time;
		void* retVal;
		pthread_t thread_id;
		RPMSGTestContext ctx = {0,};

		ctx.server_name = core0_bpu_server_name;
		ctx.direction = 1;

		pthread_create(&thread_id, NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx);
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
			sleep(sleep_time);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}

		ctx.quit = 1;
		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		ASSERT_EQ(ctx.result, 1);
		sleep(sleep_time);
	}
	sleep(sleep_time);
}

// /*library reliability test: rollcount and no rpmsg crc*/
TEST_F(VdspAcoreRpmsgTest, test_rely_rc_nocrc) {
	int32_t run_time = mGlobalTestTime;
	int32_t msleep_time = mGlobalSleepTime * 1000;
	struct timespec test_start_time, test_cur_time;
	/*#4--case4 #0--no rpmsg crc #1--app crc #55--data_len #10--period*/
	char cmd_data[RPMSG_SIZE];
	struct rpmsg_handle *cmd_hd = NULL;
	pthread_t tid_tx = 0;
	pthread_t tid_rx = 0;
	struct th_arg_t crc_arg = {.Is_Enable = true, .data_len = (uint32_t)mGlobalLength,
		.sleep_time = (uint32_t)msleep_time, .result = 0, .flag = 1u,};

	ASSERT_LE(0, snprintf(cmd_data, RPMSG_SIZE, "Acorerpmsgtest1#4#0#1#%d#%d",
		mGlobalLength, mGlobalSleepTime));
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, TEST_MSLEEP, &cmd_hd));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(cmd_hd, cmd_data, RPMSG_SIZE));
	usleep(TEST_USLEEP10);
	EXPECT_EQ(0, hb_rpmsg_connect_server(HEART_SERVER_NAME, RPMSG_F_BLOCK, TEST_MSLEEP, &crc_arg.hd));
	EXPECT_EQ(0, pthread_create(&tid_rx, NULL, rpmsg_rx_thread, &crc_arg));
	usleep(TEST_USLEEP10);
	EXPECT_EQ(0, pthread_create(&tid_tx, NULL, rpmsg_tx_thread, &crc_arg));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < run_time) &&
		(crc_arg.Is_Enable == true)) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	crc_arg.Is_Enable = false;
	EXPECT_EQ(0, crc_arg.result);
	usleep(TEST_USLEEP10);
	pthread_detach(tid_tx);
	pthread_detach(tid_rx);
	memcpy(cmd_data, "stop", sizeof("stop"));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(crc_arg.hd, cmd_data, RPMSG_SIZE));
	(void)hb_rpmsg_disconnect_server(crc_arg.hd);
	EXPECT_LT(0, hb_rpmsg_recv(cmd_hd, cmd_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(cmd_data, "success"), 0);
	(void)hb_rpmsg_disconnect_server(cmd_hd);
}

// /*library reliability test: rollcount and rpmsg crc*/
TEST_F(VdspAcoreRpmsgTest, test_rely_rc_crc) {
	int32_t run_time = mGlobalTestTime;
	int32_t msleep_time = mGlobalSleepTime * 1000;
	struct timespec test_start_time, test_cur_time;
	/*#4--case4 #1--rpmsg crc #1--app crc #55--data_len #10--period*/
	char cmd_data[RPMSG_SIZE];
	struct rpmsg_handle *cmd_hd = NULL;
	pthread_t tid_tx = 0;
	pthread_t tid_rx = 0;
	struct th_arg_t crc_arg = {.Is_Enable = true, .data_len = (uint32_t)mGlobalLength,
		.sleep_time = (uint32_t)msleep_time, .result = 0, .flag = 1u,};

	ASSERT_LE(0, snprintf(cmd_data, RPMSG_SIZE, "Acorerpmsgtest1#4#1#1#%d#%d",
		mGlobalLength, mGlobalSleepTime));
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, TEST_MSLEEP, &cmd_hd));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(cmd_hd, cmd_data, RPMSG_SIZE));
	usleep(TEST_USLEEP10);
	EXPECT_EQ(0, hb_rpmsg_connect_server(HEART_SERVER_NAME, RPMSG_F_BLOCK | RPMSG_F_CRC_CHECK, TEST_MSLEEP, &crc_arg.hd));
	EXPECT_EQ(0, pthread_create(&tid_rx, NULL, rpmsg_rx_thread, &crc_arg));
	usleep(TEST_USLEEP10);
	EXPECT_EQ(0, pthread_create(&tid_tx, NULL, rpmsg_tx_thread, &crc_arg));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < run_time) &&
		(crc_arg.Is_Enable == true)) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	crc_arg.Is_Enable = false;
	EXPECT_EQ(0, crc_arg.result);
	usleep(TEST_USLEEP10);
	pthread_detach(tid_tx);
	pthread_detach(tid_rx);
	memcpy(cmd_data, "stop", sizeof("stop"));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(crc_arg.hd, cmd_data, RPMSG_SIZE));
	(void)hb_rpmsg_disconnect_server(crc_arg.hd);
	EXPECT_LT(0, hb_rpmsg_recv(cmd_hd, cmd_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(cmd_data, "success"), 0);
	(void)hb_rpmsg_disconnect_server(cmd_hd);
}

/******************************************************************************/
/*----------------------------------testability testing-----------------------*/
/******************************************************************************/
/*library testability test all case*/
/*library testability test: rpmsg op server statistics*/
TEST_F(VdspAcoreRpmsgTest, test_test_statistics_rpmsg_op) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {RECV_BLOCK_FLAGS};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t fd = 0;
	char buf[DEV_README_BUFSIZE] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	fd = open(OP_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, fd);
	if (fd >= 0) {
		memset(buf, '\0', sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(fd, buf, DEV_README_BUFSIZE));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_LE(0, read(fd, buf, DEV_README_BUFSIZE));
		test_dbg("\n%s\n", buf);
		close(fd);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library testability test: rpmsg bpu server statistics*/
TEST_F(VdspAcoreRpmsgTest, test_test_statistics_rpmsg_bpu) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {RECV_BLOCK_FLAGS};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t fd = 0;
	char buf[DEV_README_BUFSIZE] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(MUL_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	fd = open(BPU_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, fd);
	if (fd >= 0) {
		memset(buf, '\0', sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(fd, buf, DEV_README_BUFSIZE));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_LE(0, read(fd, buf, DEV_README_BUFSIZE));
		test_dbg("\n%s\n", buf);
		close(fd);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library testability test: acore heart server statistics*/
TEST_F(VdspAcoreRpmsgTest, test_test_statistics_acore_heart) {
	int32_t fd = 0;
	char buf[DEV_README_BUFSIZE] = {0};

	fd = open(HEART_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, fd);
	if (fd >= 0) {
		memset(buf, '\0', sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(fd, buf, DEV_README_BUFSIZE));
		EXPECT_LE(0, read(fd, buf, DEV_README_BUFSIZE));
		test_dbg("\n%s\n", buf);
		close(fd);
	}
}

/*library testability test: acore diag server statistics*/
TEST_F(VdspAcoreRpmsgTest, test_test_statistics_acore_diag) {
	int32_t fd = 0;
	char buf[DEV_README_BUFSIZE] = {0};

	fd = open(DIAG_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, fd);
	if (fd >= 0) {
		memset(buf, '\0', sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(fd, buf, DEV_README_BUFSIZE));
		EXPECT_LE(0, read(fd, buf, DEV_README_BUFSIZE));
		test_dbg("\n%s\n", buf);
		close(fd);
	}
}

/*library testability test: device op server statistics*/
TEST_F(VdspAcoreRpmsgTest, test_test_statistics_dev_op) {
	int32_t fd = 0;
	char buf[DEV_README_BUFSIZE] = {0};

	fd = open(DEVOP_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, fd);
	if (fd >= 0) {
		memset(buf, '\0', sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(fd, buf, DEV_README_BUFSIZE));
		EXPECT_LE(0, read(fd, buf, DEV_README_BUFSIZE));
		test_dbg("\n%s\n", buf);
		close(fd);
	}
}

/******************************************************************************/
/*----------------------------------death testing-----------------------*/
/******************************************************************************/
/*library testability test: always connect until failed*/
TEST_F(VdspAcoreRpmsgTest, test_api_always_connect) {
	struct rpmsg_handle *handle = NULL;
	int32_t times = mGlobalLoopTimes;

	while (times--) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library testability test: always send until failed*/
TEST_F(VdspAcoreRpmsgTest, test_api_always_send) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	int32_t times = mGlobalLoopTimes;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (times--) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library testability test: always send timeout until failed*/
TEST_F(VdspAcoreRpmsgTest, test_api_always_send_timeout) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	int32_t times = mGlobalLoopTimes;
	int32_t timeout = mGlobalTimeOut;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (times--) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, RPMSG_SIZE, timeout));
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/******************************************************************************/
/*----------------------------------exit testing-----------------------*/
/******************************************************************************/
TEST_F(VdspAcoreRpmsgTest, test_exit1) {
	struct rpmsg_handle *handle = NULL;

	while (1) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	}
}

/*library api paired loop test: send-->recv*/
TEST_F(VdspAcoreRpmsgTest, test_exit2) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (1) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api paired loop test: send timeout-->recv*/
TEST_F(VdspAcoreRpmsgTest, test_exit3) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (1) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, RPMSG_SIZE, mGlobalTimeOut));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api paired loop test: send-->recv timeout*/
TEST_F(VdspAcoreRpmsgTest, test_exit4) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (1) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, mGlobalTimeOut));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api paired loop test: send timeout-->recv timeout*/
TEST_F(VdspAcoreRpmsgTest, test_exit5) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (1) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, RPMSG_SIZE, mGlobalTimeOut));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, mGlobalTimeOut));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api paired loop test: connect-->send-->recv-->disconnect*/
TEST_F(VdspAcoreRpmsgTest, test_exit6) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	while (1) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	}
}

/*library api paired loop test: connect-->send timeout-->recv-->disconnect*/
TEST_F(VdspAcoreRpmsgTest, test_exit7) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	while (1) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, RPMSG_SIZE, mGlobalTimeOut));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	}
}

/*library api paired loop test: connect-->send-->recv timeout-->disconnect*/
TEST_F(VdspAcoreRpmsgTest, test_exit8) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	while (1) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, mGlobalTimeOut));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	}
}

/*library api paired loop test: connect-->send timeout-->recv timeout-->disconnect*/
TEST_F(VdspAcoreRpmsgTest, test_exit9) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	while (1) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, RPMSG_SIZE, mGlobalTimeOut));
		sleep(sleep_time);
		EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, mGlobalTimeOut));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	}
}

/*abnormal exit test:
	thread:
	dcore0_rpmsg_op: vdsp->cpu
	dcore0_rpmsg_bpu: vdsp->cpu
*/
TEST_F(VdspAcoreRpmsgTest, test_abnormal_double_vdsp2cpu_multi_thread) {
	pthread_t *thread_id = NULL;
	RPMSGTestContext *ctx = NULL;
	void* retVal;
	struct timespec test_start_time, test_cur_time;
	int32_t thread_num = mGlobalThreadNum;
	int32_t run_time = mGlobalTestTime;
	int32_t sleep_time = mGlobalSleepTime;
	int32_t j;

	sleep(TEST_SLEEP3);
	ASSERT_EQ(thread_num, 2);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (RPMSGTestContext *)malloc(thread_num * sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, thread_num * sizeof(*ctx));

	ctx[0].server_name = core0_op_server_name;
	ctx[0].direction = 2;
	ctx[1].server_name = core0_bpu_server_name;
	ctx[1].direction = 2;

	for (j = 0; j < thread_num; j++) {
		pthread_create(&thread_id[j], NULL, (void* (*)(void*))tx_pthread_multi_server2, &ctx[j]);
	}

	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < run_time) {
		sleep(sleep_time);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	for (j = 0; j < thread_num; j++) {
		ctx[j].quit = 1;
	}

	for (j = 0; j < thread_num; j++) {
		pthread_join(thread_id[j], &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}

	for (j = 0; j < thread_num; j++) {
		ASSERT_EQ(ctx[j].result, 1);
	}

	free(ctx);
	free(thread_id);
}

/*library bnormal exit test: send and recv*/
TEST_F(VdspAcoreRpmsgTest, test_abnormal_tx_rx) {
	int32_t i = mGlobalTestTime;
	struct timespec test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_240B] = {"Acorerpmsgtest1#2"};
	char rx_data[TEST_DATA_240B] = {0};
	struct rpmsg_handle *test_hd = NULL;
	char test_data[TEST_DATA_240B] = {0};
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};

	sleep(TEST_SLEEP);
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 3000, &handle));
	EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(handle, tx_data, TEST_DATA_240B));
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_rpmsg_connect_server(HEART_SERVER_NAME, RPMSG_F_BLOCK, 3000, &test_hd));
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < (long)i) {
		EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B));
		EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B));
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B));
	EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B));
	EXPECT_EQ(strcmp(test_data, "stop"), 0);
	(void)hb_rpmsg_disconnect_server(test_hd);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_240B));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	(void)hb_rpmsg_disconnect_server(handle);
}

/*library bnormal exit test: connect and disconnect*/
TEST_F(VdspAcoreRpmsgTest, test_abnormal_connect_disconnect) {
	int32_t i = mGlobalTestTime;
	struct timespec test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;

	sleep(TEST_SLEEP);
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < (long)i) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 3000, &handle));
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
}

}  // namespace test
}  // namespace vdspMemoryManage
