/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
//#include <gmock/gmock.h>
#include <cstdint>
#include <gtest/gtest.h>

#include <time.h>
#include <unistd.h>
#include <math.h>
#include <stdlib.h>
#include <poll.h>
#include "hb_vdsp_mgr.h"
#include "include/common.h"
#include <thread>

#define TAG "[VdspAcoreLibApiTest]"

#define FUNC_ENTRY_PRINT(dsp_id, pathname) printf("%s-%s dsp%d pathname=%s.\n", TAG, __func__, dsp_id, pathname);

using namespace ::testing;

namespace VdspAcoreLibApi {
namespace test {

typedef struct VdspAcoreLibApiTestContext {
} VdspAcoreLibApiTestContext;



class VdspAcoreLibApiTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup VdspAcoreLibApiTest test case"<<std::endl;
}

static void TearDownTestCase() {
	std::cout<<"Tear down VdspAcoreLibApiTest test case"<<std::endl;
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

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_get_version) {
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
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_start_param_check) {

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start((int32_t)-1, VDSP_BOOT_MODE_SYNC, g_str_vdsp_pathname), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_start((int32_t)2, VDSP_BOOT_MODE_SYNC, g_str_vdsp_pathname), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_start_flow_func) {
	int32_t status = 0;
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_start_noinit) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	ASSERT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_ERR_NOT_INITED);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_start2time) {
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
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_stop_param_check) {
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

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_stop_flow_func) {
	int32_t status = 0;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	sleep(15);

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_stop_noinit) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_ERR_NOT_INITED);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_ERR_NOT_INITED);
	EXPECT_EQ(status, 0);

	ASSERT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_NOT_INITED);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_stop_nostart) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	// EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_OFFLINE);

	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_STOP_IOCTL_ERR);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_stop2time) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	sleep(15);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_STOP_IOCTL_ERR);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* hb_vdsp_get_status */
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_get_status_param_check) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status((int32_t)-1, &status), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_get_status((int32_t)2, &status), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_get_status_flow_func) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	sleep(15);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_get_status_noinit) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_ERR_NOT_INITED);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
}

/* hb_vdsp_set_path */
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_set_path_param_check) {
	int32_t status = 0;
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char vdspnameinvilid[MAX_FILE_PATH] = "invfwvdsp0";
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
	EXPECT_EQ(hb_vdsp_set_path(g_i_vdsp_id, vdsppath), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_set_name(g_i_vdsp_id, vdspnameinvilid), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, NULL), (int32_t)HB_VDSP_START_IOCTL_ERR);

	EXPECT_EQ(hb_vdsp_set_name(g_i_vdsp_id, vdspname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, NULL), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_set_path((int32_t)-1, vdsppath), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_path((int32_t)2, vdsppath), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_path(g_i_vdsp_id, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	sleep(15);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* hb_vdsp_set_name*/
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_set_name_param_check) {
	int32_t status = 0;
	char vdsppath[MAX_FILE_PATH] = {0};
	char vdspname[MAX_FILE_PATH] = {0};
	char vdspnameinvilid[MAX_FILE_PATH] = "invfwvdsp0";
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
	EXPECT_EQ(hb_vdsp_set_name(g_i_vdsp_id, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	/* after start */
	EXPECT_EQ(hb_vdsp_set_path(g_i_vdsp_id, vdsppath), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_set_name(g_i_vdsp_id, vdspnameinvilid), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, NULL), (int32_t)HB_VDSP_START_IOCTL_ERR);

	EXPECT_EQ(hb_vdsp_set_name(g_i_vdsp_id, vdspname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, NULL), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_set_name((int32_t)-1, vdspname), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_name((int32_t)2, vdspname), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_set_name(g_i_vdsp_id, NULL), (int32_t)HB_VDSP_PARAM_INVALID);

	sleep(15);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_setpathname_flow_func) {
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

	sleep(15);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_setpathname_noinit) {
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
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_init_param_check) {

	ASSERT_EQ(hb_vdsp_init((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	ASSERT_EQ(hb_vdsp_init((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_init_3time) {

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	ASSERT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* hb_vdsp_deinit */
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_deinit_param_check) {

	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_deinit((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	ASSERT_EQ(hb_vdsp_deinit((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_deinit((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	ASSERT_EQ(hb_vdsp_deinit((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_deinit_noinit) {

	// ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	ASSERT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_deinit_3time) {

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_DEINIT);
}

/* hb_vdsp_mem_alloc */
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mem_alloc_param_check) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, 0ULL, hbmem_flags, NULL, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, 0ULL, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, NULL, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_alloc((int32_t)-1, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_alloc((int32_t)2, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mem_alloc_flow_func) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mem_alloc_noinit) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_ERR_ALLOC_COM_BUF);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mem_alloc_nofree) {
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);

	//EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mem_alloc2_nofree) {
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
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mem_free_param_check) {

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, 0ULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_free((int32_t)-1, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_free((int32_t)2, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mem_free_flow_func) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mem_free_noinit) {

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_PARAM_INVALID);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mem_free_noalloc) {

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mem_free_3time) {
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_alloc(g_i_vdsp_id, g_u_size, hbmem_flags, &g_p_va, &g_p_iova), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mem_free(g_i_vdsp_id, g_p_va), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* hb_vdsp_mmu_map */
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_param_check) {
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
	EXPECT_EQ(hb_vdsp_mmu_map((int32_t)-1, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map((int32_t)2, (uint64_t)com_buf.virt_addr, g_u_size, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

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
	EXPECT_EQ(hb_vdsp_mmu_map((int32_t)-1, g_p_iova, g_u_size, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map((int32_t)2, g_p_iova, g_u_size, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_flow_func) {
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

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_noinit) {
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

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_nounmap) {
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

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_with_va_offset) {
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

	uint64_t offset = 0x400;
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size-offset, &g_p_iova), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(offset, g_p_iova % (uint64_t)pow(2, 16));
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+com_buf.size, g_u_size, &g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_alloc_alloc_map_map) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0};
	hb_mem_common_buf_t info = {0};
	hb_mem_common_buf_t com_buf2 = {0};
	hb_mem_common_buf_t info2 = {0};
	uint64_t iova;
	uint64_t iova2;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf2), 0);
	EXPECT_GE(com_buf2.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf2.fd, &info2), 0);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf2.virt_addr, g_u_size, &iova2), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf2.virt_addr), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	EXPECT_EQ(hb_mem_free_buf(com_buf2.fd), 0);

	EXPECT_EQ(hb_mem_module_close(), 0);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_same_buf_multiple_times) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0};
	hb_mem_common_buf_t info = {0};
	uint64_t iova, iova2;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova2), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(iova, iova2);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);

	EXPECT_NE(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	EXPECT_EQ(hb_mem_module_close(), 0);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_same_buf_multiple_times_offset) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0};
	hb_mem_common_buf_t info = {0};
	uint64_t iova, iova2;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	uint64_t offset = 0x400;
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size-offset, &iova), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size-offset, &iova2), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(iova, iova2);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), (int32_t)HB_VDSP_OK);

	EXPECT_NE(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	EXPECT_EQ(hb_mem_module_close(), 0);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_same_buf_multiple_times_offsetMix) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0};
	hb_mem_common_buf_t info = {0};
	uint64_t iova, iova2;
	uint64_t iova3, iova4;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova2), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(iova, iova2);

	uint64_t offset = 0x400;
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size-offset, &iova3), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size-offset, &iova4), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(iova3, iova4);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), (int32_t)HB_VDSP_OK);

	EXPECT_NE(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), (int32_t)HB_VDSP_OK);
	EXPECT_NE(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	EXPECT_EQ(hb_mem_module_close(), 0);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_same_buf_multiple_times_exception_invalid_va_size) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0};
	hb_mem_common_buf_t info = {0};
	uint64_t iova, iova2;
	uint64_t offset = 0x400;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size, &iova2), HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova), HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova2), HB_VDSP_OK);
	EXPECT_EQ(iova, iova2);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size-offset, &iova2), HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size, &iova2), HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+g_u_size, g_u_size, &iova2), HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, 0, &iova2), HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	EXPECT_EQ(hb_mem_module_close(), 0);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_same_buf_multiple_times_exception_invalid_unmap_va) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0};
	hb_mem_common_buf_t info = {0};
	uint64_t iova, iova2;
	uint64_t offset = 0x400;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova), HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova2), HB_VDSP_OK);
	EXPECT_EQ(iova, iova2);

	EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size-offset, &iova2), HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+4), HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset+4), HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	EXPECT_EQ(hb_mem_module_close(), 0);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_map_multi_thread) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0};
	hb_mem_common_buf_t info = {0};
	std::vector<std::thread> ths;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);

	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	for (int i = 0; i < 1; i++) {
		auto test_loop = [&]() {
			uint64_t iova, iova2;
			uint64_t offset = 0x400;
			EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova), HB_VDSP_OK);
			EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_u_size, &iova2), HB_VDSP_OK);
			EXPECT_EQ(iova, iova2);

			EXPECT_EQ(hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset, g_u_size-offset, &iova2), HB_VDSP_OK);

			EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+4), HB_VDSP_PARAM_INVALID);
			EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset+4), HB_VDSP_PARAM_INVALID);

			EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), HB_VDSP_OK);
			EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr), HB_VDSP_OK);
			EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr+offset), HB_VDSP_OK);
		};
		ths.push_back(std::move(std::thread([&]() {
			for (int j = 0; j < 10; j++) {
				test_loop();
			}
		})));
	}

	for (auto &th : ths) {
		th.join();
	}

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	EXPECT_EQ(hb_mem_module_close(), 0);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), HB_VDSP_OK);
}

/* hb_vdsp_mmu_unmap */
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_unmap_param_check) {
	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, 0ULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_unmap((int32_t)-1, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_unmap((int32_t)2, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_alloc_com_buf(g_u_size, flags, &com_buf), 0);
	EXPECT_GE(com_buf.fd, 0);
	EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);

	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, 0ULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_unmap(g_i_vdsp_id, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_unmap((int32_t)-1, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_mmu_unmap((int32_t)2, g_p_iova), (int32_t)HB_VDSP_PARAM_INVALID);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	printf("%s-%s dsp%d hb_mem_module_close.\n", TAG, __func__, g_i_vdsp_id);
	EXPECT_EQ(hb_mem_module_close(), 0);
	EXPECT_NE(do_hbmem_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_unmap_flow_func) {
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

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_unmap_noinit) {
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

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_unmap_nomap) {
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

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_mmu_unmap_3time) {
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
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_reset_param_check) {
	int32_t status = 0;

	EXPECT_EQ(hb_vdsp_reset((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_reset((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	EXPECT_EQ(hb_vdsp_reset((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_reset((int32_t)2), (int32_t)HB_VDSP_PARAM_INVALID);

	sleep(15);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_reset_flow_func) {
	int32_t status = 0;

	FUNC_ENTRY_PRINT(g_i_vdsp_id, g_str_vdsp_pathname);

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	sleep(15);
	EXPECT_EQ(hb_vdsp_reset(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	sleep(15);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_reset_noinit) {

	EXPECT_EQ(hb_vdsp_reset(g_i_vdsp_id), (int32_t)HB_VDSP_ERR_NOT_INITED);
}

/* sync boot */
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_sync_boot) {
	int32_t status = 0;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_TIMEOUT, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);

	sleep(15);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

/* async boot */
TEST_F(VdspAcoreLibApiTest, test_hb_vdsp_async_boot) {
	int32_t status = 0;
	int32_t fd;
	struct pollfd pollfds;
	int32_t timeout = -1;

	ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, VDSP_BOOT_MODE_ASYNC, g_str_vdsp_pathname), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_fd((int32_t)-1, &fd), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_get_fd((int32_t)2, &fd), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_get_fd(g_i_vdsp_id, NULL), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_get_fd(g_i_vdsp_id, &fd), (int32_t)HB_VDSP_OK);

	pollfds.fd = fd;
	pollfds.events = POLLIN | POLLRDNORM;
	EXPECT_EQ(poll(&pollfds, 1, timeout), 1);
	ASSERT_EQ(pollfds.revents, POLLIN | POLLRDNORM);

	EXPECT_EQ(hb_vdsp_close_fd((int32_t)-1), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_close_fd(fd+1), (int32_t)HB_VDSP_PARAM_INVALID);
	EXPECT_EQ(hb_vdsp_close_fd(fd), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(status, RPROC_RUNNING);
	sleep(15);
	EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
	EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
}

}  // namespace test
}  // namespace VdspAcoreLibApi
