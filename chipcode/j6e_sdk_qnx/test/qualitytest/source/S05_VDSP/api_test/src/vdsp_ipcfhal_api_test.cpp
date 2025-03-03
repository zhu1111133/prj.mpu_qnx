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

#define TAG "[VdspIpcfHalApiTest]"

#define RPMSG_NAME_SIZE (32)

using namespace ::testing;

namespace VdspIpcfHalApi {
namespace test {

class VdspIpcfHalApiTest:public testing::Test {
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

TEST_F(VdspIpcfHalApiTest, test_api_param_version) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#1"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_param_strerror) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#2"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_init_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#3"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_init_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#4"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_getchan_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#5"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}


TEST_F(VdspIpcfHalApiTest, test_api_getchan_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#6"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}


TEST_F(VdspIpcfHalApiTest, test_api_config_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#7"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}


TEST_F(VdspIpcfHalApiTest, test_api_config_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#8"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_send_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#9"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_send_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#10"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_recv_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#11"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_recv_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#12"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_deinit_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#13"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_deinit_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#14"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_Init_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#15"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_Init_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#16"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_GetChan_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#17"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_GetChan_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#18"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_Config_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#19"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_Config_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#20"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_Send_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#21"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_Send_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#22"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_Recv_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#23"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_Recv_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#24"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_Deinit_invalid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#25"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_Horizon_Deinit_valid_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#26"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

TEST_F(VdspIpcfHalApiTest, test_api_register_callback_param) {
	struct rpmsg_handle *handle = NULL;
	char tx_data[RPMSG_SIZE] = {"VdspIpcfHalapitest#27"};
	char rx_data[RPMSG_SIZE] = {0};
	int32_t sleep_time = mGlobalSleepTime;

	ASSERT_EQ(0, hb_rpmsg_connect_server(core0_op_server_name, RPMSG_F_BLOCK, 0, &handle));
	EXPECT_EQ(RPMSG_SIZE, hb_rpmsg_send(handle, tx_data, RPMSG_SIZE));
	sleep(sleep_time);
	EXPECT_LE(0, hb_rpmsg_recv(handle, rx_data, RPMSG_SIZE));
	EXPECT_EQ(strcmp(rx_data, "success"), 0);
	EXPECT_EQ(0, hb_rpmsg_disconnect_server(handle));
}

}  // namespace test
}  // namespace vdspMemoryManage
