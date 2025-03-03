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
class test_hb_cam_free_data_cimdma : public ::testing::Test {
protected:
  test_hb_cam_free_data_cimdma() {
    // You can do set-up work for each test here.
  }
  ~test_hb_cam_free_data_cimdma() {
    // You can do clean-up work that doesn't throw exceptions here.
  }
  void api_test_get_camera_data(CAM_DATA_TYPE_E data_type, int api_order,
                                const char *vio_cfg, uint32_t pipe_mask) {
    int ret = testSetUP(api_order, vio_cfg, pipe_mask, NULL, 0, pipe_mask, 0);
    if (ret != 0) {
      testTearDown(api_order, pipe_mask, 0, pipe_mask, 0);
      return;
    }
    hb_vio_buffer_t buf;
    for (int i = 0; i < MAX_PIPE; i++) {
      if (BIT(i) & pipe_mask) {
        test_api_info("get_data test %u times...", get_loops);
        for (int j = 0; j < get_loops; j++) {
          test_api_info("j=%d", j);
          memset(&buf, 0, sizeof(hb_vio_buffer_t));
          EXPECT_EQ(hb_cam_get_data(i, data_type, &buf), HB_VIO_NO_ERR);
          EXPECT_EQ(hb_cam_free_data(i, data_type, &buf), HB_VIO_NO_ERR);
        }
      }
    }
    testTearDown(api_order, pipe_mask, 0, pipe_mask, 0);
  }
};

TEST_F(test_hb_cam_free_data_cimdma, free_HB_CAM_RAW_DATA) {
  test_api_func_case("test_hb_cam_free_data_cimdma, free_HB_CAM_RAW_DATA");
  api_test_get_camera_data(HB_CAM_RAW_DATA, VIO_START,
                           "/app/testcase/S09_VPS/testsuite/cfg/"
                           "1v_cpe0_tp_cim0_ddr_4k/vpm_config.json",
                           1);
}

TEST_F(test_hb_cam_free_data_cimdma, free_HB_CAM_YUV_DATA) {
  test_api_func_case("test_hb_cam_free_data_cimdma, free_HB_CAM_YUV_DATA");
  api_test_get_camera_data(HB_CAM_YUV_DATA, VIO_START,
                           "/app/testcase/S09_VPS/testsuite/cfg/"
                           "1v_cpe0_tp_yuv_cim0_ddr_4k_vapi/vpm_config.json",
                           1);
}

TEST_F(test_hb_cam_free_data_cimdma, free_HB_CAM_EMB_DATA) {
  test_api_func_case("test_hb_cam_free_data_cimdma, free_HB_CAM_EMB_DATA");
  api_test_get_camera_data(HB_CAM_EMB_DATA, VIO_START,
                           "/app/testcase/S09_VPS/testsuite/cfg/"
                           "1v_cpe0_tp_cim0_ddr_emb_1080p/vpm_config.json",
                           1);
}

TEST_F(test_hb_cam_free_data_cimdma, free_HB_CAM_EMB_INFO) {
  test_api_func_case("test_hb_cam_free_data_cimdma, free_HB_CAM_EMB_INFO");

  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "hbn_sen_cim_raw_4k_dummy_emb/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, "/app/testcase/S09_VPS/testsuite/cfg/"
                           "hbn_sen_cim_raw_4k_dummy_emb/hb_j6dev.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

  struct embed_data_info_s emb_info;
  uint32_t pipe_mask = 1;
  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      test_api_info("get_data test %u times...", get_loops);
      for (int j = 0; j < get_loops; j++) {
        test_api_info("j=%d", j);
        memset(&emb_info, 0, sizeof(embed_data_info_s));
        usleep(1000);
        EXPECT_EQ(hb_cam_get_data(i, HB_CAM_EMB_INFO, &emb_info),
                  HB_VIO_NO_ERR);
        EXPECT_EQ(hb_cam_free_data(i, HB_CAM_EMB_INFO, &emb_info),
                  HB_VIO_NO_ERR);
      }
    }
  }

  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, free_HB_CAM_ROI_DATA) {
  test_api_func_case("test_hb_cam_free_data_cimdma, free_HB_CAM_ROI_DATA");
  api_test_get_camera_data(HB_CAM_ROI_DATA, VIO_START,
                           "/app/testcase/S09_VPS/testsuite/cfg/"
                           "1v_cpe0_tp_cim0_ddr_roi_1080p/vpm_config.json",
                           1);
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_not_start) {
  test_api_func_case("test_hb_cam_free_data_cimdma, bad_free_not_start");
  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "2v_cpe0_tp_cim0_ddr_4k/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);

  uint32_t pipe_mask = 1;
  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i + 1, HB_CAM_RAW_DATA, &buf),
                -HB_VIO_INVALID_OPERATION);
    }
  }

  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_unexsit_port) {
  test_api_func_case("test_hb_cam_free_data_cimdma, bad_free_unexsit_port");
  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "hbn_sen_cim_raw_4k_dummy_emb/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, "/app/testcase/S09_VPS/testsuite/cfg/"
                           "hbn_sen_cim_raw_4k_dummy_emb/hb_j6dev.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

  uint32_t pipe_mask = 1;
  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i + 1, HB_CAM_RAW_DATA, &buf),
                -HB_VIO_PIPELINE_NULL_POINTER);
    }
  }

  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_out_max_port) {
  test_api_func_case("test_hb_cam_free_data_cimdma, bad_out_max_port");
  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "hbn_sen_cim_raw_4k_dummy_emb/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, "/app/testcase/S09_VPS/testsuite/cfg/"
                           "hbn_sen_cim_raw_4k_dummy_emb/hb_j6dev.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

  uint32_t pipe_mask = 1;
  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(MAX_PIPE, HB_CAM_EMB_INFO, &buf),
                -HB_VIO_CAM_PORT_ID_INVALID);
    }
  }

  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_out_data_type) {
  test_api_func_case("test_hb_cam_free_data_cimdma, bad_out_data_type");
  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "hbn_sen_cim_raw_4k_dummy_emb/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, "/app/testcase/S09_VPS/testsuite/cfg/"
                           "hbn_sen_cim_raw_4k_dummy_emb/hb_j6dev.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

  uint32_t pipe_mask = 1;
  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_MAX, &buf),
                -HB_VIO_VIN_INVALID_DATATYPE);
    }
  }

  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_missmatch_raw_type) {
  test_api_func_case(
      "test_hb_cam_free_data_cimdma, bad_free_missmatch_raw_type");
  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "1v_cpe0_tp_cim0_ddr_4k/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);

  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_YUV_DATA, &buf),
                -HB_VIO_VIN_TYPE_MISSMATCH);
    }
  }

  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_missmatch_yuv_type) {
  test_api_func_case(
      "test_hb_cam_free_data_cimdma, bad_free_missmatch_yuv_type");
  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "1v_cpe0_tp_yuv_cim0_ddr_4k_vapi/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);

  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_RAW_DATA, &buf),
                -HB_VIO_VIN_TYPE_MISSMATCH);
    }
  }

  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_data_null) {
  test_api_func_case("test_hb_cam_free_data_cimdma, bad_free_data_null");
  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "1v_cpe0_tp_cim0_ddr_4k/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);

  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_RAW_DATA, NULL),
                -HB_VIO_VIN_BUF_NULL);
    }
  }

  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  hb_vio_deinit();

  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "hbn_sen_cim_raw_4k_dummy_emb/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, "/app/testcase/S09_VPS/testsuite/cfg/"
                           "hbn_sen_cim_raw_4k_dummy_emb/hb_j6dev.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_EMB_INFO, NULL),
                -HB_VIO_VIN_BUF_NULL);
    }
  }

  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_missmatch_data_raw_type) {
  test_api_func_case(
      "test_hb_cam_free_data_cimdma, bad_free_missmatch_data_raw_type");
  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "1v_cpe0_tp_cim0_ddr_4k/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);

  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_data(i, HB_CAM_RAW_DATA, &buf), HB_VIO_NO_ERR);
      buf.img_info.data_type = HB_VIO_CIM_YUV_DATA;
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_RAW_DATA, &buf),
                -HB_VIO_VIN_TYPE_MISSMATCH);
    }
  }

  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_missmatch_data_yuv_type) {
  test_api_func_case(
      "test_hb_cam_free_data_cimdma, bad_free_missmatch_data_yuv_type");
  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "1v_cpe0_tp_yuv_cim0_ddr_4k_vapi/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);

  hb_vio_buffer_t buf;
  uint32_t pipe_mask = 1;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_data(i, HB_CAM_YUV_DATA, &buf), HB_VIO_NO_ERR);
      buf.img_info.data_type = HB_VIO_CIM_RAW_DATA;
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_YUV_DATA, &buf),
                -HB_VIO_VIN_TYPE_MISSMATCH);
    }
  }

  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_data_before_init) {
  test_api_func_case("test_hb_cam_free_data_cimdma, bad_free_data_before_init");
  uint32_t pipe_mask = 1;
  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_RAW_DATA, &buf),
                -HB_VIO_PIPELINE_NULL_POINTER);
    }
  }
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_data_before_start) {
  test_api_func_case(
      "test_hb_cam_free_data_cimdma, bad_free_data_before_start");

  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "hbn_sen_cim_raw_4k_dummy_emb/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, "/app/testcase/S09_VPS/testsuite/cfg/"
                           "hbn_sen_cim_raw_4k_dummy_emb/hb_j6dev.json"),
            HB_VIO_NO_ERR);

  uint32_t pipe_mask = 1;
  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_RAW_DATA, &buf),
                -HB_VIO_INVALID_OPERATION);
    }
  }
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_data_after_stop) {
  test_api_func_case("test_hb_cam_free_data_cimdma, bad_free_data_after_stop");

  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "hbn_sen_cim_raw_4k_dummy_emb/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, "/app/testcase/S09_VPS/testsuite/cfg/"
                           "hbn_sen_cim_raw_4k_dummy_emb/hb_j6dev.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
  uint32_t pipe_mask = 1;
  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_data(i, HB_CAM_RAW_DATA, &buf), HB_VIO_NO_ERR);
    }
  }
  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);

  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_RAW_DATA, &buf), HB_VIO_NO_ERR);
    }
  }

  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

TEST_F(test_hb_cam_free_data_cimdma, bad_free_data_after_deinit) {
  test_api_func_case(
      "test_hb_cam_free_data_cimdma, bad_free_data_after_deinit");

  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "hbn_sen_cim_raw_4k_dummy_emb/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, "/app/testcase/S09_VPS/testsuite/cfg/"
                           "hbn_sen_cim_raw_4k_dummy_emb/hb_j6dev.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
  uint32_t pipe_mask = 1;
  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_RAW_DATA, &buf),
                -HB_VIO_PIPELINE_NULL_POINTER);
    }
  }
}

TEST_F(test_hb_cam_free_data_cimdma, free_two_times) {
  test_api_func_case("test_hb_cam_free_data_cimdma, free_two_times");

  EXPECT_EQ(hb_vio_init("/app/testcase/S09_VPS/testsuite/cfg/"
                        "hbn_sen_cim_raw_4k_dummy_emb/vpm_config.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_init(0, "/app/testcase/S09_VPS/testsuite/cfg/"
                           "hbn_sen_cim_raw_4k_dummy_emb/hb_j6dev.json"),
            HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

  uint32_t pipe_mask = 1;
  hb_vio_buffer_t buf;
  for (int i = 0; i < MAX_PIPE; i++) {
    if (BIT(i) & pipe_mask) {
      EXPECT_EQ(hb_cam_get_data(i, HB_CAM_RAW_DATA, &buf), HB_VIO_NO_ERR);
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_RAW_DATA, &buf), HB_VIO_NO_ERR);
      EXPECT_EQ(hb_cam_free_data(i, HB_CAM_RAW_DATA, &buf),
                -HB_VIO_VIN_FREE_BUF_FAIL);
    }
  }

  EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
  EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
  hb_vio_deinit();
}

} // namespace
} // namespace vpm
} // namespace vps