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
class service_test_hb_vio_get_data_bad_cases : public ::testing::Test {
protected:
  service_test_hb_vio_get_data_bad_cases() {
    // You can do set-up work for each test here.
  }
  ~service_test_hb_vio_get_data_bad_cases() {
    // You can do clean-up work that doesn't throw exceptions here.
  }

  void api_test_with_invalid_data_type(int err_code, VIO_DATA_TYPE_E data_type,
                                       int api_order, const char *vio_cfg,
                                       uint32_t pipe_mask, const char *cam_cfg,
                                       uint32_t cam_index, uint32_t cam_mask,
                                       int sensor_type) {
    int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index,
                        cam_mask, sensor_type);
    if (ret != 0) {
      testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
      return;
    }
    for (int i = 0; i < MAX_PIPE; i++) {
      if (BIT(i) & pipe_mask) {
        hb_vio_buffer_t src_buf;
        EXPECT_EQ(hb_vio_get_data(i, data_type, &src_buf), err_code);
      }
    }
    testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
  }
};

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_ISP_YUV_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_ISP_YUV_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_ISP_YUV_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_ISP_RAW_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_ISP_RAW_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_ISP_RAW_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_SIF_FEEDBACK_SRC_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_ISP_RAW_DATA");
  api_test_with_invalid_data_type(-HB_VIO_CLIENT_BAD_TYPE,
                                  HB_VIO_SIF_FEEDBACK_SRC_DATA, VIO_START,
                                  vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                                  cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_IPU_DS0_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_IPU_DS0_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_IPU_DS0_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_IPU_DS1_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_IPU_DS1_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_IPU_DS1_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_IPU_DS2_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_IPU_DS2_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_IPU_DS2_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_IPU_DS3_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_IPU_DS3_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_IPU_DS3_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_IPU_DS4_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_IPU_DS4_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_IPU_DS4_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_IPU_US_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_IPU_US_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_IPU_US_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_CIM_RAW_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_CIM_RAW_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_INVALID_DATATYPE, HB_VIO_CIM_RAW_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_CIM_YUV_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_CIM_YUV_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_INVALID_DATATYPE, HB_VIO_CIM_YUV_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_CIM_ROI_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_CIM_ROI_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_INVALID_DATATYPE, HB_VIO_CIM_ROI_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_EMBED_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_EMBED_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_INVALID_DATATYPE, HB_VIO_EMBED_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_EMBED_INFO) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_EMBED_INFO");
  api_test_with_invalid_data_type(
      -HB_VIO_INVALID_DATATYPE, HB_VIO_EMBED_INFO, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_PYM_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_PYM_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_PYM_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_PYM_COMMON_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_PYM_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_PYM_COMMON_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_PYM_DATA_V2) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_PYM_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_PYM_DATA_V2, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_GDC1_FEEDBACK_SRC_DATA) {
  test_api_bad_case(
      "hb_vio_get_data, data type is HB_VIO_GDC1_FEEDBACK_SRC_DATA");
  api_test_with_invalid_data_type(-HB_VIO_CLIENT_BAD_TYPE,
                                  HB_VIO_GDC1_FEEDBACK_SRC_DATA, VIO_START,
                                  vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                                  cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_GDC1_DATA) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_GDC1_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_GDC1_DATA, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_with_invalid_type_HB_VIO_DATA_TYPE_MAX) {
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_DATA_TYPE_MAX");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_DATA_TYPE_MAX, VIO_START, vio_cfg_file,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_HB_VIO_ISP_YUV_DATA_with_invalid_cfg_file) {
  // This test case only works if the vpm configuration file has ISP dma output
  // raw data.
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_ISP_YUV_DATA");
  api_test_with_invalid_data_type(-HB_VIO_CLIENT_BAD_TYPE, HB_VIO_ISP_YUV_DATA,
                                  VIO_START, cimdma_isp0_raw_out, vio_pipe_mask,
                                  cam_cfg_file, cam_index, cam_port_mask,
                                  sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_HB_VIO_ISP_RAW_DATA_with_invalid_cfg_file) {
  // This test case only works if the vpm configuration file has ISP dma output
  // yuv data.
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_ISP_RAW_DATA");
  api_test_with_invalid_data_type(-HB_VIO_CLIENT_BAD_TYPE, HB_VIO_ISP_RAW_DATA,
                                  VIO_START, cimdma_isp0_ddr_pym0,
                                  vio_pipe_mask, cam_cfg_file, cam_index,
                                  cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_HB_VIO_ISP_YUV_DATA_with_null_isp_cfg) {
  // This test case only works if the vpm configuration file has null ISP
  // config.
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_ISP_YUV_DATA");
  api_test_with_invalid_data_type(-HB_VIO_CLIENT_BAD_TYPE, HB_VIO_ISP_YUV_DATA,
                                  VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p,
                                  vio_pipe_mask, cam_cfg_file, cam_index,
                                  cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_HB_VIO_ISP_RAW_DATA_with_null_isp_cfg) {
  // This test case only works if the vpm configuration file has null ISP
  // config.
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_ISP_RAW_DATA");
  api_test_with_invalid_data_type(-HB_VIO_CLIENT_BAD_TYPE, HB_VIO_ISP_RAW_DATA,
                                  VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p,
                                  vio_pipe_mask, cam_cfg_file, cam_index,
                                  cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_HB_VIO_PYM_DATA_V3_with_null_pym_cfg) {
  // This test case only works if the vpm configuration file has null PYM
  // config.
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_PYM_DATA_V3");
  api_test_with_invalid_data_type(-HB_VIO_NO_AVAILABLE_BUFF, HB_VIO_PYM_DATA_V3,
                                  VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p,
                                  vio_pipe_mask, cam_cfg_file, cam_index,
                                  cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases,
       get_data_HB_VIO_PYM_COMMON_DATA_with_null_pym_cfg) {
  // This test case only works if the vpm configuration file has null PYM
  // config.
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_PYM_COMMON_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_PYM_COMMON_DATA, VIO_START,
      vio_cfg_pipes_1_ddr_gdc_1080p, vio_pipe_mask, cam_cfg_file, cam_index,
      cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases, get_data_HB_VIO_GDC_DATA) {
  // This test case only works if the vpm configuration file has null PYM
  // config.
  test_api_bad_case("hb_vio_get_data, data type is HB_VIO_GDC_DATA");
  api_test_with_invalid_data_type(
      -HB_VIO_CLIENT_BAD_TYPE, HB_VIO_GDC_DATA, VIO_START, cimdma_isp0_ddr_pym0,
      vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases, get_data_before_vio_init) {
  test_api_bad_case("hb_vio_get_data, get_data_before_vio_init");
  api_test_with_invalid_data_type(-HB_VIO_PIPELINE_NULL_POINTER,
                                  HB_VIO_PYM_FEEDBACK_SRC_DATA, BEFORE_VIO_INIT,
                                  vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                                  cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases, get_data_before_vio_start) {
  test_api_bad_case("hb_vio_get_data, before vio start");
  api_test_with_invalid_data_type(-HB_VIO_INVALID_OPERATION,
                                  HB_VIO_PYM_FEEDBACK_SRC_DATA, VIO_INIT,
                                  vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                                  cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases, get_data_after_vio_stop) {
  test_api_bad_case("hb_vio_get_data, after vio stop");
  api_test_with_invalid_data_type(-HB_VIO_INVALID_OPERATION,
                                  HB_VIO_PYM_FEEDBACK_SRC_DATA, VIO_STOP,
                                  vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                                  cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases, get_data_after_vio_deinit) {
  test_api_bad_case("hb_vio_get_data, after vio deinit");
  api_test_with_invalid_data_type(-HB_VIO_PIPELINE_NULL_POINTER,
                                  HB_VIO_PYM_FEEDBACK_SRC_DATA, VIO_DEINIT,
                                  vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                                  cam_index, cam_port_mask, sensor_type);
}

TEST_F(service_test_hb_vio_get_data_bad_cases, get_data_with_invalid_pipeid) {
  test_api_bad_case("hb_vio_get_data, invalid pipelineid");
  int ret = testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                      cam_index, cam_port_mask, FEEDBACK);
  if (ret != 0) {
    testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, FEEDBACK);
    return;
  }

  for (int i = MAX_PIPE - 1; i >= 0; i--) {
    if (BIT(i) & vio_pipe_mask) {
      hb_vio_buffer_t src_buf;
      EXPECT_EQ(hb_vio_get_data(i + 1, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf),
                -HB_VIO_PIPELINE_NULL_POINTER);
      break;
    }
  }
  testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_get_data_bad_cases, get_data_with_less_pipeid) {
  test_api_bad_case("hb_vio_get_data, get_data_with_invalid_pipeid_out_range");
  int ret = testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                      cam_index, cam_port_mask, FEEDBACK);
  if (ret != 0) {
    testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, FEEDBACK);
    return;
  }

  for (int i = MAX_PIPE - 1; i >= 0; i--) {
    if (BIT(i) & vio_pipe_mask) {
      hb_vio_buffer_t src_buf;
      EXPECT_EQ(hb_vio_get_data(-1, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf),
                -HB_VIO_CLIENT_BAD_PIPEID);
      break;
    }
  }
  testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_get_data_bad_cases, get_data_with_more_pipeid) {
  test_api_bad_case("hb_vio_get_data, get_data_with_invalid_pipeid_out_range");
  int ret = testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                      cam_index, cam_port_mask, FEEDBACK);
  if (ret != 0) {
    testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, FEEDBACK);
    return;
  }

  for (int i = MAX_PIPE - 1; i >= 0; i--) {
    if (BIT(i) & vio_pipe_mask) {
      hb_vio_buffer_t src_buf;
      EXPECT_EQ(
          hb_vio_get_data(MAX_PIPE, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf),
          -HB_VIO_CLIENT_BAD_PIPEID);
      break;
    }
  }
  testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_get_data_bad_cases, get_data_with_invalid_null) {
  test_api_bad_case("hb_vio_get_data, data is null");
  int ret = testSetUP(VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                      cam_index, cam_port_mask, FEEDBACK);
  if (ret != 0) {
    testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, FEEDBACK);
    return;
  }

  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & vio_pipe_mask) {
      hb_vio_buffer_t src_buf;
      EXPECT_EQ(hb_vio_get_data(i, HB_VIO_GDC_FEEDBACK_SRC_DATA, NULL),
                -HB_VIO_CLIENT_PARAM_NULL);
    }
  }
  testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, FEEDBACK);
}

} // namespace
} // namespace vpm
} // namespace vps
