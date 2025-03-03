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
#include <sys/syscall.h>
#include <pthread.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#include "gtest/gtest.h"
#include "hb_rpmsg_interface.h"
#include "include/common.h"

#define TAG "[AcoreRpmsgApiTest]"

/*param info*/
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

#define TEST_DATA_240B		(240)

#define TEST_256B_LEN		(256)

#define VALID_SERVER_NAME	"dcore0_rpmsg_op"
#define MUL_SERVER_NAME		"dcore0_rpmsg_bpu"

#define RPMSG_NAME_SIZE (32)

struct rpmsg_handle {
	char server_name[RPMSG_NAME_SIZE];/**< server name*/
	int32_t fd;/** device fd*/
};

class AcoreRpmsgApiTest : public testing::Test {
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

};

/******************************************************************************/
/*----------------------------------api testing-------------------------------*/
/******************************************************************************/
/*library ipcfhal single api case*/
TEST_F(AcoreRpmsgApiTest, test_api_param_version) {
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

/* const char *hb_rpmsg_error_message(int32_t error_code); */
TEST_F(AcoreRpmsgApiTest, test_api_param_strerror) {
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

TEST_F(AcoreRpmsgApiTest, test_api_hb_rpmsg_connect_server) {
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

TEST_F(AcoreRpmsgApiTest, test_api_hb_rpmsg_disconnect_server) {
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle handle2 = {};

	ASSERT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	//当handle=NULL时断开连接
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_disconnect_server(NULL));

	//当handle=已启动的server句柄时断开连接
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当handle=已停止的server句柄时断开连接
	EXPECT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_disconnect_server(handle));

	//当handle=非法句柄断开连接
	EXPECT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_disconnect_server(&handle2));
}

TEST_F(AcoreRpmsgApiTest, test_api_hb_rpmsg_send) {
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

TEST_F(AcoreRpmsgApiTest, test_api_hb_rpmsg_recv) {
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle handle2;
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
	//当handle=非法句柄接收数据
	EXPECT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_recv(&handle2, rx_data, RPMSG_SIZE));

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

TEST_F(AcoreRpmsgApiTest, test_api_hb_rpmsg_send_timeout) {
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

TEST_F(AcoreRpmsgApiTest, test_api_hb_rpmsg_recv_timeout) {
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle handle2;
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
	EXPECT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_recv_timeout(&handle2, rx_data, RPMSG_SIZE, timeout));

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
