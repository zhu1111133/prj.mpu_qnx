/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2024, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/

#include <gtest/gtest.h>
#include <unistd.h>
#include "./vdspMacro.h"
#include "hb_rpmsg_interface.h"
#include "include/common.h"

#define TAG "[vdspExceptionTest]"

using namespace ::testing;

namespace vdspException {
namespace test {

typedef struct vdspExceptionTestContext {
} vdspExceptionTestContext;

class vdspExceptionTest : public testing::Test {
protected:
  virtual void SetUp() {
    int32_t status = 0;

    std::string sys_path = "/sys/class/remoteproc/remoteproc" + std::to_string(g_i_vdsp_id + 1) + "/state";
    system(("bash -c \"if [ `cat " + sys_path + "` == 'running' ]; then echo stop > " + sys_path + "; fi\"").c_str());

    ASSERT_EQ(hb_vdsp_init(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
    EXPECT_EQ(hb_vdsp_start(g_i_vdsp_id, 6000, g_str_vdsp_pathname),
              (int32_t)HB_VDSP_OK);
    EXPECT_EQ(hb_vdsp_get_status(g_i_vdsp_id, &status), (int32_t)HB_VDSP_OK);
    EXPECT_EQ(status, RPROC_RUNNING);
  }

  virtual void TearDown() {
    if (!skipStop) {
      EXPECT_EQ(hb_vdsp_stop(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
    }
    EXPECT_EQ(hb_vdsp_deinit(g_i_vdsp_id), (int32_t)HB_VDSP_OK);
  }

public:
  int32_t idx;
  bool skipStop = false;
};

TEST_F(vdspExceptionTest, test_vdsp_coredump) {
  int32_t ret = 0;
  char buf[RPMSG_SIZE] = {"coredump"};

  struct rpmsg_handle *handle = NULL;
  ret = hb_rpmsg_connect_server("dcore0_rpmsg_op", RPMSG_F_BLOCK, 0, &handle);
  EXPECT_EQ(ret, (int32_t)HB_VDSP_OK);
  EXPECT_EQ(ret = hb_rpmsg_send(handle, buf, RPMSG_SIZE), (int32_t)RPMSG_SIZE);

  do_system("rm -rfv " VDSP_COREDUMP_DIR "/*");

  // wait vdsp wdt timeout
  do_system("sleep 5");

  EXPECT_EQ(4, (int)getFileListFromDir(VDSP_COREDUMP_DIR).size());
  skipStop = true;
}

} // namespace test
} // namespace vdspException
