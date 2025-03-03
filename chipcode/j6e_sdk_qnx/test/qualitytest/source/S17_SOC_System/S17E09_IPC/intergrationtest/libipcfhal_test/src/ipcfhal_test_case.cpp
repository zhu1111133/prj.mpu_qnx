#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <time.h>
#include <sys/mman.h>
#ifndef IPC_QNX
#include <sys/syscall.h>
#endif
#include <pthread.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#include "gtest/gtest.h"
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
#include "ipcfhal_test.h"

#define IPCFHAL_CHANNEL_CONFIG_MIN 128
/*param info*/
#define CPU_DELAY_TIME		(100000)//us
#define CPU_DELAY_TIMEOUT	(1000000)//us
#define TEST_CHAN		(0)
#define MIN_CHAN		(0)
#define TEST_POOL		(0)
#define MIN_POOL		(0)
#define TEST_BUF_SIZE		(32)
#define TEST_LOOP_TIMES		(1000)
#define TEST_RELY_TIME		(86400L)//(86400L)//s, 24h
#define TEST_OFFSET		(1)
#define TEST_THREAD_ERR		(-1)
#define TEST_BUF_NUM		(5)
#define PERF_CPU2MCU		(1000000L)//ns, 1ms
#define PERF_CPU2VDSP		(100000L)//ns, 100us
#define PERF_BIT_CNT		(3)
#define PERF_LOOP_CNT		(1 << PERF_BIT_CNT)
#define TIME_SEC_TO_NS		(1000000000L)//seconds convert to nanoseconds
#define test_err(fmt, ...)	printf("libipcfhal-test: %s() [%d] error :" fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define test_dbg(fmt, ...)	printf("libipcfhal-test: %s() [%d] info :" fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define test_dbg(fmt, ...)
#endif /*DEBUG*/
#define TEST_MAJOR		(1U)
#define TEST_MINOR		(0U)
#define TEST_PATCH		(0U)
#define ERRCODE_INVALID		(1)
#define TEST_CHAN_NUM		(8)
#define INPUT_CONFIG_PATH_LEN	(256u)
#define TEST_INVALID_CH_MIN	(-1)
#define TEST_INVALID_CH_MAX	(100)
#define TEST_DATA_LEN		(32)
#define TEST_DATA_INVALID_LEN	(-1)
#define TEST_TIMEOUT_POLL	(-1)
#define TEST_TIMEOUT_VAL	(1000)
#define TEST_CHAN_ID		(0)
#define TEST_CHAN_NAME		"cpu2cpu_ins5ch0"
#define TEST_32B_LEN		(32)
#define TEST_256B_LEN		(256)
#define TEST_512B_LEN		(512)
#define TEST_1KB_LEN		(1024)
#define TEST_4KB_LEN		(4096)
#define TEST_8KB_LEN		(8192)
#define TEST_16KB_LEN		(0x4000)
#define TEST_SLEEP		(1)//s
#define TEST_USLEEP		(10)//us
#define DEV_README_BUFSIZE	(2048u)
#define DEV_DUMP_BUFSIZE	(128u)
#define TX_STATISTIC_PATH	"/sys/kernel/debug/ipcdrv-ins-5/statistic"
#define TX_TSDUMP_PATH		"/sys/kernel/debug/ipcdrv-ins-5/tsdump"
#define TX_WDUMP_PATH		"/sys/kernel/debug/ipcdrv-ins-5/wdump"
#define TX_RDUMP_PATH		"/sys/kernel/debug/ipcdrv-ins-5/rdump"
#define TX_DUMPLEN_PATH		"/sys/kernel/debug/ipcdrv-ins-5/dumplen"
#define RX_STATISTIC_PATH	"/sys/kernel/debug/ipcdrv-ins-6/statistic"
#define RX_TSDUMP_PATH		"/sys/kernel/debug/ipcdrv-ins-6/tsdump"
#define RX_WDUMP_PATH		"/sys/kernel/debug/ipcdrv-ins-6/wdump"
#define RX_RDUMP_PATH		"/sys/kernel/debug/ipcdrv-ins-6/rdump"
#define RX_DUMPLEN_PATH		"/sys/kernel/debug/ipcdrv-ins-6/dumplen"
#define CFG_FILE		"/app/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/testsuite/ipcf_config.json"
#define HAL_TEST_INVAL		(-1)
#define HAL_TEST_DATA_ERR	(-2)
#define TX_ID_IDX		(0u)
#define TX_ALLCNT_IDX		(4u)
#define TX_SUCCCNT_IDX		(8u)
#define TX_FAILCNT_IDX		(12u)
#define TEST_SCHED_PRIORITY	(50)
#define TEST_MB_TO_BYTE		(0x100000)
#define PERF_BANDWIDTH		(10llu)
#define DIRECT_NOTHING		(0)
#define DIRECT_RX_THREAD	(1)
#define DIRECT_TX_THREAD	(2)
#define DIRECT_DUAL_THREAD	(3)


class IPCFHALTest : public testing::Test {
protected:
	static void SetUpTestCase() {
		std::cout << "Setup CaseTest IPCFHALTest" << std::endl;
	}

	static void TearDownTestCase() {
		std::cout << "Tear down CaseTest IPCFHALTest" << std::endl;
	}

public:
	ipcfhal_chan_t G_MCU_CMD_HD;
	void SetUp() override {
		// init
#ifdef MCU_ENV
		(void)hb_ipcfhal_getchan_byjson(
				"cpu2mcu_ins1ch7",
				&G_MCU_CMD_HD,
				CFG_FILE);
		(void)hb_ipcfhal_init(&G_MCU_CMD_HD);
		(void)hb_ipcfhal_config(&G_MCU_CMD_HD);
#endif

	}

	void TearDown() override {
		// deinit
#ifdef MCU_ENV
		(void)hb_ipcfhal_deinit(&G_MCU_CMD_HD);
#endif
	}
};

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
struct th_arg_t {
	ipcfhal_chan_t ch;
	bool Is_Enable;
	uint32_t data_len;//bytes
	int32_t sleeptime;//us
	uint64_t tx_bandwidth;//Bytes
	uint64_t rx_bandwidth;//Bytes
};
/******************************************************************************/
/*-----------------------------------assistant function-----------------------*/
/******************************************************************************/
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

int32_t cmd_start(ipcfhal_chan_t *cmd_hd, uint8_t *cmd, uint32_t size)
{
	int32_t ret = 0;

	ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins3ch7", cmd_hd, CFG_FILE);
	if (ret != 7) {
		test_err("cpu2mcu_ins3ch7 not found, ret = %d\n", ret);
		return ret;
	}
	ret = hb_ipcfhal_init(cmd_hd);
	if (ret != 0) {
		test_err("cpu2mcu_ins3ch7 init failed, ret =%d\n", ret);
		return ret;
	}
	ret = hb_ipcfhal_config(cmd_hd);
	if (ret != 0) {
		test_err("cpu2mcu_ins3ch7 config failed, ret =%d\n", ret);
		return ret;
	}
	ret = hb_ipcfhal_send(cmd, size, cmd_hd);
	if (ret != (int32_t)size) {
		test_err("cpu2mcu_ins3ch7 send failed, ret =%d\n", ret);
		return ret;
	}

	return 0;
}

int32_t cmd_stop(ipcfhal_chan_t *cmd_hd)
{
	int32_t ret = 0;
	uint8_t result_data[TEST_32B_LEN] = {0};
	uint8_t success_data[TEST_32B_LEN] = {"succ"};
	uint8_t stop_data[TEST_32B_LEN] = {"IpcTest_Stop"};

	ret = hb_ipcfhal_send(stop_data, sizeof(stop_data), cmd_hd);
	if (ret != sizeof(stop_data)) {
		test_err("cpu2mcu_ins3ch7 send stop failed, ret = %d\n", ret);
		return ret;
	}
	ret = hb_ipcfhal_recv(result_data, TEST_32B_LEN, 2000, cmd_hd);
	if (ret <= 0) {
		test_err("cpu2mcu_ins3ch7 recv result failed, ret = %d\n", ret);
		return ret;
	}
	if (strcmp((const char*)result_data, (const char*)success_data) != 0) {
		test_err("cpu2mcu_ins3ch7 recv result failed\n");
		return ret;
	}
	(void)hb_ipcfhal_deinit(cmd_hd);

	return 0;
}

void *tx2_pthread(void *argv)
{
	int32_t tx_ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint8_t *tx1_data;
	uint8_t *tx2_data;
	uint32_t *tx1_id, *tx1_all_cnt, *tx1_succ_cnt, *tx1_fail_cnt;
	uint32_t *tx2_id, *tx2_all_cnt, *tx2_succ_cnt, *tx2_fail_cnt;

	if (pth_arg == NULL) {
		return NULL;
	}

	tx1_data = (uint8_t *)malloc(pth_arg->data_len);
	if (tx1_data == NULL) {
		pth_arg->Is_Enable = false;
		return NULL;
	}
	tx2_data = (uint8_t *)malloc(pth_arg->data_len);
	if (tx2_data == NULL) {
		free(tx1_data);
		pth_arg->Is_Enable = false;
		return NULL;
	}
	tx1_id = (uint32_t *)tx1_data;
	tx1_all_cnt = (uint32_t *)&tx1_data[TX_ALLCNT_IDX];
	tx1_succ_cnt = (uint32_t *)&tx1_data[TX_SUCCCNT_IDX];
	tx1_fail_cnt = (uint32_t *)&tx1_data[TX_FAILCNT_IDX];
	tx2_id = (uint32_t *)tx2_data;
	tx2_all_cnt = (uint32_t *)&tx2_data[TX_ALLCNT_IDX];
	tx2_succ_cnt = (uint32_t *)&tx2_data[TX_SUCCCNT_IDX];
	tx2_fail_cnt = (uint32_t *)&tx2_data[TX_FAILCNT_IDX];
	memset(tx1_data, 0, pth_arg->data_len);
	memset(tx2_data, 0, pth_arg->data_len);
	while (pth_arg->Is_Enable) {
		/*tx1*/
		*tx1_id = 1;
		tx_ret = hb_ipcfhal_send(tx1_data, pth_arg->data_len, &pth_arg->ch);
		if (tx_ret == (int32_t)(pth_arg->data_len)) {
			*tx1_succ_cnt += 1;
			test_dbg("------Ins[%u]Ch[%d]tx[1] success-------\n", pth_arg->ch.instance, pth_arg->ch.id);
		} else {
			*tx1_fail_cnt += 1;
			test_dbg("------Ins[%u]Ch[%d]tx[1] failed-------\n", pth_arg->ch.instance, pth_arg->ch.id);
		}
		*tx1_all_cnt += 1;

		/*tx2*/
		*tx2_id = 2;
		tx_ret = hb_ipcfhal_send(tx2_data, pth_arg->data_len, &pth_arg->ch);
		if (tx_ret == (int32_t)(pth_arg->data_len)) {
			*tx2_succ_cnt += 1;
			test_dbg("------Ins[%u]Ch[%d]tx[2] success-------\n", pth_arg->ch.instance, pth_arg->ch.id);
		} else {
			*tx2_fail_cnt += 1;
			test_dbg("------Ins[%u]Ch[%d]tx[2] failed-------\n", pth_arg->ch.instance, pth_arg->ch.id);
		}
		*tx2_all_cnt += 1;

		test_dbg("-------Ins[%u]Ch[%u]-------\n\
			tx1[%u]<-->tx1_all[%u]<-->tx1_succ[%u]<-->tx1_fail[%u]\n\
			tx2[%u]<-->tx2_all[%u]<-->tx2_succ[%u]<-->tx2_fail[%u]\n",
			pth_arg->ch.instance, pth_arg->ch.id,
			*tx1_id, *tx1_all_cnt, *tx1_succ_cnt, *tx1_fail_cnt,
			*tx2_id, *tx2_all_cnt, *tx2_succ_cnt, *tx2_fail_cnt);
		sleep(TEST_SLEEP);
	}
	free(tx2_data);
	free(tx1_data);

	return NULL;
}

void *tx_bandwidth_pthread(void *argv)
{
	int32_t tx_ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint8_t tx1_data[TEST_8KB_LEN] = {0};
	uint32_t *tx1_id, *tx1_all_cnt, *tx1_succ_cnt, *tx1_fail_cnt;

	if (pth_arg == NULL) {
		return NULL;
	}

	tx1_id = (uint32_t *)tx1_data;
	tx1_all_cnt = (uint32_t *)&tx1_data[TX_ALLCNT_IDX];
	tx1_succ_cnt = (uint32_t *)&tx1_data[TX_SUCCCNT_IDX];
	tx1_fail_cnt = (uint32_t *)&tx1_data[TX_FAILCNT_IDX];
	memset(tx1_data, 0u, pth_arg->data_len);
	pth_arg->tx_bandwidth = 0llu;
	while (pth_arg->Is_Enable) {
		/*tx1*/
		*tx1_id = 1;
		tx_ret = hb_ipcfhal_send(tx1_data, pth_arg->data_len, &pth_arg->ch);
		if (tx_ret == (int32_t)(pth_arg->data_len)) {
			*tx1_succ_cnt += 1u;
		} else {
			*tx1_fail_cnt += 1u;
		}
		*tx1_all_cnt += 1u;
		usleep(pth_arg->sleeptime);
	}

	pth_arg->tx_bandwidth = (uint64_t)pth_arg->data_len * (uint32_t)(*tx1_succ_cnt);
	test_dbg("---Ins[%u]Ch[%u]-tx1[%u] tx1_all[%u] tx1_succ[%u] tx1_fail[%u] tx_len[%d] tx_bandwidth[%lu]Bytes---\n",
		pth_arg->ch.instance, pth_arg->ch.id,
		*tx1_id, *tx1_all_cnt, *tx1_succ_cnt, *tx1_fail_cnt, pth_arg->data_len, pth_arg->tx_bandwidth);

	return NULL;
}

void *rx_bandwidth_pthread(void *argv)
{
	int32_t ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint8_t data[TEST_8KB_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint32_t rx_cnt = 0u;
	uint32_t rx_timeout_cnt = 0u;
	uint32_t rx_check_succ_cnt = 0u;

	if (pth_arg == NULL) {
		return NULL;
	}
	pth_arg->rx_bandwidth = 0llu;
	while (pth_arg->Is_Enable) {
		memset(data, 0, sizeof(data));
		ret = hb_ipcfhal_recv(data, sizeof(data), timeout, &pth_arg->ch);
		if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0) {
			test_err("Ins[%u]Ch[%u] recv failed: %d\n",
				pth_arg->ch.instance, pth_arg->ch.id, ret);
			pth_arg->Is_Enable = false;
			break;
		}

		rx_cnt++;
		if (ret >= 0) {
			rx_check_succ_cnt++;
		} else {
			rx_timeout_cnt++;
		}
	}

	pth_arg->rx_bandwidth = (uint64_t)pth_arg->data_len * (uint64_t)rx_check_succ_cnt;
	test_dbg("***Ins[%u]Ch[%u] Recv Count[%u] succ_cnt[%u] timeout_cnt[%u] rx_bandwidth[%lu]Bytes***\n",
		pth_arg->ch.instance, pth_arg->ch.id, rx_cnt,
		rx_check_succ_cnt, rx_timeout_cnt, pth_arg->rx_bandwidth);

	return NULL;
}

void *tx_pthread(void *argv)
{
	int32_t tx_ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint8_t tx1_data[TEST_4KB_LEN] = {0};
	uint32_t *tx1_id, *tx1_all_cnt, *tx1_succ_cnt, *tx1_fail_cnt;

	if (pth_arg == NULL) {
		return NULL;
	}

	tx1_id = (uint32_t *)tx1_data;
	tx1_all_cnt = (uint32_t *)&tx1_data[TX_ALLCNT_IDX];
	tx1_succ_cnt = (uint32_t *)&tx1_data[TX_SUCCCNT_IDX];
	tx1_fail_cnt = (uint32_t *)&tx1_data[TX_FAILCNT_IDX];
	memset(tx1_data, 0u, pth_arg->data_len);
	while (pth_arg->Is_Enable) {
		/*tx1*/
		*tx1_id = 1;
		tx_ret = hb_ipcfhal_send(tx1_data, pth_arg->data_len, &pth_arg->ch);
		if (tx_ret == (int32_t)(pth_arg->data_len)) {
			*tx1_succ_cnt += 1u;
		} else {
			*tx1_fail_cnt += 1u;
		}
		*tx1_all_cnt += 1u;

		if (*tx1_all_cnt % 100u == 0u) {
			test_dbg("-------Ins[%u]Ch[%u]-------\n\
				tx1[%u]<-->tx1_all[%u]<-->tx1_succ[%u]<-->tx1_fail[%u]\n",
				pth_arg->ch.instance, pth_arg->ch.id,
				*tx1_id, *tx1_all_cnt, *tx1_succ_cnt, *tx1_fail_cnt);
		}
		usleep(pth_arg->sleeptime);
	}
	test_dbg("-------Ins[%u]Ch[%u]-------\n\
		tx1[%u]<-->tx1_all[%u]<-->tx1_succ[%u]<-->tx1_fail[%u]\n",
		pth_arg->ch.instance, pth_arg->ch.id,
		*tx1_id, *tx1_all_cnt, *tx1_succ_cnt, *tx1_fail_cnt);

	return NULL;
}

void *rx_pthread(void *argv)
{
	int32_t ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint8_t data[TEST_4KB_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	int32_t tx0_cnt = -1;
	uint32_t rx_cnt = 0u;

	if (pth_arg == NULL) {
		return NULL;
	}

	while (pth_arg->Is_Enable) {
		memset(data, 0, sizeof(data));
		ret = hb_ipcfhal_recv(data, sizeof(data), timeout, &pth_arg->ch);
		if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0) {
			test_err("Ins[%u]Ch[%u] recv failed: %d\n",
				pth_arg->ch.instance, pth_arg->ch.id, ret);
			pth_arg->Is_Enable = false;
			break;
		}

		rx_cnt++;
		if (ret >= 0) {
			if ((tx0_cnt + 1) != *((int32_t *)(&data[TX_ALLCNT_IDX]))) {
				test_err("Ins[%u]Ch[%u] user recv data check failed,\n\
					pre_cnt[%d] cur_cnt[%d]\n",
					pth_arg->ch.instance, pth_arg->ch.id,
					tx0_cnt, *((int32_t *)(&data[TX_ALLCNT_IDX])));
			}
			tx0_cnt = *((int32_t *)(&data[TX_ALLCNT_IDX]));
		}

		if (rx_cnt % 100u == 0u) {
			test_dbg("*************Ins[%u]Ch[%u] Recv Count[%u]****************\n",
				pth_arg->ch.instance, pth_arg->ch.id, rx_cnt);
		}

		usleep(TEST_USLEEP);
	}
	test_dbg("*************Ins[%u]Ch[%u] Recv Count[%u]****************\n",
		pth_arg->ch.instance, pth_arg->ch.id, rx_cnt);

	return NULL;
}

/******************************************************************************/
/*----------------------------------api testing-------------------------------*/
/******************************************************************************/
/*library ipcfhal single api case*/
TEST_F(IPCFHALTest, test_api_param_version) {
	uint32_t major, minor, patch;

	// get version by valid paramter
	EXPECT_EQ(0, hb_ipcfhal_get_version(&major, &minor, &patch));
	EXPECT_EQ(major, TEST_MAJOR);
	EXPECT_EQ(minor, TEST_MINOR);
	EXPECT_EQ(patch, TEST_PATCH);

	// get version by invalid paramter
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_get_version(NULL, &minor, &patch));
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_get_version(&major, NULL, &patch));
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_get_version(&major, &minor, NULL));
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_get_version(NULL, NULL, NULL));
}

TEST_F(IPCFHALTest, test_api_param_strerror) {
	int32_t err_code;
	char *p;

	// error code to string description by valid parameter
	err_code = IPCF_HAL_E_OK;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("General OK\n", p);

	err_code = -IPCF_HAL_E_NOK;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("General Not OK\n", p);

	err_code = -IPCF_HAL_E_CONFIG_FAIL;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Config fail\n", p);

	err_code = -IPCF_HAL_E_WRONG_CONFIGURATION;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Wrong configuration\n", p);

	err_code = -IPCF_HAL_E_NULL_POINTER;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("A null pointer was passed as an argument\n", p);

	err_code = -IPCF_HAL_E_PARAM_INVALID;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("A parameter was invalid\n", p);

	err_code = -IPCF_HAL_E_LENGTH_TOO_SMALL;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Length too small\n", p);

	err_code = -IPCF_HAL_E_INIT_FAILED;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Initialization failed\n", p);

	err_code = -IPCF_HAL_E_UNINIT;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Called before initialization\n", p);

	err_code = -IPCF_HAL_E_BUFFER_OVERFLOW;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Source address or destination address Buffer overflow\n", p);

	err_code = -IPCF_HAL_E_ALLOC_FAIL;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Source alloc fail\n", p);

	err_code = -IPCF_HAL_E_TIMEOUT;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Expired the time out\n", p);

	err_code = -IPCF_HAL_E_REINIT;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Re initilize\n", p);

	err_code = -IPCF_HAL_E_BUSY;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Busy\n", p);

	err_code = -IPCF_HAL_E_CHANNEL_INVALID;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Channel is invalid\n", p);

	// error code to string description by invalid error code
	err_code = ERRCODE_INVALID;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID, hb_ipcfhal_trans_err(err_code, &p));

	// error code to string description by NULL error buffer
	err_code = -IPCF_HAL_E_NOK;
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_trans_err(err_code, NULL));
}

/*library getchan api valid value test --> name valid*/
TEST_F(IPCFHALTest, test_api_single_getchan_valid_name) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*name*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
}

/*library getchan valid value test --> channel valid*/
TEST_F(IPCFHALTest, test_api_single_getchan_valid_channel) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*channel*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
}

/*library getchan valid value test --> jsonfile valid*/
TEST_F(IPCFHALTest, test_api_single_getchan_valid_jsonfile) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*jsonfile*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
}

/*library getchan invalid value test --> name invalid*/
TEST_F(IPCFHALTest, test_api_single_getchan_invalid_name) {
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*name*/
	/*name is invalid*/
	EXPECT_EQ((int32_t)(-IPCFHAL_CHANNEL_ID_UNUSED),
		hb_ipcfhal_getchan_byjson(
		"invalid-channel",
		&chan_handle,
		json_path));

	/*name is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_getchan_byjson(
		NULL,
		&chan_handle,
		json_path));
}

/*library getchan invalid value test --> channel invalid*/
TEST_F(IPCFHALTest, test_api_single_getchan_invalid_channel) {
	const char *chan_name = TEST_CHAN_NAME;
	const char *json_path = CFG_FILE;

	/*channel*/
	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		NULL,
		json_path));
}

/*library getchan invalid value test --> jsonfile invalid*/
TEST_F(IPCFHALTest, test_api_single_getchan_invalid_jsonfile) {
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;

	/*jsonfile*/
	/*jsonfile is invalid*/
	EXPECT_EQ(-IPCF_HAL_E_CONFIG_FAIL,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		"invalid.json"));

	/*jsonfile is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		NULL));
}

/*library getchan repeated call test*/
TEST_F(IPCFHALTest, test_api_single_getchan_repeat) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*repeat*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
}

/*library init valid value test --> channel valid*/
TEST_F(IPCFHALTest, test_api_single_init_valid_channel) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*channel*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library init invalid value test --> channel invalid*/
TEST_F(IPCFHALTest, test_api_single_init_invalid_channel) {
	ipcfhal_chan_t chan_handle;

	/*channel id is invalid*/
	chan_handle.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_init(&chan_handle));

	/*channel name is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_init(&chan_handle));

	/*channel ipcf_hal init_state is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = 'i';
	chan_handle.ipcf_hal.init_state = true;
	EXPECT_EQ(-IPCF_HAL_E_REINIT, hb_ipcfhal_init(&chan_handle));

	/*channel ipcf_dev dev_name is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = 'i';
	chan_handle.ipcf_hal.init_state = false;
	chan_handle.ipcf_dev.dev_name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_init(&chan_handle));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_init(NULL));
}

/*library init repeated call test*/
TEST_F(IPCFHALTest, test_api_single_init_repeat) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*repeat*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(-IPCF_HAL_E_REINIT,
		hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library config valid value test --> channel valid*/
TEST_F(IPCFHALTest, test_api_single_config_valid_channel) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*channel*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library config invalid value test --> channel invalid*/
TEST_F(IPCFHALTest, test_api_single_config_invalid_channel) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*channel id is invalid: min */
	chan_handle.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_config(&chan_handle));

	/*channel id is invalid: max */
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	chan_handle.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));

	/*channel name is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_config(&chan_handle));

	/*channel ipcf_hal init_state is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = 'i';
	chan_handle.ipcf_hal.init_state = false;
	EXPECT_EQ(-IPCF_HAL_E_UNINIT, hb_ipcfhal_config(&chan_handle));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_config(NULL));
}

/*library config repeated call test*/
TEST_F(IPCFHALTest, test_api_single_config_repeat) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*repeat*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library deinit valid value test --> channel valid*/
TEST_F(IPCFHALTest, test_api_single_deinit_valid_channel) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library deinit invalid value test --> channel invalid*/
TEST_F(IPCFHALTest, test_api_single_deinit_invalid_channel) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*channel id is invalid: min */
	chan_handle.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_deinit(&chan_handle));

	/*channel id is invalid: max */
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	chan_handle.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));

	/*channel name is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_deinit(&chan_handle));

	/*channel ipcf_hal init_state is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = 'i';
	chan_handle.ipcf_hal.init_state = false;
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_deinit(NULL));
}

/*library deinit repeated call test*/
TEST_F(IPCFHALTest, test_api_single_deinit_repeat) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	/*repeat*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library send valid value test --> channel valid*/
TEST_F(IPCFHALTest, test_api_single_send_valid_channel) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(data, TEST_DATA_LEN, &chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library send invalid value test --> data invalid*/
TEST_F(IPCFHALTest, test_api_single_send_invalid_data) {
	ipcfhal_chan_t chan_handle;

	/*data*/
	/*data is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_send(
		NULL,
		TEST_DATA_LEN,
		&chan_handle));
}

/*library send invalid value test --> length invalid*/
TEST_F(IPCFHALTest, test_api_single_send_invalid_length) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};

	/*length is invalid: min*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_send(
		data,
		TEST_DATA_INVALID_LEN,
		&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));

	/*length is invalid: max*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_send(
		data,
		chan_handle.ipcf_hal.pkg_size_max + 1,
		&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library send invalid value test --> channel invalid*/
TEST_F(IPCFHALTest, test_api_single_send_invalid_channel) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};

	/*channel id is invalid: min */
	chan_handle.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		&chan_handle));

	/*channel id is invalid: max */
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	chan_handle.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));

	/*channel name is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		&chan_handle));

	/*channel ipcf_hal init_state is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = 'i';
	chan_handle.ipcf_hal.init_state = false;
	EXPECT_EQ(-IPCF_HAL_E_UNINIT,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		&chan_handle));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		NULL));
}

/*library send repeated call test*/
TEST_F(IPCFHALTest, test_api_single_send_repeat) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(TEST_DATA_LEN,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		&chan_handle));
	EXPECT_EQ(TEST_DATA_LEN,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library recv valid value test --> channel valid*/
TEST_F(IPCFHALTest, test_api_single_recv_valid_channel) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_DATA_LEN] = {0, 1, 2, 3, 4 ,5, 6, 7};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
	EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
}

#define LIBIPCF_LONG_TIME
#ifdef LIBIPCF_LONG_TIME
/*library recv invalid value test --> timeout valid*/
TEST_F(IPCFHALTest, test_api_single_recv_valid_timeout) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_DATA_LEN] = {0, 1, 2, 3, 4 ,5, 6, 7};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	/*timeout is 0*/
	timeout = 0;
	/*rx data, success*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
	sleep(TEST_SLEEP);
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
	EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));

	/*no data, again*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_EQ(-IPCF_HAL_E_CHANNEL_INVALID, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));

	/*timeout is < 0*/
	timeout = -1;
	/*rx data, success*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
	sleep(TEST_SLEEP);
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
	EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));

	/*timeout is > 0*/
	timeout = TEST_TIMEOUT_VAL;
	/*rx data, success*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
	sleep(TEST_SLEEP);
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
	EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));

	/*no data, timeout*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_EQ(-IPCF_HAL_E_TIMEOUT, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
}
#endif

/*library recv invalid value test --> data invalid*/
TEST_F(IPCFHALTest, test_api_single_recv_invalid_data) {
	ipcfhal_chan_t chan_handle;
	int32_t timeout = 0;

	/*data is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(
		NULL,
		TEST_DATA_LEN,
		timeout,
		&chan_handle));
}

/*library recv invalid value test --> length invalid*/
TEST_F(IPCFHALTest, test_api_single_recv_invalid_length) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_DATA_LEN] = {0, 1, 2, 3, 4 ,5, 6, 7};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	/*length is invalid: min*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID, hb_ipcfhal_recv(rx_data, IPCFHAL_CHANNEL_PACKAGE_SIZE_MIN, timeout, &rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));

	/*length is invalid: rx len < tx len*/
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
	EXPECT_EQ(-IPCF_HAL_E_BUFFER_OVERFLOW,
		hb_ipcfhal_recv(rx_data, TEST_DATA_LEN - 1, timeout, &rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
}

/*library recv invalid value test --> channel invalid*/
TEST_F(IPCFHALTest, test_api_single_recv_invalid_channel) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};
	int32_t timeout = 0;

	/*channel id is invalid: min */
	chan_handle.id = TEST_INVALID_CH_MIN;
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(
		data,
		TEST_DATA_LEN,
		timeout,
		&chan_handle));

	/*channel id is invalid: max */
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	chan_handle.id = TEST_INVALID_CH_MAX;
	EXPECT_EQ(-IPCF_HAL_E_PARAM_INVALID,
		hb_ipcfhal_recv(
		data,
		TEST_DATA_LEN,
		timeout,
		&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));

	/*channel name is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = '\0';
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(
		data,
		TEST_DATA_LEN,
		timeout,
		&chan_handle));

	/*channel ipcf_hal init_state is invalid*/
	chan_handle.id = IPCFHAL_CHANNEL_CONFIG_MIN;
	chan_handle.name[0] = 'i';
	chan_handle.ipcf_hal.init_state = false;
	EXPECT_EQ(-IPCF_HAL_E_UNINIT,
		hb_ipcfhal_recv(
		data,
		TEST_DATA_LEN,
		timeout,
		&chan_handle));

	/*channel is NULL*/
	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(
		data,
		TEST_DATA_LEN,
		timeout,
		NULL));
}

/*library recv repeated call test*/
TEST_F(IPCFHALTest, test_api_single_recv_repeat) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_DATA_LEN] = {0, 1, 2, 3, 4 ,5, 6, 7};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
	EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(-IPCF_HAL_E_TIMEOUT, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
}

/*library api series test: no getchan_byjson, init*/
TEST_F(IPCFHALTest, test_api_series_init) {
	ipcfhal_chan_t chan_handle;

	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_init(&chan_handle));
}

/*library api series test: deinit-->init*/
TEST_F(IPCFHALTest, test_api_series_deinit_init) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library api series test: no getchan_byjson, config*/
TEST_F(IPCFHALTest, test_api_series_config) {
	ipcfhal_chan_t chan_handle;

	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_config(&chan_handle));
}

/*library api series test: no init, config*/
TEST_F(IPCFHALTest, test_api_series_getchan_config) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(-IPCF_HAL_E_UNINIT, hb_ipcfhal_config(&chan_handle));
}

/*library api series test: deinit-->config*/
TEST_F(IPCFHALTest, test_api_series_deinit_config) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(-IPCF_HAL_E_UNINIT, hb_ipcfhal_config(&chan_handle));
}

/*library api series test: no getchan_byjson, deinit*/
TEST_F(IPCFHALTest, test_api_series_deinit) {
	ipcfhal_chan_t chan_handle;

	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_deinit(&chan_handle));
}

/*library api series test: no init, deinit*/
TEST_F(IPCFHALTest, test_api_series_getchan_deinit) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library api series test: no config, deinit*/
TEST_F(IPCFHALTest, test_api_series_init_deinit) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library api series test: no getchan_byjson, send*/
TEST_F(IPCFHALTest, test_api_series_send) {
	uint8_t data[TEST_DATA_LEN] = {0};
	ipcfhal_chan_t chan_handle;

	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		&chan_handle));
}

/*library api series test: no init, send*/
TEST_F(IPCFHALTest, test_api_series_getchan_send) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(-IPCF_HAL_E_UNINIT,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		&chan_handle));
}

/*library api series test: no config, send*/
TEST_F(IPCFHALTest, test_api_series_init_send) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(-IPCF_HAL_E_UNINIT,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library api series test: deinit-->send*/
TEST_F(IPCFHALTest, test_api_series_deinit_send) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(-IPCF_HAL_E_UNINIT,
		hb_ipcfhal_send(
		data,
		TEST_DATA_LEN,
		&chan_handle));
}

/*library api series test: no getchan_byjson, recv*/
TEST_F(IPCFHALTest, test_api_series_recv) {
	ipcfhal_chan_t chan_handle;
	uint8_t data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	EXPECT_EQ(-IPCF_HAL_E_NOK,
		hb_ipcfhal_recv(
		data,
		TEST_DATA_INVALID_LEN,
		timeout,
		&chan_handle));
}

/*library api series test: no init, recv*/
TEST_F(IPCFHALTest, test_api_series_getchan_recv) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(-IPCF_HAL_E_UNINIT,
		hb_ipcfhal_recv(
		data,
		TEST_DATA_INVALID_LEN,
		timeout,
		&chan_handle));
}

/*library api series test: no config, recv*/
TEST_F(IPCFHALTest, test_api_series_init_recv) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(-IPCF_HAL_E_UNINIT,
		hb_ipcfhal_recv(
		data,
		TEST_DATA_INVALID_LEN,
		timeout,
		&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library api series test: deinit-->recv*/
TEST_F(IPCFHALTest, test_api_series_deinit_recv) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(-IPCF_HAL_E_UNINIT,
		hb_ipcfhal_recv(
		data,
		TEST_DATA_INVALID_LEN,
		timeout,
		&chan_handle));
}

/*library api series test: normal*/
TEST_F(IPCFHALTest, test_api_series_normal) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_DATA_LEN] = {0, 1, 2, 3, 4 ,5, 6, 7};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
	EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
	EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
}

/*library api paired loop test: init-->cofig-->deinit*/
TEST_F(IPCFHALTest, test_api_loop_init_deinit) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *chan_name = TEST_CHAN_NAME;
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	int32_t times = g_RunTime;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	while (times--) {
		EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
		EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
		EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	}
}

/******************************************************************************/
/*----------------------------------function testing--------------------------*/
/******************************************************************************/
/*library function test all case*/
/*library cpu to cpu functin test: 1kb*/
TEST_F(IPCFHALTest, test_func_cpu2cpu_1kb) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_4KB_LEN] = {0};
	uint8_t rx_data[TEST_4KB_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	int32_t data_len = g_Length;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	EXPECT_LE(0, snprintf((char *)tx_data, data_len, "%s", __func__));
	EXPECT_EQ(data_len, hb_ipcfhal_send(tx_data, data_len, &tx_hd));
	sleep(TEST_SLEEP);
	EXPECT_EQ(data_len, hb_ipcfhal_recv(rx_data, data_len, timeout, &rx_hd));
	EXPECT_EQ(0, check_data(tx_data, rx_data, data_len));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
}

/*library cpu to mcu functin test: 1kb*/
TEST_F(IPCFHALTest, test_func_cpu2mcu_1kb) {
	uint8_t cmd_tx_data[TEST_32B_LEN] = {"IpcTest_Start_LoopBack"};
	int32_t chan_id = 0;
	const char *chan_name = "cpu2mcu_ins3ch0";
	ipcfhal_chan_t cmd_hd;
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_4KB_LEN] = {0};
	uint8_t rx_data[TEST_4KB_LEN] = {0};
	int32_t data_len = g_Length;

	EXPECT_EQ(0, cmd_start(&cmd_hd, cmd_tx_data, sizeof(cmd_tx_data)));
	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	EXPECT_LE(0,
		hb_ipcfhal_send(
		tx_data,
		data_len,
		&chan_handle));
	EXPECT_LE(0,
		hb_ipcfhal_recv(
			rx_data,
			sizeof(rx_data),
			timeout,
			&chan_handle));
	EXPECT_EQ(0, check_data(tx_data, rx_data, data_len));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(0, cmd_stop(&cmd_hd));
}

/******************************************************************************/
/*----------------------------------performance testing-----------------------*/
/******************************************************************************/
/*library cpu and os performance test case*/
/*library cpu to cpu performance test: 1kb*/
TEST_F(IPCFHALTest, test_perf_cpu2cpu_1kb) {
	int32_t chan_id = 0;
	const char *chan_name = "cpu2cpu_ins5ch0";
	ipcfhal_chan_t chan_handle;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_4KB_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint32_t i = PERF_LOOP_CNT;
	int32_t data_len = g_Length;

	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	while (i--) {
		EXPECT_EQ(data_len,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
	}
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	test_dbg("performance time: %ld[ns]\n",
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) >> PERF_BIT_CNT);
	EXPECT_GT(PERF_CPU2MCU,
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) >> PERF_BIT_CNT);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
}

/*library cpu to mcu performance test: 1kb*/
TEST_F(IPCFHALTest, test_perf_cpu2mcu_1kb) {
	int32_t chan_id = 0;
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_4KB_LEN] = {0};
	uint8_t rx_data[TEST_4KB_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint64_t min_ts = 0, max_ts = 0, avg_ts = 0;
	uint64_t tmp_ts = 0;
	uint64_t sum_ts = 0;
	uint32_t rx_cnt = 0;
	uint8_t cmd_tx_data[TEST_32B_LEN] = {"IpcTest_Start_LoopBack"};
	const char *chan_name = "cpu2mcu_ins3ch0";
	ipcfhal_chan_t cmd_hd;
	int32_t runtime = g_RunTime;
	int32_t data_len = g_Length;
	int32_t sleeptime = g_Period * 1000;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};

	EXPECT_EQ(0, cmd_start(&cmd_hd, cmd_tx_data, sizeof(cmd_tx_data)));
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
	while (runtime--) {
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
				rx_data,
				sizeof(rx_data),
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

		if (rx_cnt % 100u == 0) {/*100count log*/
			clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
			test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
				test_cur_time.tv_sec, test_cur_time.tv_nsec,
				min_ts, max_ts, avg_ts);
		}

		usleep(sleeptime);
	}

	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(0, cmd_stop(&cmd_hd));
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	test_dbg("[%09lu.%09lu]\tmin_ts[%lu]\tmax_ts[%lu]\tavg_ts[%lu]\n",
		test_cur_time.tv_sec, test_cur_time.tv_nsec,
		min_ts, max_ts, avg_ts);
	EXPECT_GT(PERF_CPU2MCU, (const long int)max_ts);
}

/*library cpu to mcu performance test: bandwidth*/
TEST_F(IPCFHALTest, test_perf_cpu2mcu_bandwidth) {
	int32_t chan_id = 0;
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_4KB_LEN] = {0};
	uint8_t rx_data[TEST_4KB_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint32_t rx_cnt = 0;
	uint8_t cmd_tx_data[TEST_32B_LEN] = {"IpcTest_Start_LoopBack"};
	const char *chan_name = "cpu2mcu_ins3ch0";
	ipcfhal_chan_t cmd_hd;
	int32_t runtime = g_RunTime;
	int32_t data_len = g_Length;
	int32_t period = g_Period;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};
	uint64_t bandwidth = 0llu;

	EXPECT_EQ(0, cmd_start(&cmd_hd, cmd_tx_data, sizeof(cmd_tx_data)));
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
	while (test_cur_time.tv_sec - test_start_time.tv_sec < runtime) {
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
				rx_data,
				sizeof(rx_data),
				timeout,
				&chan_handle));
		usleep(period);
		rx_cnt++;
		clock_gettime(CLOCK_REALTIME, &test_cur_time);
	}

	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(0, cmd_stop(&cmd_hd));
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	bandwidth = (uint64_t)data_len * (uint64_t)rx_cnt * 2llu / (uint64_t)runtime / TEST_MB_TO_BYTE;
	test_dbg("bandwidth[%luMB/S]time[%ds] count[%u] buf_size[%dBytes]\n",
		bandwidth, runtime, rx_cnt, data_len);
	EXPECT_LE(PERF_BANDWIDTH, bandwidth);
}

/*library cpu to mcu performance test: acore->mcu bandwidth*/
TEST_F(IPCFHALTest, test_perf_cpu2mcu_bandwidth_rx) {
	int32_t chan_id = 0;
	ipcfhal_chan_t chan_handle;
	uint8_t tx_data[TEST_4KB_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint32_t rx_cnt = 0;
	uint8_t cmd_tx_data[TEST_32B_LEN] = {"IpcTest_Start_Recv"};
	const char *chan_name = "cpu2mcu_ins3ch0";
	ipcfhal_chan_t cmd_hd;
	int32_t runtime = g_RunTime;
	int32_t data_len = g_Length;
	int32_t period = g_Period;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};
	uint64_t bandwidth = 0llu;

	EXPECT_EQ(0, cmd_start(&cmd_hd, cmd_tx_data, sizeof(cmd_tx_data)));
	memset(tx_data, 0, data_len);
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
	while (test_cur_time.tv_sec - test_start_time.tv_sec < runtime) {
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		usleep(period);
		rx_cnt++;
		clock_gettime(CLOCK_REALTIME, &test_cur_time);
	}
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(0, cmd_stop(&cmd_hd));
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	bandwidth = (uint64_t)data_len * (uint64_t)rx_cnt / (uint64_t)runtime / TEST_MB_TO_BYTE;
	test_dbg("bandwidth[%luMB/S]time[%ds] count[%u] buf_size[%dBytes]\n",
		bandwidth, runtime, rx_cnt, data_len);
	EXPECT_LE(PERF_BANDWIDTH, bandwidth);
}

/*library cpu to mcu performance test: mcu->acore bandwidth*/
TEST_F(IPCFHALTest, test_perf_cpu2mcu_bandwidth_tx) {
	int32_t chan_id = 0;
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t rx_data[TEST_4KB_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint32_t rx_cnt = 0;
	uint8_t cmd_tx_data[TEST_32B_LEN];
	const char *chan_name = "cpu2mcu_ins3ch0";
	ipcfhal_chan_t cmd_hd;
	int32_t runtime = g_RunTime;
	int32_t data_len = g_Length;
	int32_t period = g_Period;
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};
	uint64_t bandwidth = 0llu;

	ASSERT_LE(0, snprintf((char *)cmd_tx_data, TEST_32B_LEN, "IpcTest_Start_Send#%d#%d", data_len, period));
	EXPECT_EQ(0, cmd_start(&cmd_hd, cmd_tx_data, sizeof(cmd_tx_data)));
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
	while (test_cur_time.tv_sec - test_start_time.tv_sec < runtime) {
		EXPECT_LE(0,
			hb_ipcfhal_recv(
				rx_data,
				sizeof(rx_data),
				timeout,
				&chan_handle));
		usleep(period);
		rx_cnt++;
		clock_gettime(CLOCK_REALTIME, &test_cur_time);
	}
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(0, cmd_stop(&cmd_hd));
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	bandwidth = (uint64_t)data_len * (uint64_t)rx_cnt / (uint64_t)runtime / TEST_MB_TO_BYTE;
	test_dbg("bandwidth[%luMB/S]time[%ds] count[%u] buf_size[%dBytes]\n",
		bandwidth, runtime, rx_cnt, data_len);
	EXPECT_LE(PERF_BANDWIDTH, bandwidth);
}

/******************************************************************************/
/*----------------------------------scenario testing--------------------------*/
/******************************************************************************/
/*library cpu and os scenario test case*/
/*library scenario test all case*/
TEST_F(IPCFHALTest, test_scen_all) {
	;
}

#ifdef LIBIPCF_LONG_TIME
/******************************************************************************/
/*----------------------------------reliability testing--------------------------*/
/******************************************************************************/
/*library cpu and os reliability test case*/
/*library cpu to mcu reliability test:send 2 times*/
TEST_F(IPCFHALTest, test_rely_cpu2mcu_tx2_24h) {
	int32_t tx_ch_id = 0, rx_ch_id = 1;
	const char *tx_name = "cpu2mcu_ins1ch0";
	const char *rx_name = "cpu2mcu_ins1ch1";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t *tx1_data;
	uint8_t *tx2_data;
	uint8_t *rx_data;
	// int32_t timeout = TEST_TIMEOUT_VAL;
	uint32_t *tx1_id, *tx1_all_cnt, *tx1_succ_cnt, *tx1_fail_cnt;
	uint32_t *tx2_id, *tx2_all_cnt, *tx2_succ_cnt, *tx2_fail_cnt;
	struct timespec test_start_time, test_cur_time;
	int32_t tx_ret = 0;

	tx1_data = (uint8_t *)malloc(TEST_4KB_LEN);
	ASSERT_TRUE(tx1_data != NULL);
	tx2_data = (uint8_t *)malloc(TEST_4KB_LEN);
	if (tx2_data == NULL) {
		free(tx1_data);
		ASSERT_TRUE(tx2_data != NULL);
	}
	rx_data = (uint8_t *)malloc(TEST_4KB_LEN);
	if (rx_data == NULL) {
		free(tx2_data);
		free(tx1_data);
		ASSERT_TRUE(rx_data != NULL);
	}
	memset(tx1_data, 0, TEST_4KB_LEN);
	memset(tx2_data, 0, TEST_4KB_LEN);
	memset(rx_data, 0, TEST_4KB_LEN);
	EXPECT_EQ(tx_ch_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(rx_ch_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	tx1_id = (uint32_t *)tx1_data;
	tx1_all_cnt = (uint32_t *)&tx1_data[4];
	tx1_succ_cnt = (uint32_t *)&tx1_data[8];
	tx1_fail_cnt = (uint32_t *)&tx1_data[12];
	tx2_id = (uint32_t *)tx2_data;
	tx2_all_cnt = (uint32_t *)&tx2_data[4];
	tx2_succ_cnt = (uint32_t *)&tx2_data[8];
	tx2_fail_cnt = (uint32_t *)&tx2_data[12];
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		/*tx1*/
		*tx1_id = 1;
		tx_ret = hb_ipcfhal_send(tx1_data, TEST_4KB_LEN, &tx_hd);
		if (tx_ret == TEST_4KB_LEN) {
			*tx1_succ_cnt += 1;
			test_dbg("-------tx[1] success-------\n");
		} else {
			*tx1_fail_cnt += 1;
			test_dbg("-------tx[1] faild-------\n");
		}
		*tx1_all_cnt += 1;
		usleep(40000);
		/*tx2*/
		*tx2_id = 2;
		tx_ret = hb_ipcfhal_send(tx2_data, TEST_4KB_LEN, &tx_hd);
		if (tx_ret == TEST_4KB_LEN) {
			*tx2_succ_cnt += 1;
			test_dbg("-------tx[2] success-------\n");
		} else {
			*tx2_fail_cnt += 1;
			test_dbg("-------tx[2] faild-------\n");
		}
		*tx2_all_cnt += 1;

		test_dbg("-------Ins[%u]Ch[%u]-------\n\
			tx1[%u]<-->tx1_all[%u]<-->tx1_succ[%u]<-->tx1_fail[%u]\n\
			tx2[%u]<-->tx2_all[%u]<-->tx2_succ[%u]<-->tx2_fail[%u]\n",
			tx_hd.instance, tx_hd.id,
			*tx1_id, *tx1_all_cnt, *tx1_succ_cnt, *tx1_fail_cnt,
			*tx2_id, *tx2_all_cnt, *tx2_succ_cnt, *tx2_fail_cnt);
		/*rx*/
		// rx_ret = hb_ipcfhal_recv(rx_data, TEST_4KB_LEN, timeout, &rx_hd);
		sleep(1);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
	free(rx_data);
	free(tx1_data);
	free(tx2_data);
}

/*library cpu to mcu reliability test: multithreaded two-chan*/
TEST_F(IPCFHALTest, test_rely_cpu2mcu_multh_chan2_24h) {
	const char *json_path = CFG_FILE;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0, tx_arg1;
	uint8_t cmd_tx_data[TEST_32B_LEN] = {"IpcTest_Start_LoopBack"};
	ipcfhal_chan_t cmd_hd;
	int32_t runtime = g_RunTime;
	int32_t length = g_Length;
	int32_t sleeptime = g_Period * 1000;

	EXPECT_EQ(0, cmd_start(&cmd_hd, cmd_tx_data, sizeof(cmd_tx_data)));
	EXPECT_EQ(0,
		hb_ipcfhal_getchan_byjson(
		"cpu2mcu_ins3ch0",
		&tx_arg0.ch,
		json_path));
	EXPECT_EQ(1,
		hb_ipcfhal_getchan_byjson(
		"cpu2mcu_ins3ch1",
		&tx_arg1.ch,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg1.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg1.ch));
	sleep(TEST_SLEEP);
	tx_arg0.data_len = length;
	tx_arg1.data_len = length;
	tx_arg0.sleeptime = sleeptime;
	tx_arg1.sleeptime = sleeptime;
	tx_arg0.Is_Enable = true;
	tx_arg1.Is_Enable = true;
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg1));
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	EXPECT_EQ(0, pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg1));//recv by tx_arg1.ch
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)runtime) &&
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
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg1.ch));
	EXPECT_EQ(0, cmd_stop(&cmd_hd));
}

/*library cpu to mcu reliability test: multithreaded one-chan*/
TEST_F(IPCFHALTest, test_rely_cpu2mcu_multh_chan1_24h) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *json_path = CFG_FILE;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0;
	uint8_t cmd_tx_data[TEST_32B_LEN] = {"IpcTest_Start_LoopBack"};
	ipcfhal_chan_t cmd_hd;
	int32_t runtime = g_RunTime;
	int32_t length = g_Length;
	int32_t sleeptime = g_Period * 1000;

	EXPECT_EQ(0, cmd_start(&cmd_hd, cmd_tx_data, sizeof(cmd_tx_data)));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		"cpu2mcu_ins3ch0",
		&tx_arg0.ch,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	sleep(TEST_SLEEP);
	tx_arg0.data_len = length;
	tx_arg0.sleeptime = sleeptime;
	tx_arg0.Is_Enable = true;
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0
	EXPECT_EQ(0, pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)runtime) &&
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
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	EXPECT_EQ(0, cmd_stop(&cmd_hd));
}

/*library cpu to mcu reliability test: multiprocess two-chan*/
TEST_F(IPCFHALTest, test_rely_cpu2mcu_mulps_chan2_24h) {
	const char *json_path = CFG_FILE;
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	pid_t ps_pid;
	struct th_arg_t tx_arg0;
	uint8_t cmd_tx_data[TEST_32B_LEN] = {"IpcTest_Start_LoopBack"};
	ipcfhal_chan_t cmd_hd;
	int32_t runtime = g_RunTime;
	int32_t length = g_Length;
	int32_t sleeptime = g_Period * 1000;

	EXPECT_EQ(0, cmd_start(&cmd_hd, cmd_tx_data, sizeof(cmd_tx_data)));
	ps_pid = fork();
	if (ps_pid < 0) {
		EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	}
	ASSERT_TRUE(ps_pid >= 0);
	if (ps_pid > 0) {
		EXPECT_EQ(0,
			hb_ipcfhal_getchan_byjson(
			"cpu2mcu_ins3ch0",
			&tx_arg0.ch,
			json_path));
	} else {
		EXPECT_EQ(1,
			hb_ipcfhal_getchan_byjson(
			"cpu2mcu_ins3ch1",
			&tx_arg0.ch,
			json_path));
	}

	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	sleep(TEST_SLEEP);
	tx_arg0.data_len = length;
	tx_arg0.sleeptime = sleeptime;
	tx_arg0.Is_Enable = true;
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)runtime) &&
		tx_arg0.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	EXPECT_TRUE(tx_arg0.Is_Enable);
	tx_arg0.Is_Enable = false;
	sleep(TEST_SLEEP);
	pthread_detach(tid_tx0);
	pthread_detach(tid_rx0);
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	if (ps_pid > 0) {
		wait(NULL);
		test_dbg("child process[%d] exit\n", ps_pid);
	} else {
		test_dbg("child process[%d] exiting\n", ps_pid);
		exit(0);
	}
	EXPECT_EQ(0, cmd_stop(&cmd_hd));
}

/*library cpu to mcu reliability test: multiprocess one-chan*/
TEST_F(IPCFHALTest, test_rely_cpu2mcu_mulps_chan1_24h) {
	int32_t ret = 0;
	int32_t chan_id = 0;
	const char *chan_name = "cpu2mcu_ins3ch0";
	const char *json_path = CFG_FILE;
	pid_t ps_pid;
	struct th_arg_t tx_arg0;

	ps_pid = fork();
	if (ps_pid < 0) {
		EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	}
	ASSERT_TRUE(ps_pid >= 0);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&tx_arg0.ch,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	ret = hb_ipcfhal_config(&tx_arg0.ch);
	if (ret == 0 || ret == -5) {
		test_dbg("case pass\n");
	}

	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	if (ps_pid > 0) {
		wait(NULL);
		test_dbg("child process[%d] exit\n", ps_pid);
	} else {
		test_dbg("child process[%d] exiting\n", ps_pid);
		exit(0);
	}
}

/*Acore与Rcore init->send->recv->deinit，kill case process then restart case*/
TEST_F(IPCFHALTest, test_abnormal_cpu2mcu_multh_chan2_24h) {
	const char *json_path = CFG_FILE;
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0, tx_arg1;
	uint8_t cmd_tx_data[TEST_32B_LEN] = {"IpcTest_Start_LoopBack"};
	ipcfhal_chan_t cmd_hd;
	int32_t runtime = g_RunTime;
	int32_t length = g_Length;
	int32_t sleeptime = g_Period * 1000;

	EXPECT_EQ(0, cmd_start(&cmd_hd, cmd_tx_data, sizeof(cmd_tx_data)));
	EXPECT_EQ(0,
		hb_ipcfhal_getchan_byjson(
		"cpu2mcu_ins3ch0",
		&tx_arg0.ch,
		json_path));
	EXPECT_EQ(1,
		hb_ipcfhal_getchan_byjson(
		"cpu2mcu_ins3ch1",
		&tx_arg1.ch,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg1.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg1.ch));
	sleep(TEST_SLEEP);
	tx_arg0.data_len = length;
	tx_arg1.data_len = length;
	tx_arg0.sleeptime = sleeptime;
	tx_arg1.sleeptime = sleeptime;
	tx_arg0.Is_Enable = true;
	tx_arg1.Is_Enable = true;
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg1));
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0.ch
	EXPECT_EQ(0, pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg1));//recv by tx_arg1.ch
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)runtime) &&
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
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0.ch));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg1.ch));
	EXPECT_EQ(0, cmd_stop(&cmd_hd));
}
#endif

/*Acore与Rcore send->recv，kill case process then restart case*/
TEST_F(IPCFHALTest, test_abnormal_cpu2mcu_tx_rx) {
	int32_t chan_id = 0;
	ipcfhal_chan_t chan_handle;
	int32_t timeout = TEST_TIMEOUT_VAL;
	uint8_t tx_data[TEST_4KB_LEN] = {0};
	uint8_t rx_data[TEST_4KB_LEN] = {0};
	struct timespec test_start_time, test_cur_time;
	uint8_t cmd_tx_data[TEST_32B_LEN] = {"IpcTest_Start_LoopBack"};
	const char *chan_name = "cpu2mcu_ins3ch0";
	ipcfhal_chan_t cmd_hd;
	int32_t runtime = g_RunTime;
	int32_t data_len = g_Length;

	EXPECT_EQ(0, cmd_start(&cmd_hd, cmd_tx_data, sizeof(cmd_tx_data)));
	memset(tx_data, 0, data_len);
	memset(rx_data, 0, data_len);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		chan_name,
		&chan_handle,
		CFG_FILE));
	EXPECT_EQ(0, hb_ipcfhal_init(&chan_handle));
	EXPECT_EQ(0, hb_ipcfhal_config(&chan_handle));
	clock_gettime(CLOCK_REALTIME, &test_start_time);
	clock_gettime(CLOCK_REALTIME, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < runtime) {
		EXPECT_LE(0,
			hb_ipcfhal_send(
			tx_data,
			data_len,
			&chan_handle));
		EXPECT_LE(0,
			hb_ipcfhal_recv(
			rx_data,
			sizeof(rx_data),
			timeout,
			&chan_handle));
		clock_gettime(CLOCK_REALTIME, &test_cur_time);
	}
	EXPECT_EQ(0, hb_ipcfhal_deinit(&chan_handle));
	EXPECT_EQ(0, cmd_stop(&cmd_hd));
}

/*Acore init->config->init，kill case process then restart case*/
TEST_F(IPCFHALTest, test_abnormal_cpu2mcu_init_deinit) {
	int32_t chan_id = 0;
	ipcfhal_chan_t chan_handle;
	struct timespec test_start_time, test_cur_time;
	const char *chan_name = "cpu2mcu_ins3ch0";
	int32_t runtime = g_RunTime;

	clock_gettime(CLOCK_REALTIME, &test_start_time);
	clock_gettime(CLOCK_REALTIME, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < runtime) {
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

static inline bool get_thread_status(struct th_arg_t (*tx_arg0)[16], int32_t chan_num)
{
	uint32_t thread_status = 0u;
	for (int i = 0; i < chan_num; i++) {
		for (int j = 0; j < chan_num; j++) {
			if (tx_arg0[i][j].Is_Enable == false) {
				thread_status++;
			}
		}
	}

	if (thread_status == 0u) {
		return true;
	} else {
		return false;
	}
}

static inline void stop_thread_status(struct th_arg_t (*tx_arg0)[16], int32_t chan_num)
{
	for (int i = 0; i < chan_num; i++) {
		for (int j = 0; j < chan_num; j++) {
			tx_arg0[i][j].Is_Enable = false;
		}
	}
}

#ifdef LIBIPCF_LONG_TIME
/*library cpu to mcu reliability test: multithreaded num-chan*/
TEST_F(IPCFHALTest, test_rely_cpu2mcu_multh_24h) {
	pthread_t tid_tx0[16][16] = {0};
	pthread_t tid_rx0[16][16] = {0};
	struct timespec test_start_time, test_cur_time;
	struct th_arg_t tx_arg0[16][16];
	int32_t runtime = g_RunTime;
	int32_t length = g_Length;
	int32_t sleeptime = g_Period;
	int32_t chan_num = g_Thread;
	char chan_name[64];
	bool run_status = true;
	int32_t direction = g_Direction;
	uint64_t tx_bandwidth = 0llu;
	uint64_t rx_bandwidth = 0llu;

	for (int i = 0; i < chan_num; i++) {
		for (int j = 0; j < chan_num; j++) {
			/* config channel info*/
			tx_arg0[i][j].ch.instance = i;
			tx_arg0[i][j].ch.id = j;
			tx_arg0[i][j].ch.fifo_size = 64000;
			tx_arg0[i][j].ch.fifo_type = 0;
			tx_arg0[i][j].ch.ipcf_hal.pkg_size_max = 8192;
			(void)snprintf(chan_name, 64, "cpu2mcu_ins%dch%d", i, j);
			memcpy(tx_arg0[i][j].ch.name, chan_name, sizeof(chan_name));
			memcpy(tx_arg0[i][j].ch.ipcf_dev.dev_path, "/dev/ipcdrv", sizeof("/dev/ipcdrv"));
			memcpy(tx_arg0[i][j].ch.ipcf_dev.dev_name, "ipcdrv", sizeof("ipcdrv"));
			EXPECT_EQ(0, hb_ipcfhal_init(&tx_arg0[i][j].ch));
			EXPECT_EQ(0, hb_ipcfhal_config(&tx_arg0[i][j].ch));
			tx_arg0[i][j].data_len = length;
			tx_arg0[i][j].sleeptime = sleeptime;
			tx_arg0[i][j].Is_Enable = true;
			tx_arg0[i][j].tx_bandwidth = 0llu;
			tx_arg0[i][j].rx_bandwidth = 0llu;
			if (direction == DIRECT_TX_THREAD || direction == DIRECT_DUAL_THREAD) {
				EXPECT_EQ(0, pthread_create(&tid_tx0[i][j], NULL, tx_bandwidth_pthread, &tx_arg0[i][j]));
			}

			if (direction == DIRECT_RX_THREAD || direction == DIRECT_DUAL_THREAD) {
				EXPECT_EQ(0, pthread_create(&tid_rx0[i][j], NULL, rx_bandwidth_pthread, &tx_arg0[i][j]));//recv by tx_arg0.ch
			}
		}
	}
	run_status = get_thread_status(tx_arg0, chan_num);
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < (long)runtime) && run_status) {
		sleep(TEST_SLEEP);
		run_status = get_thread_status(tx_arg0, chan_num);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	run_status = get_thread_status(tx_arg0, chan_num);
	EXPECT_TRUE(run_status);
	stop_thread_status(tx_arg0, chan_num);
	sleep(TEST_SLEEP);
	for (int i = 0; i < chan_num; i++) {
		for (int j = 0; j < chan_num; j++) {
			pthread_detach(tid_tx0[i][j]);
			pthread_detach(tid_rx0[i][j]);
		}
	}
	sleep(TEST_SLEEP);
	for (int i = 0; i < chan_num; i++) {
		for (int j = 0; j < chan_num; j++) {
			EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_arg0[i][j].ch));
		}
	}
	sleep(TEST_SLEEP);
	for (int i = 0; i < chan_num; i++) {
		for (int j = 0; j < chan_num; j++) {
			tx_bandwidth += tx_arg0[i][j].tx_bandwidth;
			rx_bandwidth += tx_arg0[i][j].rx_bandwidth;
		}
	}
	tx_bandwidth = tx_bandwidth / (uint64_t)runtime / 1024llu;
	rx_bandwidth = rx_bandwidth / (uint64_t)runtime / 1024llu;
	test_dbg("all channel[%d] tx_bandwidth[%luKB/S] rx_bandwidth[%luKB/S] time[%ds] period[%d] buf_size[%dBytes]\n",
		chan_num * chan_num, tx_bandwidth, rx_bandwidth, runtime, sleeptime, length);
}
#endif


/******************************************************************************/
/*----------------------------------testability testing-----------------------*/
/******************************************************************************/
/*library testability test all case*/
/*library testability test: statistic*/
TEST_F(IPCFHALTest, test_test_statistic) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_DATA_LEN] = {0, 1, 2, 3, 4 ,5, 6, 7};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	int32_t tx_fd = 0, rx_fd = 0;
	char *tx_buf;
	char *rx_buf;

	tx_buf = (char *)malloc(DEV_README_BUFSIZE);
	ASSERT_TRUE(tx_buf != NULL);
	rx_buf = (char *)malloc(DEV_README_BUFSIZE);
	if (rx_buf == NULL) {
		free(tx_buf);
	}
	ASSERT_TRUE(rx_buf != NULL);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	tx_fd = open(TX_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, tx_fd);
	rx_fd = open(RX_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, rx_fd);
	if (tx_fd >= 0 && rx_fd >= 0) {
		memset(tx_buf, 0, sizeof(DEV_README_BUFSIZE));
		memset(rx_buf, 0, sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(tx_fd, tx_buf, DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(rx_fd, rx_buf, DEV_README_BUFSIZE));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
		EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &rx_hd));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_hd));
		EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
		EXPECT_LT(0, read(tx_fd, tx_buf, DEV_README_BUFSIZE));
		EXPECT_LT(0, read(rx_fd, rx_buf, DEV_README_BUFSIZE));
		sleep(TEST_SLEEP);
		test_dbg("\n%s\n", tx_buf);
		test_dbg("\n%s\n", rx_buf);
	}
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
	if (rx_fd >= 0) {
		close(rx_fd);
	}
	if (tx_fd >= 0) {
		close(tx_fd);
	}
	free(rx_buf);
	free(tx_buf);
}

/*library testability test: tsdump*/
TEST_F(IPCFHALTest, test_test_tsdump) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_DATA_LEN] = {0, 1, 2, 3, 4 ,5, 6, 7};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	int32_t tx_fd = 0, rx_fd = 0;
	char *tx_buf;
	char *rx_buf;

	tx_buf = (char *)malloc(DEV_DUMP_BUFSIZE);
	ASSERT_TRUE(tx_buf != NULL);
	rx_buf = (char *)malloc(DEV_DUMP_BUFSIZE);
	if (rx_buf == NULL) {
		free(tx_buf);
	}
	ASSERT_TRUE(rx_buf != NULL);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	tx_fd = open(TX_TSDUMP_PATH, O_RDWR);
	EXPECT_LE(0, tx_fd);
	rx_fd = open(RX_TSDUMP_PATH, O_RDWR);
	EXPECT_LE(0, rx_fd);
	if (tx_fd >= 0 && rx_fd >= 0) {
		memset(tx_buf, 0, DEV_DUMP_BUFSIZE);
		memset(rx_buf, 0, DEV_DUMP_BUFSIZE);
		(void)snprintf(tx_buf, TEST_DATA_LEN, "%d", chan_id);
		(void)snprintf(rx_buf, TEST_DATA_LEN, "%d", chan_id);
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
		EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &rx_hd));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_hd));
		EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
		EXPECT_LT(0, read(tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_LT(0, read(rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		sleep(TEST_SLEEP);
		test_dbg("\n%s\n", tx_buf);
		test_dbg("\n%s\n", rx_buf);
		(void)snprintf(tx_buf, TEST_DATA_LEN, "%d", TEST_INVALID_CH_MIN);
		(void)snprintf(rx_buf, TEST_DATA_LEN, "%d", TEST_INVALID_CH_MIN);
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
	}
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
	if (rx_fd >= 0) {
		close(rx_fd);
	}
	if (tx_fd >= 0) {
		close(tx_fd);
	}
	free(rx_buf);
	free(tx_buf);
}

/*library testability test: wdump*/
TEST_F(IPCFHALTest, test_test_wdump) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_DATA_LEN] = {0, 1, 2, 3, 4 ,5, 6, 7};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	int32_t tx_fd = 0, rx_fd = 0;
	char *tx_buf;
	char *rx_buf;

	tx_buf = (char *)malloc(DEV_DUMP_BUFSIZE);
	ASSERT_TRUE(tx_buf != NULL);
	rx_buf = (char *)malloc(DEV_DUMP_BUFSIZE);
	if (rx_buf == NULL) {
		free(tx_buf);
	}
	ASSERT_TRUE(rx_buf != NULL);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	tx_fd = open(TX_WDUMP_PATH, O_RDWR);
	EXPECT_LE(0, tx_fd);
	rx_fd = open(RX_WDUMP_PATH, O_RDWR);
	EXPECT_LE(0, rx_fd);
	if (tx_fd >= 0 && rx_fd >= 0) {
		memset(tx_buf, 0, DEV_DUMP_BUFSIZE);
		memset(rx_buf, 0, DEV_DUMP_BUFSIZE);
		(void)snprintf(tx_buf, TEST_DATA_LEN, "%d", chan_id);
		(void)snprintf(rx_buf, TEST_DATA_LEN, "%d", chan_id);
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
		EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &rx_hd));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_hd));
		EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
		EXPECT_LT(0, read(tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_LT(0, read(rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		sleep(TEST_SLEEP);
		test_dbg("\n%s\n", tx_buf);
		test_dbg("\n%s\n", rx_buf);
		(void)snprintf(tx_buf, TEST_DATA_LEN, "%d", TEST_INVALID_CH_MIN);
		(void)snprintf(rx_buf, TEST_DATA_LEN, "%d", TEST_INVALID_CH_MIN);
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
	}
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
	if (rx_fd >= 0) {
		close(rx_fd);
	}
	if (tx_fd >= 0) {
		close(tx_fd);
	}
	free(rx_buf);
	free(tx_buf);
}

/*library testability test: rdump*/
TEST_F(IPCFHALTest, test_test_rdump) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_DATA_LEN] = {0, 1, 2, 3, 4 ,5, 6, 7};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	int32_t tx_fd = 0, rx_fd = 0;
	char *tx_buf;
	char *rx_buf;

	tx_buf = (char *)malloc(DEV_DUMP_BUFSIZE);
	ASSERT_TRUE(tx_buf != NULL);
	rx_buf = (char *)malloc(DEV_DUMP_BUFSIZE);
	if (rx_buf == NULL) {
		free(tx_buf);
	}
	ASSERT_TRUE(rx_buf != NULL);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	tx_fd = open(TX_RDUMP_PATH, O_RDWR);
	EXPECT_LE(0, tx_fd);
	rx_fd = open(RX_RDUMP_PATH, O_RDWR);
	EXPECT_LE(0, rx_fd);
	if (tx_fd >= 0 && rx_fd >= 0) {
		memset(tx_buf, 0, DEV_DUMP_BUFSIZE);
		memset(rx_buf, 0, DEV_DUMP_BUFSIZE);
		(void)snprintf(tx_buf, TEST_DATA_LEN, "%d", chan_id);
		(void)snprintf(rx_buf, TEST_DATA_LEN, "%d", chan_id);
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
		EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &rx_hd));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_hd));
		EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
		EXPECT_LT(0, read(tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_LT(0, read(rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		sleep(TEST_SLEEP);
		test_dbg("\n%s\n", tx_buf);
		test_dbg("\n%s\n", rx_buf);
		(void)snprintf(tx_buf, TEST_DATA_LEN, "%d", TEST_INVALID_CH_MIN);
		(void)snprintf(rx_buf, TEST_DATA_LEN, "%d", TEST_INVALID_CH_MIN);
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
	}
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
	if (rx_fd >= 0) {
		close(rx_fd);
	}
	if (tx_fd >= 0) {
		close(tx_fd);
	}
	free(rx_buf);
	free(tx_buf);
}

/*library testability test: dumplen*/
TEST_F(IPCFHALTest, test_test_dumplen) {
	int32_t chan_id = TEST_CHAN_ID;
	const char *tx_name = "cpu2cpu_ins5ch0";
	const char *rx_name = "cpu2cpu_ins6ch0";
	ipcfhal_chan_t tx_hd, rx_hd;
	const char *json_path = CFG_FILE;
	uint8_t tx_data[TEST_DATA_LEN] = {0, 1, 2, 3, 4 ,5, 6, 7};
	uint8_t rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;
	int32_t wdump_tx_fd = 0, wdump_rx_fd = 0;
	int32_t rdump_tx_fd = 0, rdump_rx_fd = 0;
	int32_t dumplen_tx_fd = 0, dumplen_rx_fd = 0;
	char *tx_buf;
	char *rx_buf;

	tx_buf = (char *)malloc(DEV_DUMP_BUFSIZE);
	ASSERT_TRUE(tx_buf != NULL);
	rx_buf = (char *)malloc(DEV_DUMP_BUFSIZE);
	if (rx_buf == NULL) {
		free(tx_buf);
	}
	ASSERT_TRUE(rx_buf != NULL);
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		tx_name,
		&tx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&tx_hd));
	EXPECT_EQ(chan_id,
		hb_ipcfhal_getchan_byjson(
		rx_name,
		&rx_hd,
		json_path));
	EXPECT_EQ(0, hb_ipcfhal_init(&rx_hd));
	EXPECT_EQ(0, hb_ipcfhal_config(&rx_hd));
	wdump_tx_fd = open(TX_WDUMP_PATH, O_RDWR);
	EXPECT_LE(0, wdump_tx_fd);
	wdump_rx_fd = open(RX_WDUMP_PATH, O_RDWR);
	EXPECT_LE(0, wdump_rx_fd);
	rdump_tx_fd = open(TX_RDUMP_PATH, O_RDWR);
	EXPECT_LE(0, rdump_tx_fd);
	rdump_rx_fd = open(RX_RDUMP_PATH, O_RDWR);
	EXPECT_LE(0, rdump_rx_fd);
	dumplen_tx_fd = open(TX_DUMPLEN_PATH, O_RDWR);
	EXPECT_LE(0, dumplen_tx_fd);
	dumplen_rx_fd = open(RX_DUMPLEN_PATH, O_RDWR);
	EXPECT_LE(0, dumplen_rx_fd);
	if (wdump_tx_fd >= 0 && wdump_rx_fd >= 0 &&
	    rdump_tx_fd >= 0 && rdump_rx_fd >= 0 &&
	    dumplen_tx_fd >= 0 && dumplen_rx_fd >= 0) {
		memset(tx_buf, 0, DEV_DUMP_BUFSIZE);
		memset(rx_buf, 0, DEV_DUMP_BUFSIZE);
		(void)snprintf(tx_buf, TEST_DATA_LEN, "%d", chan_id);
		(void)snprintf(rx_buf, TEST_DATA_LEN, "%d", chan_id);
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(wdump_tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(wdump_rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(rdump_tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(rdump_rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		sleep(TEST_SLEEP);
		(void)snprintf(tx_buf, TEST_DATA_LEN, "%u", 16u);
		(void)snprintf(rx_buf, TEST_DATA_LEN, "%u", 16u);
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(dumplen_tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(dumplen_rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		sleep(TEST_SLEEP);
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &tx_hd));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &rx_hd));
		EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
		sleep(TEST_SLEEP);
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_send(tx_data, TEST_DATA_LEN, &rx_hd));
		EXPECT_EQ(TEST_DATA_LEN, hb_ipcfhal_recv(rx_data, TEST_DATA_LEN, timeout, &tx_hd));
		EXPECT_EQ(0, check_data(tx_data, rx_data, TEST_DATA_LEN));
		memset(tx_buf, 0, DEV_DUMP_BUFSIZE);
		memset(rx_buf, 0, DEV_DUMP_BUFSIZE);
		EXPECT_LT(0, read(dumplen_tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_LT(0, read(dumplen_rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		sleep(TEST_SLEEP);
		test_dbg("\n%s\n", tx_buf);
		test_dbg("\n%s\n", rx_buf);
		sleep(TEST_SLEEP);
		memset(tx_buf, 0, DEV_DUMP_BUFSIZE);
		memset(rx_buf, 0, DEV_DUMP_BUFSIZE);
		EXPECT_LT(0, read(rdump_tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_LT(0, read(rdump_rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		sleep(TEST_SLEEP);
		test_dbg("\n%s\n", tx_buf);
		test_dbg("\n%s\n", rx_buf);
		sleep(TEST_SLEEP);
		memset(tx_buf, 0, DEV_DUMP_BUFSIZE);
		memset(rx_buf, 0, DEV_DUMP_BUFSIZE);
		EXPECT_LT(0, read(wdump_tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_LT(0, read(wdump_rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		sleep(TEST_SLEEP);
		test_dbg("\n%s\n", tx_buf);
		test_dbg("\n%s\n", rx_buf);
		memset(tx_buf, 0, DEV_DUMP_BUFSIZE);
		memset(rx_buf, 0, DEV_DUMP_BUFSIZE);
		(void)snprintf(tx_buf, TEST_DATA_LEN, "%u", 0u);
		(void)snprintf(rx_buf, TEST_DATA_LEN, "%u", 0u);
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(dumplen_tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(dumplen_rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		memset(tx_buf, 0, DEV_DUMP_BUFSIZE);
		memset(rx_buf, 0, DEV_DUMP_BUFSIZE);
		(void)snprintf(tx_buf, TEST_DATA_LEN, "%d", TEST_INVALID_CH_MIN);
		(void)snprintf(rx_buf, TEST_DATA_LEN, "%d", TEST_INVALID_CH_MIN);
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(rdump_tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(rdump_rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(wdump_tx_fd, tx_buf, DEV_DUMP_BUFSIZE));
		EXPECT_EQ(DEV_DUMP_BUFSIZE, write(wdump_rx_fd, rx_buf, DEV_DUMP_BUFSIZE));
	}
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_ipcfhal_deinit(&tx_hd));
	EXPECT_EQ(0, hb_ipcfhal_deinit(&rx_hd));
	if (dumplen_rx_fd >= 0) {
		close(dumplen_rx_fd);
	}
	if (dumplen_tx_fd >= 0) {
		close(dumplen_tx_fd);
	}
	if (rdump_rx_fd >= 0) {
		close(rdump_rx_fd);
	}
	if (rdump_tx_fd >= 0) {
		close(rdump_tx_fd);
	}
	if (rdump_rx_fd >= 0) {
		close(rdump_rx_fd);
	}
	if (rdump_tx_fd >= 0) {
		close(rdump_tx_fd);
	}
	free(rx_buf);
	free(tx_buf);
}
