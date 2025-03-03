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

#define TAG "[VdspXosTest]"

using namespace ::testing;

namespace vdspXos {
namespace test {

typedef struct VdspXosTestContext {
} VdspXosTestContext;

class VdspXosTest:public testing::Test {
protected:
static void SetUpTestCase() {
	int32_t status = 0;
	std::cout<<"Setup VdspXosTest test case timeout 60s"<<std::endl;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 60000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	// sleep(30); // sparkler
}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspXosTest test case"<<std::endl;

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

virtual void SetUp() {
}

virtual void TearDown() {
}

public:
	int32_t idx;

};

TEST_F(VdspXosTest, test_vdsp_system_xos_thread) {
	char buf[RPMSG_SIZE] = {"xosthread"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspXosTest, test_vdsp_system_xos_threadcond) {
	char buf[RPMSG_SIZE] = {"xosthreadcond"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspXosTest, test_vdsp_system_xos_barrier) {
	char buf[RPMSG_SIZE] = {"xosbarrier"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspXosTest, test_vdsp_system_xos_mutex) {
	char buf[RPMSG_SIZE] = {"xosmutex"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspXosTest, test_vdsp_system_xos_semphore) {
	char buf[RPMSG_SIZE] = {"xossemphore"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspXosTest, test_vdsp_system_xos_loading) {
	char buf[RPMSG_SIZE] = {"xosloading"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspXosTest, test_vdsp_system_xos_interrupt) {
	char buf[RPMSG_SIZE] = {"xosinterrupt"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspXosTest, test_vdsp_system_xos_clk) {
	char buf[RPMSG_SIZE] = {"xosclk"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspXosTest, test_vdsp_system_xos_thread_priority_tc) {
	char buf[RPMSG_SIZE] = {"xosthreadprio"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspXosTest, test_vdsp_system_xos_thread_state_tc) {
	char buf[RPMSG_SIZE] = {"xosthreadsta"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspXosTest, test_vdsp_system_xos_thread_id_tc) {
	char buf[RPMSG_SIZE] = {"xosthreadid"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace vdspXos
