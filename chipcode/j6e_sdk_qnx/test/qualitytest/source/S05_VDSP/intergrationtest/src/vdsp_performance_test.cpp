/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2022-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>

#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include <stdlib.h>
#include "hb_rpmsg_interface.h"
#include "include/common.h"

#define TAG "[vdspPerformanceTest]"

using namespace ::testing;

namespace vdspPerformance {
namespace test {

typedef struct vdspPerformanceTestContext {
} vdspPerformanceTestContext;

class vdspPerformanceTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup vdspPerformanceTest test case"<<std::endl;
}

static void TearDownTestCase() {
	std::cout<<"Tear down vdspPerformanceTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

TEST_F(vdspPerformanceTest, test_hb_vdsp_mem_performance) {
	uint8_t *ptr = 0;
	int32_t status = 0;
	char cmd[] = {"mem_perf"};
	char buf[RPMSG_SIZE] = {0};
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_SRAM;
	uint32_t buf_size = 10*1024;

	EXPECT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	//alloc buffer
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va2, &g_p_iova2), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova2=0x%lx g_p_va2=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova2, g_p_va2);
	memset((void *)g_p_va, 0x5A, buf_size);
	memset((void *)g_p_va2, 0xA5, buf_size);

	//start vdsp
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	//rpmsg send cmd
	ptr = (uint8_t *)g_p_va;
	printf("%s ptr-0 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));
	ptr = (uint8_t *)g_p_va2;
	printf("%s ptr-1 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

	snprintf(buf, RPMSG_SIZE, "%s#%lu#%lu", cmd, g_p_iova, g_p_iova2);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);

	ptr = (uint8_t *)g_p_va2;
	printf("%s ptr-ret 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

	//free
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va2), (int32_t)HB_VDSP_OK);
	//stop
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(vdspPerformanceTest, test_hb_vdsp_idma_performance) {
	int32_t status = 0;
	char buf[RPMSG_SIZE] = {"idma_perf"};

	//start vdsp
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	//rpmsg send cmd
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);

	//stop vdsp
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace vdspPerformance
