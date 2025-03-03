#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_api_test.h"
#include "vio_api_utilities.h"
#include "vio_test_imgs_and_cfgs.h"
#include "vio_test_utilities.h"
#include "gtest/gtest.h"
#include <fstream>
#include <iostream>
#include <unistd.h>

using namespace std;

namespace vps {
namespace vpm {
namespace {
class service_test_hb_vio_get_data_conditional_bad_cases
    : public ::testing::Test {
protected:
  service_test_hb_vio_get_data_conditional_bad_cases() {
    // You can do set-up work for each test here.
  }
  ~service_test_hb_vio_get_data_conditional_bad_cases() {
    // You can do clean-up work that doesn't throw exceptions here.
  }

  void api_test_with_invalid_data_type(int err_code, VIO_DATA_TYPE_E data_type,
                                       int32_t times, int api_order,
                                       const char *vio_cfg, uint32_t pipe_mask,
                                       const char *cam_cfg, uint32_t cam_index,
                                       uint32_t cam_mask, int sensor_type) {
    int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index,
                        cam_mask, sensor_type);
    if (ret != 0) {
      testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
      return;
    }
    for (int i = 0; i < MAX_PIPE; i++) {
      if (BIT(i) & pipe_mask) {
        hb_vio_buffer_t src_buf;
        //coverity[overrun-buffer-val:SUPPRESS]
        EXPECT_EQ(hb_vio_get_data_conditional(i, data_type, &src_buf, times),
                  err_code);
      }
    }
    testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
  }

  int32_t times0 = -100;
  int32_t times1 = 0;
  int32_t times2 = 100;
};

TEST_F(service_test_hb_vio_get_data_conditional_bad_cases,
       get_data_conditional) {
  test_api_bad_case(
      "hb_vio_get_data_conditional, data type is HB_VIO_PYM_DATA_V3");
  api_test_with_invalid_data_type(-HB_VIO_NOT_SUPPORT_FUNC, HB_VIO_PYM_DATA_V3,
                                  times1, VIO_START, vio_cfg_file,
                                  vio_pipe_mask, cam_cfg_file, cam_index,
                                  cam_port_mask, sensor_type);
}

} // namespace
} // namespace vpm
} // namespace vps
