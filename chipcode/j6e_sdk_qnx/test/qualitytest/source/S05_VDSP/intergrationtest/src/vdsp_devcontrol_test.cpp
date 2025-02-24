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
#include <sys/time.h>
#include "hb_rpmsg_interface.h"
#include "include/common.h"

#define TAG "[VdspDevcontrolTest]"

using namespace ::testing;

namespace vdspDevcontrol {
namespace test {

typedef struct VdspDevcontrolTestContext {
} VdspDevcontrolTestContext;

class VdspDevcontrolTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup VdspDevcontrolTest test case"<<std::endl;

}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspDevcontrolTest test case"<<std::endl;

}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

#define VDSP_SMMU_EXP_ADDR			(0x08090000)

TEST_F(VdspDevcontrolTest, test_vdsp_control_smmu) {
	char cmd[] = {"smmu_test"};
	char buf[RPMSG_SIZE] = {0};
	int32_t status = 0;
	int32_t ret = 0;
	char sys_cmd[256];

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	printf("%s-%s vdsp%d start.\n", TAG, __func__, g_i_vdsp_id);

	snprintf(buf, RPMSG_SIZE, "%s#%d", cmd, VDSP_SMMU_EXP_ADDR);
	EXPECT_EQ(rpmsg_test_norecv(buf), (int32_t)HB_VDSP_OK);

	sleep(10);//waiting for coredump
	hb_vdsp_stop(g_i_vdsp_id);
	hb_vdsp_deinit(g_i_vdsp_id);

	snprintf(sys_cmd, sizeof(sys_cmd), "grep \"iommu pte fetch failed, sid: 0x00000003, input address: 0x0000000008090000\" -r /log/kernel/");
	printf("%s-%s vdsp%d grep smmu sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep smmu ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(VdspDevcontrolTest, test_vdsp_control_mpu) {
	char buf[RPMSG_SIZE] = {"mpu_test"};
	int32_t status = 0;
#if 0 //need open when acore log ready
	int32_t ret = 0;
	char sys_cmd[256];
#endif

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	printf("%s-%s vdsp%d start.\n", TAG, __func__, g_i_vdsp_id);

	EXPECT_EQ(rpmsg_test_norecv(buf), (int32_t)HB_VDSP_OK);

	sleep(10);//waiting for coredump
	hb_vdsp_stop(g_i_vdsp_id);
	hb_vdsp_deinit(g_i_vdsp_id);

#if 0 //need open when acore log ready
	snprintf(sys_cmd, sizeof(sys_cmd), "grep \"current access addr is 0x0\" -r /log/dsp0/");
	printf("%s-%s vdsp%d grep mpu sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep mpu ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
#endif
}

TEST_F(VdspDevcontrolTest, test_vdsp_system_xos_exception) {
	char buf[RPMSG_SIZE] = {"xosexception"};
	int32_t status = 0;
#if 0 //need open when acore log ready
	int32_t ret = 0;
	char sys_cmd[256];
#endif

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(rpmsg_test_norecv(buf), (int32_t)HB_VDSP_OK);

	sleep(10);//waiting for coredump

	hb_vdsp_stop(g_i_vdsp_id);
	hb_vdsp_deinit(g_i_vdsp_id);

#if 0 //need open when acore log ready
	snprintf(sys_cmd, sizeof(sys_cmd), "grep \"exception happend: cause is 401671\" -r /log/dsp0/");
	printf("%s-%s vdsp%d grep exception sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep exception ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
#endif
}

TEST_F(VdspDevcontrolTest, test_vdsp_control_timesync) {
	uint32_t *ptr = 0;
	uint32_t time_s = 0;
	char cmd[] = {"getsystimes"};
	char buf[RPMSG_SIZE] = {0};
	int32_t status = 0;
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint32_t buf_size = g_u_size;
	struct timeval current_time;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, buf_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	ptr = (uint32_t *)g_p_va;
	memset((void *)g_p_va, 0, buf_size);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	//before sync systime
	snprintf(buf, RPMSG_SIZE, "%s#%lu", cmd, g_p_iova);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
	printf("%s-%d ptr %u\n", __func__, __LINE__, *ptr);
	time_s = 1388534400;
	EXPECT_GE(*ptr, time_s);

	sleep(15); // wait for hrut_remoteproc_timesync sync systime to vdsp

	//after sync systime
	gettimeofday(&current_time, NULL);
	printf("%s-%d current_time.tv_sec %ld\n", __func__, __LINE__, current_time.tv_sec);
	time_s = current_time.tv_sec;

	sleep(3);
	snprintf(buf, RPMSG_SIZE, "%s#%lu", cmd, g_p_iova);
	EXPECT_EQ(rpmsg_test(buf), (int32_t)HB_VDSP_OK);
	printf("%s-%d ptr %u\n", __func__, __LINE__, *ptr);
	EXPECT_GT(*ptr, time_s);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace vdspDevcontrol
