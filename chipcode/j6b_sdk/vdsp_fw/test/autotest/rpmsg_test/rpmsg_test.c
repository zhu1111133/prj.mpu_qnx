/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <stdlib.h>
#include "hb_rpmsg_interface.h"
#include "rpmsg_lib_internal.h"
#include <xtensa/xos.h>

#define DEBUG
/* convenience wrappers for printing errors and debug messages */
#define test_err(fmt, ...) printf("rpmsg_test: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
#define test_dbg(fmt, ...) printf("rpmsg_test: %s()[%d] info: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define test_dbg(fmt, ...)
#endif

#define CORE_COM_TX_RX_PAYLOAD_SIZE     (240)
#define MAX_PAYLOAD (CORE_COM_TX_RX_PAYLOAD_SIZE)
#define VALID_SERVER_NAME	"dcore%d_rpmsg_op"
#define MUL_SERVER_NAME		"dcore%d_rpmsg_bpu"
#define RECV_NOBLOCK_FLAGS	'r'
#define RECV_BLOCK_FLAGS	'b'
#define RECV_240BYTES_FLAGS	'l'
#define TEST_DATA_LEN		(32)
#define TEST_DATA_240B		(240)

int32_t test_cb(void *payload, uint32_t payload_len, uint32_t src, void *priv)
{
	test_dbg("[vdsp0],mycallback test! payload is 0x%lx ,payload_len is %d, src is %d\n",
			(unsigned long)payload, payload_len, src);

	return 0;
}

int32_t rpmsg_test_main(void *arg, int32_t wake_value)
{
	int32_t ret;
	rpmsg_handle *handle = NULL;
	char buffer_rev[MAX_PAYLOAD] = {0};
	char test_data[TEST_DATA_LEN] ="test message from vdsp\n";
	char test_240data[TEST_DATA_240B] ="test 240bytes message from vdsp\n";
	const char *srvname = (const char *)arg;

	xos_thread_sleep_msec(1000);
	test_dbg("rpmsg_test_main test start...!!\n");
	wait_link_up();
	test_dbg("rpmsg_test_main wait link up success!!\n");
	test_dbg("rpmsg_test_main 20240110!!\n");

	ret = hb_rpmsg_start_server(srvname, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, test_cb, NULL, 0, &handle);
	if (ret != 0) {
		test_err("hb_rpmsg_start_server[%s] fail!, ret =%d\n", srvname, ret);

		return ret;
	}

	test_dbg("%s server start,(block/recv) way!!\n", (const char *)srvname);
	while(1) {
		memset(buffer_rev, '\0', MAX_PAYLOAD);
		ret = hb_rpmsg_recv(handle, buffer_rev, MAX_PAYLOAD);
		if (ret < 0) {
			test_err("rpmsg_recv error [[[%d]]]\n", ret);
			break;
		}

		test_dbg("hb_rpmsg_recv(block/recv) success, buffer_rev: %s\n", buffer_rev);
		if (buffer_rev[0] == RECV_BLOCK_FLAGS) {
			ret = hb_rpmsg_send(handle, test_data, TEST_DATA_LEN);
			if (ret < 0) {
				test_err("rpmsg_send error [[[%d]]]\n", ret);
				break;
			}
		} else if (buffer_rev[0] == RECV_240BYTES_FLAGS) {
			ret = hb_rpmsg_send(handle, test_240data, TEST_DATA_240B);
			if (ret < 0) {
				test_err("rpmsg_send error [[[%d]]]\n", ret);
				break;
			}
		}

		xos_thread_sleep_msec(100);
	}

	ret = hb_rpmsg_stop_server(handle);
	if (ret < 0) {
		test_err("server:%s stop error [[[%d]]]\n", (const char *)srvname, ret);
	}
	test_dbg("%s server stop(block/recv)!!\n", (const char *)srvname);
	test_dbg("Another test item\n");

	return 0;
}
