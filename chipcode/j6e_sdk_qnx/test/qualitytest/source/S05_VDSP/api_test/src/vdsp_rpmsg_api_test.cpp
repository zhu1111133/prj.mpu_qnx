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

#define TAG "[VdspRpmsgApiTest]"

#define RPMSG_NAME_SIZE (32)

using namespace ::testing;

namespace VdspRpmsgApi {
namespace test {

class VdspRpmsgApiTest:public testing::Test {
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

static char core0_op_server_name[RPMSG_NAME_SIZE] = {"dcore0_rpmsg_op"};
static char core0_heart_server_name[RPMSG_NAME_SIZE] = {"dcore0_acore_heart"};
static char core0_heart_init_cmd[RPMSG_SIZE] = "init_dcore0_acore_heart";
static char core0_heart_deinit_cmd[RPMSG_SIZE] = "deinit_dcore0_acore_heart";
static char core0_heart_recv_test_cmd[RPMSG_SIZE] = "vdsp_rpmsg_api_recv_test";

TEST_F(VdspRpmsgApiTest, test_api_start_server) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Vdsprpmsgapitest#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspRpmsgApiTest, test_api_stop_server) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Vdsprpmsgapitest#2"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspRpmsgApiTest, test_api_send_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Vdsprpmsgapitest#3"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspRpmsgApiTest, test_api_send_valid_param) {
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle *handle_heart = NULL;
	char tx_data[RPMSG_SIZE] = {"Vdsprpmsgapitest#4"};
	char tx_success_data[RPMSG_SIZE] = {"success"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	while(1) {
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		if (strcmp(rx_data, core0_heart_init_cmd) == 0) {
			sleep(sleep_time);
			printf("ready to connect server:core0_heart_server\n");
			ASSERT_EQ(0, hb_rpmsg_connect_server(core0_heart_server_name, RPMSG_F_BLOCK, 0, &handle_heart));
		} else if (strcmp(rx_data, core0_heart_deinit_cmd) == 0) {
			printf("ready to disconnect server:core0_heart_server\n");
			ASSERT_EQ(0, hb_rpmsg_disconnect_server(handle_heart));
		} else {
			printf("test exit\n");
			break;
		}
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_success_data, RPMSG_SIZE));
	}
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspRpmsgApiTest, test_api_recv_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Vdsprpmsgapitest#5"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspRpmsgApiTest, test_api_recv_valid_param) {
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle *handle_heart = NULL;
	char tx_data[RPMSG_SIZE] = {"Vdsprpmsgapitest#6"};
	char tx_data_recv_test[RPMSG_SIZE] = {"vdsp_rpmsg_api_recv_test_back"};
	char tx_success_data[RPMSG_SIZE] = {"success"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	while(1) {
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		if (strcmp(rx_data, core0_heart_init_cmd) == 0) {
			sleep(sleep_time);
			printf("ready to connect server:core0_heart_server\n");
			ASSERT_EQ(0, hb_rpmsg_connect_server(core0_heart_server_name, RPMSG_F_BLOCK, 0, &handle_heart));
		} else if (strcmp(rx_data, core0_heart_deinit_cmd) == 0) {
			printf("ready to disconnect server:core0_heart_server\n");
			ASSERT_EQ(0, hb_rpmsg_disconnect_server(handle_heart));
		} else if (strcmp(rx_data, core0_heart_recv_test_cmd) == 0) {
			printf("ready to send cmd\n");
			EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle_heart, tx_data_recv_test, RPMSG_SIZE));
		} else {
			printf("test exit\n");
			break;
		}
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_success_data, RPMSG_SIZE));
	}
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspRpmsgApiTest, test_api_send_timeout_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Vdsprpmsgapitest#7"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspRpmsgApiTest, test_api_send_timeout_valid_param) {
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle *handle_heart = NULL;
	char tx_data[RPMSG_SIZE] = {"Vdsprpmsgapitest#8"};
	char tx_success_data[RPMSG_SIZE] = {"success"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	while(1) {
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		if (strcmp(rx_data, core0_heart_init_cmd) == 0) {
			sleep(sleep_time);
			printf("ready to connect server:core0_heart_server\n");
			ASSERT_EQ(0, hb_rpmsg_connect_server(core0_heart_server_name, RPMSG_F_BLOCK, 0, &handle_heart));
		} else if (strcmp(rx_data, core0_heart_deinit_cmd) == 0) {
			printf("ready to disconnect server:core0_heart_server\n");
			ASSERT_EQ(0, hb_rpmsg_disconnect_server(handle_heart));
		} else {
			printf("test exit\n");
			break;
		}
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_success_data, RPMSG_SIZE));
	}
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspRpmsgApiTest, test_api_recv_timeout_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"Vdsprpmsgapitest#9"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspRpmsgApiTest, test_api_recv_timeout_valid_param) {
	struct rpmsg_handle *handle = NULL;
	struct rpmsg_handle *handle_heart = NULL;
	char tx_data[RPMSG_SIZE] = {"Vdsprpmsgapitest#10"};
	char tx_data_recv_test[RPMSG_SIZE] = {"vdsp_rpmsg_api_recv_test_back"};
	char tx_success_data[RPMSG_SIZE] = {"success"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	while(1) {
		EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
		if (strcmp(rx_data, core0_heart_init_cmd) == 0) {
			sleep(sleep_time);
			printf("ready to connect server:core0_heart_server\n");
			ASSERT_EQ(0, hb_rpmsg_connect_server(core0_heart_server_name, RPMSG_F_BLOCK, 0, &handle_heart));
		} else if (strcmp(rx_data, core0_heart_deinit_cmd) == 0) {
			printf("ready to disconnect server:core0_heart_server\n");
			ASSERT_EQ(0, hb_rpmsg_disconnect_server(handle_heart));
		} else if (strcmp(rx_data, core0_heart_recv_test_cmd) == 0) {
			printf("ready to send cmd\n");
			EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle_heart, tx_data_recv_test, RPMSG_SIZE));
		} else {
			printf("test exit\n");
			break;
		}
		EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_success_data, RPMSG_SIZE));
	}
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

}  // namespace test
}  // namespace vdspMemoryManage
