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
class test_hb_cam_get_sns_info : public ::testing::Test {
protected:
  test_hb_cam_get_sns_info() {
    // You can do set-up work for each test here.
  }
  ~test_hb_cam_get_sns_info() {
    // You can do clean-up work that doesn't throw exceptions here.
  }
};

TEST_F(test_hb_cam_get_sns_info, get_sns_before_start) {
  test_api_func_case("test_hb_cam_get_sns_info, get_sns_before_start");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  // EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  // EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_sns_info(i, &l_cam_param, CAMERA_SENSOR_PARAM),
                HB_VIO_NO_ERR);
      test_api_func_case(
          "width: %d, height: %d, fps: %f", l_cam_param.sns_param.width,
          l_cam_param.sns_param.height, l_cam_param.sns_param.fps);
    }
  }
  // EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  // EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_get_sns_info, get_sns_after_stop) {
  test_api_func_case("test_hb_cam_get_sns_info, get_sns_after_stop");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_sns_info(i, &l_cam_param, CAMERA_SENSOR_PARAM),
                HB_VIO_NO_ERR);
      test_api_func_case(
          "width: %d, height: %d, fps: %f", l_cam_param.sns_param.width,
          l_cam_param.sns_param.height, l_cam_param.sns_param.fps);
    }
  }

  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_get_sns_info, get_sns_type_sensor_param) {
  test_api_func_case("test_hb_cam_get_sns_info, get_sns_type_sensor_param");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_sns_info(i, &l_cam_param, CAMERA_SENSOR_PARAM),
                HB_VIO_NO_ERR);
      test_api_func_case(
          "width: %d, height: %d, fps: %f", l_cam_param.sns_param.width,
          l_cam_param.sns_param.height, l_cam_param.sns_param.fps);
    }
  }
  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_get_sns_info, get_sns_type_eeprom_init_param) {
  test_api_func_case(
      "test_hb_cam_get_sns_info, get_sns_type_epprom_init_param");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_sns_info(i, &l_cam_param, CAMERA_EEPROM_INTRI_PARAM),
                HB_VIO_NO_ERR);
      test_api_func_case(
          "width: %d, height: %d, fps: %f", l_cam_param.sns_param.width,
          l_cam_param.sns_param.height, l_cam_param.sns_param.fps);
    }
  }
  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_get_sns_info, get_sns_type_epprom_full_param) {
  test_api_func_case(
      "test_hb_cam_get_sns_info, get_sns_type_epprom_full_param");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_sns_info(i, &l_cam_param, CAMERA_EEPROM_FULL_PARAM),
                HB_VIO_NO_ERR);
      test_api_func_case(
          "width: %d, height: %d, fps: %f", l_cam_param.sns_param.width,
          l_cam_param.sns_param.height, l_cam_param.sns_param.fps);
    }
  }
  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_get_sns_info, get_sns_not_start) {
  test_api_func_case("test_hb_cam_get_sns_info, get_sns_not_start");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_sns_info(i + 1, &l_cam_param, CAMERA_SENSOR_PARAM),
                -HB_VIO_GET_CAMERA_HANDLE_FAIL);
    }
  }
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_get_sns_info, get_sns_not_exist) {
  test_api_func_case("test_hb_cam_get_sns_info, get_sns_not_exist");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_sns_info(i + 1, &l_cam_param, CAMERA_SENSOR_PARAM),
                -HB_VIO_GET_CAMERA_HANDLE_FAIL);
    }
  }
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_get_sns_info, get_sns_out_max_port) {
  test_api_func_case("test_hb_cam_get_sns_info, get_sns_out_max_port");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(
          hb_cam_get_sns_info(MAX_PIPE, &l_cam_param, CAMERA_SENSOR_PARAM),
          -HB_VIO_CAM_PORT_ID_INVALID);
    }
  }
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_get_sns_info, get_sns_sp_null) {
  test_api_func_case("test_hb_cam_get_sns_info, get_sns_sp_null");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_sns_info(i, NULL, CAMERA_SENSOR_PARAM),
                -HB_VIO_NULL_POINTER);
    }
  }
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_get_sns_info, get_sns_invalid_type) {
  test_api_func_case("test_hb_cam_get_sns_info, get_sns_invalid_type");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(
          hb_cam_get_sns_info(i, &l_cam_param, CAMERA_EEPROM_FULL_PARAM + 1),
          -HB_VIO_INVALID_DATATYPE);
    }
  }
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_get_sns_info, get_sns_before_init) {
  test_api_func_case("test_hb_cam_get_sns_info, get_sns_before_init");
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_sns_info(i, &l_cam_param, CAMERA_SENSOR_PARAM),
                -HB_VIO_GET_CAMERA_HANDLE_FAIL);
    }
  }
}

TEST_F(test_hb_cam_get_sns_info, get_sns_after_deint) {
  test_api_func_case("test_hb_cam_get_sns_info, get_sns_after_deint");
  EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
  cam_parameter_t l_cam_param = {0};
  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_sns_info(i, &l_cam_param, CAMERA_SENSOR_PARAM),
                -HB_VIO_GET_CAMERA_HANDLE_FAIL);
    }
  }
}

} // namespace
} // namespace vpm
} // namespace vps
