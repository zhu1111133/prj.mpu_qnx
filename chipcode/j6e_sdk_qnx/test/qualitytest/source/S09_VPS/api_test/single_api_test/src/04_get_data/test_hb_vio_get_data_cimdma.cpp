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
class test_hb_vio_get_data_cimdma : public ::testing::Test {
protected:
  test_hb_vio_get_data_cimdma() {
    // You can do set-up work for each test here.
  }
  ~test_hb_vio_get_data_cimdma() {
    // You can do clean-up work that doesn't throw exceptions here.
    ddr_pym = 0;
  }

  void api_test_get_data_pym(VIO_DATA_TYPE_E data_type, int api_order,
                             const char *vio_cfg, uint32_t pipe_mask,
                             const char *cam_cfg, uint32_t cam_index,
                             uint32_t cam_mask, int sensor_type) {
    int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index,
                        cam_mask, sensor_type);
    if (ret != 0) {
      testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
      return;
    }
    pym_buffer_v3_t pym_buf_v3;
    hb_vio_buffer_t isp_buf;
    hb_vio_buffer_t gdc_buf;
    hb_vio_buffer_t gdc_dst_buf;
    for (uint32_t i = 0; i < MAX_PIPE; i++) {
      if (BIT(i) & pipe_mask) {
        test_api_info("get_data test %u times...ddr_pym=%d", get_loops,
                      ddr_pym);
        for (int j = 0; j < get_loops; j++) {
          test_api_info("j=%d", j);

          memset(&pym_buf_v3, 0, sizeof(pym_buffer_v3_t));
          memset(&isp_buf, 0, sizeof(hb_vio_buffer_t));
          memset(&gdc_buf, 0, sizeof(hb_vio_buffer_t));
          memset(&gdc_dst_buf, 0, sizeof(hb_vio_buffer_t));
          if (ddr_pym == 1u) {
            EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &isp_buf),
                      HB_VIO_NO_ERR);
            EXPECT_EQ(hb_vio_run_pym(i, &isp_buf), HB_VIO_NO_ERR);
            EXPECT_EQ(hb_vio_free_ispbuf(i, &isp_buf), HB_VIO_NO_ERR);
          }
          if (data_type == HB_VIO_PYM_DATA_V3 ||
              data_type == HB_VIO_PYM_FEEDBACK_SRC_DATA) {
            EXPECT_EQ(hb_vio_get_data(i, data_type, &pym_buf_v3),
                      HB_VIO_NO_ERR);
            EXPECT_EQ(hb_vio_free_pymbuf(i, data_type, &pym_buf_v3),
                      HB_VIO_NO_ERR);
          }
          if (data_type == HB_VIO_GDC_FEEDBACK_SRC_DATA) {
            EXPECT_EQ(hb_vio_get_data(i, data_type, &gdc_buf), HB_VIO_NO_ERR);
            EXPECT_EQ(hb_vio_free_gdcbuf(i, &gdc_buf), HB_VIO_NO_ERR);
          }
          if (data_type == HB_VIO_SIF_FEEDBACK_SRC_DATA) {
            EXPECT_EQ(hb_vio_get_data(i, data_type, &isp_buf), HB_VIO_NO_ERR);
            EXPECT_EQ(hb_vio_run_raw(i, &isp_buf, 0), HB_VIO_NO_ERR);
            EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &isp_buf),
                      HB_VIO_NO_ERR);
            EXPECT_EQ(hb_vio_free_ispbuf(i, &isp_buf), HB_VIO_NO_ERR);
          }
          if (data_type == HB_VIO_ISP_RAW_DATA) {
            EXPECT_EQ(hb_vio_get_data(i, data_type, &isp_buf), HB_VIO_NO_ERR);
            EXPECT_EQ(hb_vio_free_ispbuf(i, &isp_buf), HB_VIO_NO_ERR);
          }
        }
      }
    }
    testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
  }

  int32_t times0 = -100;
  int32_t times1 = 0;
  int32_t times2 = 100;

  void api_test_get_data_conditional_pym(
      VIO_DATA_TYPE_E data_type, int32_t times, int api_order,
      const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg,
      uint32_t cam_index, uint32_t cam_mask, int sensor_type) {
    int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index,
                        cam_mask, sensor_type);
    if (ret != 0) {
      testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
      return;
    }
    pym_buffer_v3_t pym_buf_v3;
    for (uint32_t i = 0; i < MAX_PIPE; i++) {
      if (BIT(i) & pipe_mask) {
        test_api_info("get_data test %u times...ddr_pym=%d", get_loops,
                      ddr_pym);
        for (int j = 0; j < get_loops; j++) {
          test_api_info("j=%d", j);
          memset(&pym_buf_v3, 0, sizeof(pym_buffer_v3_t));
          if (data_type == HB_VIO_PYM_DATA_V3) {
            EXPECT_EQ(
                hb_vio_get_data_conditional(i, data_type, &pym_buf_v3, times),
                HB_VIO_NO_ERR);
            EXPECT_EQ(hb_vio_free_pymbuf(i, data_type, &pym_buf_v3),
                      HB_VIO_NO_ERR);
          }
        }
      }
    }
    testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
  }

  void api_test_get_data(VIO_DATA_TYPE_E data_type, int api_order,
                         const char *vio_cfg, uint32_t pipe_mask,
                         const char *cam_cfg, uint32_t cam_index,
                         uint32_t cam_mask, int sensor_type) {
    int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index,
                        cam_mask, sensor_type);
    if (ret != 0) {
      testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
      return;
    }
    for (uint32_t i = 0; i < MAX_PIPE; i++) {
      if (BIT(i) & pipe_mask) {
        hb_vio_buffer_t src_buf = {0};
        test_api_info("get_data test %u times...", get_loops);
        for (int j = 0; j < get_loops; j++) {
          test_api_info("j=%d", j);
          // coverity[overrun-buffer-val:SUPPRESS]
          EXPECT_EQ(hb_vio_get_data(i, data_type, &src_buf), HB_VIO_NO_ERR);
          if (data_type == HB_VIO_GDC_DATA) {
            EXPECT_EQ(hb_vio_free_gdcbuf(i, &src_buf), HB_VIO_NO_ERR);
          } else if (data_type == HB_VIO_ISP_RAW_DATA) {
            EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
          } else if (data_type == HB_VIO_CIM_RAW_DATA) {
            EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf),
                      HB_VIO_NO_ERR); // not sure
          } else if (data_type == HB_VIO_CIM_YUV_DATA) {
            EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf),
                      HB_VIO_NO_ERR); // not sure
          } else if (data_type == HB_VIO_EMBED_DATA) {
            EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf),
                      HB_VIO_NO_ERR); // not sure
          } else {
            test_api_info("unsupported data type\n");
          }
        }
      }
    }
    testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
  }
};

TEST_F(test_hb_vio_get_data_cimdma, get_data_pym_data_v3_cimdma_isp0_otf_pym0) {
  test_api_func_case(
      "hb_vio_get_data, cimdma_isp0_otf_pym0, get pym data_v3 data");
  ddr_pym = 0;
  api_test_get_data_pym(HB_VIO_PYM_DATA_V3, (int)VIO_START, vio_cfg_file,
                        vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
                        (int)RAW_4K);
}

TEST_F(test_hb_vio_get_data_cimdma, get_data_pym_data_v3_cimdma_isp0_ddr_pym0) {
  test_api_func_case(
      "hb_vio_get_data, cimdma_isp0_ddr_pym0, get pym data_v3 data");
  ddr_pym = 1;
  api_test_get_data_pym(HB_VIO_PYM_DATA_V3, (int)VIO_START,
                        cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1,
                        (int)RAW_4K);
}

TEST_F(test_hb_vio_get_data_cimdma, get_data_gdc_src_data) {
  test_api_func_case("hb_vio_get_data, get_data_gdc_src_data");
  ddr_pym = 0;
  api_test_get_data_pym(HB_VIO_GDC_FEEDBACK_SRC_DATA, (int)VIO_START,
                        vio_cfg_pipes_1_ddr_gdc_1080p, 1, cam_cfg_file,
                        cam_index, 1, (int)RAW_4K);
}

TEST_F(test_hb_vio_get_data_cimdma, get_data_pym_src_data) {
  test_api_func_case("hb_vio_get_data, get_data_pym_src_data");
  ddr_pym = 0;
  api_test_get_data_pym(HB_VIO_PYM_FEEDBACK_SRC_DATA, (int)VIO_START,
                        vio_cfg_pipe_1, 1, cam_cfg_file, cam_index, 1,
                        (int)RAW_4K);
}

TEST_F(test_hb_vio_get_data_cimdma, get_data_isp_src_data) {
  test_api_func_case("hb_vio_get_data, get_data_isp_src_data");
  ddr_pym = 0;
  api_test_get_data_pym(HB_VIO_SIF_FEEDBACK_SRC_DATA, (int)VIO_START,
                        vio_cfg_pipes_1_ddr_isp_1080p, 1, cam_cfg_file,
                        cam_index, 1, (int)RAW_4K);
}

TEST_F(test_hb_vio_get_data_cimdma, get_data_isp_out_yuv_data) {
  test_api_func_case("hb_vio_get_data, get_data_isp_out_yuv_data");
  ddr_pym = 0;
  api_test_get_data_pym(HB_VIO_SIF_FEEDBACK_SRC_DATA, (int)VIO_START,
                        vio_cfg_pipes_1_ddr_isp_1080p, 1, cam_cfg_file,
                        cam_index, 1, (int)RAW_4K);
}

TEST_F(test_hb_vio_get_data_cimdma, get_data_isp_out_raw_data) {
  test_api_func_case("hb_vio_get_data, get_data_isp_out_raw_data");
  ddr_pym = 0;
  api_test_get_data_pym(HB_VIO_ISP_RAW_DATA, (int)VIO_START,
                        cimdma_isp0_raw_out, 1, cam_cfg_file, cam_index, 1,
                        (int)RAW_4K);
}

TEST_F(test_hb_vio_get_data_cimdma,
       get_data_conditional_pym_data_v3_cimdma_pym0) {
  test_api_func_case("hb_vio_get_data_conditional, cimdma_pym0, get pym "
                     "data_v3 data, times=0");
  api_test_get_data_conditional_pym(HB_VIO_PYM_DATA_V3, times1, (int)VIO_START,
                                    vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                                    cam_index, cam_port_mask, (int)RAW_4K);
}

TEST_F(test_hb_vio_get_data_cimdma,
       get_data_conditional_pym_data_v3_cimdma_pym0_times__100) {
  test_api_func_case("hb_vio_get_data_conditional, cimdma_pym0, get pym "
                     "data_v3 data, times=-100");
  api_test_get_data_conditional_pym(HB_VIO_PYM_DATA_V3, times0, (int)VIO_START,
                                    vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                                    cam_index, cam_port_mask, (int)RAW_4K);
}

TEST_F(test_hb_vio_get_data_cimdma,
       get_data_conditional_pym_data_v3_cimdma_pym0_times_0) {
  test_api_func_case("hb_vio_get_data_conditional, cimdma_pym0, get pym "
                     "data_v3 data, times=0");
  api_test_get_data_conditional_pym(HB_VIO_PYM_DATA_V3, times1, (int)VIO_START,
                                    vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                                    cam_index, cam_port_mask, (int)RAW_4K);
}

TEST_F(test_hb_vio_get_data_cimdma,
       get_data_conditional_pym_data_v3_cimdma_pym0_times_100) {
  test_api_func_case("hb_vio_get_data_conditional, cimdma_pym0, get pym "
                     "data_v3 data, times=100");
  api_test_get_data_conditional_pym(HB_VIO_PYM_DATA_V3, times2, (int)VIO_START,
                                    vio_cfg_file, vio_pipe_mask, cam_cfg_file,
                                    cam_index, cam_port_mask, (int)RAW_4K);
}
} // namespace
} // namespace vpm
} // namespace vps