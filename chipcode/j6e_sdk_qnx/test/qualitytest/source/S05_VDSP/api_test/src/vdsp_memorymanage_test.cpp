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

#define TAG "[VdspMemoryManageApiTest]"

using namespace ::testing;

namespace VdspMemoryManageApi {
namespace test {

typedef struct VdspMemoryManageApiTestContext {
} VdspMemoryManageApiTestContext;

class VdspMemoryManageApiTest:public testing::Test {
protected:
static void SetUpTestCase() {
	int32_t status = 0;
	std::cout<<"Setup VdspMemoryManageApiTest test case"<<std::endl;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	sleep(15);
}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspMemoryManageApiTest test case"<<std::endl;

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

/* init */
TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_initialize_flow_func) {
	char buf[RPMSG_SIZE] = {"meminitfunc"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_initialize_param_check) {
	char buf[RPMSG_SIZE] = {"meminitparam"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_initialize_flow_exp) {
	char buf[RPMSG_SIZE] = {"meminitexp"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

/* deinit */
TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_deinitialize_flow_func) {
	char buf[RPMSG_SIZE] = {"memdeinitfunc"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_deinitialize_param_check) {
	char buf[RPMSG_SIZE] = {"memdeinitparam"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_deinitialize_flow_exp) {
	char buf[RPMSG_SIZE] = {"memdeinitexp"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

/* alloc */
TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_alloc_flow_func) {
	char buf[RPMSG_SIZE] = {"memallocfunc"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_alloc_param_check) {
	char buf[RPMSG_SIZE] = {"memallocparam"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_alloc_flow_exp) {
	char buf[RPMSG_SIZE] = {"memallocexp"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

/* free */
TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_free_flow_func) {
	char buf[RPMSG_SIZE] = {"memfreefunc"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_free_param_check) {
	char buf[RPMSG_SIZE] = {"memfreeparam"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_free_flow_exp) {
	char buf[RPMSG_SIZE] = {"memfreeexp"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_free_flow_exp2) {
	char buf[RPMSG_SIZE] = {"memfreeexp2"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

/* status */
TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_get_status_flow_func) {
	char buf[RPMSG_SIZE] = {"memstatusfunc"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_get_status_param_check) {
	char buf[RPMSG_SIZE] = {"memstatusparam"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_get_status_flow_exp) {
	char buf[RPMSG_SIZE] = {"memstatusexp"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

/* flow */
TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_allflow_func) {
	char buf[RPMSG_SIZE] = {"memallfunc"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

/* loop */
TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_init_deinit_loop) {
	char buf[RPMSG_SIZE] = {"meminitloop"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_alloc_free_loop) {
	char buf[RPMSG_SIZE] = {"memallocloop"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_all_loop) {
	char buf[RPMSG_SIZE] = {"memallloop"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

/* multi_thread */
TEST_F(VdspMemoryManageApiTest, test_vdsp_hb_mem_heap_multi_thread) {
	char buf[RPMSG_SIZE] = {"memmthread"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace VdspMemoryManageApi
