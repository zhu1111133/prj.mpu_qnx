/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <time.h>
#include <sys/mman.h>
#include <pthread.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <gtest/gtest.h>
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
#include "hb_rpmsg_interface.h"
#include "include/common.h"

#define TAG "[LibIpcfHalFunctionTest]"

#define RPMSG_NAME_SIZE (32)

#define TEST_CHAN_NUM		(14)

#define TEST_CHAN_ID0		(0)
#define TEST_CHAN_ID1		(1)

#define TEST_CHAN_TX_SELF0	2
#define TEST_CHAN_RX_SELF0	1
#define TEST_CHAN_TX		0

#define DEBUG
#define TEST_DATA_LEN		(4096)
#define PERF_CPU2VDSP		(200000L)//ns, 200us
#define PERF_BIT_CNT		(3)
#define PERF_LOOP_CNT		(1 << PERF_BIT_CNT)
#define TIME_SEC_TO_NS		(1000000000L)//seconds convert to nanoseconds
#define test_err(fmt, ...)	printf("libipcfhal-test: %s() [%d] error :" fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define test_dbg(fmt, ...)	printf("libipcfhal-test: %s() [%d] info :" fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define test_dbg(fmt, ...)
#endif
#define TEST_256B_LEN		(256)
#define TEST_1KB_LEN		(1024)
#define TX_ID_IDX		(0u)
#define TX_ALLCNT_IDX		(4u)
#define TX_SUCCCNT_IDX		(8u)
#define TX_FAILCNT_IDX		(12u)
#define TEST_SLEEP		(1u)//s
#define TEST_SLEEP_1US		(1u)//us
#define TEST_SLEEP_10US		(10u)//us
#define TEST_SLEEP_100US	(100u)//us
#define TEST_SLEEP_500US	(500u)//us
#define TEST_SLEEP_1MS		(1000u)//us
#define TEST_SLEEP_2MS		(2000u)//us
#define TEST_SLEEP_10MS		(10000u)//us
#define TEST_SLEEP_100MS	(100000u)//us
#define TEST_SLEEP_5S		(5u)//s
#define TEST_SLEEP_10S		(10u)//s
#define HAL_TEST_INVAL		(-1)
#define HAL_TEST_DATA_ERR	(-2)
#define TEST_TIMEOUT_VAL	(5000)
#define TEST_STOP_TIME		(5000)
#define TEST_SCHED_PRIORITY	(50)
#define TEST_MB_TO_BYTE		(0x100000)
#define PERF_BANDWIDTH		(4llu)
#define CLOCKFD 3
#define FD_TO_CLOCKID(fd)	((clockid_t) ((((uint32_t) ~fd) << 3) | CLOCKFD))

struct rpmsg_handle {
	char server_name[RPMSG_NAME_SIZE];/**< server name*/
	int32_t fd;/** device fd*/
};

typedef struct RPMSGTestContext {
	char *server_name;
	int32_t start;		/*1: enable*/
	int32_t quit;		/*1: enable*/
	int32_t direction;	/*1: Acore->vdsp; 2: vdsp->Acore*/
	int32_t result;		/*thread result*/
} RPMSGTestContext;

static char core0_op_server_name[RPMSG_NAME_SIZE] = {"dcore0_rpmsg_op"};
ipcfhal_chan_t TEST_CH[TEST_CHAN_NUM];
const char *CH_NAME[TEST_CHAN_NUM] = {
	"cpu-vdsp-ins22ch0",
	"cpu-vdsp-ins23ch0",
	"cpu-vdsp-ins24ch0",
	"cpu-vdsp-ins25ch0",
	"cpu-vdsp-ins26ch0",
	"cpu-vdsp-ins27ch0",
	"cpu-vdsp-ins28ch0",
	"cpu-vdsp-ins22ch1",
	"cpu-vdsp-ins23ch1",
	"cpu-vdsp-ins24ch1",
	"cpu-vdsp-ins25ch1",
	"cpu-vdsp-ins26ch1",
	"cpu-vdsp-ins27ch1",
	"cpu-vdsp-ins28ch1",
};
const char *CFG_FILE = "/app/testcase/S05_VDSP/testsuite/ipcf_config.json";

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

class LibIpcfHalFunctionTest:public testing::Test {
protected:
static void SetUpTestCase() {
	int32_t status = 0;
	std::cout<<"Setup LibIpcfHalFunctionTest test case"<<std::endl;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
}

static void TearDownTestCase() {
	std::cout<<"Tear down LibIpcfHalFunctionTest test case"<<std::endl;

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:

};

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
struct th_arg_t {
	ipcfhal_chan_t ch;
	bool Is_Enable;
	uint32_t data_len;
	uint32_t sleep_time;
	int32_t result;
};

/******************************************************************************/
/*-----------------------------------assistant function-----------------------*/
/******************************************************************************/

int32_t rtc_gettime(struct timespec *ts)
{
	int32_t rtc_fd = 0;
	rtc_fd = open("/dev/hrtc0", O_RDWR);
	if (rtc_fd < 0) {
		return -1;
	}
	clock_gettime(FD_TO_CLOCKID(rtc_fd), ts);
	close(rtc_fd);

	return 0;
}

int32_t check_data(uint8_t *src, uint8_t *dst, uint32_t len)
{
	if (src == NULL || dst == NULL || len == 0u) {
		test_err("invalid param\n");
		return HAL_TEST_INVAL;
	}

	for (uint32_t i = 0; i < len; i++) {
		if (src[i] != dst[i]) {
			test_err("data no same, src%u[%u]<-->dst%u[%u]\n",
				i, src[i], i, dst[i]);
			return HAL_TEST_DATA_ERR;
		}
	}

	return 0;
}

static void *tx_pthread(void *argv)
{
	int32_t ret = 0;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint32_t tx_cnt = 0u;
	uint16_t crc_val = 0u;

	test_dbg("[Acore][PID %d : TID %ld]tx_pthread start\n", getpid(), gettid());
	while (pth_arg->Is_Enable == true) {
		tx_cnt++;
		tx_data[0] = (uint8_t)tx_cnt;
		crc_val = crc16(tx_data, pth_arg->data_len - 2u);
		tx_data[pth_arg->data_len - 2u] = (uint8_t)crc_val;
		tx_data[pth_arg->data_len - 1u] =  (uint8_t)(crc_val >> 8u);
		ret = hb_ipcfhal_send(tx_data, pth_arg->data_len, &pth_arg->ch);
		if (ret < 0) {
			test_err("[Acore][PID %d : TID %ld]tx_thread fail, ret = %d\n",
				getpid(), gettid(), ret);
			break;
		}
		usleep(pth_arg->sleep_time);
	}

	if (ret < 0) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	test_dbg("[Acore][PID %d : TID %ld]tx_pthread end, tx_result[%d] tx_allcnt[%u]\n",
		getpid(), gettid(), pth_arg->result, tx_cnt);

	return NULL;
}

static void *rx_pthread(void *argv)
{
	int32_t ret = 0;
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint32_t rx_cnt = 0u;
	uint16_t crc_val = 0u;
	uint32_t rc_fail_cnt = 0u;
	uint32_t crc_fail_cnt = 0u;
	int32_t timeout = TEST_TIMEOUT_VAL;

	test_dbg("[Acore][PID %d : TID %ld]rx_pthread start\n", getpid(), gettid());
	while (pth_arg->Is_Enable == true) {
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &pth_arg->ch);
		if (ret < 0 && ret != -IPCF_HAL_E_TIMEOUT) {
			test_err("[Acore][PID %d : TID %ld]rx_pthread fail, ret = %d\n",
				getpid(), gettid(), ret);
			break;
		} else if (ret == -IPCF_HAL_E_TIMEOUT) {
			test_dbg("[Acore][PID %d : TID %ld] notice: rx_pthread timeout occur\n",
				getpid(), gettid());
			ret = 0;
			continue;
		}

		rx_cnt++;
		if (rx_data[0] != (uint8_t)rx_cnt) {
			rc_fail_cnt++;
			test_err("[Acore][PID %d : TID %ld]rollcount fail, expect[%u] != actual[%u], cnt[%u]\n",
				getpid(), gettid(), (uint8_t)rx_cnt, rx_data[0], rc_fail_cnt);
		}

		crc_val = crc16(rx_data, ret - 2u);
		if ((rx_data[ret - 2u] != (uint8_t)crc_val) ||
			(rx_data[ret - 1u] != (uint8_t)(crc_val >> 8u))) {
			crc_fail_cnt++;
			test_err("[Acore][PID %d : TID %ld]crc_check fail, cnt[%u]\n",
			getpid(), gettid(), crc_fail_cnt);
		}
	}
	if (ret < 0 || rc_fail_cnt > 0u || crc_fail_cnt > 0u) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	test_dbg("[Acore][PID %d : TID %ld]rx_pthread end, rx_result[%d] rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n",
		getpid(), gettid(), pth_arg->result, rx_cnt, rc_fail_cnt, crc_fail_cnt);

	return NULL;
}

/******************************************************************************/
/*----------------------------------function testing-------------------------------*/
/******************************************************************************/
TEST_F(LibIpcfHalFunctionTest, test_ipcfhal_loopback_test)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#3"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = -1;

	//1. 通过rpmsg给VDSP发送信息，初始化VDSP侧通道
	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	//2. 初始化Acore这边的通道
	sleep(mGlobalSleepTime);
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX], &TEST_CH[TEST_CHAN_TX], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX]));

	//3. 回环发送
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX]));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_TX]));

	//4. 停止发送
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX]));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_TX]));

	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX]));

	//5. rpmsg检查测试结果
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp functin test: 256bytes*/
TEST_F(LibIpcfHalFunctionTest, test_func_cpu2vdsp_256b) {
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#3"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint32_t data_len = TEST_256B_LEN;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(mGlobalSleepTime);
	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_LE(0, snprintf((char *)tx_data, TEST_DATA_LEN, "%s", __func__));
	EXPECT_LE(0, hb_ipcfhal_send(tx_data, data_len, &chan_handle));
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, data_len, timeout, &chan_handle));
	EXPECT_EQ(0, check_data(tx_data, rx_data, data_len));
	sleep(mGlobalSleepTime);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &chan_handle));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));

	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp functin test: 1kbytes*/
TEST_F(LibIpcfHalFunctionTest, test_func_cpu2vdsp_1kb) {
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#3"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint32_t data_len = TEST_1KB_LEN;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(mGlobalSleepTime);
	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_LE(0, snprintf((char *)tx_data, TEST_DATA_LEN, "%s", __func__));
	EXPECT_LE(0, hb_ipcfhal_send(tx_data, data_len, &chan_handle));
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, data_len, timeout, &chan_handle));
	EXPECT_EQ(0, check_data(tx_data, rx_data, data_len));
	sleep(mGlobalSleepTime);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &chan_handle));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));

	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp functin test: register callback*/
TEST_F(LibIpcfHalFunctionTest, test_func_ipcfhal_callback)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#9"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};

	//1. 通过rpmsg给VDSP发送信息，初始化VDSP侧通道
	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	//2. 初始化Acore这边的通道
	sleep(mGlobalSleepTime);
	EXPECT_EQ(TEST_CHAN_ID0,
		hb_ipcfhal_getchan_byjson(CH_NAME[TEST_CHAN_TX], &TEST_CH[TEST_CHAN_TX], CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX]));
	EXPECT_EQ(0, hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX]));

	//3. 发送
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX]));

	EXPECT_EQ(0, hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX]));

	//5. rpmsg检查测试结果
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp performance test: register callback*/
TEST_F(LibIpcfHalFunctionTest, test_perf_cpu2vdsp_callback) {
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct timespec test_start_time, test_cur_time, test_mid_time;
	uint32_t i = mGlobalLoopTimes;
	uint32_t data_len = TEST_1KB_LEN;
	uint64_t min_ts = 0, max_ts = 0, avg_ts = 0;
	uint64_t tmp_ts = 0, mid_ts;
	uint32_t rx_cnt = 0;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(mGlobalSleepTime);

	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	while (i--) {
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		clock_gettime(CLOCK_MONOTONIC, &test_mid_time);
		EXPECT_LE(0,
			hb_ipcfhal_recv(
				rx_data,
				TEST_DATA_LEN,
				timeout,
				&chan_handle));
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		tmp_ts = (test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
			(test_cur_time.tv_nsec - test_start_time.tv_nsec);
		mid_ts = (test_mid_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
			(test_mid_time.tv_nsec - test_start_time.tv_nsec);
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

		if (tmp_ts > PERF_CPU2VDSP / 2) {
			test_dbg("[%09lu.%09lu] min_ts[%lu] max_ts[%lu] avg_ts[%lu] mid_ts[%lu] cur_ts[%lu]\n",
				test_cur_time.tv_sec, test_cur_time.tv_nsec,
				min_ts, max_ts, avg_ts, mid_ts, tmp_ts);
		}

		usleep(10000u);
	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &chan_handle));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	sleep(mGlobalSleepTime);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
		test_cur_time.tv_sec, test_cur_time.tv_nsec,
		min_ts, max_ts, avg_ts);
	EXPECT_GT(PERF_CPU2VDSP, (const long int)max_ts);
}

/*cpu & vdsp bandwidth: register callback*/
TEST_F(LibIpcfHalFunctionTest, test_perf_cpu2vdsp_callback_bandwidth) {
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint32_t i = mGlobalTestTime;
	uint32_t data_len = mGlobalLength;
	uint32_t rx_cnt = 0;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};
	uint64_t bandwidth = 0llu;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(mGlobalSleepTime);

	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	clock_gettime(CLOCK_REALTIME, &test_start_time);
	clock_gettime(CLOCK_REALTIME, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < (long)i) {
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
			rx_data,
			TEST_DATA_LEN,
			timeout,
			&chan_handle));
		rx_cnt++;
		clock_gettime(CLOCK_REALTIME, &test_cur_time);
	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &chan_handle));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	bandwidth = (uint64_t)data_len * (uint64_t)rx_cnt * 2llu / (uint64_t)i / TEST_MB_TO_BYTE;
	test_dbg("bandwidth[%luMB/S]time[%us] count[%u] buf_size[%dBytes]\n",
		bandwidth, i, rx_cnt, data_len);
	EXPECT_LE(PERF_BANDWIDTH, bandwidth);
}

/*library cpu to vdsp reliability test: multithreaded two-chan, register callback*/
TEST_F(LibIpcfHalFunctionTest, test_rely_cpu2vdsp_multh_chan2_callback_24h) {
	struct rpmsg_handle *handle = NULL;
	//#11--第11个case  #1--通道1  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#11#1#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0, tx_arg1;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	EXPECT_EQ(0,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins22ch0",
		&tx_arg0.ch,
		CFG_FILE));
	EXPECT_EQ(0,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins23ch0",
		&tx_arg1.ch,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg1.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg1.ch));
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg1.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg1.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg1.Is_Enable = true;
	tx_arg0.result = 0;
	tx_arg1.result = 0;
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	EXPECT_EQ(0, pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg1));//recv by tx_arg1.ch
	usleep(TEST_SLEEP_100MS);
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg1));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable && tx_arg1.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	EXPECT_EQ(0, tx_arg0.result);
	EXPECT_EQ(0, tx_arg1.result);
	pthread_detach(tid_tx0);
	pthread_detach(tid_tx1);
	pthread_detach(tid_rx0);
	pthread_detach(tid_rx1);
	sleep(mGlobalSleepTime);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg1.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg1.ch));

	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg1.ch));

	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp reliability test: multiprocess two-ins&chan, register callabck*/
TEST_F(LibIpcfHalFunctionTest, test_rely_cpu2vdsp_mulps_ins2chan2_callback_24h) {
	struct rpmsg_handle *handle = NULL;
	//#11--第11个case  #1--通道1  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#11#1#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	pid_t ps_pid;
	struct th_arg_t tx_arg0;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	ps_pid = fork();
	ASSERT_TRUE(ps_pid >= 0);
	if (ps_pid > 0) {
		EXPECT_EQ(0,
			hb_ipcfhal_getchan_byjson(
			"cpu-vdsp-ins22ch0",
			&tx_arg0.ch,
			CFG_FILE));
	} else {
		EXPECT_EQ(0,
			hb_ipcfhal_getchan_byjson(
			"cpu-vdsp-ins23ch0",
			&tx_arg0.ch,
			CFG_FILE));
	}

	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	sleep(TEST_SLEEP);
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	usleep(TEST_SLEEP_100MS);
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	tx_arg0.Is_Enable = false;
	EXPECT_EQ(0, tx_arg0.result);
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_rx0);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	if (ps_pid > 0) {
		EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	} else {
		sleep(TEST_SLEEP_5S);
	}

	if (ps_pid > 0) {
		wait(NULL);
		test_dbg("child process[%d] exit\n", ps_pid);
	} else {
		test_dbg("child process[%d] exiting\n", ps_pid);
		exit(0);
	}
}

/*library cpu to vdsp reliability test: multithreaded one-ins-two-chan, register callabck*/
TEST_F(LibIpcfHalFunctionTest, test_rely_cpu2vdsp_multh_ins1chan2_callback_24h) {
	struct rpmsg_handle *handle = NULL;
	//#8--第8个case  #1--通道1  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#12#1#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0, tx_arg1;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	EXPECT_EQ(1,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins24ch1",
		&tx_arg0.ch,
		CFG_FILE));
	EXPECT_EQ(2,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins24ch2",
		&tx_arg1.ch,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg1.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg1.ch));
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg1.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg1.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg1.Is_Enable = true;
	tx_arg0.result = 0;
	tx_arg1.result = 0;
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	EXPECT_EQ(0, pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg1));//recv by tx_arg1.ch
	usleep(TEST_SLEEP_100MS);
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg1));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable && tx_arg1.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	EXPECT_EQ(0, tx_arg0.result);
	EXPECT_EQ(0, tx_arg1.result);
	pthread_detach(tid_tx0);
	pthread_detach(tid_tx1);
	pthread_detach(tid_rx0);
	pthread_detach(tid_rx1);
	sleep(mGlobalSleepTime);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg1.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg1.ch));

	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg1.ch));

	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/******************************************************************************/
/*******************************multi thread/process***************************/
/******************************************************************************/
/*cpu&vdsp 延时测试，连续发8包，取均值*/
/*library cpu to vdsp performance test: 256bytes*/
TEST_F(LibIpcfHalFunctionTest, test_perf_cpu2vdsp_256b) {
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#7#0"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint32_t i = mGlobalLoopTimes;
	uint32_t data_len = mGlobalLength;
	uint64_t min_ts = 0, max_ts = 0, avg_ts = 0;
	uint64_t tmp_ts = 0;
	uint64_t sum_ts = 0;
	uint32_t rx_cnt = 0;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(mGlobalSleepTime);

	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	while (i--) {
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
				rx_data,
				TEST_DATA_LEN,
				timeout,
				&chan_handle));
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
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &chan_handle));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	sleep(mGlobalSleepTime);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
		test_cur_time.tv_sec, test_cur_time.tv_nsec,
		min_ts, max_ts, avg_ts);
	EXPECT_GT(PERF_CPU2VDSP, (const long int)max_ts);
}

/*library cpu to vdsp performance test: 1kb*/
TEST_F(LibIpcfHalFunctionTest, test_perf_cpu2vdsp_1kb) {
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#3"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint32_t i = mGlobalLoopTimes;
	uint32_t data_len = TEST_1KB_LEN;
	uint64_t min_ts = 0, max_ts = 0, avg_ts = 0;
	uint64_t tmp_ts = 0;
	uint32_t rx_cnt = 0;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(mGlobalSleepTime);

	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	while (i--) {
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
				rx_data,
				TEST_DATA_LEN,
				timeout,
				&chan_handle));
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		tmp_ts = (test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
			(test_cur_time.tv_nsec - test_start_time.tv_nsec);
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
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
			test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
				test_cur_time.tv_sec, test_cur_time.tv_nsec,
				min_ts, max_ts, avg_ts);
		}

		usleep(10000u);
	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &chan_handle));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	sleep(mGlobalSleepTime);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
		test_cur_time.tv_sec, test_cur_time.tv_nsec,
		min_ts, max_ts, avg_ts);
	EXPECT_GT(PERF_CPU2VDSP, (const long int)max_ts);
}

/*cpu & vdsp bandwidth*/
TEST_F(LibIpcfHalFunctionTest, test_perf_cpu2vdsp_bandwidth) {
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#7#0"};//#0 no rtc timestamp
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint32_t i = mGlobalTestTime;
	uint32_t data_len = mGlobalLength;
	uint32_t rx_cnt = 0;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};
	uint64_t bandwidth = 0llu;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(mGlobalSleepTime);

	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	clock_gettime(CLOCK_REALTIME, &test_start_time);
	clock_gettime(CLOCK_REALTIME, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < (long)i) {
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
			rx_data,
			TEST_DATA_LEN,
			timeout,
			&chan_handle));
		rx_cnt++;
		clock_gettime(CLOCK_REALTIME, &test_cur_time);
	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &chan_handle));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	bandwidth = (uint64_t)data_len * (uint64_t)rx_cnt * 2llu / (uint64_t)i / TEST_MB_TO_BYTE;
	test_dbg("bandwidth[%luMB/S]time[%us] count[%u] buf_size[%dBytes]\n",
		bandwidth, i, rx_cnt, data_len);
	EXPECT_LE(PERF_BANDWIDTH, bandwidth);
}

/*cpu & vdsp: cpu-->vdsp*/
TEST_F(LibIpcfHalFunctionTest, test_perf_cpu2vdsp_send) {
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#7#1"};//#1 rtc timestamp
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct timespec test_start_time;
	uint32_t i = mGlobalLoopTimes;
	uint32_t data_len = mGlobalLength;
	uint64_t min_ts = 0, max_ts = 0, avg_ts = 0;
	uint64_t tmp_ts = 0;
	uint32_t rx_cnt = 0;
	uint32_t rtc_sec, rtc_usec;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(mGlobalSleepTime);

	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	while (i--) {
		if (rtc_gettime(&test_start_time) < 0) {
			test_start_time.tv_sec = 0llu;
			test_start_time.tv_nsec = 0lu;
		}
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
			rx_data,
			TEST_DATA_LEN,
			timeout,
			&chan_handle));
		memcpy((uint8_t *)&rtc_sec, rx_data, sizeof(uint32_t));
		memcpy((uint8_t *)&rtc_usec, rx_data + sizeof(uint32_t), sizeof(uint32_t));
		tmp_ts = ((uint64_t)rtc_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
			((uint64_t)rtc_usec - test_start_time.tv_nsec / 1000lu) * 1000lu;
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
			clock_gettime(CLOCK_MONOTONIC, &test_start_time);
			test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
				test_start_time.tv_sec, test_start_time.tv_nsec,
				min_ts, max_ts, avg_ts);
		}

		usleep(10000u);
	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &chan_handle));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	sleep(mGlobalSleepTime);
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
		test_start_time.tv_sec, test_start_time.tv_nsec,
		min_ts, max_ts, avg_ts);
	EXPECT_GT(PERF_CPU2VDSP/2, (const long int)max_ts);
}

/*cpu & vdsp: vdsp-->cpu*/
TEST_F(LibIpcfHalFunctionTest, test_perf_cpu2vdsp_recv) {
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#7#1"};//#1 no rtc timestamp
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct timespec test_start_time;
	uint32_t i = mGlobalLoopTimes;
	uint32_t data_len = mGlobalLength;
	uint64_t min_ts = 0, max_ts = 0, avg_ts = 0;
	uint64_t tmp_ts = 0;
	uint32_t rx_cnt = 0;
	uint32_t rtc_sec, rtc_usec;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(mGlobalSleepTime);

	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	while (i--) {
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
			rx_data,
			TEST_DATA_LEN,
			timeout,
			&chan_handle));
		if (rtc_gettime(&test_start_time) < 0) {
			test_start_time.tv_sec = 0llu;
			test_start_time.tv_nsec = 0lu;
		}
		memcpy((uint8_t *)&rtc_sec, rx_data, sizeof(uint32_t));
		memcpy((uint8_t *)&rtc_usec, rx_data + sizeof(uint32_t), sizeof(uint32_t));
		tmp_ts = (test_start_time.tv_sec - (uint64_t)rtc_sec) * TIME_SEC_TO_NS +
			(test_start_time.tv_nsec / 1000lu - (uint64_t)rtc_usec) * 1000lu;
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
			clock_gettime(CLOCK_MONOTONIC, &test_start_time);
			test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
				test_start_time.tv_sec, test_start_time.tv_nsec,
				min_ts, max_ts, avg_ts);
		}

		usleep(10000u);
	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &chan_handle));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	sleep(mGlobalSleepTime);
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
		test_start_time.tv_sec, test_start_time.tv_nsec,
		min_ts, max_ts, avg_ts);
	EXPECT_GT(PERF_CPU2VDSP/2, (const long int)max_ts);
}

/*library cpu to vdsp reliability test: multithreaded one-chan*/
TEST_F(LibIpcfHalFunctionTest, test_rely_cpu2vdsp_multh_chan1_24h) {
	struct rpmsg_handle *handle = NULL;
	//#4--第四个case  #0--通道0  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#4#0#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t chan_id = TEST_CHAN_ID0;
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(mGlobalSleepTime);

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins22ch0",
		&tx_arg0.ch,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	sleep(TEST_SLEEP);
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0
	EXPECT_EQ(0, pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	EXPECT_TRUE(tx_arg0.Is_Enable);
	tx_arg0.Is_Enable = false;
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_tx1);
	pthread_detach(tid_rx0);
	pthread_detach(tid_rx1);
	sleep(mGlobalSleepTime);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));

	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp reliability test: multithreaded two-chan*/
TEST_F(LibIpcfHalFunctionTest, test_rely_cpu2vdsp_multh_chan2_24h) {
	struct rpmsg_handle *handle = NULL;
	//#5--第五个case  #1--通道1  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#5#1#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0, tx_arg1;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	EXPECT_EQ(0,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins22ch0",
		&tx_arg0.ch,
		CFG_FILE));
	EXPECT_EQ(0,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins23ch0",
		&tx_arg1.ch,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg1.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg1.ch));
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg1.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg1.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg1.Is_Enable = true;
	tx_arg0.result = 0;
	tx_arg1.result = 0;
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	EXPECT_EQ(0, pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg1));//recv by tx_arg1.ch
	usleep(TEST_SLEEP_100MS);
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg1));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable && tx_arg1.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	EXPECT_EQ(0, tx_arg0.result);
	EXPECT_EQ(0, tx_arg1.result);
	pthread_detach(tid_tx0);
	pthread_detach(tid_tx1);
	pthread_detach(tid_rx0);
	pthread_detach(tid_rx1);
	sleep(mGlobalSleepTime);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg1.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg1.ch));

	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg1.ch));

	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp reliability test: multiprocess two-ins&chan, 10ms*/
TEST_F(LibIpcfHalFunctionTest, test_rely_cpu2vdsp_mulps_ins2chan2_10ms_24h) {
	struct rpmsg_handle *handle = NULL;
	//#5--第五个case  #1--通道1  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#5#1#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	pid_t ps_pid;
	struct th_arg_t tx_arg0;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	ps_pid = fork();
	ASSERT_TRUE(ps_pid >= 0);
	if (ps_pid > 0) {
		EXPECT_EQ(0,
			hb_ipcfhal_getchan_byjson(
			"cpu-vdsp-ins22ch0",
			&tx_arg0.ch,
			CFG_FILE));
	} else {
		EXPECT_EQ(0,
			hb_ipcfhal_getchan_byjson(
			"cpu-vdsp-ins23ch0",
			&tx_arg0.ch,
			CFG_FILE));
	}

	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	sleep(TEST_SLEEP);
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	usleep(TEST_SLEEP_100MS);
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	tx_arg0.Is_Enable = false;
	EXPECT_EQ(0, tx_arg0.result);
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_rx0);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	if (ps_pid > 0) {
		EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	} else {
		sleep(TEST_SLEEP_5S);
	}

	if (ps_pid > 0) {
		wait(NULL);
		test_dbg("child process[%d] exit\n", ps_pid);
	} else {
		test_dbg("child process[%d] exiting\n", ps_pid);
		exit(0);
	}
}

/*library cpu to vdsp reliability test: multithreaded one-chan*/
TEST_F(LibIpcfHalFunctionTest, test_rely_cpu2vdsp_multh_func_24h) {
	struct rpmsg_handle *handle = NULL;
	//#6--第六个case  #0--通道0  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#6#0#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	EXPECT_EQ(0,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins22ch0",
		&tx_arg0.ch,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	usleep(TEST_SLEEP_100MS);
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	tx_arg0.Is_Enable = false;
	EXPECT_EQ(0, tx_arg0.result);
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_rx0);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp reliability test: multithreaded one-ins-two-chan*/
TEST_F(LibIpcfHalFunctionTest, test_rely_cpu2vdsp_multh_ins1chan2_24h) {
	struct rpmsg_handle *handle = NULL;
	//#8--第8个case  #1--通道1  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#8#1#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0, tx_arg1;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	EXPECT_EQ(1,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins24ch1",
		&tx_arg0.ch,
		CFG_FILE));
	EXPECT_EQ(2,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins24ch2",
		&tx_arg1.ch,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg1.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg1.ch));
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg1.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg1.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg1.Is_Enable = true;
	tx_arg0.result = 0;
	tx_arg1.result = 0;
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	EXPECT_EQ(0, pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg1));//recv by tx_arg1.ch
	usleep(TEST_SLEEP_100MS);
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg1));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable && tx_arg1.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	EXPECT_EQ(0, tx_arg0.result);
	EXPECT_EQ(0, tx_arg1.result);
	pthread_detach(tid_tx0);
	pthread_detach(tid_tx1);
	pthread_detach(tid_rx0);
	pthread_detach(tid_rx1);
	sleep(mGlobalSleepTime);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg1.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg1.ch));

	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg1.ch));

	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp reliability test: multiprocess one-ins-two-chan*/
TEST_F(LibIpcfHalFunctionTest, test_rely_cpu2vdsp_mulps_ins1chan2_24h) {
	struct rpmsg_handle *handle = NULL;
	//#8--第8个case  #1--通道1  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#8#1#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	pid_t ps_pid;
	struct th_arg_t tx_arg0;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	ps_pid = fork();
	ASSERT_TRUE(ps_pid >= 0);
	if (ps_pid > 0) {
		EXPECT_EQ(1,
			hb_ipcfhal_getchan_byjson(
			"cpu-vdsp-ins24ch1",
			&tx_arg0.ch,
			CFG_FILE));
	} else {
		EXPECT_EQ(2,
			hb_ipcfhal_getchan_byjson(
			"cpu-vdsp-ins24ch2",
			&tx_arg0.ch,
			CFG_FILE));
	}

	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	sleep(TEST_SLEEP);
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	usleep(TEST_SLEEP_100MS);
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	tx_arg0.Is_Enable = false;
	EXPECT_EQ(0, tx_arg0.result);
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_rx0);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	if (ps_pid > 0) {
		EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	} else {
		sleep(TEST_SLEEP_5S);
	}

	if (ps_pid > 0) {
		wait(NULL);
		test_dbg("child process[%d] exit\n", ps_pid);
	} else {
		test_dbg("child process[%d] exiting\n", ps_pid);
		exit(0);
	}
}

/*library cpu to vdsp reliability test: multithreaded one-chan[J6AITC-3694]*/
TEST_F(LibIpcfHalFunctionTest, test_rely_cpu2vdsp_ins1ch1_24h_j6aitc_3694) {
	struct rpmsg_handle *handle = NULL;
	//#6--第六个case  #0--通道0  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#6#0#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0;
	uint64_t tmp_ts = 0lu;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	EXPECT_EQ(0,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins22ch0",
		&tx_arg0.ch,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	tx_arg0.sleep_time = TEST_SLEEP_10US;
	tx_arg0.data_len = mGlobalLength;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	usleep(TEST_SLEEP_100MS);
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	tmp_ts = (test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
			(test_cur_time.tv_nsec - test_start_time.tv_nsec);
	while ((tmp_ts < 300000lu) &&
		tx_arg0.Is_Enable) {
		usleep(TEST_SLEEP_1US);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		tmp_ts = (test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
			(test_cur_time.tv_nsec - test_start_time.tv_nsec);
	}
	tx_arg0.Is_Enable = false;
	EXPECT_EQ(0, tx_arg0.result);
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_rx0);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}
/******************************************************************************/
/**********************************death testing*******************************/
/******************************************************************************/

/******************************************************************************/
/**********************************exit testing********************************/
/******************************************************************************/

/*library cpu to vdsp abnormal exit test: multithreaded one-chan*/
TEST_F(LibIpcfHalFunctionTest, test_abnormal_cpu2vdsp_multh_func_24h) {
	struct rpmsg_handle *handle = NULL;
	//#6--第六个case  #0--通道0  #1--1kbytes  #10--10ms
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#6#0#1#10"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0;

	sleep(mGlobalSleepTime);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	EXPECT_EQ(0,
		hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins22ch0",
		&tx_arg0.ch,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg0.result = 0;
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	usleep(TEST_SLEEP_100MS);
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	tx_arg0.Is_Enable = false;
	EXPECT_EQ(0, tx_arg0.result);
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_rx0);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp abnormal exit test: send and recv*/
TEST_F(LibIpcfHalFunctionTest, test_abnormal_cpu2vdsp_tx_rx) {
	struct rpmsg_handle *handle = NULL;
	char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#7#0"};//#0 no rtc timestamp
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint32_t i = mGlobalTestTime;
	uint32_t data_len = mGlobalLength;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};

	sleep(TEST_SLEEP);
	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, rpmsg_tx_data, RPMSG_SIZE));
	sleep(TEST_SLEEP);

	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	clock_gettime(CLOCK_REALTIME, &test_start_time);
	clock_gettime(CLOCK_REALTIME, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < (long)i) {
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
			rx_data,
			TEST_DATA_LEN,
			timeout,
			&chan_handle));
		clock_gettime(CLOCK_REALTIME, &test_cur_time);
	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &chan_handle));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rpmsg_rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rpmsg_rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library cpu to vdsp abnormal exit test: init->config->deinit*/
TEST_F(LibIpcfHalFunctionTest, test_abnormal_init_deinit) {
	int32_t chan_id = 0;
	const char *chan_name = "cpu-vdsp-ins22ch0";
	ipcfhal_chan_t chan_handle;
	struct timespec test_start_time, test_cur_time;
	uint32_t i = mGlobalTestTime;

	clock_gettime(CLOCK_REALTIME, &test_start_time);
	clock_gettime(CLOCK_REALTIME, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < (long)i) {
		EXPECT_EQ(chan_id,
			hb_ipcfhal_getchan_byjson(
			chan_name,
			&chan_handle,
			CFG_FILE));
		EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
		EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
		EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
		clock_gettime(CLOCK_REALTIME, &test_cur_time);
	}
}
