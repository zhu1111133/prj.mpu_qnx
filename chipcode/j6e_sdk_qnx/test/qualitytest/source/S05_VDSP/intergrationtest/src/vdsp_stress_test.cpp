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

#define TAG "[vdspStressTest]"

using namespace ::testing;

namespace vdspStress {
namespace test {

typedef struct vdspStressTestContext {
} vdspStressTestContext;

class vdspStressTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup vdspStressTest test case"<<std::endl;
}

static void TearDownTestCase() {
	std::cout<<"Tear down vdspStressTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

TEST_F(vdspStressTest, test_hb_vdsp_sample_yuv_flip_stress) {
	uint8_t *ptr = 0;
	int32_t status = 0;
	char cmd[] = {"flip"};
	char buf[RPMSG_SIZE] = {0};
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t yuv_size = mGlobalUserWidth * mGlobalUserHeight * 3 / 2;
	uint32_t buf_size = 0;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = mGlobalTestTime;
	test_time_in_ms *= 1000;

	if (yuv_size/(64*1024)*(64*1024) < yuv_size) {
		buf_size = (yuv_size/(64*1024)+1)*(64*1024);
	}
	printf("%s-%s-%d: Width=0x%x Height=0x%x yuv_size=0x%x buf_size=0x%x.\n", TAG, __func__, __LINE__, mGlobalUserWidth, mGlobalUserHeight, yuv_size, buf_size);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000 + start_time.tv_usec / 1000;
	printf("%s-start test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);
	while (execute_time_in_ms < test_time_in_ms) {
		printf("%s test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);
//boot flip stress test start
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
		printf("%s ptr-ret 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

		EXPECT_EQ(write_yuv_nv12(g_str_flipyuv_pathname, (void *)g_p_va2, yuv_size), (int32_t)HB_VDSP_OK);

	//free
		// sleep(15);
		EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va2), (int32_t)HB_VDSP_OK);
	//stop
		EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
		EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
//boot flip stress test end
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000 + current_time.tv_usec / 1000;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	printf("%s-end test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);
}

TEST_F(vdspStressTest, test_hb_vdsp_sample_yuv_rpmsg_stress) {
	int32_t status = 0;
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t yuv_size = mGlobalUserWidth * mGlobalUserHeight * 3 / 2;
	uint32_t buf_size = 0;
	uint8_t *ptr = 0;
	char cmd[] = {"flip"};
	struct rpmsg_handle *handle = NULL;
	char buf[RPMSG_SIZE] = {0};
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = mGlobalTestTime;
	test_time_in_ms *= 1000;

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
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 60000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	printf("%s-%s vdsp%d %s %d\n", TAG, __func__, g_i_vdsp_id, buf, RPMSG_SIZE);
	EXPECT_EQ(hb_rpmsg_connect_server("dcore0_rpmsg_op", RPMSG_F_BLOCK, 0, &handle), (int32_t)HB_VDSP_OK);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000 + start_time.tv_usec / 1000;
	printf("%s-start test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);

	while (execute_time_in_ms < test_time_in_ms) {
		printf("%s test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);
//rpmsg stress test start
		memset((void *)g_p_va2, 0, buf_size);
		ptr = (uint8_t *)g_p_va;
		printf("%s ptr-0 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));
		ptr = (uint8_t *)g_p_va2;
		printf("%s ptr-1 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

		snprintf(buf, RPMSG_SIZE, "%s#%lu#%lu", cmd, g_p_iova, g_p_iova2);
		EXPECT_EQ(hb_rpmsg_send(handle, buf, RPMSG_SIZE), (int32_t)RPMSG_SIZE);
		// sleep(3); // sparkler
		EXPECT_EQ(hb_rpmsg_recv(handle, buf, RPMSG_SIZE), (int32_t)RPMSG_SIZE);
		printf("%s-%s vdsp%d hb_rpmsg_recv buf-%s.\n", TAG, __func__, g_i_vdsp_id, buf);
		EXPECT_EQ(strcmp(buf, "success"), 0);

		ptr = (uint8_t *)g_p_va2;
		printf("%s ptr-ret 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));
//rpmsg stress test end
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000 + current_time.tv_usec / 1000;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	printf("%s-end test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);

	EXPECT_EQ(hb_rpmsg_disconnect_server(handle), (int32_t)HB_VDSP_OK);
//free
	// sleep(30); // sparkler
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va2), (int32_t)HB_VDSP_OK);
//stop
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(vdspStressTest, test_hb_vdsp_sample_yuv_mem_stress) {
	int32_t status = 0;
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t yuv_size = mGlobalUserWidth * mGlobalUserHeight * 3 / 2;
	uint32_t buf_size = 0;
	uint8_t *ptr = 0;
	uint8_t *ptr2 = 0;
	char cmd[] = {"memstress"};
	struct rpmsg_handle *handle = NULL;
	char buf[RPMSG_SIZE] = {0};
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = mGlobalTestTime;
	test_time_in_ms *= 1000;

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
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 60000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	printf("%s-%s vdsp%d %s %d\n", TAG, __func__, g_i_vdsp_id, buf, RPMSG_SIZE);
	EXPECT_EQ(hb_rpmsg_connect_server("dcore0_rpmsg_op", RPMSG_F_BLOCK, 0, &handle), (int32_t)HB_VDSP_OK);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000 + start_time.tv_usec / 1000;
	printf("%s-start test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);

	while (execute_time_in_ms < test_time_in_ms) {
		printf("%s test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);
//mem stress test start
		memset((void *)g_p_va2, 0, buf_size);
		ptr = (uint8_t *)g_p_va;
		printf("%s ptr-0 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));
		ptr2 = (uint8_t *)g_p_va2;
		printf("%s ptr-1 0x%x 0x%x 0x%x\n", __func__, *ptr2, *(ptr2+1), *(ptr2+6));

		snprintf(buf, RPMSG_SIZE, "%s#%lu#%lu", cmd, g_p_iova, g_p_iova2);
		EXPECT_EQ(hb_rpmsg_send(handle, buf, RPMSG_SIZE), (int32_t)RPMSG_SIZE);
		sleep(3);
		EXPECT_EQ(hb_rpmsg_recv(handle, buf, RPMSG_SIZE), (int32_t)RPMSG_SIZE);
		printf("%s-%s vdsp%d hb_rpmsg_recv buf-%s.\n", TAG, __func__, g_i_vdsp_id, buf);
		EXPECT_EQ(strcmp(buf, "success"), 0);

		ptr2 = (uint8_t *)g_p_va2;
		if ( (*(ptr2) == *(ptr)) &&  (*(ptr2+1) == *(ptr+1)) && (*(ptr2+6) == *(ptr+6)) ) {
			printf("%s ptr-ret-pass 0x%x 0x%x 0x%x\n", __func__, *ptr2, *(ptr2+1), *(ptr2+6));
		} else {
			printf("%s ptr-ret-failed 0x%x 0x%x 0x%x\n", __func__, *ptr2, *(ptr2+1), *(ptr2+6));
			break;
		}
//mem stress test end
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000 + current_time.tv_usec / 1000;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	printf("%s-end test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);

	EXPECT_EQ(hb_rpmsg_disconnect_server(handle), (int32_t)HB_VDSP_OK);
//free
	// sleep(30); // sparkler
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va2), (int32_t)HB_VDSP_OK);
//stop
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(vdspStressTest, test_hb_vdsp_sample_yuv_flip_sysboot_stress) {
	int32_t ret = 0;
	//sys control
	char str_sys_rpoc_path[256];
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char *last_slash;
	int32_t sys_vdsp_idx = g_i_vdsp_id + g_i_vdsp_rprocoffset;
	//rpmsg
	char cmd[] = {"xosclk"};
	struct rpmsg_handle *handle = NULL;
	char buf[RPMSG_SIZE] = {0};
	//time
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = mGlobalTestTime;
	test_time_in_ms *= 1000;

	last_slash = strrchr(g_str_vdsp_pathname, '/');
	if(last_slash != NULL) {
		strncpy(vdsppath, g_str_vdsp_pathname, last_slash - g_str_vdsp_pathname);
		vdsppath[last_slash - g_str_vdsp_pathname] = '\0';
		strncpy(vdspname, last_slash+1, strlen(last_slash+1) + 1);
	}

	snprintf(str_sys_rpoc_path, sizeof(str_sys_rpoc_path), "%s%d",
		HB_VDSP_SYS_RPROC, sys_vdsp_idx);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000 + start_time.tv_usec / 1000;
	printf("%s-start test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);

	while (execute_time_in_ms < test_time_in_ms) {
		printf("%s test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);
//mem stress test start
		ret = do_sys_command((int32_t)2, (char *)HB_VDSP_SYS_FWPATH, (char *)HB_VDSP_SYS_FWNAME, vdsppath);
		printf("%s-%s vdsp%d set fw path ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
		ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_FWNAME, vdspname);
		printf("%s-%s vdsp%d set vdsp name ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
		ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, (char *)HB_VDSP_SYS_RPROC_STATE_START);
		printf("%s-%s vdsp%d start vdsp ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
		ret = do_sys_command((int32_t)0, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, NULL);
		printf("%s-%s vdsp%d state=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
		sleep(1);
		ret = do_sys_command((int32_t)0, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, NULL);
		printf("%s-%s vdsp%d state=%d.\n", TAG, __func__, g_i_vdsp_id, ret);

		printf("%s-%s vdsp%d %s %d\n", TAG, __func__, g_i_vdsp_id, buf, RPMSG_SIZE);
		EXPECT_EQ(hb_rpmsg_connect_server("dcore0_rpmsg_op", RPMSG_F_BLOCK, 0, &handle), (int32_t)HB_VDSP_OK);

		snprintf(buf, RPMSG_SIZE, "%s", cmd);
		EXPECT_EQ(hb_rpmsg_send(handle, buf, RPMSG_SIZE), (int32_t)RPMSG_SIZE);
		sleep(1);
		EXPECT_EQ(hb_rpmsg_recv(handle, buf, RPMSG_SIZE), (int32_t)RPMSG_SIZE);
		printf("%s-%s vdsp%d hb_rpmsg_recv buf-0x%x\n", TAG, __func__, g_i_vdsp_id, buf[0]);
		EXPECT_EQ(strcmp(buf, "success"), 0);

		EXPECT_EQ(hb_rpmsg_disconnect_server(handle), (int32_t)HB_VDSP_OK);

		ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, (char *)HB_VDSP_SYS_RPROC_STATE_STOP);
		printf("%s-%s vdsp%d stop vdsp ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
//mem stress test end
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000 + current_time.tv_usec / 1000;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	printf("%s-end test_time_in_ms-%ld, execute_time_in_ms-%ld.\n", __func__, test_time_in_ms, execute_time_in_ms);
}

TEST_F(vdspStressTest, test_hb_vdsp_flip_thread_loading) {
	uint8_t *ptr = 0;
	int32_t status = 0;
	char cmd[] = {"flipstress"};
	char buf[RPMSG_SIZE] = {0};
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t yuv_size = mGlobalUserWidth * mGlobalUserHeight * 3 / 2;
	uint32_t buf_size = 0;

	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;

	int32_t ithreadcnt = mGlobalThreadNum;
	int32_t itesttime = mGlobalTestTime;
	int32_t iloading = mGloballoading;

	// char sys_cmd[256];

	if (yuv_size/(64*1024)*(64*1024) < yuv_size) {
		buf_size = (yuv_size/(64*1024)+1)*(64*1024);
	}
	printf("%s-%s-%d: Width=0x%x Height=0x%x yuv_size=0x%x buf_size=0x%x.\n", TAG, __func__, __LINE__, mGlobalUserWidth, mGlobalUserHeight, yuv_size, buf_size);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000 + start_time.tv_usec / 1000;
	printf("%s-start start_time_in_ms-%ld.\n", __func__, start_time_in_ms);

//boot flip stress test start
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

	snprintf(buf, RPMSG_SIZE, "%s#%lu#%lu#%d#%d#%d", cmd, g_p_iova, g_p_iova2, ithreadcnt, itesttime, iloading);
	printf("%s-%s vdsp%d rpmsg_test buf=%s.\n", TAG, __func__, g_i_vdsp_id, buf);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);

	ptr = (uint8_t *)g_p_va2;
	printf("%s ptr-ret 0x%x 0x%x 0x%x\n", __func__, *ptr, *(ptr+1), *(ptr+6));

	// EXPECT_EQ(write_yuv_nv12(g_str_flipyuv_pathname, (void *)g_p_va2, yuv_size), (int32_t)HB_VDSP_OK);
	//free
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va2), (int32_t)HB_VDSP_OK);
	//stop
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
//boot flip stress test end
	gettimeofday(&current_time, NULL);
	current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000 + current_time.tv_usec / 1000;
	execute_time_in_ms = current_time_in_ms - start_time_in_ms;

	printf("%s-end execute_time_in_s-%ld.\n", __func__, execute_time_in_ms/1000);
}

}  // namespace test
}  // namespace vdspStress
