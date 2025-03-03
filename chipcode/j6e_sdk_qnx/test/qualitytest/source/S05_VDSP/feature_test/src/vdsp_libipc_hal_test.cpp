#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <time.h>
// // #include <sys/mman.h>
// // #include <sys/syscall.h>
#include <pthread.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <gtest/gtest.h>
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
#include "hb_rpmsg_interface.h"
#include "../include/common.h"
#include "hb_crypto.h"
// #define gettid() syscall(SYS_gettid)
#define TAG "[LibIpcfHalFunctionTest]"
#define RPMSG_NAME_SIZE (32)
#define TEST_CHAN_NUM		(30)
#define TEST_CHAN_ID0		(0)
#define TEST_CHAN_ID1		(1)
#define TEST_CHAN_TX_SELF0	2
#define TEST_CHAN_RX_SELF0	1
#define TEST_CHAN_TX		0
#define TEST_DATA_LEN		(4096)
#define PERF_CPU2VDSP		(100000L)//ns, 100us
#define PERF_BIT_CNT		(3)
#define PERF_LOOP_CNT		(1 << PERF_BIT_CNT)
#define TIME_SEC_TO_NS		(1000000000L)//seconds convert to nanoseconds
#define test_err_vdsp(fmt, ...)	printf("libipcfhal-test: %s() [%d] error :" fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define test_dbg_vdsp(fmt, ...)	printf("libipcfhal-test: %s() [%d] info :" fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define test_dbg_vdsp(fmt, ...)
#endif
#define TEST_256B_LEN		(256)
#define TEST_1KB_LEN		(4096)
#define TEST_1GB_LEN		(1024*10)  //待检查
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

// extern int hb_get_hwrng(void *buf, size_t len);

int32_t mGlobalSleepTime = 1;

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
// static char core0_op_server_name[RPMSG_NAME_SIZE] = {"dcore0_rpmsg_op"};
ipcfhal_chan_t TEST_CH[TEST_CHAN_NUM];
const char *CH_NAME[TEST_CHAN_NUM] = {
	"cpu-vdsp-ins22ch0",
	"cpu-vdsp-ins23ch0",
	"cpu-vdsp-ins24ch0",
	"cpu-vdsp-ins22ch1",
	"cpu-vdsp-ins23ch1",
	"cpu-vdsp-ins24ch1",
	"cpu-vdsp-ins22ch2",
	"cpu-vdsp-ins23ch2",
	"cpu-vdsp-ins24ch2",
	"cpu-vdsp-ins22ch3",
	"cpu-vdsp-ins23ch3",
	"cpu-vdsp-ins24ch3",
	"cpu-vdsp-ins22ch4",
	"cpu-vdsp-ins23ch4",
	"cpu-vdsp-ins24ch4",
	"cpu-vdsp-ins22ch5",
	"cpu-vdsp-ins23ch5",
	"cpu-vdsp-ins24ch5",
	"cpu-vdsp-ins22ch6",
	"cpu-vdsp-ins23ch6",
	"cpu-vdsp-ins24ch6",
	"cpu-vdsp-ins22ch7",
	"cpu-vdsp-ins23ch7",
	"cpu-vdsp-ins24ch7",
};
// const char *CFG_FILE = "/map/vdsp_model/ipcf_config.json";
extern char CFG_FILE[256];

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
// int32_t rtc_gettime(struct timespec *ts)
// {
// 	int32_t rtc_fd = 0;
// 	rtc_fd = open("/dev/hrtc0", O_RDWR);
// 	if (rtc_fd < 0) {
// 		return -1;
// 	}
// 	clock_gettime(FD_TO_CLOCKID(rtc_fd), ts);
// 	close(rtc_fd);

// 	return 0;
// }

int32_t check_data(uint8_t *src, uint8_t *dst, uint32_t len)
{
	if (src == NULL || dst == NULL || len == 0u) {
		test_err_vdsp("invalid param\n");
		return HAL_TEST_INVAL;
	}

	for (uint32_t i = 0; i < len; i++) {
		if (src[i] != dst[i]) {
			test_err_vdsp("data no same, src%u[%u]<-->dst%u[%u]\n",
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
	pth_arg->result = 0;

	test_dbg_vdsp("[Acore][PID %d : TID %ld]tx_pthread start\n", getpid(), gettid());
	while (pth_arg->Is_Enable == true) {
		tx_cnt++;
		tx_data[0] = (uint8_t)tx_cnt;
		crc_val = crc16(tx_data, pth_arg->data_len - 2u);
		tx_data[pth_arg->data_len - 2u] = (uint8_t)crc_val;
		tx_data[pth_arg->data_len - 1u] =  (uint8_t)(crc_val >> 8u);
		ret = hb_ipcfhal_send(tx_data, pth_arg->data_len, &pth_arg->ch);
		if (ret < 0) {
			test_err_vdsp("[Acore][PID %d : TID %ld]tx_thread fail, ret = %d\n",
				getpid(), gettid(), ret);
			break;
		}
		usleep(pth_arg->sleep_time);
	}

	if (ret < 0) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	test_dbg_vdsp("[Acore][PID %d : TID %ld]tx_pthread end, tx_result[%d] tx_allcnt[%u]\n",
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
	pth_arg->result = 0;

	test_dbg_vdsp("[Acore][PID %d : TID %ld]rx_pthread start\n", getpid(), gettid());
	while (pth_arg->Is_Enable == true) {
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &pth_arg->ch);
		if (ret < 0 && ret != -IPCF_HAL_E_TIMEOUT) {
			test_err_vdsp("[Acore][PID %d : TID %ld]rx_pthread fail, ret = %d\n",
				getpid(), gettid(), ret);
			break;
		} else if (ret == -IPCF_HAL_E_TIMEOUT) {
			test_dbg_vdsp("[Acore][PID %d : TID %ld] notice: rx_pthread timeout occur\n",
				getpid(), gettid());
			ret = 0;
			continue;
		}

		rx_cnt++;
		// if (rx_data[0] != (uint8_t)rx_cnt) {
		// 	rc_fail_cnt++;
		// 	test_err_vdsp("[Acore][PID %d : TID %ld]rollcount fail, expect[%u] != actual[%u], cnt[%u]\n",
		// 		getpid(), gettid(), (uint8_t)rx_cnt, rx_data[0], rc_fail_cnt);
		// }

		crc_val = crc16(rx_data, ret - 2u);
		if ((rx_data[ret - 2u] != (uint8_t)crc_val) ||
			(rx_data[ret - 1u] != (uint8_t)(crc_val >> 8u))) {
			crc_fail_cnt++;
			test_err_vdsp("[Acore][PID %d : TID %ld]crc_check fail, cnt[%u]\n",
			getpid(), gettid(), crc_fail_cnt);
		}
	}
	if (ret < 0 || rc_fail_cnt > 0u || crc_fail_cnt > 0u) {
		pth_arg->result = -1;
	}
	pth_arg->Is_Enable = false;
	test_dbg_vdsp("[Acore][PID %d : TID %ld]rx_pthread end, rx_result[%d] rx_allcnt[%u] rc_failcnt[%u] crc_failcnt[%u]\n",
		getpid(), gettid(), pth_arg->result, rx_cnt, rc_fail_cnt, crc_fail_cnt);

	return NULL;
}
/******************************************************************************/
/*----------------------------------function testing-------------------------------*/
/******************************************************************************/
int test_ipcfhal_loopback_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t flag_link_loop = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_loopback_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_loopback_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_loopback_test_2") == 0) testcase = 2;
	else if  (strcmp(message, "test_ipcfhal_loopback_test_acore_link_loop") == 0) 
	{
		testcase = 0;
		flag_link_loop = 1;
	}
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

    while (flag_link_loop == 1)
	{
		memset(tx_data, 0, TEST_DATA_LEN);
		memcpy(tx_data, "start", sizeof("start"));
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
		memset(rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_loopback_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_loopback_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_loopback_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_mixdata_normal_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_small[1] = {0};
	uint8_t rx_data_small[1] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_normal_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_normal_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_normal_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

        memset(tx_data_small, 0, 1);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_small[i] = 'A' + random_ascii;
            } else {
                tx_data_small[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_small);
        ret = hb_ipcfhal_send(tx_data_small, 1, &TEST_CH[testcase]);
        memset(rx_data_small, 0, 1);
        ret = hb_ipcfhal_recv(rx_data_small, 1, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_normal_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_normal_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_normal_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_mixdata_only1bit_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_small[1] = {0};
	uint8_t rx_data_small[1] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_only1bit_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_only1bit_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_only1bit_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data_small, 0, 1);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_small[i] = 'A' + random_ascii;
            } else {
                tx_data_small[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_small);
        ret = hb_ipcfhal_send(tx_data_small, 1, &TEST_CH[testcase]);
        memset(rx_data_small, 0, 1);
        ret = hb_ipcfhal_recv(rx_data_small, 1, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1bit_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1bit_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1bit_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_mixdata_only1k_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_only1k_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_only1k_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_only1k_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1k_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1k_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1k_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}


int test_ipcfhal_randomdata_and_randomlength_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	// uint8_t msg_random[TEST_DATA_LEN] = {0};
	// uint8_t length_random = 0;
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;
	int32_t testcase_link = 0;
	// memset(msg_random, 0, TEST_DATA_LEN);
	// ret = hb_get_hwrng(msg_random, TEST_DATA_LEN);
	// for (int i = 0; i < TEST_DATA_LEN; i++) {
    //     printf("msg_random = %02x\n", msg_random[i]);
    // }
	// length_random = msg_random[0];
	// printf("length_random = %d\n", length_random);

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_randomdata_and_randomlength_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_randomdata_and_randomlength_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_randomdata_and_randomlength_test_2") == 0) testcase = 2;
	else if  (strcmp(message, "test_ipcfhal_randomdata_and_randomlength_test_link") == 0) testcase_link = -1;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

    if ( testcase_link != -1)
	{
		for (int j = 0; j < 10; j++) {
			// memset(tx_data, 0, TEST_DATA_LEN);
			// ret = hb_get_hwrng(tx_data, TEST_DATA_LEN);
			// for (int i = 0; i < TEST_DATA_LEN; i++) {
			//     printf("tx_data = %02x\n", tx_data[i]);
			// }
			memset(tx_data, 0, TEST_DATA_LEN);
			for (int i = 0; i < TEST_DATA_LEN; i++) {
				int random_ascii = rand() % 52;
				if (random_ascii < 26) {
					tx_data[i] = 'A' + random_ascii;
				} else {
					tx_data[i] = 'a' + (random_ascii - 26);
				}
			}
			ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
			memset(rx_data, 0, TEST_DATA_LEN);
			ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);
		}
	}
	else
	{
		while(1)
		{
			memset(tx_data, 0, TEST_DATA_LEN);
			for (int i = 0; i < TEST_DATA_LEN; i++) {
				int random_ascii = rand() % 52;
				if (random_ascii < 26) {
					tx_data[i] = 'A' + random_ascii;
				} else {
					tx_data[i] = 'a' + (random_ascii - 26);
				}
			}
			ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
			memset(rx_data, 0, TEST_DATA_LEN);
			ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);
		}
	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_randomdata_and_randomlength_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_randomdata_and_randomlength_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_randomdata_and_randomlength_test_2");
	else if (testcase == -1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_randomdata_and_randomlength_test_link");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return ret;
}

int test_ipcfhal_mixdata_randomdata_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_randomdata_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_randomdata_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_randomdata_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
		for (int i = 0; i < TEST_DATA_LEN; i++) {
			int random_ascii = rand() % 52;
			if (random_ascii < 26) {
				tx_data[i] = 'A' + random_ascii;
			} else {
				tx_data[i] = 'a' + (random_ascii - 26);
			}
		}
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_randomdata_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_randomdata_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_randomdata_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return ret;
}

int test_ipcfhal_mixdata_error1_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_small[1] = {0};
	uint8_t rx_data_small[1] = {0};
	int32_t timeout = 2;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_error1_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_error1_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_error1_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

        // memset(tx_data_small, 0, 1);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_small[i] = 'A' + random_ascii;
            } else {
                tx_data_small[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_small);
        ret = hb_ipcfhal_send(tx_data_small, 1, &TEST_CH[testcase]);
        memset(rx_data_small, 0, 1);
        ret = hb_ipcfhal_recv(rx_data_small, 1, timeout, &TEST_CH[testcase]);
    }
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);
	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error1_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error1_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error1_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_mixdata_error2_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_big[TEST_1GB_LEN] = {0};
	uint8_t rx_data_big[TEST_1GB_LEN] = {0};
	int32_t timeout = 2;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_error2_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_error2_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_error2_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

        memset(tx_data_big, 0, TEST_1GB_LEN);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_big[i] = 'A' + random_ascii;
            } else {
                tx_data_big[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_big);
        ret = hb_ipcfhal_send(tx_data_big, TEST_1GB_LEN, &TEST_CH[testcase]);
		if (ret < 0) {
        	printf("hb_ipcfhal_send fail\n");
			ret = hb_rpmsg_disconnect_server(handle);
        	return 0;
    	}
        memset(rx_data_big, 0, TEST_1GB_LEN);
        ret = hb_ipcfhal_recv(rx_data_big, TEST_1GB_LEN, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error2_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error2_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error2_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_rxtx_error_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_small[1] = {0};
	uint8_t rx_data_small[1] = {0};
	int32_t timeout = 2;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_rxtx_error_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_rxtx_error_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_rxtx_error_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);     //send 1024 recv 1
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

        memset(tx_data_small, 0, 1);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_small[i] = 'A' + random_ascii;
            } else {
                tx_data_small[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_small);
        ret = hb_ipcfhal_send(tx_data_small, 1, &TEST_CH[testcase]);      //send 1 recv 1024
        memset(rx_data_small, 0, 1);
        ret = hb_ipcfhal_recv(rx_data_small, 1, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_rxtx_error1_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_small[1] = {0};
	uint8_t rx_data_small[1] = {0};
	int32_t timeout = 2;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_rxtx_error1_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_rxtx_error1_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_rxtx_error1_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);  //send 1 recv 1024

        memset(tx_data_small, 0, 1);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_small[i] = 'A' + random_ascii;
            } else {
                tx_data_small[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_small);
        ret = hb_ipcfhal_send(tx_data_small, 1, &TEST_CH[testcase]);
        memset(rx_data_small, 0, 1);
        ret = hb_ipcfhal_recv(rx_data_small, 1, timeout, &TEST_CH[testcase]);    //send 1024 recv 1
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error1_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error1_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error1_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_performance(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;
	int32_t flag_ipchal = 0;;
	struct timespec tv;
	int64_t start, end, between;
	int64_t max_between = 0, min_between = 300, total_between = 0;
	int32_t error_times = 0;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[TEST_CHAN_TX], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX]);
	ret = hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX]);
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	memset(rx_data, 0, TEST_DATA_LEN);
	while(1)
	{
		clock_gettime(CLOCK_REALTIME, &tv);
		start = tv.tv_sec * 1000 + tv.tv_nsec / 1000000;
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX]);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_TX]);
		clock_gettime(CLOCK_REALTIME, &tv);
		end = tv.tv_sec * 1000 + tv.tv_nsec / 1000000;
		between = end - start;
		total_between += between;
		if (between > max_between) {
            max_between = between;
        }
        if (between < min_between) {
            min_between = between;
        }
		printf ("start=%ld, end=%ld, between=%ld\n", start, end, between);
		if (between > 200) {
			printf ("----bad ipcf performance time = %ld----\n", between);
			error_times++;
		}
		// printf("hb_ipcfhal_recv success, acore recv is %s\n", rx_data);
		flag_ipchal++;
		if (flag_ipchal == 1000000) {
			printf ("Max between =%ld, Min between =%ld, Average between = %.2ld\n", max_between, min_between, total_between/10000000);
			printf("error_times= %d\n",error_times);
			printf("test test_ipcfhal_performance finish\n");
			break;
		}

	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_TX]);

	ret = hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (ret < 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_bandwidth_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};
	struct timespec test_start_time, test_cur_time;
	uint32_t i = 300;
	uint32_t data_len = 4096;
	uint32_t rx_cnt = 0;
	uint64_t bandwidth = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	message = "test_ipcfhal_loopback_test";
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[TEST_CHAN_TX], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX]);
	ret = hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX]);
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	clock_gettime(CLOCK_REALTIME, &test_start_time);
	clock_gettime(CLOCK_REALTIME, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < (long)i) {
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			TEST_DATA_LEN,
			&TEST_CH[TEST_CHAN_TX]));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
			rx_data,
			TEST_DATA_LEN,
			timeout,
			&TEST_CH[TEST_CHAN_TX]));
		rx_cnt++;
		clock_gettime(CLOCK_REALTIME, &test_cur_time);
	}

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_TX]);

	ret = hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (ret < 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);

	bandwidth = (uint64_t)data_len * (uint64_t)rx_cnt * 2llu / (uint64_t)i / TEST_MB_TO_BYTE;
	printf("bandwidth[%luMB/S]time[%us] count[%u] buf_size[%dBytes]\n",
		bandwidth, i, rx_cnt, data_len);
	return 0;
}


/*library cpu to vdsp reliability test: multithreaded one-chan*/
int hb_libipchal_two_thread_single(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	int32_t ret = 0;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0;
	int32_t mGlobalTestTime = 1;
	int32_t testcase = 0;

	if (strcmp(message, "hb_libipchal_two_thread_single") == 0) testcase = 0;
	else if  (strcmp(message, "hb_libipchal_two_thread_single_1") == 0) testcase = 1;
	else if  (strcmp(message, "hb_libipchal_two_thread_single_2") == 0) testcase = 2;
	
    sleep(mGlobalTestTime);
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &tx_arg0.ch, CFG_FILE);
	ret = hb_ipcfhal_init(&tx_arg0.ch);
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	sleep(TEST_SLEEP);
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	ret = pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0);
	ret = pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0);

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
	pthread_detach(tid_rx0);
	sleep(mGlobalSleepTime);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));

	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch);
	ret = hb_ipcfhal_deinit(&tx_arg0.ch);
	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "hb_libipchal_two_thread_single");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "hb_libipchal_two_thread_single_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "hb_libipchal_two_thread_single_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

/*library cpu to vdsp reliability test: multithreaded one-chan*/
int hb_libipchal_four_thread_single(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	int32_t ret = 0;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0;
	int32_t mGlobalTestTime = 5;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
	ret = hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins22ch0",
		&tx_arg0.ch,
		CFG_FILE);
	ret = hb_ipcfhal_init(&tx_arg0.ch);
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	sleep(TEST_SLEEP);
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	ret = pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0);
	ret = pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg0);
	ret = pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0);//recv by tx_arg0
	ret = pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg0);//recv by tx_arg0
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
	sleep(TEST_SLEEP_5S);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch);
	ret = hb_ipcfhal_deinit(&tx_arg0.ch);
	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "hb_libipchal_four_thread_single");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}


/*library cpu to vdsp reliability test: multithreaded two-chan*/
int hb_libipchal_two_thread_two_instance(const char* serverName, const char* message) 
{
	struct rpmsg_handle *handle = NULL;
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
	int32_t mGlobalTestTime = 5;
	int32_t ret = 0;

	sleep(TEST_SLEEP_5S);
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	ret = hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins22ch0",
		&tx_arg0.ch,
		CFG_FILE);
	ret = hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins23ch0",
		&tx_arg1.ch,
		CFG_FILE);
	ret = hb_ipcfhal_init(&tx_arg0.ch);
	ret = hb_ipcfhal_init(&tx_arg1.ch);
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	ret = hb_ipcfhal_config(&tx_arg1.ch);
	sleep(TEST_SLEEP);
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg1.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg1.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg1.Is_Enable = true;
	ret = pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0);
	ret = pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg1);
	ret = pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0);//recv by tx_arg0.ch
	ret = pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg1);//recv by tx_arg1.ch
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable && tx_arg1.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	EXPECT_TRUE(tx_arg0.Is_Enable);
	EXPECT_TRUE(tx_arg1.Is_Enable);
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_tx1);
	pthread_detach(tid_rx0);
	pthread_detach(tid_rx1);
	sleep(TEST_SLEEP_5S);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg1.ch);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg1.ch);

	ret = hb_ipcfhal_deinit(&tx_arg0.ch);
	ret = hb_ipcfhal_deinit(&tx_arg1.ch);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "hb_libipchal_two_thread_two_instance");
	if (ret != 0) {
        // printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}


/*library cpu to vdsp reliability test: multithreaded three-chan*/
int hb_libipchal_two_thread_three_instance(const char* serverName, const char* message) 
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_tx2 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	pthread_t tid_rx2 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0, tx_arg1, tx_arg2;
	int32_t mGlobalTestTime = 5;
	int32_t ret = 0;

	sleep(TEST_SLEEP_5S);
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	ret = hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins22ch0",
		&tx_arg0.ch,
		CFG_FILE);
	ret = hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins23ch0",
		&tx_arg1.ch,
		CFG_FILE);
	ret = hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins24ch0",
		&tx_arg2.ch,
		CFG_FILE);
	ret = hb_ipcfhal_init(&tx_arg0.ch);
	ret = hb_ipcfhal_init(&tx_arg1.ch);
	ret = hb_ipcfhal_init(&tx_arg2.ch);
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	ret = hb_ipcfhal_config(&tx_arg1.ch);
	ret = hb_ipcfhal_config(&tx_arg2.ch);
	sleep(TEST_SLEEP);
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg1.sleep_time = TEST_SLEEP_10MS;
	tx_arg2.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg1.data_len = TEST_1KB_LEN;
	tx_arg2.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg1.Is_Enable = true;
	tx_arg2.Is_Enable = true;
	ret = pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0);
	ret = pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg1);
	ret = pthread_create(&tid_tx2, NULL, tx_pthread, &tx_arg2);
	ret = pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0);
	ret = pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg1);
	ret = pthread_create(&tid_rx2, NULL, rx_pthread, &tx_arg2);
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable && tx_arg1.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	EXPECT_TRUE(tx_arg0.Is_Enable);
	EXPECT_TRUE(tx_arg1.Is_Enable);
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	tx_arg2.Is_Enable = false;
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_tx1);
	pthread_detach(tid_tx2);
	pthread_detach(tid_rx0);
	pthread_detach(tid_rx1);
	pthread_detach(tid_rx2);
	sleep(TEST_SLEEP_5S);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg1.ch);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg1.ch);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg2.ch);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg2.ch);

    ret = hb_ipcfhal_deinit(&tx_arg0.ch);
	ret = hb_ipcfhal_deinit(&tx_arg1.ch);
	ret = hb_ipcfhal_deinit(&tx_arg2.ch);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "hb_libipchal_two_thread_three_instance");
	if (ret != 0) {
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}


int hb_libipchal_three_ins_more_channel_more_thread(const char* serverName, const char* message) 
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx[24] = {0}; 
    pthread_t tid_rx[24] = {0};
	th_arg_t  tx_args[24];
	struct timespec test_start_time, test_cur_time;
	int32_t mGlobalTestTime = 5;
	int32_t ret = 0;
	char channel_name[32];
	int j = 0;

	sleep(TEST_SLEEP_5S);
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	for (int i = 0; i < 24; i += 3) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins22ch%d", j);
		printf("channel_name = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins23ch%d", j);
		printf("channel_name1 = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+1].ch, CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins24ch%d", j);
		printf("channel_name2 = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+2].ch, CFG_FILE);
		j += 1;
		printf("i = %d ; j = %d\n", i, j);
	}

	sleep(TEST_SLEEP);
	for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
		ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].sleep_time = TEST_SLEEP_10MS;
		tx_args[i].data_len = TEST_1KB_LEN;
		tx_args[i].Is_Enable = true;
		pthread_create(&tid_tx[i], NULL, tx_pthread, (void *)&tx_args[i]);
		pthread_create(&tid_rx[i], NULL, rx_pthread, (void *)&tx_args[i]);
	}
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	for (int i = 0; i < 24; i++) {
		while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
			tx_args[i].Is_Enable) {
			sleep(TEST_SLEEP);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}
	}
	for (int i = 0; i < 24; i++) {
		tx_args[i].Is_Enable = false;
	}
	sleep(TEST_SLEEP);
	for (int i = 0; i < 24; i++) {
		pthread_detach(tid_tx[i]);
		pthread_detach(tid_rx[i]);
	}

	sleep(TEST_SLEEP_5S);
	for (int i = 0; i < 24; i++) {
		memset(tx_data, 0, TEST_DATA_LEN);
		memcpy(tx_data, "stop", sizeof("stop"));
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_args[i].ch);
		memset(rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_args[i].ch);
	}
    for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "hb_libipchal_two_thread_three_instance");
	if (ret != 0) {
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}


int hb_libipchal_one_ins_more_channel_more_thread(const char* serverName, const char* message) 
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx[24] = {0}; 
    pthread_t tid_rx[24] = {0};
	th_arg_t  tx_args[24];
	struct timespec test_start_time, test_cur_time;
	int32_t mGlobalTestTime = 5;
	int32_t ret = 0;
	char channel_name[32];

	sleep(TEST_SLEEP_5S);
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	for (int i = 0; i < 8; i ++) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins22ch%d", i);
		printf("channel_name = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, CFG_FILE);
	}

	sleep(TEST_SLEEP);
	for (int i = 0; i < 8; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
		ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].sleep_time = TEST_SLEEP_10MS;
		tx_args[i].data_len = TEST_1KB_LEN;
		tx_args[i].Is_Enable = true;
		pthread_create(&tid_tx[i], NULL, tx_pthread, (void *)&tx_args[i]);
		pthread_create(&tid_rx[i], NULL, rx_pthread, (void *)&tx_args[i]);
	}
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	for (int i = 0; i < 8; i++) {
		while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
			tx_args[i].Is_Enable) {
			sleep(TEST_SLEEP);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}
	}
	for (int i = 0; i < 8; i++) {
		tx_args[i].Is_Enable = false;
	}
	sleep(TEST_SLEEP);
	for (int i = 0; i < 8; i++) {
		pthread_detach(tid_tx[i]);
		pthread_detach(tid_rx[i]);
	}

	sleep(TEST_SLEEP_5S);
	for (int i = 0; i < 8; i++) {
		memset(tx_data, 0, TEST_DATA_LEN);
		memcpy(tx_data, "stop", sizeof("stop"));
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_args[i].ch);
		memset(rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_args[i].ch);
	}
    for (int i = 0; i < 8; i++) {
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "hb_libipchal_two_thread_three_instance");
	if (ret != 0) {
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

// int  hb_libipchal_three_ins_more_channel(const char* serverName, const char* message) 
// {
// 	struct rpmsg_handle *handle = NULL;
// 	char rpmsg_rx_data[RPMSG_SIZE] = {0};
// 	uint8_t tx_data[TEST_DATA_LEN] = {0};
// 	uint8_t rx_data[TEST_DATA_LEN] = {0};
// 	int32_t timeout = TEST_TIMEOUT_VAL;
// 	pthread_t tid_tx[24] = {0}; 
//     pthread_t tid_rx[24] = {0};
// 	th_arg_t  tx_args[24];
// 	struct timespec test_start_time, test_cur_time;
// 	int32_t mGlobalTestTime = 5;
// 	int32_t ret = 0;
// 	char channel_name[32];
// 	int j = 0;

// 	sleep(TEST_SLEEP_5S);
// 	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
//     if (ret < 0) {
//         printf("connect %s fail\n", serverName);
//         return ret;
//     }
// 	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
// 	sleep(TEST_SLEEP_5S);

// 	for (int i = 0; i < 24; i += 3) {
// 		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins22ch%d", j);
// 		printf("channel_name = %s\n", channel_name);
// 		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, CFG_FILE);

// 		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins23ch%d", j);
// 		printf("channel_name1 = %s\n", channel_name);
// 		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+1].ch, CFG_FILE);

// 		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins24ch%d", j);
// 		printf("channel_name2 = %s\n", channel_name);
// 		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+2].ch, CFG_FILE);
// 		j += 1;
// 		printf("i = %d ; j = %d\n", i, j);
// 	}
// 	printf("111111111111111111111111111\n");

// 	sleep(TEST_SLEEP);
// 	for (int i = 0; i < 24; i++) {
// 		ret = hb_ipcfhal_init(&tx_args[i].ch);
// 		ret = hb_ipcfhal_config(&tx_args[i].ch);
// 		tx_args[i].sleep_time = TEST_SLEEP_10MS;
// 		tx_args[i].data_len = TEST_1KB_LEN;
// 		memset(tx_data, 0, TEST_DATA_LEN);

// 		ret = hb_get_hwrng(tx_data, TEST_DATA_LEN);
// 		// for (int i = 0; i < TEST_DATA_LEN; i++) {
// 		//     printf("tx_data = %02x\n", tx_data[i]);
// 		// }
// 		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
// 		memset(rx_data, 0, TEST_DATA_LEN);
// 		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);
// 	}
// 	printf("3333333333333333333333333333333333\n");

// 	for (int i = 0; i < 24; i++) {
// 		memset(tx_data, 0, TEST_DATA_LEN);
// 		memcpy(tx_data, "stop", sizeof("stop"));
// 		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_args[i].ch);
// 		memset(rx_data, 0, TEST_DATA_LEN);
// 		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_args[i].ch);
// 	}
//     for (int i = 0; i < 24; i++) {
// 		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
// 	}

// 	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
// 	ret = strcmp(rpmsg_rx_data, "hb_libipchal_two_thread_three_instance");
// 	if (ret != 0) {
//         return ret;
//     }
// 	ret = hb_rpmsg_disconnect_server(handle);
// 	return 0;
// }




int hb_libipchal_two_process(const char* serverName, const char* message) 
{
	struct rpmsg_handle *handle = NULL;
	// char rpmsg_tx_data[RPMSG_SIZE] = {"IpcfhalMultiThreadtest#5#1#1#2"};
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	pid_t ps_pid;
	struct th_arg_t tx_arg0;
	int32_t ret = 0;
	int32_t mGlobalTestTime = 5;

	ps_pid = fork();
	sleep(TEST_SLEEP_5S);

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	
	// ps_pid = fork();
	// if ps_pid > 0 {
    //     ps_pid1 = fork();
	// }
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

	ret = hb_ipcfhal_init(&tx_arg0.ch);
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	sleep(TEST_SLEEP);
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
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
	pthread_detach(tid_rx0);
	sleep(TEST_SLEEP_5S);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch));
	memset(rx_data, 0, TEST_DATA_LEN);
	EXPECT_LE(0,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	if (ps_pid > 0) {
		wait(NULL);
		test_dbg_vdsp("child process[%d] exit\n", ps_pid);
	} else {
		test_dbg_vdsp("child process[%d] exiting\n", ps_pid);
		exit(0);
	}

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "hb_libipchal_two_process");
	if (ret != 0) {
        printf("check hb_libipchal_two_process message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;

}



int test_ipcfhal_mixdata_only1bit_callback_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_small[1] = {0};
	uint8_t rx_data_small[1] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_only1bit_callback_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_only1bit_callback_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_only1bit_callback_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data_small, 0, 1);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_small[i] = 'A' + random_ascii;
            } else {
                tx_data_small[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_small);
        ret = hb_ipcfhal_send(tx_data_small, 1, &TEST_CH[testcase]);
        memset(rx_data_small, 0, 1);
        ret = hb_ipcfhal_recv(rx_data_small, 1, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1bit_callback_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1bit_callback_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1bit_callback_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_mixdata_only1k_callback_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_only1k_callback_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_only1k_callback_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_only1k_callback_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1k_callback_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1k_callback_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_only1k_callback_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}


int test_ipcfhal_mixdata_randomdata_callback_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_randomdata_callback_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_randomdata_callback_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_randomdata_callback_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
		for (int i = 0; i < TEST_DATA_LEN; i++) {
			int random_ascii = rand() % 52;
			if (random_ascii < 26) {
				tx_data[i] = 'A' + random_ascii;
			} else {
				tx_data[i] = 'a' + (random_ascii - 26);
			}
		}
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_randomdata_callback_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_randomdata_callback_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_randomdata_callback_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return ret;
}

int test_ipcfhal_mixdata_error1_callback_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_small[1] = {0};
	uint8_t rx_data_small[1] = {0};
	int32_t timeout = 2;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_error1_callback_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_error1_callback_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_error1_callback_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

        // memset(tx_data_small, 0, 1);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_small[i] = 'A' + random_ascii;
            } else {
                tx_data_small[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_small);
        ret = hb_ipcfhal_send(tx_data_small, 1, &TEST_CH[testcase]);
        memset(rx_data_small, 0, 1);
        ret = hb_ipcfhal_recv(rx_data_small, 1, timeout, &TEST_CH[testcase]);
    }
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);
	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error1_callback_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error1_callback_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error1_callback_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_mixdata_error2_callback_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_big[TEST_1GB_LEN] = {0};
	uint8_t rx_data_big[TEST_1GB_LEN] = {0};
	int32_t timeout = 2;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_error2_callback_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_error2_callback_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_error2_callback_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

        memset(tx_data_big, 0, TEST_1GB_LEN);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_big[i] = 'A' + random_ascii;
            } else {
                tx_data_big[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_big);
        ret = hb_ipcfhal_send(tx_data_big, TEST_1GB_LEN, &TEST_CH[testcase]);
		if (ret < 0) {
        	printf("hb_ipcfhal_send fail\n");
			ret = hb_rpmsg_disconnect_server(handle);
        	return -1;
    	}
        memset(rx_data_big, 0, TEST_1GB_LEN);
        ret = hb_ipcfhal_recv(rx_data_big, TEST_1GB_LEN, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error2_callback_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error2_callback_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_error2_callback_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}


int test_ipcfhal_rxtx_error_callback_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_small[1] = {0};
	uint8_t rx_data_small[1] = {0};
	int32_t timeout = 2;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_rxtx_error_callback_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_rxtx_error_callback_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_rxtx_error_callback_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);     //send 1024 recv 1
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

        memset(tx_data_small, 0, 1);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_small[i] = 'A' + random_ascii;
            } else {
                tx_data_small[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_small);
        ret = hb_ipcfhal_send(tx_data_small, 1, &TEST_CH[testcase]);      //send 1 recv 1024
        memset(rx_data_small, 0, 1);
        ret = hb_ipcfhal_recv(rx_data_small, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);
		if (ret < 0) {
        	printf("hb_ipcfhal_recv fail\n");
			ret = hb_rpmsg_disconnect_server(handle);
        	return -1;
    	}
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error_callback_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error_callback_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error_callback_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_rxtx_error1_callback_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_small[1] = {0};
	uint8_t rx_data_small[1] = {0};
	int32_t timeout = 2;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_rxtx_error1_callback_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_rxtx_error1_callback_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_rxtx_error1_callback_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);  //send 1 recv 1024

        memset(tx_data_small, 0, 1);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_small[i] = 'A' + random_ascii;
            } else {
                tx_data_small[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_small);
        ret = hb_ipcfhal_send(tx_data_small, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data_small, 0, 1);
        ret = hb_ipcfhal_recv(rx_data_small, 1, timeout, &TEST_CH[testcase]);    //send 1024 recv 1
		if (ret < 0) {
        	printf("hb_ipcfhal_recv fail\n");
			ret = hb_rpmsg_disconnect_server(handle);
        	return -1;
    	}
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error1_callback_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error1_callback_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_error1_callback_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int hb_libipchal_one_ins_more_channel_more_thread_callback(const char* serverName, const char* message) 
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx[24] = {0}; 
    pthread_t tid_rx[24] = {0};
	th_arg_t  tx_args[24];
	struct timespec test_start_time, test_cur_time;
	int32_t mGlobalTestTime = 5;
	int32_t ret = 0;
	char channel_name[32];

	sleep(TEST_SLEEP_5S);
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	for (int i = 0; i < 8; i ++) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins22ch%d", i);
		printf("channel_name = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, CFG_FILE);
	}

	sleep(TEST_SLEEP);
	for (int i = 0; i < 8; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
		ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].sleep_time = TEST_SLEEP_10MS;
		tx_args[i].data_len = TEST_1KB_LEN;
		tx_args[i].Is_Enable = true;
		pthread_create(&tid_tx[i], NULL, tx_pthread, (void *)&tx_args[i]);
		pthread_create(&tid_rx[i], NULL, rx_pthread, (void *)&tx_args[i]);
	}
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	for (int i = 0; i < 8; i++) {
		while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
			tx_args[i].Is_Enable) {
			sleep(TEST_SLEEP);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}
	}
	for (int i = 0; i < 8; i++) {
		tx_args[i].Is_Enable = false;
	}
	sleep(TEST_SLEEP);
	for (int i = 0; i < 8; i++) {
		pthread_detach(tid_tx[i]);
		pthread_detach(tid_rx[i]);
	}

	sleep(TEST_SLEEP_5S);
	for (int i = 0; i < 8; i++) {
		memset(tx_data, 0, TEST_DATA_LEN);
		memcpy(tx_data, "stop", sizeof("stop"));
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_args[i].ch);
		memset(rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_args[i].ch);
	}
    for (int i = 0; i < 8; i++) {
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "hb_libipchal_one_ins_more_channel_more_thread_callback");
	if (ret != 0) {
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}


int hb_libipchal_three_ins_more_channel_more_thread_callback(const char* serverName, const char* message) 
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx[24] = {0}; 
    pthread_t tid_rx[24] = {0};
	th_arg_t  tx_args[24];
	struct timespec test_start_time, test_cur_time;
	int32_t mGlobalTestTime = 5;
	int32_t ret = 0;
	char channel_name[32];
	int j = 0;

	sleep(TEST_SLEEP_5S);
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	for (int i = 0; i < 24; i += 3) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins22ch%d", j);
		printf("channel_name = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins23ch%d", j);
		printf("channel_name1 = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+1].ch, CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins24ch%d", j);
		printf("channel_name2 = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+2].ch, CFG_FILE);
		j += 1;
		printf("i = %d ; j = %d\n", i, j);
	}

	sleep(TEST_SLEEP);
	for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
		ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].sleep_time = TEST_SLEEP_10MS;
		tx_args[i].data_len = TEST_1KB_LEN;
		tx_args[i].Is_Enable = true;
		pthread_create(&tid_tx[i], NULL, tx_pthread, (void *)&tx_args[i]);
		pthread_create(&tid_rx[i], NULL, rx_pthread, (void *)&tx_args[i]);
	}
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	for (int i = 0; i < 24; i++) {
		while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
			tx_args[i].Is_Enable) {
			sleep(TEST_SLEEP);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}
	}
	for (int i = 0; i < 24; i++) {
		tx_args[i].Is_Enable = false;
	}
	sleep(TEST_SLEEP);
	for (int i = 0; i < 24; i++) {
		pthread_detach(tid_tx[i]);
		pthread_detach(tid_rx[i]);
	}

	sleep(TEST_SLEEP_5S);
	for (int i = 0; i < 24; i++) {
		memset(tx_data, 0, TEST_DATA_LEN);
		memcpy(tx_data, "stop", sizeof("stop"));
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_args[i].ch);
		memset(rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_args[i].ch);
	}
    for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "hb_libipchal_three_ins_more_channel_more_thread_callback");
	if (ret != 0) {
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_mixdata_normal_callback_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	uint8_t tx_data_small[1] = {0};
	uint8_t rx_data_small[1] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);
    if (strcmp(message, "test_ipcfhal_mixdata_normal_callback_test") == 0) testcase = 0;
	else if  (strcmp(message, "test_ipcfhal_mixdata_normal_callback_test_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_ipcfhal_mixdata_normal_callback_test_2") == 0) testcase = 2;
	

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[testcase], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[testcase]);
	ret = hb_ipcfhal_config(&TEST_CH[testcase]);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	for (int j = 0; j < 10; j++) {
        memset(tx_data, 0, TEST_DATA_LEN);
        for (int i = 0; i < TEST_DATA_LEN; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data[i] = 'A' + random_ascii;
            } else {
                tx_data[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data);
        ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
        memset(rx_data, 0, TEST_DATA_LEN);
        ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

        memset(tx_data_small, 0, 1);
        for (int i = 0; i < 1; i++) {
            int random_ascii = rand() % 52;
            if (random_ascii < 26) {
                tx_data_small[i] = 'A' + random_ascii;
            } else {
                tx_data_small[i] = 'a' + (random_ascii - 26);
            }
        }
        // printf("%s\n", tx_data_small);
        ret = hb_ipcfhal_send(tx_data_small, 1, &TEST_CH[testcase]);
        memset(rx_data_small, 0, 1);
        ret = hb_ipcfhal_recv(rx_data_small, 1, timeout, &TEST_CH[testcase]);
    }

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[testcase]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[testcase]);

	ret = hb_ipcfhal_deinit(&TEST_CH[testcase]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (testcase == 0) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_normal_callback_test");
	else if (testcase == 1) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_normal_callback_test_1");
	else if (testcase == 2) ret = strcmp(rpmsg_rx_data, "test_ipcfhal_mixdata_normal_callback_test_2");
	if (ret != 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}


int test_ipcfhal_rxtx_counterror_callback_test(const char* serverName, const char* message) 
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_tx2 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	pthread_t tid_rx2 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0, tx_arg1, tx_arg2;
	int32_t mGlobalTestTime = 5;
	int32_t ret = 0;

	sleep(TEST_SLEEP_5S);
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	ret = hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins22ch0",
		&tx_arg0.ch,
		CFG_FILE);
	ret = hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins23ch0",
		&tx_arg1.ch,
		CFG_FILE);
	ret = hb_ipcfhal_getchan_byjson(
		"cpu-vdsp-ins24ch0",
		&tx_arg2.ch,
		CFG_FILE);
	ret = hb_ipcfhal_init(&tx_arg0.ch);
	ret = hb_ipcfhal_init(&tx_arg1.ch);
	ret = hb_ipcfhal_init(&tx_arg2.ch);
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	ret = hb_ipcfhal_config(&tx_arg1.ch);
	ret = hb_ipcfhal_config(&tx_arg2.ch);
	sleep(TEST_SLEEP);
	tx_arg0.sleep_time = TEST_SLEEP_10MS;
	tx_arg1.sleep_time = TEST_SLEEP_10MS;
	tx_arg2.sleep_time = TEST_SLEEP_10MS;
	tx_arg0.data_len = TEST_1KB_LEN;
	tx_arg1.data_len = TEST_1KB_LEN;
	tx_arg2.data_len = TEST_1KB_LEN;
	tx_arg0.Is_Enable = true;
	tx_arg1.Is_Enable = true;
	tx_arg2.Is_Enable = true;
	ret = pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0);
	ret = pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg1);
	ret = pthread_create(&tid_tx2, NULL, tx_pthread, &tx_arg2);
	ret = pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0);
	ret = pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg1);
	ret = pthread_create(&tid_rx2, NULL, rx_pthread, &tx_arg2);
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
		tx_arg0.Is_Enable && tx_arg1.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	EXPECT_TRUE(tx_arg0.Is_Enable);
	EXPECT_TRUE(tx_arg1.Is_Enable);
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	tx_arg2.Is_Enable = false;
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_tx1);
	pthread_detach(tid_tx2);
	pthread_detach(tid_rx0);
	pthread_detach(tid_rx1);
	pthread_detach(tid_rx2);
	sleep(TEST_SLEEP_5S);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg0.ch);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg0.ch);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg1.ch);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg1.ch);

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_arg2.ch);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_arg2.ch);

    ret = hb_ipcfhal_deinit(&tx_arg0.ch);
	ret = hb_ipcfhal_deinit(&tx_arg1.ch);
	ret = hb_ipcfhal_deinit(&tx_arg2.ch);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "test_ipcfhal_rxtx_counterror_callback_test");
	if (ret != 0) {
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_callback_performance(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;
	int32_t flag_ipchal = 0;;
	struct timespec tv;
	int64_t start, end, between;
	int64_t max_between = 0, min_between = 300, total_between = 0;
	int32_t error_times = 0;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[TEST_CHAN_TX], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX]);
	ret = hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX]);
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "start", sizeof("start"));
	memset(rx_data, 0, TEST_DATA_LEN);
	while(1)
	{
		clock_gettime(CLOCK_REALTIME, &tv);
		start = tv.tv_sec * 1000 + tv.tv_nsec / 1000000;
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX]);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_TX]);
		clock_gettime(CLOCK_REALTIME, &tv);
		end = tv.tv_sec * 1000 + tv.tv_nsec / 1000000;
		between = end - start;
		total_between += between;
		if (between > max_between) {
            max_between = between;
        }
        if (between < min_between) {
            min_between = between;
        }
		printf ("start=%ld, end=%ld, between=%ld\n", start, end, between);
		if (between > 200) {
			printf ("----bad ipcf performance time = %ld----\n", between);
			error_times++;
		}
		// printf("hb_ipcfhal_recv success, acore recv is %s\n", rx_data);
		flag_ipchal++;
		if (flag_ipchal == 1000000) {
			printf ("Max between =%ld, Min between =%ld, Average between = %.2ld\n", max_between, min_between, total_between/10000000);
			printf("error_times= %d\n",error_times);
			printf("test test_ipcfhal_performance finish\n");
			break;
		}

	}
	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_TX]);

	ret = hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (ret < 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int test_ipcfhal_bandwidth_callback_test(const char* serverName, const char* message)
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = -1;
	int32_t ret = 0;
	int32_t testcase = 0;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};
	struct timespec test_start_time, test_cur_time;
	uint32_t i = 300;
	uint32_t data_len = 4096;
	uint32_t rx_cnt = 0;
	uint64_t bandwidth = 0;

	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	ret = hb_ipcfhal_getchan_byjson(CH_NAME[testcase], &TEST_CH[TEST_CHAN_TX], CFG_FILE);
	ret = hb_ipcfhal_init(&TEST_CH[TEST_CHAN_TX]);
	ret = hb_ipcfhal_config(&TEST_CH[TEST_CHAN_TX]);
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
	clock_gettime(CLOCK_REALTIME, &test_start_time);
	clock_gettime(CLOCK_REALTIME, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < (long)i) {
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			TEST_DATA_LEN,
			&TEST_CH[TEST_CHAN_TX]));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
			rx_data,
			TEST_DATA_LEN,
			timeout,
			&TEST_CH[TEST_CHAN_TX]));
		rx_cnt++;
		clock_gettime(CLOCK_REALTIME, &test_cur_time);
	}

	memset(tx_data, 0, TEST_DATA_LEN);
	memcpy(tx_data, "stop", sizeof("stop"));
	ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &TEST_CH[TEST_CHAN_TX]);
	memset(rx_data, 0, TEST_DATA_LEN);
	ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &TEST_CH[TEST_CHAN_TX]);

	ret = hb_ipcfhal_deinit(&TEST_CH[TEST_CHAN_TX]);

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	if (ret < 0) {
        printf("check rpmsg_rx_data message fail\n");
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);

	bandwidth = (uint64_t)data_len * (uint64_t)rx_cnt * 2llu / (uint64_t)i / TEST_MB_TO_BYTE;
	printf("bandwidth[%luMB/S]time[%us] count[%u] buf_size[%dBytes]\n",
		bandwidth, i, rx_cnt, data_len);
	return 0;
}


int hb_libipchal_three_ins_more_channel_more_thread_half_callback(const char* serverName, const char* message) 
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx[24] = {0}; 
    pthread_t tid_rx[24] = {0};
	th_arg_t  tx_args[24];
	struct timespec test_start_time, test_cur_time;
	int32_t mGlobalTestTime = 5;
	int32_t ret = 0;
	char channel_name[32];
	int j = 0;

	sleep(TEST_SLEEP_5S);
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	for (int i = 0; i < 24; i += 3) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins22ch%d", j);
		printf("channel_name = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins23ch%d", j);
		printf("channel_name1 = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+1].ch, CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins24ch%d", j);
		printf("channel_name2 = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+2].ch, CFG_FILE);
		j += 1;
		printf("i = %d ; j = %d\n", i, j);
	}

	sleep(TEST_SLEEP);
	for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
		ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].sleep_time = TEST_SLEEP_10MS;
		tx_args[i].data_len = TEST_1KB_LEN;
		tx_args[i].Is_Enable = true;
		pthread_create(&tid_tx[i], NULL, tx_pthread, (void *)&tx_args[i]);
		pthread_create(&tid_rx[i], NULL, rx_pthread, (void *)&tx_args[i]);
	}
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	for (int i = 0; i < 24; i++) {
		while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
			tx_args[i].Is_Enable) {
			sleep(TEST_SLEEP);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}
	}
	for (int i = 0; i < 24; i++) {
		tx_args[i].Is_Enable = false;
	}
	sleep(TEST_SLEEP);
	for (int i = 0; i < 24; i++) {
		pthread_detach(tid_tx[i]);
		pthread_detach(tid_rx[i]);
	}

	sleep(TEST_SLEEP_5S);
	for (int i = 0; i < 24; i++) {
		memset(tx_data, 0, TEST_DATA_LEN);
		memcpy(tx_data, "stop", sizeof("stop"));
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_args[i].ch);
		memset(rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_args[i].ch);
	}
    for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "hb_libipchal_three_ins_more_channel_more_thread_half_callback");
	if (ret != 0) {
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}

int hb_libipchal_three_ins_more_channel_more_thread_addtime_callback(const char* serverName, const char* message) 
{
	struct rpmsg_handle *handle = NULL;
	char rpmsg_rx_data[RPMSG_SIZE] = {0};
	uint8_t tx_data[TEST_DATA_LEN] = {0};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	pthread_t tid_tx[24] = {0}; 
    pthread_t tid_rx[24] = {0};
	th_arg_t  tx_args[24];
	struct timespec test_start_time, test_cur_time;
	int32_t mGlobalTestTime = 5;
	int32_t ret = 0;
	char channel_name[32];
	int j = 0;
	int addtime = TEST_SLEEP_10MS;

	sleep(TEST_SLEEP_5S);
	ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	message = "hb_libipchal_three_ins_more_channel_more_thread_callback";
	ret = hb_rpmsg_send(handle, message, RPMSG_SIZE);
	sleep(TEST_SLEEP_5S);

	for (int i = 0; i < 24; i += 3) {
		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins22ch%d", j);
		printf("channel_name = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i].ch, CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins23ch%d", j);
		printf("channel_name1 = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+1].ch, CFG_FILE);

		snprintf(channel_name, sizeof(channel_name), "cpu-vdsp-ins24ch%d", j);
		printf("channel_name2 = %s\n", channel_name);
		ret = hb_ipcfhal_getchan_byjson(channel_name, &tx_args[i+2].ch, CFG_FILE);
		j += 1;
		printf("i = %d ; j = %d\n", i, j);
	}

	sleep(TEST_SLEEP);
	for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_init(&tx_args[i].ch);
		ret = hb_ipcfhal_config(&tx_args[i].ch);
		tx_args[i].sleep_time = addtime;
		tx_args[i].data_len = TEST_1KB_LEN;
		tx_args[i].Is_Enable = true;
		pthread_create(&tid_tx[i], NULL, tx_pthread, (void *)&tx_args[i]);
		pthread_create(&tid_rx[i], NULL, rx_pthread, (void *)&tx_args[i]);
		addtime = addtime + TEST_SLEEP_10MS;
	}
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	for (int i = 0; i < 24; i++) {
		while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)mGlobalTestTime) &&
			tx_args[i].Is_Enable) {
			sleep(TEST_SLEEP);
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
		}
	}
	for (int i = 0; i < 24; i++) {
		tx_args[i].Is_Enable = false;
	}
	sleep(TEST_SLEEP);
	for (int i = 0; i < 24; i++) {
		pthread_detach(tid_tx[i]);
		pthread_detach(tid_rx[i]);
	}

	sleep(TEST_SLEEP_5S);
	for (int i = 0; i < 24; i++) {
		memset(tx_data, 0, TEST_DATA_LEN);
		memcpy(tx_data, "stop", sizeof("stop"));
		ret = hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_args[i].ch);
		memset(rx_data, 0, TEST_DATA_LEN);
		ret = hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_args[i].ch);
	}
    for (int i = 0; i < 24; i++) {
		ret = hb_ipcfhal_deinit(&tx_args[i].ch);
	}

	ret = hb_rpmsg_recv(handle, rpmsg_rx_data, 64);
	ret = strcmp(rpmsg_rx_data, "hb_libipchal_three_ins_more_channel_more_thread_addtime_callback");
	if (ret != 0) {
        return ret;
    }
	ret = hb_rpmsg_disconnect_server(handle);
	return 0;
}