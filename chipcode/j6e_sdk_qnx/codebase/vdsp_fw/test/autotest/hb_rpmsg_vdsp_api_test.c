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

#define FAIL(x) {fprintf(stderr, "%s:%d Failure\n", x, __LINE__); return -1;}
#define SUSS(x) {fprintf(stdout, "%s:%d Success\n", x, __LINE__);}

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

#define VDSP_RPMSG_START_SERVER		1
#define VDSP_RPMSG_STOP_SERVER		2
#define VDSP_RPMSG_SEND_INVALID		3
#define VDSP_RPMSG_SEND_VALID		4
#define VDSP_RPMSG_RECV_INVALID		5
#define VDSP_RPMSG_RECV_VALID		6
#define VDSP_RPMSG_SEND_TIMEOUT_INVALID		7
#define VDSP_RPMSG_SEND_TIMEOUT_VALID		8
#define VDSP_RPMSG_RECV_TIMEOUT_INVALID		9
#define VDSP_RPMSG_RECV_TIMEOUT_VALID		10

#define INVLIAD_NAME_LEN	513
#define OVER_BUFFER_LEN		241

#define NORMAL_TIMEOUT		20

rpmsg_handle *handle_test_heart = NULL;

/* int32_t hb_rpmsg_start_server(const char* server_name, uint32_t flags,
			rl_ept_rx_cb_t rx_cb, void* rx_cb_data, uint32_t timeout, rpmsg_handle ** handle); */
static int32_t hb_mem_rpmsg_vdsp_api_test_start(rpmsg_handle *handle_test, int32_t *param)
{
	rpmsg_handle *handle_test_heart2 = NULL;
	//char invalid_name[INVLIAD_NAME_LEN] = {"invalid_name"};
	int32_t ret = 0;

	//IPC通信，启动dsp server，server_name为合法值dcore0_rpmsg_op、dcore1_rpmsg_op
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，启动dsp server，server_name为异常值NULL或者超过512个字节的字符串
	ret = hb_rpmsg_start_server(NULL, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_LE(__FUNCTION__, ret, 0);

	/* ret = hb_rpmsg_start_server(invalid_name, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_LE(__FUNCTION__, ret, 0); */

	//IPC通信，启动dsp server，flags为合法值RPMSG_F_BLOCK、RPMSG_F_NONBLOCK、RPMSG_F_QUEUE_RECV等
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，启动dsp server，flags为异常值0xffffffff==》正常值
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", 0XFFFFFFFF, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，启动dsp server，rx_cb为合法值NULL等
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，启动dsp server，rx_cb为异常值
	//怎么样算异常值

	//IPC通信，启动dsp server，rx_cb_data为合法值NULL等
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，启动dsp server，rx_cb_data为异常值
	//怎么样算异常值

	//IPC通信，启动dsp server，timeout为合法值0,10,100
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 10, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 100, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，启动dsp server，timeout为异常值0xffffffff==>正常值
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0xFFFFFFFF, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，启动dsp server，handle为合法值指向NULL的指针
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，启动dsp server，handle为异常值NULL
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, NULL);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_stop_server
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//连续调用两次hb_rpmsg_start_server
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	//是否可以多次start==》不可多次open
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart2);
	ASSERT_LE(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	return 0;
}

/* int32_t hb_rpmsg_stop_server(rpmsg_handle* handle); */
static int32_t hb_mem_rpmsg_vdsp_api_test_stop(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	//不调用hb_rpmsg_start_server，直接调用hb_rpmsg_stop_server
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//IPC通信，停止dsp server，handle为合法值rpmsg_handle类型指针
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，停止dsp server，handle为异常值NULL
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(NULL);
	ASSERT_LE(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，连续进行两次hb_rpmsg_stop_server
	ret = hb_rpmsg_start_server("dcore%d_acore_heart", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_LE(__FUNCTION__, ret, 0);

	return 0;
}

/* int32_t hb_rpmsg_send(const rpmsg_handle* handle, char *buf, uint32_t len); */
static int32_t hb_mem_rpmsg_vdsp_api_test_send_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	int8_t buffer_send[RPMASG_SIZE] = {};
	int32_t ret = 0;

	snprintf((char *)buffer_send, sizeof(buffer_send), "dcore%d_rpmsg_heart_test", xthal_get_prid());

	//IPC通信，发送rpmsg消息，handle为异常值NULL
	ret = hb_rpmsg_send(NULL, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//IPC通信，发送rpmsg消息，buf为异常值，如241个字节的字符串，或直接NULL
	ret = hb_rpmsg_send(handle_test_heart, NULL, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//IPC通信，发送rpmsg消息，len为异常值0xffffffff，241
	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, OVER_BUFFER_LEN);
	ASSERT_LE(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, 0xFFFFFFFF);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//不调用hb_rpmsg_start_server，直接进行hb_rpmsg_send发送vdsp_test字符串
	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, ret, 0);

	return 0;
}

static int32_t hb_mem_rpmsg_start_server_func(rpmsg_handle *handle_test, uint32_t flags)
{
	int32_t ret = 0;
	int8_t buffer_send[RPMASG_SIZE] = {};
	int8_t buffer_recv[RPMASG_SIZE] = {0};
	snprintf((char *)buffer_send, sizeof(buffer_send), "init_dcore%d_acore_heart", xthal_get_prid());

	ret = hb_rpmsg_start_server("dcore%d_acore_heart", flags, NULL, NULL, 10000, &handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_send(handle_test, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);

	ret = hb_rpmsg_recv(handle_test, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "success"), 0);

	return 0;
}

static int32_t hb_mem_rpmsg_stop_server_func(rpmsg_handle *handle_test)
{
	int32_t ret = 0;
	int8_t buffer_send[RPMASG_SIZE] = {};
	int8_t buffer_recv[RPMASG_SIZE] = {0};

	snprintf((char *)buffer_send, sizeof(buffer_send), "deinit_dcore%d_acore_heart", xthal_get_prid());

	ret = hb_rpmsg_send(handle_test, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);

	ret = hb_rpmsg_recv(handle_test, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "success"), 0);

	ret = hb_rpmsg_stop_server(handle_test_heart);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	return 0;
}

static int32_t hb_mem_rpmsg_send_func(rpmsg_handle *handle_test)
{
	int32_t ret = 0;
	int8_t buffer_send[RPMASG_SIZE] = {"vdsp_rpmsg_api_recv_test"};
	int8_t buffer_recv[RPMASG_SIZE] = {0};

	ret = hb_rpmsg_send(handle_test, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);

	ret = hb_rpmsg_recv(handle_test, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "success"), 0);

	return 0;
}

static int32_t hb_mem_rpmsg_vdsp_api_test_send_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int8_t buffer_send[RPMASG_SIZE] = {};

	snprintf((char *)buffer_send, sizeof(buffer_send), "dcore%d_rpmsg_heart_test", xthal_get_prid());

	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，发送rpmsg消息，handle为合法值rpmsg_handle类型指针
	//IPC通信，发送rpmsg消息，buf为合法字符串，如vdsp_test等
	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);

	//IPC通信，发送rpmsg消息，len为合法值，1,10,100
	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, 1);
	ASSERT_EQ(__FUNCTION__, ret, 1);

	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, 10);
	ASSERT_EQ(__FUNCTION__, ret, 10);

	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, 100);
	ASSERT_EQ(__FUNCTION__, ret, 100);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_send发送vdsp_test字符串，然后hb_rpmsg_stop_server
	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);
	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，连续两次进行hb_rpmsg_send发送vdsp_test字符串
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);
	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);
	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_send发送vdsp_test字符串，然后hb_rpmsg_stop_server，再进行hb_rpmsg_send发送vdsp_test字符串
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);
	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_send(handle_test_heart, (char *)buffer_send, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, ret, 0);

	return 0;

}

/* int32_t hb_rpmsg_recv(rpmsg_handle* handle, char* buf, uint32_t len); */
static int32_t hb_mem_rpmsg_vdsp_api_recv_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	int8_t buffer_recv[RPMASG_SIZE] = {0};
	int32_t ret = 0;

	//IPC通信，接收rpmsg消息，handle为异常值NULL
	ret = hb_rpmsg_recv(NULL, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//IPC通信，接收rpmsg消息，buf为异常值，如241个字节的字符串和NULL
	ret = hb_rpmsg_recv(handle_test_heart, NULL, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//IPC通信，接收rpmsg消息，len为异常值0和241
	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, 0);
	ASSERT_LE(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, OVER_BUFFER_LEN);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//不调用hb_rpmsg_start_server，直接进行hb_rpmsg_recv接收vdsp_test字符串
	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, ret, 0);

	return 0;
}

static int32_t hb_mem_rpmsg_vdsp_api_recv_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int8_t buffer_recv[RPMASG_SIZE] = {0};

	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	//IPC通信，接收rpmsg消息，handle为合法值rpmsg_handle类型指针
	//IPC通信，接收rpmsg消息，buf为合法字符串，如vdsp_test等
	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "vdsp_rpmsg_api_recv_test_back"), 0);

	//IPC通信，接收rpmsg消息，len为合法值，1,10,100
	/* ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, 1);
	ASSERT_LE(__FUNCTION__, 0, ret);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, 10);
	ASSERT_LE(__FUNCTION__, 0, ret); */

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, 0, ret);

	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_recv接收vdsp_test字符串，然后hb_rpmsg_stop_server
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "vdsp_rpmsg_api_recv_test_back"), 0);

	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，连续两次进行hb_rpmsg_recv接收vdsp_test字符串
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "vdsp_rpmsg_api_recv_test_back"), 0);

	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_recv接收vdsp_test字符串，然后hb_rpmsg_stop_server，再进行hb_rpmsg_recv接收vdsp_test字符串
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "vdsp_rpmsg_api_recv_test_back"), 0);

	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_recv接收vdsp_test字符串，然后hb_rpmsg_stop_server，但是hb_rpmsg_recv的len小于Acore发送字节数
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE - 1);
	ASSERT_LE(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	return 0;
}

/* int32_t hb_rpmsg_send_timeout(const rpmsg_handle* handle, char *buf, uint32_t len, uint32_t timeout); */
static int32_t hb_mem_rpmsg_vdsp_api_send_timeout_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	int8_t buffer_send[RPMASG_SIZE] = {};
	int32_t ret = 0;

	snprintf((char *)buffer_send, sizeof(buffer_send), "dcore%d_rpmsg_heart_test", xthal_get_prid());

	//IPC通信，发送rpmsg消息超时，handle为异常值NULL
	ret = hb_rpmsg_send_timeout(NULL, (char *)buffer_send, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//IPC通信，发送rpmsg消息超时，buf为异常值，如241个字节的字符串
	ret = hb_rpmsg_send_timeout(handle_test_heart, NULL, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//IPC通信，发送rpmsg消息超时，len为异常值0xffffffff，241，0
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, 0xFFFFFFFF, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, 241, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, 0, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);
	
	//IPC通信，发送rpmsg消息超时，timeout为异常值0xffffffff
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, 0xFFFFFFFF);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//不调用hb_rpmsg_start_server，直接进行hb_rpmsg_send_timeout发送vdsp_test字符串
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	return 0;
}

static int32_t hb_mem_rpmsg_vdsp_api_send_timeout_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int8_t buffer_send[RPMASG_SIZE] = {};

	snprintf((char *)buffer_send, sizeof(buffer_send), "dcore%d_rpmsg_heart_test", xthal_get_prid());

	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，发送rpmsg消息超时，handle为合法值rpmsg_handle类型指针
	//IPC通信，发送rpmsg消息超时，buf为合法字符串，如vdsp_test等
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);

	//IPC通信，发送rpmsg消息超时，len为合法值，1,10,100
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, 1, NORMAL_TIMEOUT);
	ASSERT_EQ(__FUNCTION__, ret, 1);

	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, 10, NORMAL_TIMEOUT);
	ASSERT_EQ(__FUNCTION__, ret, 10);

	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, 100, NORMAL_TIMEOUT);
	ASSERT_EQ(__FUNCTION__, ret, 100);

	//IPC通信，发送rpmsg消息超时，timeout为合法值，0,1,10,100
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, 0);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);

	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, 1);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);

	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, 10);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);

	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, 100);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);
	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_send_timeout发送vdsp_test字符串，然后hb_rpmsg_stop_server
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);
	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，连续两次进行hb_rpmsg_send_timeout发送vdsp_test字符串
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);
	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_send_timeout发送vdsp_test字符串，然后hb_rpmsg_stop_server，再进行hb_rpmsg_send_timeout发送vdsp_test字符串
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_EQ(__FUNCTION__, ret, RPMASG_SIZE);
	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_send_timeout(handle_test_heart, (char *)buffer_send, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	return 0;
}

/* int32_t hb_rpmsg_recv_timeout(rpmsg_handle* handle, char* buf, uint32_t len, uint32_t timeout); */
static int32_t hb_mem_rpmsg_vdsp_api_recv_timeout_invalid_param(rpmsg_handle *handle_test, int32_t *param)
{
	int8_t buffer_recv[RPMASG_SIZE] = {0};
	int8_t buffer_recv_over[OVER_BUFFER_LEN] = {0};
	int32_t ret = 0;

	//IPC通信，接收rpmsg消息超时，handle为异常值NULL
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//IPC通信，接收rpmsg消息超时，buf为异常值，如241个字节的字符串
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv_over, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//IPC通信，接收rpmsg消息超时，len为异常值0xffffffff，241,0
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, 0xFFFFFFFF, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, 241, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, 0, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//IPC通信，接收rpmsg消息超时，timeout为异常值0xffffffff
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, 0xFFFFFFFF);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//不调用hb_rpmsg_start_server，直接进行hb_rpmsg_recv_timeout接收vdsp_test字符串
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	return 0;
}

static int32_t hb_mem_rpmsg_vdsp_api_recv_timeout_valid_param(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int8_t buffer_recv[RPMASG_SIZE] = {0};

	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//IPC通信，接收rpmsg消息超时，handle为合法值rpmsg_handle类型指针
	//IPC通信，接收rpmsg消息超时，buf为合法字符串，如vdsp_test等
	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "vdsp_rpmsg_api_recv_test_back"), 0);

	//IPC通信，接收rpmsg消息超时，len为合法值，1,10,100
	/* ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, 1, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, 0, ret);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, 10, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, 0, ret); */

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, 0, ret);

	//IPC通信，接收rpmsg消息超时，timeout为合法值，0,1,10,100
	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, 0);
	ASSERT_LE(__FUNCTION__, 0, ret);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, 1);
	ASSERT_LE(__FUNCTION__, 0, ret);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, 10);
	ASSERT_LE(__FUNCTION__, 0, ret);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, 100);
	ASSERT_LE(__FUNCTION__, 0, ret);

	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_recv_timeout接收vdsp_test字符串，然后hb_rpmsg_stop_server
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "vdsp_rpmsg_api_recv_test_back"), 0);

	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，连续两次进行hb_rpmsg_recv_timeout接收vdsp_test字符串
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "vdsp_rpmsg_api_recv_test_back"), 0);

	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_recv_timeout接收vdsp_test字符串，然后hb_rpmsg_stop_server，再进行hb_rpmsg_recv_timeout接收vdsp_test字符串
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, 0, ret);
	ASSERT_EQ(__FUNCTION__, strcmp((char *)buffer_recv, "vdsp_rpmsg_api_recv_test_back"), 0);

	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	//调用hb_rpmsg_start_server后，进行hb_rpmsg_recv_timeout接收vdsp_test字符串，然后hb_rpmsg_stop_server，但是hb_rpmsg_recv_timeout的len小于Acore发送字节数
	ret = hb_mem_rpmsg_start_server_func(handle_test, RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_send_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_rpmsg_recv_timeout(handle_test_heart, (char *)buffer_recv, RPMASG_SIZE - 1, NORMAL_TIMEOUT);
	ASSERT_LE(__FUNCTION__, ret, 0);

	ret = hb_mem_rpmsg_stop_server_func(handle_test);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	return 0;
}

int32_t hb_mem_rpmsg_vdsp_api_test_func(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	switch(param[0]) {
		case VDSP_RPMSG_START_SERVER:
			ret = hb_mem_rpmsg_vdsp_api_test_start(handle_test, param);
			break;
		case VDSP_RPMSG_STOP_SERVER:
			ret = hb_mem_rpmsg_vdsp_api_test_stop(handle_test, param);
			break;
		case VDSP_RPMSG_SEND_INVALID:
			ret = hb_mem_rpmsg_vdsp_api_test_send_invalid_param(handle_test, param);
			break;
		case VDSP_RPMSG_SEND_VALID:
			ret = hb_mem_rpmsg_vdsp_api_test_send_valid_param(handle_test, param);
			if (ret < 0) {
				(void)hb_rpmsg_stop_server(handle_test_heart);
			}
			handle_test_heart = NULL;
			break;
		case VDSP_RPMSG_RECV_INVALID:
			ret = hb_mem_rpmsg_vdsp_api_recv_invalid_param(handle_test, param);
			break;
		case VDSP_RPMSG_RECV_VALID:
			ret = hb_mem_rpmsg_vdsp_api_recv_valid_param(handle_test, param);
			if (ret < 0) {
				(void)hb_rpmsg_stop_server(handle_test_heart);
			}
			handle_test_heart = NULL;
			break;
		case VDSP_RPMSG_SEND_TIMEOUT_INVALID:
			ret = hb_mem_rpmsg_vdsp_api_send_timeout_invalid_param(handle_test, param);
			break;
		case VDSP_RPMSG_SEND_TIMEOUT_VALID:
			ret = hb_mem_rpmsg_vdsp_api_send_timeout_valid_param(handle_test, param);
			if (ret < 0) {
				(void)hb_rpmsg_stop_server(handle_test_heart);
			}
			handle_test_heart = NULL;
			break;
		case VDSP_RPMSG_RECV_TIMEOUT_INVALID:
			ret = hb_mem_rpmsg_vdsp_api_recv_timeout_invalid_param(handle_test, param);
			break;
		case VDSP_RPMSG_RECV_TIMEOUT_VALID:
			ret = hb_mem_rpmsg_vdsp_api_recv_timeout_valid_param(handle_test, param);
			if (ret < 0) {
				(void)hb_rpmsg_stop_server(handle_test_heart);
			}
			handle_test_heart = NULL;
			break;
		default:
			fprintf(stderr, "%s:%d invalid parameter: %d\n", __FUNCTION__, __LINE__, param[0]);
			break;
	}

	return ret;
}
