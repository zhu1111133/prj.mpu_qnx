/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <time.h>
#include <sys/mman.h>
#if !defined(RPMSG_QNX)
#include <sys/syscall.h>
#endif
#include <pthread.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#include "gtest/gtest.h"
#include "hb_rpmsg_interface.h"

/*param info*/
#define TEST_LOOP_TIMES		(5)
#define TEST_RELY_TIME		(10800L)//(86400L)//s, 24h
#define PERF_RPMSG_TIME		(1000000L)//ns, 1ms
#define PERF_BIT_CNT		(3)
#define PERF_LOOP_CNT		(1 << PERF_BIT_CNT)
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
#define TEST_DATA_LEN		(32)
#define TEST_DATA_240B		(240)
#define TEST_DATA_INVALID_LEN	(512)
#define TEST_DATA_MIN_LEN	(0)
#define TEST_DATA_OVERFLOW_LEN	(1)
#define TEST_TIMEOUT_INVAL	(-1)
#define TEST_TIMEOUT_VAL	(1000)
#define TEST_SV			(0)
#define TEST_32B_LEN		(32)
#define TEST_256B_LEN		(256)
#define TEST_512B_LEN		(512)
#define TEST_1KB_LEN		(1024)
#define TEST_16KB_LEN		(0x4000)
#define TEST_SLEEP		(1)//s
#define TEST_USLEEP		(100000)//s
#define DEV_README_BUFSIZE	(2048u)
#define DEV_DUMP_BUFSIZE	(128u)

#define VALID_TEST_NO_MIN	(1)
#define VALID_TEST_NO_MAX	(20)
#define INVALID_SERVER_NAME	"invalid_server_name"
#define VALID_SERVER_NAME	"dcore0_rpmsg_op"
#define NOTSTART_SERVER_NAME	"dcore0_acore_diag_errcode"
#define MUL_SERVER_NAME		"dcore0_rpmsg_bpu"
#define RECV_NOBLOCK_FLAGS	'r'
#define RECV_BLOCK_FLAGS	'b'
#define RECV_240BYTES_FLAGS	'l'
#define OP_STATISTIC_PATH	"/proc/rpmsg_server/dcore0_rpmsg_op/statistics"
#define BPU_STATISTIC_PATH	"/proc/rpmsg_server/dcore0_rpmsg_bpu/statistics"
#define HEART_STATISTIC_PATH	"/proc/rpmsg_server/dcore0_acore_heart//statistics"
#define DIAG_STATISTIC_PATH	"/proc/rpmsg_server/dcore0_acore_diag_errcode/statistics"
#define DEVOP_STATISTIC_PATH	"/proc/rpmsg_server/dcore0_device_op/statistics"
#define TEST_INVALID_TIMEOUT	(-1)

enum test_type_e
{
	API_TEST = 1,
	FUNCTION_TEST,
	PERFORMANCE_TEST,
	SCENARIO_TEST,
	RELIABILITY_TEST,
	TESTABILITY_TEST
};

class RPMSGTest : public testing::Test {
protected:
	static void SetUpTestCase() {
		std::cout << "Setup CaseTest RPMSGTest" << std::endl;
	}

	static void TearDownTestCase() {
		std::cout << "Tear down CaseTest RPMSGTest" << std::endl;
	}

public:
	void SetUp() override {
		// init
		;

	}

	void TearDown() override {
		// deinit
		;
	}
};

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------------assistant function-----------------------*/
/******************************************************************************/
void *tx_pthread(void *argv)
{
	int32_t ret = 0;
	struct th_arg {
		struct rpmsg_handle *handle;
		bool Is_Enable;
	} *pth_arg;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};

	pth_arg = (struct th_arg *)argv;
	while (pth_arg->Is_Enable) {
		ret = hb_rpmsg_send(pth_arg->handle, tx_data, TEST_DATA_LEN);
		if (ret < 0) {
			test_err("user send failed: %d\n", ret);
			pth_arg->Is_Enable = false;
			break;
		}
		usleep(TEST_USLEEP);
	}

	return NULL;
}

void *rx_pthread(void *argv)
{
	int32_t ret = 0;
	struct th_arg {
		struct rpmsg_handle *handle;
		bool Is_Enable;
	} *pth_arg;
	char rx_data[TEST_DATA_LEN] = {0};

	pth_arg = (struct th_arg *)argv;
	while (pth_arg->Is_Enable) {
		ret = hb_rpmsg_recv(pth_arg->handle, rx_data, TEST_DATA_LEN);
		if (ret < 0 && ret != -RPMSG_ERR_TIMEOUT) {
			test_err("user recv failed: %d\n", ret);
			pth_arg->Is_Enable = false;
			break;
		}
		usleep(TEST_USLEEP);
	}

	return NULL;
}
/******************************************************************************/
/*----------------------------------api testing-------------------------------*/
/******************************************************************************/
/*library ipcfhal single api case*/
TEST_F(RPMSGTest, test_api_param_version) {
	uint32_t major, minor, patch;

	// get version by valid paramter
	EXPECT_EQ(0, hb_rpmsg_get_version(&major, &minor, &patch));
	EXPECT_EQ(major, TEST_MAJOR);
	EXPECT_EQ(minor, TEST_MINOR);
	EXPECT_EQ(patch, TEST_PATCH);

	// get version by invalid paramter
	EXPECT_EQ(-EINVAL, hb_rpmsg_get_version(NULL, &minor, &patch));
	EXPECT_EQ(-EINVAL, hb_rpmsg_get_version(&major, NULL, &patch));
	EXPECT_EQ(-EINVAL, hb_rpmsg_get_version(&major, &minor, NULL));
	EXPECT_EQ(-EINVAL, hb_rpmsg_get_version(NULL, NULL, NULL));
}

TEST_F(RPMSGTest, test_api_param_strerror) {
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
	EXPECT_STREQ("unclassed error code", hb_rpmsg_error_message(err_code));

	// error code to string description by invalid error code: min
	err_code = ERRCODE_INVALID;
	EXPECT_STREQ("invalid error code", hb_rpmsg_error_message(err_code));

	// error code to string description by invalid error code: max
	err_code = ERRCODE_MAX - 1;
	EXPECT_STREQ("invalid error code", hb_rpmsg_error_message(err_code));
}

/*library connect api valid value test --> valid param*/
TEST_F(RPMSGTest, test_api_single_connect_valid) {
	struct rpmsg_handle *handle = NULL;

	/*block and noc crc connect*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*noblock and no crc connect*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*block and crc check connect*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME,
			RPMSG_F_BLOCK | RPMSG_F_CRC_CHECK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*noblock and crc check connect*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME,
			RPMSG_F_NONBLOCK | RPMSG_F_CRC_CHECK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library connect api invalid value test --> invalid param*/
TEST_F(RPMSGTest, test_api_single_connect_invalid) {
	struct rpmsg_handle *handle = NULL;

	/*invalid server name*/
	ASSERT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_connect_server(INVALID_SERVER_NAME,
			RPMSG_F_BLOCK, 0, &handle));
	/*NULL server name*/
	ASSERT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_connect_server(NULL,
			RPMSG_F_BLOCK, 0, &handle));
	/*NULL handle*/
	ASSERT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_connect_server(NULL,
			RPMSG_F_BLOCK, 0, NULL));

	/*block and timeout < 0*/
	ASSERT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_connect_server(NULL,
			RPMSG_F_BLOCK, TEST_INVALID_TIMEOUT, NULL));
}

/*library connect repeated call test*/
TEST_F(RPMSGTest, test_api_single_connect_repeat) {
	/*repeat*/
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle *repeat_handle = NULL;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &repeat_handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(repeat_handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library disconnect api valid value test --> valid param*/
TEST_F(RPMSGTest, test_api_single_disconnect_valid) {
	struct rpmsg_handle *handle = NULL;

	/*block and noc crc connect*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library disconnect api invalid value test --> invalid param*/
TEST_F(RPMSGTest, test_api_single_disconnect_invalid) {
	/*handle is NULL*/
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_disconnect_server(NULL));
}

/*library disconnect repeated call test*/
TEST_F(RPMSGTest, test_api_single_disconnect_repeat) {
	/*repeat*/
	struct rpmsg_handle *handle = NULL;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_disconnect_server(handle));
}

/*library send api valid value test --> valid param*/
TEST_F(RPMSGTest, test_api_single_send_valid) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library send api invalid value test --> invalid param*/
TEST_F(RPMSGTest, test_api_single_send_invalid) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {0};

	/*handle is NULL*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(NULL, tx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*data is NULL*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(handle, NULL, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*len is invalid*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(handle, tx_data, TEST_DATA_MIN_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library recv api valid value test --> valid param*/
TEST_F(RPMSGTest, test_api_single_recv_valid) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};
	char rx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library recv api invalid value test --> invalid param*/
TEST_F(RPMSGTest, test_api_single_recv_invalid) {
	struct rpmsg_handle *handle = NULL;
	char rx_data[TEST_DATA_LEN] = {0};

	/*handle is NULL*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(NULL, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*data is NULL*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(handle, NULL, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*len is invalid*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(handle, rx_data, TEST_DATA_MIN_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library sendtimeout api valid value test --> valid param*/
TEST_F(RPMSGTest, test_api_single_sendtimeout_valid) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send_timeout(handle, tx_data, TEST_DATA_LEN, timeout));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library sendtimeout api invalid value test --> invalid param*/
TEST_F(RPMSGTest, test_api_single_sendtimeout_invalid) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	/*handle is NULL*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(NULL, tx_data, TEST_DATA_LEN, timeout));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*data is NULL*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, NULL, TEST_DATA_LEN, timeout));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*len is invalid*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, tx_data, TEST_DATA_MIN_LEN, timeout));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*timeout is invalid*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, tx_data,
			TEST_DATA_MIN_LEN, TEST_TIMEOUT_INVAL));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library recvtimeout api valid value test --> valid param*/
TEST_F(RPMSGTest, test_api_single_recvtimeout_valid) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};
	int32_t timeout = TEST_TIMEOUT_VAL;
	char rx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
	EXPECT_LE(0, hb_rpmsg_recv_timeout(handle, rx_data, TEST_DATA_LEN, timeout));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library recvtimeout api invalid value test --> invalid param*/
TEST_F(RPMSGTest, test_api_single_recvtimeout_invalid) {
	struct rpmsg_handle *handle = NULL;
	char rx_data[TEST_DATA_LEN] = {0};
	int32_t timeout = TEST_TIMEOUT_VAL;

	/*handle is NULL*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(NULL, rx_data, TEST_DATA_LEN, timeout));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*data is NULL*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, NULL, TEST_DATA_LEN, timeout));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*len is invalid*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, rx_data, TEST_DATA_MIN_LEN, timeout));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	/*timeout is invalid*/
	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, rx_data,
			timeout, TEST_TIMEOUT_INVAL));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api series test: disconnect-->send*/
TEST_F(RPMSGTest, test_api_series_disconnect_send) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
}

/*library api series test: disconnect-->recv*/
TEST_F(RPMSGTest, test_api_series_disconnect_recv) {
	struct rpmsg_handle *handle = NULL;
	char rx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
}

/*library api series test: normal*/
TEST_F(RPMSGTest, test_api_series_normal) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};
	char rx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library api paired loop test: connect-->disconnect*/
TEST_F(RPMSGTest, test_api_loop_connect_disconnect) {
	struct rpmsg_handle *handle = NULL;
	int32_t times = TEST_LOOP_TIMES;

	while (times--) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	}
}

/*library api paired loop test: send-->recv*/
TEST_F(RPMSGTest, test_api_loop_send_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};
	char rx_data[TEST_DATA_LEN] = {0};
	int32_t times = TEST_LOOP_TIMES;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (times--) {
		EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}
/******************************************************************************/
/*----------------------------------function testing--------------------------*/
/******************************************************************************/
/*library functin test all case*/
/*library functin test: connect and disconnect server*/
TEST_F(RPMSGTest, test_func_connect) {
	struct rpmsg_handle *handle = NULL;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: block send*/
TEST_F(RPMSGTest, test_func_block_send) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: block recv*/
TEST_F(RPMSGTest, test_func_block_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};
	char rx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: noblock send*/
TEST_F(RPMSGTest, test_func_noblock_send) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: noblock recv*/
TEST_F(RPMSGTest, test_func_noblock_recv) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};
	char rx_data[TEST_DATA_LEN] = {0};
	int32_t ret = RPMSG_ERR_NO_MEM;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
	while (ret == RPMSG_ERR_NO_MEM) {
		ret = hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN);
	}
	EXPECT_LE(0, ret);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: send oversize*/
TEST_F(RPMSGTest, test_func_send_oversize) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_INVALID_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_SEND_BUF_OVERSIZE,
		hb_rpmsg_send(handle, tx_data, TEST_DATA_INVALID_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: recv overflow*/
TEST_F(RPMSGTest, test_func_recv_overflow) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};
	char rx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN,
		hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
	EXPECT_EQ(RPMSG_ERR_RECV_BUF_OVERFLOW,
		hb_rpmsg_recv(handle, rx_data, TEST_DATA_OVERFLOW_LEN));
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: recv timeout*/
TEST_F(RPMSGTest, test_func_recv_timeout) {
	struct rpmsg_handle *handle = NULL;
	char rx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME,
			RPMSG_F_BLOCK, TEST_TIMEOUT_VAL, &handle));
	EXPECT_EQ(RPMSG_ERR_TIMEOUT,
		hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: recv nomem*/
TEST_F(RPMSGTest, test_func_recv_nomem) {
	struct rpmsg_handle *handle = NULL;
	char rx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_NO_MEM,
		hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library functin test: crc send*/
TEST_F(RPMSGTest, test_func_crc_send) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME,
			RPMSG_F_NONBLOCK | RPMSG_F_CRC_CHECK, 0, &handle));
	EXPECT_EQ(TEST_DATA_LEN,
		hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}
/******************************************************************************/
/*----------------------------------performance testing-----------------------*/
/******************************************************************************/
/*library performance test case*/
/*library performance test: 32bytes*/
TEST_F(RPMSGTest, test_perf_32b) {
	int32_t i = PERF_LOOP_CNT;
	struct timespec test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};
	char rx_data[TEST_DATA_LEN] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	while (i--) {
		test_dbg("send before cnt: %d\n", i);
		EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
		test_dbg("send after cnt: %d\n", i);
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
		test_dbg("recv after cnt: %d\n", i);
	}
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	test_dbg("performance time: %ld[ns]\n",
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) >> PERF_BIT_CNT);
	EXPECT_GT(PERF_RPMSG_TIME,
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) >> PERF_BIT_CNT);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

/*library performance test: 240bytes*/
TEST_F(RPMSGTest, test_perf_240b) {
	int32_t i = PERF_LOOP_CNT;
	struct timespec test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_240B] = {RECV_240BYTES_FLAGS};
	char rx_data[TEST_DATA_240B] = {0};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	while (i--) {
		EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(handle, tx_data, TEST_DATA_240B));
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_240B));
	}
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	test_dbg("performance time: %ld[ns]\n",
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) >> PERF_BIT_CNT);
	EXPECT_GT(PERF_RPMSG_TIME,
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) >> PERF_BIT_CNT);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}
/******************************************************************************/
/*----------------------------------scenario testing--------------------------*/
/******************************************************************************/
/*library cpu and os scenario test case*/
/*library scenario test all case*/
TEST_F(RPMSGTest, test_scen_all) {
	;
}

/******************************************************************************/
/*----------------------------------reliability testing--------------------------*/
/******************************************************************************/
/*library cpu and vdsp reliability test case*/
/*library reliability test: multithreaded two-server*/
TEST_F(RPMSGTest, test_rely_cpu2vdsp_multh_sv2_24h) {
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	int32_t ret = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg {
		struct rpmsg_handle *handle;
		bool Is_Enable;
	} tx_arg0, tx_arg1;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &tx_arg0.handle));
	ret = hb_rpmsg_connect_server(MUL_SERVER_NAME, RPMSG_F_BLOCK, 0, &tx_arg1.handle);
	if (ret < 0) {
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(tx_arg0.handle));
		ASSERT_EQ(0, ret);
	}
	sleep(TEST_SLEEP);
	tx_arg0.Is_Enable = true;
	tx_arg1.Is_Enable = true;
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg1));
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0
	EXPECT_EQ(0, pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg1));//recv by tx_arg1
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) &&
		tx_arg0.Is_Enable && tx_arg1.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	EXPECT_TRUE(tx_arg0.Is_Enable);
	EXPECT_TRUE(tx_arg1.Is_Enable);
	tx_arg0.Is_Enable = false;
	tx_arg1.Is_Enable = false;
	pthread_detach(tid_tx0);
	pthread_detach(tid_tx1);
	pthread_detach(tid_rx0);
	pthread_detach(tid_rx1);
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(tx_arg0.handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(tx_arg1.handle));
}

/*library reliability test: multithreaded one-server*/
TEST_F(RPMSGTest, test_rely_cpu2vdsp_multh_sv1_24h) {
	pthread_t tid_tx0 = 0;
	pthread_t tid_tx1 = 0;
	pthread_t tid_rx0 = 0;
	pthread_t tid_rx1 = 0;
	struct timespec test_start_time, test_cur_time;
	struct th_arg {
		struct rpmsg_handle *handle;
		bool Is_Enable;
	} tx_arg0;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &tx_arg0.handle));
	sleep(TEST_SLEEP);
	tx_arg0.Is_Enable = true;
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_tx1, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0
	EXPECT_EQ(0, pthread_create(&tid_rx1, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) &&
		tx_arg0.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	EXPECT_TRUE(tx_arg0.Is_Enable);
	tx_arg0.Is_Enable = false;
	pthread_detach(tid_tx0);
	pthread_detach(tid_tx1);
	pthread_detach(tid_rx0);
	pthread_detach(tid_rx1);
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(tx_arg0.handle));
}

/*library reliability test: multiprocess two-server*/
TEST_F(RPMSGTest, test_rely_cpu2vdsp_mulps_sv2_24h) {
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	pid_t ps_pid;
	struct th_arg {
		struct rpmsg_handle *handle;
		bool Is_Enable;
	} tx_arg0;

	ps_pid = fork();
	ASSERT_TRUE(ps_pid >= 0);
	if (ps_pid > 0) {
		ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &tx_arg0.handle));
	} else {
		ASSERT_EQ(0, hb_rpmsg_connect_server(MUL_SERVER_NAME, RPMSG_F_BLOCK, 0, &tx_arg0.handle));
	}
	sleep(TEST_SLEEP);
	tx_arg0.Is_Enable = true;
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) &&
		tx_arg0.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	EXPECT_TRUE(tx_arg0.Is_Enable);
	tx_arg0.Is_Enable = false;
	pthread_detach(tid_tx0);
	pthread_detach(tid_rx0);
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(tx_arg0.handle));
	if (ps_pid > 0) {
		wait(NULL);
		test_dbg("child process[%d] exit\n", ps_pid);
	} else {
		test_dbg("child process[%d] exiting\n", ps_pid);
		exit(0);
	}
}

/*library reliability test: multiprocess one-server*/
TEST_F(RPMSGTest, test_rely_cpu2vdsp_mulps_sv1_24h) {
	pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
	struct timespec test_start_time, test_cur_time;
	pid_t ps_pid;
	struct th_arg {
		struct rpmsg_handle *handle;
		bool Is_Enable;
	} tx_arg0;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &tx_arg0.handle));
	ps_pid = fork();
	ASSERT_TRUE(ps_pid >= 0);
	sleep(TEST_SLEEP);
	tx_arg0.Is_Enable = true;
	EXPECT_EQ(0, pthread_create(&tid_tx0, NULL, tx_pthread, &tx_arg0));
	EXPECT_EQ(0, pthread_create(&tid_rx0, NULL, rx_pthread, &tx_arg0));//recv by tx_arg0
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) &&
		tx_arg0.Is_Enable) {
		sleep(TEST_SLEEP);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}
	EXPECT_TRUE(tx_arg0.Is_Enable);
	tx_arg0.Is_Enable = false;
	pthread_detach(tid_tx0);
	pthread_detach(tid_rx0);
	sleep(TEST_SLEEP);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(tx_arg0.handle));
	if (ps_pid > 0) {
		wait(NULL);
		test_dbg("child process[%d] exit\n", ps_pid);
	} else {
		test_dbg("child process[%d] exiting\n", ps_pid);
		exit(0);
	}
}
/******************************************************************************/
/*----------------------------------testability testing-----------------------*/
/******************************************************************************/
/*library testability test all case*/
/*library testability test: rpmsg op server statistics*/
TEST_F(RPMSGTest, test_test_statistics_rpmsg_op) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};
	char rx_data[TEST_DATA_LEN] = {0};
	int32_t fd = 0;
	char *buf = NULL;

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	buf = (char *)malloc(DEV_README_BUFSIZE);
	fd = open(OP_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, fd);
	if (fd >= 0) {
		memset(buf, '\0', sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(fd, buf, DEV_README_BUFSIZE));
		EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
		EXPECT_LE(0, read(fd, buf, DEV_README_BUFSIZE));
		test_dbg("\n%s\n", buf);
		close(fd);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	free(buf);
}

/*library testability test: rpmsg bpu server statistics*/
TEST_F(RPMSGTest, test_test_statistics_rpmsg_bpu) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_LEN] = {RECV_BLOCK_FLAGS};
	char rx_data[TEST_DATA_LEN] = {0};
	int32_t fd = 0;
	char *buf = NULL;

	ASSERT_EQ(0, hb_rpmsg_connect_server(MUL_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	buf = (char *)malloc(DEV_README_BUFSIZE);
	fd = open(BPU_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, fd);
	if (fd >= 0) {
		memset(buf, '\0', sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(fd, buf, DEV_README_BUFSIZE));
		EXPECT_EQ(TEST_DATA_LEN, hb_rpmsg_send(handle, tx_data, TEST_DATA_LEN));
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_LEN));
		EXPECT_LE(0, read(fd, buf, DEV_README_BUFSIZE));
		test_dbg("\n%s\n", buf);
		close(fd);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
	free(buf);
}

/*library testability test: acore heart server statistics*/
TEST_F(RPMSGTest, test_test_statistics_acore_heart) {
	int32_t fd = 0;
	char *buf = NULL;

	buf = (char *)malloc(DEV_README_BUFSIZE);
	fd = open(HEART_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, fd);
	if (fd >= 0) {
		memset(buf, '\0', sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(fd, buf, DEV_README_BUFSIZE));
		EXPECT_LE(0, read(fd, buf, DEV_README_BUFSIZE));
		test_dbg("\n%s\n", buf);
		close(fd);
	}
	free(buf);
}

/*library testability test: acore diag server statistics*/
TEST_F(RPMSGTest, test_test_statistics_acore_diag) {
	int32_t fd = 0;
	char *buf = NULL;

	buf = (char *)malloc(DEV_README_BUFSIZE);
	fd = open(DIAG_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, fd);
	if (fd >= 0) {
		memset(buf, '\0', sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(fd, buf, DEV_README_BUFSIZE));
		EXPECT_LE(0, read(fd, buf, DEV_README_BUFSIZE));
		test_dbg("\n%s\n", buf);
		close(fd);
	}
	free(buf);
}

/*library testability test: device op server statistics*/
TEST_F(RPMSGTest, test_test_statistics_dev_op) {
	int32_t fd = 0;
	char *buf = NULL;

	buf = (char *)malloc(DEV_README_BUFSIZE);
	fd = open(DEVOP_STATISTIC_PATH, O_RDWR);
	EXPECT_LE(0, fd);
	if (fd >= 0) {
		memset(buf, '\0', sizeof(DEV_README_BUFSIZE));
		EXPECT_EQ(DEV_README_BUFSIZE, write(fd, buf, DEV_README_BUFSIZE));
		EXPECT_LE(0, read(fd, buf, DEV_README_BUFSIZE));
		test_dbg("\n%s\n", buf);
		close(fd);
	}
	free(buf);
}
