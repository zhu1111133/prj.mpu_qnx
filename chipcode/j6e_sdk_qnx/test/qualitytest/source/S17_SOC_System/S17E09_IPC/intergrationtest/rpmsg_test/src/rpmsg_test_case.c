#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/io.h>
#include <linux/time.h>
#include <linux/kthread.h>
#include <linux/string.h>
#include <linux/semaphore.h>

#include "testcase.h"
#include "hobot_rpmsg.h"

#define ERRCODE_INVALID		(1)
#define ERRCODE_MAX		(-13)
#define TEST_SV_NUM		(13)
#define INPUT_CONFIG_PATH_LEN	(256u)
#define RPMSG_SIZE		(128)
#define TEST_DATA_240B		(240)
#define TEST_DATA_240B_CRC	(238)
#define TEST_256B_LEN		(256)
#define PERF_CPU2VDSP		(100000ULL)//ns, 100us
#define TIME_SEC_TO_NS		(1000000000L)//seconds convert to nanoseconds

#define VALID_SERVER_NAME	"dcore0_rpmsg_op"
#define HEART_SERVER_NAME	"dcore0_acore_heart"
#define TAG			"[VdspAcoreRpmsgTest]"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
struct th_arg_t {
	struct rpmsg_handle *hd;
	bool Is_Enable;
};
/******************************************************************************/
/*-----------------------------------assistant function-----------------------*/
/******************************************************************************/

static int tx_thread(void *arg)
{
	struct th_arg_t *tharg = (struct th_arg_t *)arg;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	int32_t thread_ret = 0;
	uint64_t count = 0llu;

	while (!kthread_should_stop() && tharg->Is_Enable) {
		count++;
		thread_ret = hb_rpmsg_send(tharg->hd, tx_data, RPMSG_SIZE);
		if (thread_ret < 0) {
			tharg->Is_Enable = false;
			break;
		}

		if (count % 1000ull == 10ull) {
			test_err("tx_thread count[%llu]\n", count);
		}
		msleep(g_Period);
	}

	while(!kthread_should_stop()) {
		msleep(g_Period);
	}

	return thread_ret;
}

static int rx_thread(void *arg)
{
	struct th_arg_t *tharg = (struct th_arg_t *)arg;
	char rx_data[RPMSG_SIZE] = {0};
	int32_t thread_ret = 0;
	uint64_t count = 0llu;

	while (!kthread_should_stop() && tharg->Is_Enable) {
		count++;
		thread_ret = hb_rpmsg_recv(tharg->hd, rx_data, RPMSG_SIZE);;
		if (thread_ret < 0) {
			tharg->Is_Enable = false;
			break;
		}

		if (count % 1000ull == 10ull) {
			test_err("rx_thread count[%llu]\n", count);
		}
		msleep(1);
	}

	while(!kthread_should_stop()) {
		msleep(g_Period);
	}

	return thread_ret;
}


/******************************************************************************/
/*----------------------------------api testing-------------------------------*/
/******************************************************************************/
void test_api_hb_rpmsg_connect_server(void)
{
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle *handle2 = NULL;

	CASE_INIT;

	//当server_name=NULL时，connect_server
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_connect_server(NULL, RPMSG_F_BLOCK, 0, &handle));

	//当server_name=非dts含特殊字符时，connect_server
	EXPECT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_connect_server("*abc_$", RPMSG_F_BLOCK, 0, &handle));

	//当server_name=非dts长字符时，connect_server
	EXPECT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_connect_server("dcore0_rpmsg_bpu_aaaaaaaaaaa",
			RPMSG_F_BLOCK, 0, &handle));

	//建立non_block的连接,当timeout等于0，建立连接
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 2000, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//建立block的连接
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	// 建立non_crc_check的连接
	// 建立crc_check的连接
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME,
			RPMSG_F_BLOCK | RPMSG_F_CRC_CHECK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME,
			RPMSG_F_NONBLOCK | RPMSG_F_CRC_CHECK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	// 当flags超出取值范围的随机数，建立连接
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, -1, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当timeout等于1，建立连接
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 1, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当timeout等于-1，建立连接
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, -1, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当timeout等于100，建立连接
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 100, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当timeout等于-1，flags=block建立连接(无法跳出阻塞状态)
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, -1, &handle));

	//handle=NULL时，建立连接
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 100, NULL));

	//handle=正常句柄结构体时，建立连接
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//handle=指向NULL的指针时，建立连接
	handle = NULL;
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//多次调用建立同一个连接（需要确认是否可以多次建立同一个连接）
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_NONBLOCK, 0, &handle2));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle2));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	CASE_EXIT;
}

void test_api_hb_rpmsg_disconnect_server(void)
{
	struct rpmsg_handle *handle = NULL;

	CASE_INIT;

	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));

	//当handle=NULL时断开连接
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_disconnect_server(NULL));

	//当handle=已启动的server句柄时断开连接
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	//当handle=已停止的server句柄时断开连接
	// EXPECT_EQ(RPMSG_ERR_INVALID_SERVER, hb_rpmsg_disconnect_server(handle));

	// 当handle=非法句柄断开连接(不支持这种场景)
	// EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_disconnect_server(&handle2));

	CASE_EXIT;
}

void test_api_hb_rpmsg_repeat_disconnect_server(void)
{
	struct rpmsg_handle *handle = NULL;
	int32_t ret = 0;
	uint64_t all_cunt = 0llu, rediscnt_fail_cnt = 0llu, discnt_fail_cnt = 0llu, connect_fail_cnt = 0llu;

	CASE_INIT;

	for (uint64_t i = 0llu; i < g_RunTime; i++) {
		all_cunt++;
		handle = NULL;
		ret = hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle);
		if (ret < 0) {
			connect_fail_cnt++;
			test_err("cnt[%llu] connect fail: %d\n", i, ret);
			continue;
		}

		ret = hb_rpmsg_disconnect_server(handle);
		if (ret < 0) {
			discnt_fail_cnt++;
			test_err("cnt[%llu] disconnect fail: %d\n", i, ret);
			continue;
		}

		if (i * 1000u * 10u % g_Period == 10u) {
			test_err("cnt[%llu] allcnt[%llu] cntfail_cnt[%llu] disfail_cnt[%llu] re-disfail_cnt[%llu]\n",
				i, all_cunt, connect_fail_cnt, discnt_fail_cnt, rediscnt_fail_cnt);
		}
		msleep(g_Period);
	}

	if (rediscnt_fail_cnt == 0 && connect_fail_cnt == 0 && discnt_fail_cnt == 0) {
		ret = 0;
	}
	EXPECT_EQ(0, ret);

	CASE_EXIT;
}

void test_api_hb_rpmsg_send(void)
{
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char tx_240data[TEST_DATA_240B] = {"Acorerpmsgtest1#1"};
	char tx_256data[TEST_256B_LEN] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = g_RunTime;

	CASE_INIT;

	//当handle=NULL时发送数据
	test_dbg("handle = NULL\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(NULL, tx_data, sizeof(tx_data)));

	//不建立连接，直接发送
	test_dbg("no connect\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(handle, tx_data, sizeof(tx_data)));

	//当handle=已启动的server句柄时发送数据, len=buf大小，发送数据
	test_dbg("connected\n");
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 10000, &handle));
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send(handle, tx_data, sizeof(tx_data)));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=单字符，发送数据
	test_dbg("single handle\n");
	EXPECT_EQ(sizeof("a"), hb_rpmsg_send(handle, "a", sizeof("a")));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=随机长度，发送数据
	test_dbg("random handle\n");
	EXPECT_EQ(sizeof("adadasdas"), hb_rpmsg_send(handle, "adadasdas", sizeof("adadasdas")));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=240字节字符，发送数据
	test_dbg("buffer len = 240\n");
	EXPECT_EQ((int32_t)sizeof(tx_240data), hb_rpmsg_send(handle, tx_240data, sizeof(tx_240data)));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=NULL，发送数据
	test_dbg("buffer = NULL\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(handle, NULL, sizeof(tx_data)));

	//buf=空字符，发送数据
	test_dbg("buffer block\n");
	EXPECT_EQ(sizeof(""), hb_rpmsg_send(handle, "", sizeof("")));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf>240字节字符，发送数据
	test_dbg("buffer len(256) > 240\n");
	EXPECT_EQ(RPMSG_ERR_SEND_BUF_OVERSIZE, hb_rpmsg_send(handle, tx_256data, sizeof(tx_256data)));

	//len=0，发送数据
	test_dbg("len = 0\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send(handle, tx_data, 0));

	//len=1，发送数据
	test_dbg("len = 1\n");
	EXPECT_EQ(1, hb_rpmsg_send(handle, tx_data, 1));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=240字节长度，len=240，发送数据
	test_dbg("len = 240\n");
	EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(handle, tx_240data, TEST_DATA_240B));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	test_dbg("disconnect\n");
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	CASE_EXIT;
}

void test_api_hb_rpmsg_recv(void)
{
	struct rpmsg_handle *handle = NULL;
	// struct rpmsg_handle handle2;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	char rx_240data[TEST_DATA_240B] = {};
	int32_t sleep_time = g_RunTime;

	CASE_INIT;

	//当handle=NULL时接收数据
	test_dbg("handle = NULL\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(NULL, rx_data, RPMSG_SIZE));

	//不建立连接，直接接收
	test_dbg("no connect\n");
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));

	//不发送数据，直接接收
	test_dbg("no send\n");
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 1000, &handle));
	EXPECT_EQ(RPMSG_ERR_TIMEOUT, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));

	//当handle=已启动的server句柄时接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	// //当handle=非法句柄接收数据
	// EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(&handle2, rx_data, RPMSG_SIZE));

	//当buf=NULL时接收数据
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(handle, NULL, RPMSG_SIZE));

	//len=0，接收数据
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(handle, rx_data, 0));

	//len=1，接收数据
	EXPECT_EQ(RPMSG_ERR_RECV_BUF_OVERFLOW, hb_rpmsg_recv(handle, rx_data, 1));

	//len=buf大小，接收数据
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//buf=240字节长度，len=240，接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_240data, TEST_DATA_240B));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_240data);
	EXPECT_EQ(strcmp(rx_240data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//len=241,接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_240data, TEST_DATA_240B + 1));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_240data);
	EXPECT_EQ(strcmp(rx_240data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//len=buf字符长度+1,接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE + 1));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//发送一次，多次接收
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);
	EXPECT_EQ(RPMSG_ERR_TIMEOUT, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));

	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	// //当handle=已停止的server句柄时接收数据, 断开连接后接收
	// EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));

	CASE_EXIT;

}

void test_api_hb_rpmsg_send_timeout(void)
{
	struct rpmsg_handle *handle = NULL;
	// struct rpmsg_handle handle2;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char tx_240data[TEST_DATA_240B] = {"Acorerpmsgtest1#1"};
	char tx_256data[TEST_256B_LEN] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t timeout = g_Period;
	int32_t sleep_time = g_RunTime;

	CASE_INIT;

	//当handle=NULL时发送数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(NULL, tx_data, sizeof(tx_data), timeout));

	//不建立连接，直接发送，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), timeout));

	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	//当handle=已启动的server句柄时发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), timeout));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=单字符，发送数据，带timeout
	EXPECT_EQ(sizeof("a"), hb_rpmsg_send_timeout(handle, "a", sizeof("a"), timeout));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=随机长度，发送数据，带timeout
	EXPECT_EQ(sizeof("asdfgsdfg"), hb_rpmsg_send_timeout(handle, "asdfgsdfg", sizeof("asdfgsdfg"), timeout));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=240字节字符，发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_240data), hb_rpmsg_send_timeout(handle, tx_240data, sizeof(tx_240data), timeout));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=NULL，发送数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, NULL, sizeof(tx_data), timeout));

	//buf=空字符，发送数据，带timeout
	EXPECT_EQ(sizeof(""), hb_rpmsg_send_timeout(handle, "", sizeof(""), timeout));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf>240字节字符，发送数据，带timeout
	EXPECT_EQ(RPMSG_ERR_SEND_BUF_OVERSIZE, hb_rpmsg_send_timeout(handle, tx_256data, sizeof(tx_256data), timeout));

	//len=0，发送数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, tx_data, 0, timeout));

	//len=1，发送数据，带timeout
	EXPECT_EQ(1, hb_rpmsg_send_timeout(handle, tx_data, 1, timeout));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "failed"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//len=buf大小，发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), timeout));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//buf=240字节长度，len=240，发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_240data), hb_rpmsg_send_timeout(handle, tx_240data, sizeof(tx_240data), timeout));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//timeout=0,发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), 0));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//timeout=1,发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), 1));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//timeout=根据发送数据量预计的时间,发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), timeout));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	//timeout=-1,发送数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), -1));

	//timeout=1000 远大于发送数据量实际发送的时间,发送数据，带timeout
	EXPECT_EQ((int32_t)sizeof(tx_data), hb_rpmsg_send_timeout(handle, tx_data, sizeof(tx_data), 1000));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, sizeof(rx_data)));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, sizeof(rx_data));

	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	CASE_EXIT;
}

void test_api_hb_rpmsg_recv_timeout(void)
{
	struct rpmsg_handle *handle = NULL;
	// struct rpmsg_handle handle2;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	char rx_240data[TEST_DATA_240B] = {};
	int32_t timeout = g_Period;
	int32_t sleep_time = g_RunTime;

	CASE_INIT;

	//当handle=NULL时接收数据
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(NULL, rx_data, RPMSG_SIZE, timeout));

	//不建立连接，直接接收，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));

	//不发送数据，直接接收，带timeout
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_ERR_TIMEOUT, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));

	//当handle=已启动的server句柄时接收数据，带timeout, len=buf大小，接收数据，带timeout
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	// //当handle=非法句柄接收数据，带timeout
	// EXPECT_EQ(RPMSG_ERR_KER_USR_TRANS, hb_rpmsg_recv_timeout(&handle2, rx_data, RPMSG_SIZE, timeout));

	//当buf=NULL时接收数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, NULL, RPMSG_SIZE, timeout));

	//len=0，接收数据，带timeout
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, rx_data, 0, timeout));

	//len=1，接收数据，带timeout
	EXPECT_EQ(RPMSG_ERR_RECV_BUF_OVERFLOW, hb_rpmsg_recv_timeout(handle, rx_data, 1, timeout));

	//buf=240字节长度，len=240，接收数据，带timeout
	EXPECT_LT(0, hb_rpmsg_recv_timeout(handle, rx_240data, TEST_DATA_240B, timeout));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_240data);
	EXPECT_EQ(strcmp(rx_240data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//len=241,接收数据，带timeout
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv_timeout(handle, rx_240data, TEST_DATA_240B + 1, timeout));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_240data);
	EXPECT_EQ(strcmp(rx_240data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//len=buf字符长度+1,接收数据，带timeout
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE + 1, timeout));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//发送一次，多次接收，带timeout
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);
	EXPECT_EQ(RPMSG_ERR_TIMEOUT, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));

	//timeout=0,接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, 0));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//timeout=1,接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, 1));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//timeout=根据接收数据量预计的时间
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, 10));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	//timeout=-1,接收数据
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_EQ(RPMSG_ERR_INVALID_ARG, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, -1));

	//timeout=1000 远大于接收数据量实际接收的时间
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	msleep(sleep_time);
	EXPECT_LT(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, 1000));
	test_dbg("%s hb_rpmsg_recv buf data: %s\n", TAG, rx_data);
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	memset((void *)rx_data, 0, RPMSG_SIZE);

	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	// //当handle=已停止的server句柄时接收数据，带timeout, 断开连接后接收，带timeout
	// EXPECT_EQ(RPMSG_ERR_KER_USR_TRANS, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));

	CASE_EXIT;

}

void test_api_single_connect_repeat(void)
{
	/*repeat*/
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle *repeat_handle = NULL;

	CASE_INIT;

	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &repeat_handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(repeat_handle));
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	CASE_EXIT;
}

/*library api paired loop test: connect-->disconnect*/
void test_api_loop_connect_disconnect(void)
{
	struct rpmsg_handle *handle = NULL;
	int32_t times = g_RunTime;

	CASE_INIT;

	test_dbg("Loop times: %d\n", times);
	while (times--) {
		handle = NULL;
		EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
		msleep(g_Period);
	}

	CASE_EXIT;
}

/*library api paired loop test: send-->recv*/
void test_api_loop_send_recv(void)
{
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t times = g_RunTime;
	int32_t sleep_time = g_Period;

	CASE_INIT;

	test_dbg("Loop times: %d\n", times);
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
	while (times--) {
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
		msleep(sleep_time);
		EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		memset((void *)rx_data, 0, RPMSG_SIZE);
		msleep(sleep_time);
	}
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	CASE_EXIT;
}

/*library api paired loop test: connect-->send timeout-->recv timeout-->disconnect*/
void test_api_loop_connect_send_timeout_recv_timeout(void)
{
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Acorerpmsgtest1#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t times = g_RunTime;
	int32_t timeout = g_Period * 10;
	int32_t sleep_time = g_Period;

	CASE_INIT;

	test_dbg("Loop times: %d\n", times);
	while (times--) {
		handle = NULL;
		EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 0, &handle));
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send_timeout(handle, tx_data, RPMSG_SIZE, timeout));
		msleep(sleep_time);
		EXPECT_LT(0, hb_rpmsg_recv_timeout(handle, rx_data, RPMSG_SIZE, timeout));
		EXPECT_EQ(strcmp(rx_data, "success"), 0);
		EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
		memset((void *)rx_data, 0, RPMSG_SIZE);
		msleep(sleep_time);
	}

	CASE_EXIT;
}

void test_api_single_error_message(void)
{
	CASE_INIT;

	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(1), "invalid error code"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(0), "invalid error code"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-1), "invalid arguments"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-2), "server not support"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-3), "local resource allocate fail"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-4), "kernel & userspace data transfer error"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-5), "send message is too big"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-6), "no comminication buffer available"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-7), "transfer block timeout"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-8), "operation stopped by signal"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-9), "receive buffer in not enough"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-10), "server not start"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-11), "crc check error"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-12), "unclassed error code"));

	CASE_EXIT;
}

/*library performance test: 240bytes*/
void test_perf_cpu2vdsp_240b(void)
{
	int32_t i = g_RunTime;
	struct timespec64 test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_240B] = {"Acorerpmsgtest1#2"};
	char rx_data[TEST_DATA_240B] = {0};
	struct rpmsg_handle *test_hd = NULL;
	char test_data[TEST_DATA_240B] = {0};

	CASE_INIT;

	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 3000, &handle));
	EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(handle, tx_data, TEST_DATA_240B));
	msleep(3000);
	EXPECT_EQ(0, hb_rpmsg_connect_server(HEART_SERVER_NAME, RPMSG_F_BLOCK, 3000, &test_hd));
	ktime_get_real_ts64(&test_start_time);
	while (i--) {
		EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B));
		EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B));
	}
	ktime_get_real_ts64(&test_cur_time);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_240B, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B));
	EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B));
	EXPECT_EQ(strcmp(test_data, "stop"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(test_hd));
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_240B));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	test_dbg("performance time: %lld[ns]\n",
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) / g_RunTime);
	EXPECT_GT(PERF_CPU2VDSP,
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) / g_RunTime);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	CASE_EXIT;
}

void test_rely_cpu2vdsp_dcore0_op_thread(void) {
	struct task_struct *tx_id, *rx_id;
	struct timespec64 test_start_time, test_cur_time;
	int32_t run_time = g_RunTime;
	struct th_arg_t arg = {.hd = NULL,};

	CASE_INIT;
	test_dbg("connected\n");
	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 10000, &arg.hd));
	arg.Is_Enable = true;
	tx_id = kthread_run(tx_thread,
				  (void *)&arg,
				  "test_tx_thread");
	if (IS_ERR_OR_NULL(tx_id)) {
		(void)hb_rpmsg_disconnect_server(arg.hd);
		return;
	}
	rx_id = kthread_run(rx_thread,
				  (void *)&arg,
				  "test_rx_thread");
	if (IS_ERR_OR_NULL(rx_id)) {
		(void)kthread_stop(tx_id);
		(void)hb_rpmsg_disconnect_server(arg.hd);
		return;
	}

	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while ((test_cur_time.tv_sec - test_start_time.tv_sec < run_time) && (arg.Is_Enable == true)) {
		msleep(1000);
		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(true, arg.Is_Enable);
	arg.Is_Enable = false;
	(void)kthread_stop(tx_id);
	(void)kthread_stop(rx_id);
	msleep(1000);


	EXPECT_EQ(0, hb_rpmsg_disconnect_server(arg.hd));

	CASE_EXIT;
}

/*library performance test: 240bytes*/
void test_perf_cpu2vdsp_240b_crc(void)
{
	int32_t i = g_RunTime;
	struct timespec64 test_start_time, test_cur_time;
	struct rpmsg_handle *handle = NULL;
	char tx_data[TEST_DATA_240B_CRC] = {"Acorerpmsgtest1#3"};
	char rx_data[TEST_DATA_240B_CRC] = {0};
	struct rpmsg_handle *test_hd = NULL;
	char test_data[TEST_DATA_240B_CRC] = {0};

	CASE_INIT;

	EXPECT_EQ(0, hb_rpmsg_connect_server(VALID_SERVER_NAME, RPMSG_F_BLOCK, 3000, &handle));
	EXPECT_EQ(TEST_DATA_240B_CRC, hb_rpmsg_send(handle, tx_data, TEST_DATA_240B_CRC));
	msleep(3000);
	EXPECT_EQ(0, hb_rpmsg_connect_server(HEART_SERVER_NAME, RPMSG_F_BLOCK | RPMSG_F_CRC_CHECK, 3000, &test_hd));
	ktime_get_real_ts64(&test_start_time);
	while (i--) {
		EXPECT_EQ(TEST_DATA_240B_CRC, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B_CRC));
		EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B_CRC));
	}
	ktime_get_real_ts64(&test_cur_time);
	memcpy(tx_data, "stop", sizeof("stop"));
	EXPECT_EQ(TEST_DATA_240B_CRC, hb_rpmsg_send(test_hd, tx_data, TEST_DATA_240B_CRC));
	EXPECT_LT(0, hb_rpmsg_recv(test_hd, test_data, TEST_DATA_240B_CRC));
	EXPECT_EQ(strcmp(test_data, "stop"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(test_hd));
	EXPECT_LT(0, hb_rpmsg_recv(handle, rx_data, TEST_DATA_240B_CRC));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	test_dbg("performance time: %lld[ns]\n",
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) / g_RunTime);
	EXPECT_GT(PERF_CPU2VDSP,
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) / g_RunTime);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));

	CASE_EXIT;
}

/******************************************************************************/
/*----------------------------------test command------------------------------*/
/******************************************************************************/
void command_handle(const char *buf)
{
	test_dbg("ipc test cmd: %s\n", buf);
	if (!strcmp(buf, "test_api_hb_rpmsg_connect_server"))
		test_api_hb_rpmsg_connect_server();
	else if (!strcmp(buf, "test_api_hb_rpmsg_disconnect_server"))
		test_api_hb_rpmsg_disconnect_server();
	else if (!strcmp(buf, "test_api_hb_rpmsg_repeat_disconnect_server"))
		test_api_hb_rpmsg_repeat_disconnect_server();
	else if (!strcmp(buf, "test_api_hb_rpmsg_send"))
		test_api_hb_rpmsg_send();
	else if (!strcmp(buf, "test_api_hb_rpmsg_recv"))
		test_api_hb_rpmsg_recv();
	else if (!strcmp(buf, "test_api_hb_rpmsg_send_timeout"))
		test_api_hb_rpmsg_send_timeout();
	else if (!strcmp(buf, "test_api_hb_rpmsg_recv_timeout"))
		test_api_hb_rpmsg_recv_timeout();
	else if (!strcmp(buf, "test_api_single_connect_repeat"))
		test_api_single_connect_repeat();
	else if (!strcmp(buf, "test_api_loop_connect_disconnect"))
		test_api_loop_connect_disconnect();
	else if (!strcmp(buf, "test_api_loop_send_recv"))
		test_api_loop_send_recv();
	else if (!strcmp(buf, "test_api_loop_connect_send_timeout_recv_timeout"))
		test_api_loop_connect_send_timeout_recv_timeout();
	else if (!strcmp(buf, "test_perf_cpu2vdsp_240b"))
		test_perf_cpu2vdsp_240b();
	else if (!strcmp(buf, "test_rely_cpu2vdsp_dcore0_op_thread"))
		test_rely_cpu2vdsp_dcore0_op_thread();
	else if (!strcmp(buf, "test_api_single_error_message"))
		test_api_single_error_message();
	else if (!strcmp(buf, "test_perf_cpu2vdsp_240b_crc"))
		test_perf_cpu2vdsp_240b_crc();
	else
		test_err("ipc test invalid command: %s\n", buf);
}
