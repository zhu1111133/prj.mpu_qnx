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

#define TAG "[VdspIdmaTest]"

using namespace ::testing;

namespace vdspIdma {
namespace test {

typedef struct VdspIdmaTestContext {
} VdspIdmaTestContext;

class VdspIdmaTest:public testing::Test {
protected:
static void SetUpTestCase() {
	int32_t status = 0;
	std::cout<<"Setup VdspIdmaTest test case"<<std::endl;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	// sleep(30); // sparkler
}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspIdmaTest test case"<<std::endl;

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

TEST_F(VdspIdmaTest, test_vdsp_system_idma_init) {
	char buf[RPMSG_SIZE] = {"idma_init"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspIdmaTest, test_vdsp_system_idma_fixbuf_add_then_sched) {
	char buf[RPMSG_SIZE] = {"idma_fixbuf_add_then_sched"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspIdmaTest, test_vdsp_system_idma_fixbuf_add_and_sched) {
	char buf[RPMSG_SIZE] = {"idma_fixbuf_add_and_sched"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspIdmaTest, test_vdsp_system_idma_task_add_then_sched) {
	char buf[RPMSG_SIZE] = {"idma_task_add_then_sched"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspIdmaTest, test_vdsp_system_idma_task_add_and_sched) {
	char buf[RPMSG_SIZE] = {"idma_task_add_and_sched"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace vdspIdma
