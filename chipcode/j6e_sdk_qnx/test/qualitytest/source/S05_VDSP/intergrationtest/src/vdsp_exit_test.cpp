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
#include "include/common.h"

#define TAG "[VdspExitTest]"

using namespace ::testing;

namespace vdspExit {
namespace test {

typedef struct VdspExitTestContext {
} VdspExitTestContext;

class VdspExitTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup VdspExitTest test case"<<std::endl;
}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspExitTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

TEST_F(VdspExitTest, test_vdsp_exit) {
	int32_t status = 0;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start((int32_t)-1, VDSP_BOOT_MODE_SYNC, g_str_vdsp_pathname), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_start((int32_t)2, VDSP_BOOT_MODE_SYNC, g_str_vdsp_pathname), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace vdspExit
