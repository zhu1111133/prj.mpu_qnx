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

#define TAG "[VdspAcoreDrvTest]"

#define FUNC_ENTRY_PRINT(dsp_id, pathname) printf("%s-%s dsp%d pathname=%s.\n", TAG, __func__, dsp_id, pathname);

using namespace ::testing;

namespace vdspAcoreDrv {
namespace test {

typedef struct VdspAcoreDrvTestContext {
} VdspAcoreDrvTestContext;

class VdspAcoreDrvTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup VdspAcoreDrvTest test case"<<std::endl;
}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspAcoreDrvTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

TEST_F(VdspAcoreDrvTest, test_vdsp_sys_start) {
	char str_sys_rpoc_path[256];
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char *last_slash;
	int32_t sys_vdsp_idx = g_i_vdsp_id + g_i_vdsp_rprocoffset;
	int32_t ret = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	last_slash = strrchr(g_str_vdsp_pathname, '/');
	if(last_slash != NULL) {
		strncpy(vdsppath, g_str_vdsp_pathname, last_slash - g_str_vdsp_pathname);
		vdsppath[last_slash - g_str_vdsp_pathname] = '\0';
		strncpy(vdspname, last_slash+1, strlen(last_slash+1) + 1);
	}

	snprintf(str_sys_rpoc_path, sizeof(str_sys_rpoc_path), "%s%d",
		HB_VDSP_SYS_RPROC, sys_vdsp_idx);

	ret = do_sys_command((int32_t)2, (char *)HB_VDSP_SYS_FWPATH, (char *)HB_VDSP_SYS_FWNAME, vdsppath);
	printf("%s-%s vdsp%d set fw path ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
	ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_FWNAME, vdspname);
	printf("%s-%s vdsp%d set vdsp name ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
	ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, (char *)HB_VDSP_SYS_RPROC_STATE_START);
	printf("%s-%s vdsp%d start vdsp ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
	ret = do_sys_command((int32_t)0, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, NULL);
	printf("%s-%s vdsp%d state=%d.\n", TAG, __func__, g_i_vdsp_id, ret);

	sleep(3);
	ret = do_sys_command((int32_t)0, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, NULL);
	printf("%s-%s vdsp%d state=%d.\n", TAG, __func__, g_i_vdsp_id, ret);

	ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, (char *)HB_VDSP_SYS_RPROC_STATE_STOP);
	printf("%s-%s vdsp%d stop vdsp ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(VdspAcoreDrvTest, test_vdsp_sys_start_auto) {
	system("echo -n /app/testcase/S05_VDSP/testsuite/ > /sys/module/firmware_class/parameters/path");
	system("echo q8sample > /sys/class/remoteproc/remoteproc1/firmware");
	EXPECT_EQ(0, system("echo start > /sys/class/remoteproc/remoteproc1/state"));
	EXPECT_EQ(0, system("echo stop > /sys/class/remoteproc/remoteproc1/state"));
}

TEST_F(VdspAcoreDrvTest, test_vdsp_sys_stop) {
	char str_sys_rpoc_path[256];
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char *last_slash;
	int32_t sys_vdsp_idx = g_i_vdsp_id + g_i_vdsp_rprocoffset;
	int32_t ret = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	last_slash = strrchr(g_str_vdsp_pathname, '/');
	if(last_slash != NULL) {
		strncpy(vdsppath, g_str_vdsp_pathname, last_slash - g_str_vdsp_pathname);
		vdsppath[last_slash - g_str_vdsp_pathname] = '\0';
		strncpy(vdspname, last_slash+1, strlen(last_slash+1) + 1);
	}

	snprintf(str_sys_rpoc_path, sizeof(str_sys_rpoc_path), "%s%d",
		HB_VDSP_SYS_RPROC, sys_vdsp_idx);

	ret = do_sys_command((int32_t)2, (char *)HB_VDSP_SYS_FWPATH, (char *)HB_VDSP_SYS_FWNAME, vdsppath);
	printf("%s-%s vdsp%d set fw path ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
	ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_FWNAME, vdspname);
	printf("%s-%s vdsp%d set vdsp name ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
	ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, (char *)HB_VDSP_SYS_RPROC_STATE_START);
	printf("%s-%s vdsp%d start vdsp ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);

	sleep(3);

	ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, (char *)HB_VDSP_SYS_RPROC_STATE_STOP);
	printf("%s-%s vdsp%d stop vdsp ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(VdspAcoreDrvTest, test_vdsp_sys_showversion) {
	char str_sys_rpoc_path[256];
	int32_t sys_vdsp_idx = g_i_vdsp_id + g_i_vdsp_rprocoffset;
	int32_t ret = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	snprintf(str_sys_rpoc_path, sizeof(str_sys_rpoc_path), "%s%d",
		HB_VDSP_SYS_RPROC, sys_vdsp_idx);

	ret = do_sys_command((int32_t)0, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_VERSION, NULL);
	printf("%s-%s vdsp%d ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(VdspAcoreDrvTest, test_vdsp_sys_showstate) {
	char str_sys_rpoc_path[256];
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char *last_slash;
	int32_t sys_vdsp_idx = g_i_vdsp_id + g_i_vdsp_rprocoffset;
	int32_t ret = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	last_slash = strrchr(g_str_vdsp_pathname, '/');
	if(last_slash != NULL) {
		strncpy(vdsppath, g_str_vdsp_pathname, last_slash - g_str_vdsp_pathname);
		vdsppath[last_slash - g_str_vdsp_pathname] = '\0';
		strncpy(vdspname, last_slash+1, strlen(last_slash+1) + 1);
	}

	snprintf(str_sys_rpoc_path, sizeof(str_sys_rpoc_path), "%s%d",
		HB_VDSP_SYS_RPROC, sys_vdsp_idx);

	//get state before start vdsp
	ret = do_sys_command((int32_t)0, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, NULL);
	printf("%s-%s vdsp%d state=%d.\n", TAG, __func__, g_i_vdsp_id, ret);

	//get state after start vdsp
	ret = do_sys_command((int32_t)2, (char *)HB_VDSP_SYS_FWPATH, (char *)HB_VDSP_SYS_FWNAME, vdsppath);
	printf("%s-%s vdsp%d set fw path ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
	ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_FWNAME, vdspname);
	printf("%s-%s vdsp%d set vdsp name ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
	ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, (char *)HB_VDSP_SYS_RPROC_STATE_START);
	printf("%s-%s vdsp%d start vdsp ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
	ret = do_sys_command((int32_t)0, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, NULL);
	printf("%s-%s vdsp%d state=%d.\n", TAG, __func__, g_i_vdsp_id, ret);

	sleep(3);
	ret = do_sys_command((int32_t)0, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, NULL);
	printf("%s-%s vdsp%d state=%d.\n", TAG, __func__, g_i_vdsp_id, ret);

	ret = do_sys_command((int32_t)1, str_sys_rpoc_path, (char *)HB_VDSP_SYS_RPROC_STATE, (char *)HB_VDSP_SYS_RPROC_STATE_STOP);
	printf("%s-%s vdsp%d stop vdsp ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(VdspAcoreDrvTest, test_vdsp_clock_config) {

}

}  // namespace test
}  // namespace vdspAcoreDrv
