/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
//#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sstream>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include "hb_rpmsg_interface.h"
#include "include/common.h"

#define TAG "[vdspPeriTest]"

using namespace ::testing;

namespace vdspPeri {
namespace test {

typedef struct vdspPeriTestContext {
} vdspPeriTestContext;

class vdspPeriTest:public testing::Test {
protected:
static void SetUpTestCase() {
	int32_t status = 0;
	std::cout<<"Setup vdspPeriTest test case"<<std::endl;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	// sleep(30); // sparkler
}

static void TearDownTestCase() {
	std::cout<<"Tear down vdspPeriTest test case"<<std::endl;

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

TEST_F(vdspPeriTest, test_vdsp_peri_uart_getparam) {
	char buf[RPMSG_SIZE] = {"uartgp"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(vdspPeriTest, test_vdsp_peri_uart_switch) {
	char buf[RPMSG_SIZE] = {"uartcheck#1"};
	char str_sys_ctrl_path[256];
	char uartswstr[MAX_FILE_PATH] = "1";

	//uart_switch : echo 1 > /sys/devices/virtual/misc/vdsp0/vdsp_ctrl/uart_switch
	snprintf(str_sys_ctrl_path, sizeof(str_sys_ctrl_path), "%s%d/%s",
		HB_VDSP_SYS_CTRL, g_i_vdsp_id, HB_VDSP_SYS_CTRL_NAME);
	do_sys_command((int32_t)1, str_sys_ctrl_path, (char *)HB_VDSP_SYS_CTRL_UARTSW, uartswstr);

	//check uart switch uart1
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(vdspPeriTest, test_vdsp_log_is_valid) {
	std::stringstream ss;
	ss << "/log/dsp" << g_i_vdsp_id << "/message";
	EXPECT_NE(0u, getFileSize(ss.str()));
}

TEST_F(vdspPeriTest, test_vdsp_devcontrol_change_loglevel) {
	char buf[RPMSG_SIZE] = {"loglevel#1"};
	char str_sys_ctrl_path[256];
	char loglevelstr[MAX_FILE_PATH] = "1";

	//uart_switch : echo 1 > /sys/devices/virtual/misc/vdsp0/vdsp_ctrl/uart_switch
	snprintf(str_sys_ctrl_path, sizeof(str_sys_ctrl_path), "%s%d/%s",
		HB_VDSP_SYS_CTRL, g_i_vdsp_id, HB_VDSP_SYS_CTRL_NAME);
	do_sys_command((int32_t)1, str_sys_ctrl_path, (char *)HB_VDSP_SYS_CTRL_LOGLEVEL, loglevelstr);

	//check log level
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace vdspPeri
