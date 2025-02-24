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

#define TAG "[VdspTimerTest]"

using namespace ::testing;

namespace vdspTimer {
namespace test {

typedef struct VdspTimerTestContext {
} VdspTimerTestContext;

class VdspTimerTest:public testing::Test {
protected:
static void SetUpTestCase() {
	int32_t status = 0;
	std::cout<<"Setup VdspTimerTest test case"<<std::endl;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	// sleep(30); // sparkler
}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspTimerTest test case"<<std::endl;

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

TEST_F(VdspTimerTest, test_vdsp_system_timer_sleep) {
	char buf[RPMSG_SIZE] = {"timer_sleep"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspTimerTest, test_vdsp_system_timer_timestamp) {
	char buf[RPMSG_SIZE] = {"timer_timestamp"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspTimerTest, test_vdsp_system_timer_control) {
	char buf[RPMSG_SIZE] = {"timer_control"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspTimerTest, test_vdsp_system_timer_period) {
	char buf[RPMSG_SIZE] = {"timer_period"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspTimerTest, test_vdsp_system_timer_freq) {
	char buf[RPMSG_SIZE] = {"timer_freq"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace vdspTimer
