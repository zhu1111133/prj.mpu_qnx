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
#include <poll.h>
#include "hb_vdsp_mgr.h"
#include "include/common.h"
#ifdef __cplusplus
extern "C" {
#endif
#include "./utils/md5_sha1.h"
#ifdef __cplusplus
}
#endif

#define TAG "[VdspAcoreLibTest]"

#define FUNC_ENTRY_PRINT(dsp_id, pathname) printf("%s-%s dsp%d pathname=%s.\n", TAG, __func__, dsp_id, pathname);

using namespace ::testing;

namespace vdspAcoreLib {
namespace test {

typedef struct VdspAcoreLibTestContext {
} VdspAcoreLibTestContext;



class VdspAcoreLibTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup VdspAcoreLibTest test case"<<std::endl;
}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspAcoreLibTest test case"<<std::endl;
}

virtual void SetUp() {
	printf("%s-%d entry.\n", __func__, __LINE__);
}

virtual void TearDown()
{
	printf("%s-%d entry.\n", __func__, __LINE__);
}

public:
	int32_t idx;

};

TEST_F(VdspAcoreLibTest, test_hb_vdsp_sample_yuv_flip) {
	uint8_t *ptr = 0;
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int32_t status = 0;
	char cmd[] = {"flip"};
	char buf[RPMSG_SIZE] = {0};
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t yuv_size = mGlobalUserWidth * mGlobalUserHeight * 3 / 2;
	uint32_t buf_size = 0;
	if (yuv_size/(64*1024)*(64*1024) < yuv_size) {
		buf_size = (yuv_size/(64*1024)+1)*(64*1024);
	}
	printf("%s-%s-%d: Width=0x%x Height=0x%x yuv_size=0x%x buf_size=0x%x.\n", TAG, __func__, __LINE__, mGlobalUserWidth, mGlobalUserHeight, yuv_size, buf_size);

	EXPECT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
//alloc buffer
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va2, &g_p_iova2), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova2=0x%lx g_p_va2=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova2, g_p_va2);
	memset((void *)g_p_va, 0, buf_size);
	memset((void *)g_p_va2, 0, buf_size);

//read yuv
	EXPECT_EQ(read_yuv_nv12(g_str_yuv_pathname, (void *)g_p_va, yuv_size), (int32_t)HB_VDSP_OK);
//start vdsp
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

//rpmsg send cmd: flip
	ptr = (uint8_t *)g_p_va;
	printf("%s ptr-0 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));
	ptr = (uint8_t *)g_p_va2;
	printf("%s ptr-1 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

	snprintf(buf, RPMSG_SIZE, "%s#%lu#%lu", cmd, g_p_iova, g_p_iova2);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);

	ptr = (uint8_t *)g_p_va2;
	printf("%s ptr-12 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

	EXPECT_EQ(write_yuv_nv12(g_str_flipyuv_pathname, (void *)g_p_va2, yuv_size), (int32_t)HB_VDSP_OK);

//free
	// sleep(15);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va2), (int32_t)HB_VDSP_OK);
//stop
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_sample_yuv_idma) {
	uint8_t *ptr = 0;
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int32_t status = 0;
	char cmd[] = {"idmacp"};
	char buf[RPMSG_SIZE] = {0};
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t yuv_size = mGlobalUserWidth * mGlobalUserHeight * 3 / 2;
	uint32_t buf_size = 0;
	if (yuv_size/(64*1024)*(64*1024) < yuv_size) {
		buf_size = (yuv_size/(64*1024)+1)*(64*1024);
	}
	printf("%s-%s-%d: Width=0x%x Height=0x%x yuv_size=0x%x buf_size=0x%x.\n", TAG, __func__, __LINE__, mGlobalUserWidth, mGlobalUserHeight, yuv_size, buf_size);

	EXPECT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
//alloc buffer
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va2, &g_p_iova2), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova2=0x%lx g_p_va2=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova2, g_p_va2);
	memset((void *)g_p_va, 0, buf_size);
	memset((void *)g_p_va2, 0, buf_size);

//read yuv
	EXPECT_EQ(read_yuv_nv12(g_str_yuv_pathname, (void *)g_p_va, yuv_size), (int32_t)HB_VDSP_OK);
//start vdsp
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

//rpmsg send cmd: flip
	ptr = (uint8_t *)g_p_va;
	printf("%s ptr-0 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));
	ptr = (uint8_t *)g_p_va2;
	printf("%s ptr-1 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

	snprintf(buf, RPMSG_SIZE, "%s#%lu#%lu", cmd, g_p_iova, g_p_iova2);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);

	ptr = (uint8_t *)g_p_va2;
	printf("%s ptr-12 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

	EXPECT_EQ(write_yuv_nv12(g_str_flipyuv_pathname, (void *)g_p_va2, yuv_size), (int32_t)HB_VDSP_OK);

//free
	// sleep(15);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va2), (int32_t)HB_VDSP_OK);
//stop
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_get_version) {
	uint32_t major, minor, patch;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_get_version(NULL, NULL, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	ASSERT_EQ(hb_vdsp_get_version(NULL, &minor, &patch), (int32_t)HB_VDSP_PARAM_INVALID);
	ASSERT_EQ(hb_vdsp_get_version(&major, NULL, &patch), (int32_t)HB_VDSP_PARAM_INVALID);
	ASSERT_EQ(hb_vdsp_get_version(&major, &minor, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	ASSERT_EQ(hb_vdsp_get_version(&major, &minor, &patch), (int32_t)HB_VDSP_OK);
	printf("%s Get version %d.%d.%d.\n", TAG, major, minor, patch);
	ASSERT_EQ(major, (uint32_t)VDSP_API_VERSION_MAJOR);
	ASSERT_EQ(minor, (uint32_t)VDSP_API_VERSION_MINOR);
	ASSERT_EQ(patch, (uint32_t)VDSP_API_VERSION_PATCH);
}

/* hb_vdsp_start */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_start_param_check) {

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start((int32_t)-1, VDSP_BOOT_MODE_SYNC, g_str_vdsp_pathname), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_start((int32_t)2, VDSP_BOOT_MODE_SYNC, g_str_vdsp_pathname), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_start_flow_func) {
	int32_t status = 0;
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_start_noinit) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	ASSERT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_ERR_NOT_INITED);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_start2time) {
	int32_t status = 0;
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_START_IOCTL_ERR);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* hb_vdsp_stop */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_stop_param_check) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	/* not start */
	EXPECT_EQ(hb_vdsp_stop((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_stop((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);

	/* after start */
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_stop((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_stop((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_stop_flow_func) {
	int32_t status = 0;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	// sleep(15);// sparkler

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_stop_noinit) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_ERR_NOT_INITED);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_ERR_NOT_INITED);
	EXPECT_EQ(status, 0);

	ASSERT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_NOT_INITED);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_stop_nostart) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	// EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_OFFLINE);

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_STOP_IOCTL_ERR);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_stop2time) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	// sleep(15);// sparkler
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_STOP_IOCTL_ERR);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* hb_vdsp_get_status */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_get_status_param_check) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status((int32_t)-1, &status), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_get_status((int32_t)2, &status), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_get_status_flow_func) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	// sleep(15);// sparkler
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_get_status_noinit) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_ERR_NOT_INITED);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
}

/* hb_vdsp_set_path */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_set_path_param_check) {
	int32_t status = 0;
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char *last_slash;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	last_slash = strrchr(g_str_vdsp_pathname, '/');
	if(last_slash != NULL) {
		strncpy(vdsppath, g_str_vdsp_pathname, last_slash - g_str_vdsp_pathname);
		vdsppath[last_slash - g_str_vdsp_pathname] = '\0';
		strncpy(vdspname, last_slash+1, strlen(last_slash+1) + 1);
	}
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	/* not start */
	EXPECT_EQ(hb_vdsp_set_path((int32_t)-1, vdsppath), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_path((int32_t)2, vdsppath), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_path(g_i_vdsp_id, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	/* after start */
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, NULL), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_set_path((int32_t)-1, vdsppath), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_path((int32_t)2, vdsppath), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_path(g_i_vdsp_id, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	// sleep(15);// sparkler
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* hb_vdsp_set_name*/
TEST_F(VdspAcoreLibTest, test_hb_vdsp_set_name_param_check) {
	int32_t status = 0;
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char *last_slash;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	last_slash = strrchr(g_str_vdsp_pathname, '/');
	if(last_slash != NULL) {
		strncpy(vdsppath, g_str_vdsp_pathname, last_slash - g_str_vdsp_pathname);
		vdsppath[last_slash - g_str_vdsp_pathname] = '\0';
		strncpy(vdspname, last_slash+1, strlen(last_slash+1) + 1);
	}
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	/* not start */
	EXPECT_EQ(hb_vdsp_set_name((int32_t)-1, vdspname), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_name((int32_t)2, vdspname), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_name(g_i_vdsp_id, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	/* after start */
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, NULL), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_set_name((int32_t)-1, vdspname), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_name((int32_t)2, vdspname), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_name(g_i_vdsp_id, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	// sleep(15);// sparkler
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_setpathname_flow_func) {
	int32_t status = 0;
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char *last_slash;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	last_slash = strrchr(g_str_vdsp_pathname, '/');
	if(last_slash != NULL) {
		strncpy(vdsppath, g_str_vdsp_pathname, last_slash - g_str_vdsp_pathname);
		vdsppath[last_slash - g_str_vdsp_pathname] = '\0';
		strncpy(vdspname, last_slash+1, strlen(last_slash+1) + 1);
	}
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_set_path(g_i_vdsp_id, vdsppath), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_set_name(g_i_vdsp_id, vdspname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, NULL), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	// sleep(15);// sparkler
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_setpathname_noinit) {
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char *last_slash;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	last_slash = strrchr(g_str_vdsp_pathname, '/');
	if(last_slash != NULL) {
		strncpy(vdsppath, g_str_vdsp_pathname, last_slash - g_str_vdsp_pathname);
		vdsppath[last_slash - g_str_vdsp_pathname] = '\0';
		strncpy(vdspname, last_slash+1, strlen(last_slash+1) + 1);
	}
	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	ASSERT_EQ(hb_vdsp_set_path(g_i_vdsp_id, vdsppath), (int32_t)HB_VDSP_ERR_NOT_INITED);
	ASSERT_EQ(hb_vdsp_set_name(g_i_vdsp_id, vdspname), (int32_t)HB_VDSP_ERR_NOT_INITED);
}

/* hb_vdsp_init */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_init_param_check) {

	ASSERT_EQ(hb_vdsp_init((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	ASSERT_EQ(hb_vdsp_init((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_init_3time) {

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	ASSERT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* hb_vdsp_deinit */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_deinit_param_check) {

	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_deinit((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	ASSERT_EQ(hb_vdsp_deinit((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_deinit((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	ASSERT_EQ(hb_vdsp_deinit((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_deinit_noinit) {

	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_deinit_3time) {

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
}

/* hb_vdsp_mem_alloc */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_mem_alloc_param_check) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, 0ULL, hbmem_flags, NULL, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, 0ULL, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, NULL, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mem_alloc_flow_func) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mem_alloc_noinit) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_ERR_ALLOC_COM_BUF);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mem_alloc_nofree) {
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);

	//EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mem_alloc2_nofree) {
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va2, &g_p_iova2), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_va2=0x%lx g_p_iova2=0x%lx.\n", TAG, __func__, __LINE__, g_p_va2, g_p_iova2);
	//EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va2), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* hb_vdsp_mem_free */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_mem_free_param_check) {

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, 0ULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mem_free_flow_func) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mem_free_noinit) {

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_PARAM_INVALID);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mem_free_noalloc) {

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mem_free_3time) {
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* hb_vdsp_mmu_map */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_map_param_check) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, 0ULL, 0ULL, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, 0ULL, g_u_size, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, 0ULL, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, g_p_iova, g_u_size, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, 0ULL, 0ULL, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, 0ULL, g_u_size, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, 0ULL, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, g_p_iova, g_u_size, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_map_flow_func) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	printf("%s-%s dsp%d hb_mem_module_open.\n", TAG, __func__, g_i_vdsp_id);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_map_noinit) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	printf("%s-%s dsp%d hb_mem_module_open.\n", TAG, __func__, g_i_vdsp_id);

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova), (int32_t)HB_VDSP_ERR_NOT_INITED);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_map_nounmap) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	printf("%s-%s dsp%d hb_mem_module_open.\n", TAG, __func__, g_i_vdsp_id);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova), (int32_t)HB_VDSP_OK);

	//EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_map_unmap_repeat) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	auto loopTime = mGlobalLoopTimes;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	loopTime = mGlobalLoopTimes;
	while (loopTime--) {
		int32_t map_cnt = 100;
		int32_t unmap_cnt = map_cnt;
		while (map_cnt--) {
			uint64_t offset = map_cnt;
			EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size-offset, &g_p_iova), (int32_t)HB_VDSP_OK);
		}
		while (unmap_cnt--) {
			uint64_t offset = unmap_cnt;
			EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), (int32_t)HB_VDSP_OK);
		}
	}

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_map_range_stresstest) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	uint32_t size = 1024 * 1024 *4;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);

	while (1) {
		int32_t ret;
		char buf[RPMSG_SIZE] = {};
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		EXPECT_GE(com_buf.fd, 0);
		EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova);
		if (ret != HB_VDSP_OK) {
			break;
		}
		printf("va:0x%lx iova:0x%08lx\n", (uint64_t)com_buf.virt_addr, g_p_iova);
		snprintf(buf, sizeof(buf), "smmu_test#%ld", g_p_iova);
		EXPECT_EQ(rpmsg_test(buf), HB_VDSP_OK);
		// EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);
	}

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

/* hb_vdsp_mmu_unmap */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_unmap_param_check) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, 0ULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, 0ULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_unmap_flow_func) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	printf("%s-%s dsp%d hb_mem_module_open.\n", TAG, __func__, g_i_vdsp_id);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK); 

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_unmap_noinit) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	printf("%s-%s dsp%d hb_mem_module_open.\n", TAG, __func__, g_i_vdsp_id);

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_ERR_NOT_INITED); 

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_unmap_nomap) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	printf("%s-%s dsp%d hb_mem_module_open.\n", TAG, __func__, g_i_vdsp_id);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_ERR_RBTREE_SEARCH_NODE); 

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_mmu_unmap_3time) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	printf("%s-%s dsp%d hb_mem_module_open.\n", TAG, __func__, g_i_vdsp_id);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK); 
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_ERR_RBTREE_SEARCH_NODE); 
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_ERR_RBTREE_SEARCH_NODE); 

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

/* hb_vdsp_reset */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_reset_param_check) {
	int32_t status = 0;

	EXPECT_EQ(hb_vdsp_reset((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_reset((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_reset((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_reset((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);

	// sleep(15);// sparkler
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_reset_flow_func) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	// sleep(15);// sparkler
	EXPECT_EQ(hb_vdsp_reset(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	// sleep(15);// sparkler
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_hb_vdsp_reset_noinit) {

	EXPECT_EQ(hb_vdsp_reset(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_NOT_INITED);
}

/* sync boot */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_sync_boot) {
	int32_t status = 0;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	// sleep(15);// sparkler
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* async boot */
TEST_F(VdspAcoreLibTest, test_hb_vdsp_async_boot) {
	int32_t status = 0;
	int32_t fd;
	struct pollfd pollfds;
	int32_t timeout = -1;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_BOOT_MODE_ASYNC, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_fd(g_i_vdsp_id, &fd), (int32_t)HB_VDSP_OK);

	pollfds.fd = fd;
	pollfds.events = POLLIN | POLLRDNORM;
	EXPECT_EQ(poll(&pollfds, 1, timeout), 1);
	ASSERT_EQ(pollfds.revents, POLLIN | POLLRDNORM);

	EXPECT_EQ(hb_vdsp_close_fd(fd), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	// sleep(15);// sparkler
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* boot latency */
TEST_F(VdspAcoreLibTest, test_vdsp_lib_boot_latency) {
	uint64_t startTime, endTime, deltaTime;
	int32_t status = 0;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	startTime = get_time_us();
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	endTime = get_time_us();
	deltaTime = endTime - startTime;
	printf("%s: vdsp start time:%ld(us)\n", TAG, deltaTime);
	// < 500ms
	EXPECT_LE(deltaTime, HB_ACORE_LIB_BOOT_LATENCY);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	startTime = get_time_us();
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	endTime = get_time_us();
	deltaTime = endTime - startTime;
	printf("%s: vdsp stop time:%ld(us)\n", TAG, deltaTime);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/******************************************************************************/
/*----------------------------------exit testing-----------------------*/
/******************************************************************************/
static bool md5_compare(const uint8_t *digest, const uint8_t* data, size_t data_size)
{
	uint8_t checksum[MD5_SIZE];
	char checksum_str[MD5_SIZE*2];
	// av_md5_sum(checksum, data, data_size);
	md5(data, data_size, checksum);
	for (uint32_t j = 0; j < sizeof(checksum); j++) {
		sprintf(&checksum_str[j*2], "%02X", checksum[j]);
	}
	return 0 == memcmp(digest, checksum_str, sizeof(checksum_str));
}

static int32_t test_exit_interaction_with_vdsp()
{
	char cmd[] = {"flip"};
	char buf[RPMSG_SIZE] = {0};
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t yuv_size = mGlobalUserWidth * mGlobalUserHeight * 3 / 2;
	uint32_t buf_size = 0;
	if (yuv_size/(64*1024)*(64*1024) < yuv_size) {
		buf_size = (yuv_size/(64*1024)+1)*(64*1024);
	}
	printf("%s-%s-%d: Width=0x%x Height=0x%x yuv_size=0x%x buf_size=0x%x.\n", TAG, __func__, __LINE__, mGlobalUserWidth, mGlobalUserHeight, yuv_size, buf_size);

	//alloc buffer
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va2, &g_p_iova2), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova2=0x%lx g_p_va2=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova2, g_p_va2);
	memset((void *)g_p_va, 0, buf_size);
	memset((void *)g_p_va2, 0, buf_size);

	//read yuv
	EXPECT_EQ(read_yuv_nv12(g_str_yuv_pathname, (void *)g_p_va, yuv_size), (int32_t)HB_VDSP_OK);
	//rpmsg send cmd: flip
	auto ptr = (uint8_t *)g_p_va;
	printf("%s ptr-0 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));
	ptr = (uint8_t *)g_p_va2;
	printf("%s ptr-1 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

	snprintf(buf, RPMSG_SIZE, "%s#%lu#%lu", cmd, g_p_iova, g_p_iova2);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);

	ptr = (uint8_t *)g_p_va2;
	printf("%s ptr-12 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

	EXPECT_EQ(true, md5_compare((const uint8_t*)"CCDA61BE4A665B6BC00811B50C321AA7", (uint8_t*)g_p_va2, yuv_size));

	EXPECT_EQ(write_yuv_nv12(g_str_flipyuv_pathname, (void *)g_p_va2, yuv_size), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va2), (int32_t)HB_VDSP_OK);

	return HB_VDSP_OK;
}

TEST_F(VdspAcoreLibTest, test_exit1) {
	int32_t status = 0;

	while (1) {
		ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(status, RPROC_RUNNING);
		EXPECT_EQ(HB_VDSP_OK, test_exit_interaction_with_vdsp());
		EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	}
}

TEST_F(VdspAcoreLibTest, test_exit2) {
	int32_t status = 0;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	while (1) {
		EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(status, RPROC_RUNNING);
		EXPECT_EQ(HB_VDSP_OK, test_exit_interaction_with_vdsp());
		EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	}
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_exit3) {
	int32_t status = 0;
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char *last_slash;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	last_slash = strrchr(g_str_vdsp_pathname, '/');
	if(last_slash != NULL) {
		strncpy(vdsppath, g_str_vdsp_pathname, last_slash - g_str_vdsp_pathname);
		vdsppath[last_slash - g_str_vdsp_pathname] = '\0';
		strncpy(vdspname, last_slash+1, strlen(last_slash+1) + 1);
	}

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	while (1) {
		EXPECT_EQ(hb_vdsp_set_path(g_i_vdsp_id, vdsppath), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_set_name(g_i_vdsp_id, vdspname), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, NULL), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(status, RPROC_RUNNING);
		EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	}
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_exit4) {
	int32_t status = 0;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	while (1) {
		EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(status, RPROC_RUNNING);
		EXPECT_EQ(hb_vdsp_reset(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(status, RPROC_RUNNING);
		EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	}
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_exit5) {
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	while (1) {
		ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	}
}

TEST_F(VdspAcoreLibTest, test_exit6) {
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	while (1) {
		EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);

	}
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibTest, test_exit7) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	EXPECT_EQ(hb_mem_module_open(), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	while (1) {
		ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	}

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibTest, test_exit8) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	EXPECT_EQ(hb_mem_module_open(), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	while (1) {
		EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);
	}
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

}  // namespace test
}  // namespace vdspAcoreLib
