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
#include "hb_rpmsg_interface.h"
#include "include/common.h"

#define TAG "[VdspWdtTest]"

using namespace ::testing;

namespace vdspWdt {
namespace test {

typedef struct VdspWdtTestContext {
} VdspWdtTestContext;

class VdspWdtTest:public testing::Test {
protected:
static void SetUpTestCase() {
	int32_t status = 0;
	std::cout<<"Setup VdspWdtTest test case"<<std::endl;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	// sleep(30); // sparkler
}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspWdtTest test case"<<std::endl;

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

TEST_F(VdspWdtTest, test_vdsp_system_wdt_init) {
	char buf[RPMSG_SIZE] = {"wdt_init"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspWdtTest, test_vdsp_system_wdt_kick) {
	char buf[RPMSG_SIZE] = {"wdt_kick"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspWdtTest, test_vdsp_system_wdt_getstate) {
	char buf[RPMSG_SIZE] = {"wdt_state"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspWdtTest, test_vdsp_system_wdt_inject) {
	char buf[RPMSG_SIZE] = {"wwdt_inject"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspWdtTest, test_vdsp_system_wdt_disable) {
	char bufen[RPMSG_SIZE] = {"wwdt_enable"};
	char bufdis[RPMSG_SIZE] = {"wwdt_disable"};
	char str_sys_ctrl_path[256];
	char disablestr[MAX_FILE_PATH] = "0";

	//check wwdt is enable
	EXPECT_EQ(rpmsg_test(bufen), (int32_t)HB_VDSP_OK);

	//disable wwdt : echo 0 > /sys/devices/virtual/misc/vdsp0/vdsp_ctrl/wwdt_enable
	snprintf(str_sys_ctrl_path, sizeof(str_sys_ctrl_path), "%s%d/%s",
		HB_VDSP_SYS_CTRL, g_i_vdsp_id, HB_VDSP_SYS_CTRL_NAME);
	do_sys_command((int32_t)1, str_sys_ctrl_path, (char *)HB_VDSP_SYS_CTRL_WWDT, disablestr);

	//check wwdt is disable
	EXPECT_EQ(rpmsg_test(bufdis), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace vdspWdt
