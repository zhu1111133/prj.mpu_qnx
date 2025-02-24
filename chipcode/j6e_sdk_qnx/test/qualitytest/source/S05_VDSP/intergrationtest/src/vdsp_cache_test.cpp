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

#define TAG "[VdspCacheTest]"

using namespace ::testing;

namespace vdspCache {
namespace test {

typedef struct VdspCacheTestContext {
} VdspCacheTestContext;

class VdspCacheTest:public testing::Test {
protected:
static void SetUpTestCase() {
	int32_t status = 0;
	std::cout<<"Setup VdspCacheTest test case"<<std::endl;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	// sleep(30); // sparkler
}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspCacheTest test case"<<std::endl;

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

#define VDSP_MEM_PADDING			(0x69)
#define VDSP_MEM_PADDING_RET			(0xA5)

TEST_F(VdspCacheTest, test_vdsp_system_cache_flush) {
	uint8_t *ptr = 0;
	char cmd1[] = {"cachenoop"};
	char cmd2[] = {"cacheflush"};
	char buf[RPMSG_SIZE] = {0};
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t buf_size = 64*1024;

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);
	memset((void *)g_p_va, VDSP_MEM_PADDING, buf_size);
	ptr = (uint8_t *)g_p_va;

	//cachenoop
	snprintf(buf, RPMSG_SIZE, "%s#%lu#%d#%d", cmd1, g_p_iova, VDSP_MEM_PADDING, VDSP_MEM_PADDING_RET);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
	printf("%s %s ptr-ret 0x%x 0x%x 0x%x\n", __func__, cmd1, *ptr, *(ptr+1), *(ptr+6));
	// EXPECT_EQ(*(ptr), VDSP_MEM_PADDING);
	// EXPECT_EQ(*(ptr+1), VDSP_MEM_PADDING);
	// EXPECT_EQ(*(ptr+2), VDSP_MEM_PADDING);

	//cache op
	snprintf(buf, RPMSG_SIZE, "%s#%lu#%d#%d", cmd2, g_p_iova, VDSP_MEM_PADDING, VDSP_MEM_PADDING_RET);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
	printf("%s %s ptr-ret 0x%x 0x%x 0x%x\n", __func__, cmd2, *ptr, *(ptr+1), *(ptr+6));
	EXPECT_EQ(*(ptr), VDSP_MEM_PADDING_RET);
	EXPECT_EQ(*(ptr+1), VDSP_MEM_PADDING_RET);
	EXPECT_EQ(*(ptr+2), VDSP_MEM_PADDING_RET);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspCacheTest, test_vdsp_system_cache_invalid) {
	char buf[RPMSG_SIZE] = {"cacheinv"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspCacheTest, test_vdsp_system_cache_bypass) {
	char buf[RPMSG_SIZE] = {"cachebypass"};

	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspCacheTest, test_vdsp_system_cache_through) {
	uint8_t *ptr = 0;
	char cmd1[] = {"cachenoop"};
	char cmd2[] = {"cachethr"};
	char buf[RPMSG_SIZE] = {0};
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t buf_size = 64*1024;

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);
	memset((void *)g_p_va, VDSP_MEM_PADDING, buf_size);
	ptr = (uint8_t *)g_p_va;

	//cachenoop
	snprintf(buf, RPMSG_SIZE, "%s#%lu#%d#%d", cmd1, g_p_iova, VDSP_MEM_PADDING, VDSP_MEM_PADDING_RET);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
	printf("%s %s ptr-ret 0x%x 0x%x 0x%x\n", __func__, cmd1, *ptr, *(ptr+1), *(ptr+6));
	// EXPECT_EQ(*(ptr), VDSP_MEM_PADDING);
	// EXPECT_EQ(*(ptr+1), VDSP_MEM_PADDING);
	// EXPECT_EQ(*(ptr+2), VDSP_MEM_PADDING);

	//cache op
	snprintf(buf, RPMSG_SIZE, "%s#%lu#%d#%d", cmd2, g_p_iova, VDSP_MEM_PADDING, VDSP_MEM_PADDING_RET);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
	printf("%s %s ptr-ret 0x%x 0x%x 0x%x\n", __func__, cmd2, *ptr, *(ptr+1), *(ptr+6));
	EXPECT_EQ(*(ptr), VDSP_MEM_PADDING_RET);
	EXPECT_EQ(*(ptr+1), VDSP_MEM_PADDING_RET);
	EXPECT_EQ(*(ptr+2), VDSP_MEM_PADDING_RET);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace vdspCache
