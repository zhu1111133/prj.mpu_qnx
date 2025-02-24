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

#define TAG "[vdspAcoreStlTest]"

using namespace ::testing;

namespace vdspAcoreStl {
namespace test {

typedef struct vdspAcoreStlTestContext {
} vdspAcoreStlTestContext;



class vdspAcoreStlTest:public testing::Test {
protected:
static void SetUpTestCase() {
	int32_t ret = 0;
	char sys_cmd[256];
	std::cout<<"Setup vdspAcoreStlTest test case"<<std::endl;

	saveHeartBeatEnableFlag();

	snprintf(sys_cmd, sizeof(sys_cmd), "ps aux | grep stl_service | grep -v grep");
	ret = system(sys_cmd);
	printf("%s-%s vdsp%d stl service sys_cmd=%s ret=%d.\n", TAG, __func__, g_i_vdsp_id, sys_cmd, ret);
	if (ret != 0) {
		snprintf(sys_cmd, sizeof(sys_cmd), "/usr/hobot/bin/stl_service &");
		printf("%s-%s vdsp%d stl service sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
		ret = system(sys_cmd);
		sleep(10);
	}
}

static void TearDownTestCase() {
	std::cout<<"Tear down vdspAcoreStlTest test case"<<std::endl;
	restoreHeartBeatEnableFlag();
}

virtual void SetUp() {
	printf("%s-%d entry.\n", __func__, __LINE__);
}

virtual void TearDown()
{
	printf("%s-%d entry.\n", __func__, __LINE__);
}

static void saveHeartBeatEnableFlag() {
	std::cout << "disable heartbeat" << std::endl;
	system("cat /sys/module/hobot_remoteproc/parameters/heartbeat_enable > /tmp/vdsp_heartbeat_enable");
	system("echo N > /sys/module/hobot_remoteproc/parameters/heartbeat_enable");
}

static void restoreHeartBeatEnableFlag() {
	system("cat /tmp/vdsp_heartbeat_enable > /sys/module/hobot_remoteproc/parameters/heartbeat_enable");
}

public:
	int32_t idx;

};

TEST_F(vdspAcoreStlTest, test_hb_vdsp_stl_selfcheck) {
	int32_t ret = 0;

	auto sys_cmd = "logcat -d | grep \"moduleid 601 stl_init_func successfully\"";
	printf("%s-%s vdsp%d grep stl sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);

	if (ret != 0) { // try grep from dir("/log/usr")
		sys_cmd = "grep \"moduleid 601 stl_init_func successfully\" -r /log/usr";
		printf("%s-%s vdsp%d grep stl sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
		ret = system(sys_cmd);
	}

	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep stl ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(vdspAcoreStlTest, test_hb_vdsp_stl_inject_errcode14) {
	int32_t ret = 0;

	auto sys_cmd = "/usr/hobot/bin/stl_service_tool -F 1 -m 601 -f 3 -c 14 && sleep 3";
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);

	sys_cmd = "logcat -d | grep \"stl_service get fchm info, module_id:601 \(3, 14\"";
	printf("%s-%s vdsp%d grep stl sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep stl ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(vdspAcoreStlTest, test_hb_vdsp_stl_inject_errcode16) {
	int32_t ret = 0;

	auto sys_cmd = "/usr/hobot/bin/stl_service_tool -F 1 -m 601 -f 3 -c 16";
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);

	sys_cmd = "logcat -d | grep \"stl_service get fchm info, module_id:601 \(3, 16\"";
	printf("%s-%s vdsp%d grep stl sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep stl ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(vdspAcoreStlTest, test_hb_vdsp_stl_inject_errcode17) {
	int32_t ret = 0;

	auto sys_cmd = "/usr/hobot/bin/stl_service_tool -F 1 -m 601 -f 3 -c 17";
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);

	sys_cmd = "logcat -d | grep \"stl_service get fchm info, module_id:601 \(3, 17\"";
	printf("%s-%s vdsp%d grep stl sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep stl ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(vdspAcoreStlTest, test_hb_vdsp_stl_inject_errcode18) {
	int32_t ret = 0;

	auto sys_cmd = "/usr/hobot/bin/stl_service_tool -F 1 -m 601 -f 3 -c 18";
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);

	sys_cmd = "logcat -d | grep \"stl_service get fchm info, module_id:601 \(3, 18\"";
	printf("%s-%s vdsp%d grep stl sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep stl ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(vdspAcoreStlTest, test_hb_vdsp_stl_inject_errcode19) {
	int32_t ret = 0;

	auto sys_cmd = "/usr/hobot/bin/stl_service_tool -F 1 -m 601 -f 3 -c 19";
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);

	sys_cmd = "logcat -d | grep \"stl_service get fchm info, module_id:601 \(3, 19\"";
	printf("%s-%s vdsp%d grep stl sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep stl ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(vdspAcoreStlTest, test_hb_vdsp_stl_inject_errcode20) {
	int32_t ret = 0;

	auto sys_cmd = "/usr/hobot/bin/stl_service_tool -F 1 -m 601 -f 3 -c 20";
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);

	sys_cmd = "logcat -d | grep \"stl_service get fchm info, module_id:601 \(3, 20\"";
	printf("%s-%s vdsp%d grep stl sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep stl ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(vdspAcoreStlTest, test_hb_vdsp_stl_inject_errcode28) {
	int32_t ret = 0;

	auto sys_cmd = "/usr/hobot/bin/stl_service_tool -F 1 -m 601 -f 3 -c 28";
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);

	sys_cmd = "logcat -d | grep \"stl_service get fchm info, module_id:601 \(3, 28\"";
	printf("%s-%s vdsp%d grep stl sys_cmd=%s.\n", TAG, __func__, g_i_vdsp_id, sys_cmd);
	ret = system(sys_cmd);
	EXPECT_EQ(ret, 0);
	printf("%s-%s vdsp%d grep stl ret=%d.\n", TAG, __func__, g_i_vdsp_id, ret);
}

TEST_F(vdspAcoreStlTest, test_hb_vdsp_stl_inject_heartbeat_lost) {
	EXPECT_EQ(0, system("echo Y > /sys/module/hobot_remoteproc/parameters/heartbeat_enable"));

	system("echo stop > /sys/class/remoteproc/remoteproc1/state");

	EXPECT_EQ(0, system("echo -n /app/testcase/S05_VDSP/testsuite > /sys/module/firmware_class/parameters/path"));
	EXPECT_EQ(0, system("echo q8sample > /sys/class/remoteproc/remoteproc1/firmware"));
	EXPECT_EQ(0, system("echo start > /sys/class/remoteproc/remoteproc1/state"));

	EXPECT_EQ(0, system("echo 1 > /sys/class/misc/vdsp0/vdsp_ctrl/heartbeat_inject"));

	system("sleep $((1 + `cat /sys/module/hobot_remoteproc/parameters/heartbeat_lost_cnt_limit 2>/dev/null || echo 7` * `cat /sys/module/hobot_remoteproc/parameters/heartbeat_interval 2>/dev/null || echo 1000` / 1000))");

	EXPECT_EQ(0, system("dmesg | grep \"moduleid:601, eventid:29\""));

	system("echo stop > /sys/class/remoteproc/remoteproc1/state");
}

}  // namespace test
}  // namespace vdspAcoreStl
