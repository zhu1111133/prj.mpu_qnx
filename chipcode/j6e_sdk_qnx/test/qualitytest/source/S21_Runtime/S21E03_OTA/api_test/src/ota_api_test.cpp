/*
 * Copyright (c) 2021 Horizon Robotics.All Rights Reserved.
 *  \file   test_ota_hl_api.cpp
 *  \brief  test ota high level api
 *  \author yinling.he
 *  \date   2023.12.27
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <hobot_ota_hl.h>
#include <openssl/ec.h>
#include <openssl/ecdsa.h>
#include <openssl/obj_mac.h>
#include <openssl/evp.h>
#include <openssl/pem.h>

#include <gtest/gtest.h>
#include "common_log.h"

#define OTA_TIMEOUT   900
#define LOG_TAG       "[ota]"

static const char* update_img_path = "/map/ota/all_in_one-secure_signed.zip";
static const char* another_img_path = "/map/ota/all_in_one-secure_signed_2.zip";
static const char* no_img_path = "/map/ota/test/xxx.zip";

namespace ota_hl_api {
class TestOtaHighLevelApi : public ::testing::Test {
 protected:
  TestOtaHighLevelApi() {
  }

  ~TestOtaHighLevelApi() {
    otaPartitionSync();
    otaDeinitLib();
    otaMarkOTASuccessful();
    otaClearFlags();
  }

  int loop_times = 20;
};

/* As writing image takes a lot time, we will test all scenarios in several cases.
 * Otherwise we will write simple cases, each case test one scenario.
 *
 * Note we need to always running current image.
 * So otaSetPartition set to upgraded image, will not be tested.
 */

// cases that do not need to write image
TEST_F(TestOtaHighLevelApi, ota_init_deinit_loop) {
  for (int i = 0; i < loop_times; i++) {
    EXPECT_EQ(otaInitLib(), 0);
    EXPECT_EQ(otaDeinitLib(), 0);
  }
}

TEST_F(TestOtaHighLevelApi, ota_init_after_init) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaInitLib(), -OTAERR_REPEAT);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_deinit_before_init) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaDeinitLib(), 0);
  EXPECT_EQ(otaDeinitLib(), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_get_lib_version_with_null_pointer) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetLibVersion(NULL, 100), -OTAERR_NULLPOINTER);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_lib_version_buffer_size_not_enough) {
  char lib_version[2];
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetLibVersion(lib_version, 2), -OTAERR_SHORTBUF);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_lib_version) {
  char lib_version[16];
  EXPECT_EQ(otaGetLibVersion(lib_version, 16), 0);
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetLibVersion(lib_version, 16), 0);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_request_start_before_init) {
  EXPECT_EQ(otaRequestStart(update_img_path, OTA_TOOL), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_request_start_image_path_null) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaRequestStart(NULL, OTA_TOOL), -OTAERR_NULLPOINTER);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_request_start_with_invalid_owner) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaRequestStart(update_img_path, OTA_N_OWNER), -OTAERR_RANGE);
  EXPECT_EQ(otaRequestStart(update_img_path, (ota_update_owner_e) 100),
                            -OTAERR_RANGE);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_result_when_not_inited) {
  EXPECT_EQ(otaGetResult(), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_get_result_when_ota_not_started) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetResult(), OTA_UPGRADE_NOT_START);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_progress_when_not_inited) {
  EXPECT_EQ(otaGetProgress(), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_get_progress_when_ota_not_started) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetProgress(), 0);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_image_name_when_not_inited) {
  char image_name[64];
  EXPECT_EQ(otaGetUpdatingImageName(image_name, 64), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_get_image_name_with_null_pointer) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetUpdatingImageName(NULL, 0), -OTAERR_NULLPOINTER);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_image_name_with_short_buffer) {
  char image_name[2];
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetUpdatingImageName(image_name, 2), -OTAERR_SHORTBUF);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_image_name_when_ota_not_started) {
  char image_name[64];
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetUpdatingImageName(image_name, 64), 0);
  EXPECT_STREQ(image_name, "idle_state");
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_system_version_when_ota_not_inited) {
  char version_name[64];
  EXPECT_EQ(otaGetSysVersion(version_name, 64), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_system_version_when_ota_inited) {
  char version_name[64];
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetSysVersion(version_name, 64), 0);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_system_version_with_null_pointer) {
  EXPECT_EQ(otaGetSysVersion(NULL, 0), -OTAERR_NULLPOINTER);
}

TEST_F(TestOtaHighLevelApi, ota_get_system_version_with_short_buffer) {
  char version_name[2];
  EXPECT_EQ(otaGetSysVersion(version_name, 2), -OTAERR_SHORTBUF);
}

TEST_F(TestOtaHighLevelApi, ota_get_partition_when_ota_not_inited) {
  uint8_t partition;
  EXPECT_EQ(otaGetPartition(&partition), 0);
  EXPECT_TRUE(partition == 0 || partition == 1);
}

TEST_F(TestOtaHighLevelApi, ota_get_partition_when_ota_inited) {
  uint8_t partition;
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetPartition(&partition), 0);
  EXPECT_TRUE(partition == 0 || partition == 1);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_partition_with_null_pointer) {
  EXPECT_EQ(otaGetPartition(NULL), -OTAERR_NULLPOINTER);
}

TEST_F(TestOtaHighLevelApi, ota_set_partition_when_ota_not_inited) {
  EXPECT_EQ(otaSetPartition(0), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_set_partition_when_ota_not_started) {
  // set to current running partition so we can keep running current image
  uint8_t partition;
  EXPECT_EQ(otaGetPartition(&partition), 0);

  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaSetPartition(partition), 0);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_set_partition_set_invalid_partition) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaSetPartition(2), -OTAERR_RANGE);
  EXPECT_EQ(otaSetPartition(100), -OTAERR_RANGE);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_owner_flag_when_ota_not_inited) {
  enum ota_update_owner owner;
  EXPECT_EQ(otaGetOwnerFlag(&owner), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_get_owner_flag_when_ota_not_started) {
  enum ota_update_owner owner;
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetOwnerFlag(&owner), 0);
  EXPECT_EQ(owner, NORMAL_BOOT);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_get_owner_flag_with_null_pointer) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaGetOwnerFlag(NULL), -OTAERR_NULLPOINTER);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_mark_successful_when_ota_not_inited) {
  EXPECT_EQ(otaMarkOTASuccessful(), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_mark_successful_when_ota_not_started) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaMarkOTASuccessful(), 0);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_check_update_when_ota_not_inited) {
  EXPECT_EQ(otaCheckUpdate(), -OTAERR_STAGE);
}

TEST_F(TestOtaHighLevelApi, ota_check_update_when_ota_not_started) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaCheckUpdate(), -OTAERR_STAGE);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_clear_flag_when_ota_not_inited) {
  otaClearFlags();
}

TEST_F(TestOtaHighLevelApi, ota_clear_flag_when_ota_not_started) {
  EXPECT_EQ(otaInitLib(), 0);
  otaClearFlags();
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_partition_sync_before_init) {
  EXPECT_EQ(otaPartitionSync(), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_partition_sync_before_ota_start) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaPartitionSync(), 0);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_partition_sync_multiple_times) {
  EXPECT_EQ(otaInitLib(), 0);
  for (uint8_t i = 0; i < 10; i++) {
    EXPECT_EQ(otaPartitionSync(), 0);
  }
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_init_sec_image_before_init) {
  ota_sec_info_t sec_info;
  EXPECT_EQ(otaInitSecImg(update_img_path, &sec_info), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_init_sec_image_with_null_image_path) {
  ota_sec_info_t sec_info;
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaInitSecImg(NULL, &sec_info), -OTAERR_NULLPOINTER);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_init_sec_image_with_not_exist_image_path) {
  ota_sec_info_t sec_info;
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaInitSecImg(no_img_path, &sec_info), -OTAERR_IO);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_init_sec_image_with_empty_image_path) {
  ota_sec_info_t sec_info;
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaInitSecImg("", &sec_info), -OTAERR_IO);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_init_sec_image_with_null_sec_info) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaInitSecImg(update_img_path, NULL), -OTAERR_NULLPOINTER);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_verify_sec_image_before_ota_init) {
  ota_sec_info_t sec_info;
  EXPECT_EQ(otaVerifySecImg(&sec_info), -OTAERR_NOTINIT);
}

TEST_F(TestOtaHighLevelApi, ota_verify_sec_image_before_sec_img_init) {
  ota_sec_info_t sec_info;
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaVerifySecImg(&sec_info), -OTAERR_IO);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_verify_sec_image_with_null_sec_info) {
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaVerifySecImg(NULL), -OTAERR_NULLPOINTER);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_verify_sec_image_with_not_signed_sec_info) {
  ota_sec_info_t sec_info;
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaInitSecImg(update_img_path, &sec_info), 0);
  EXPECT_EQ(otaVerifySecImg(&sec_info), -OTAERR_IO);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_verify_sec_image_without_sec_img) {
  ota_sec_info_t sec_info;
  sec_info.num = 0;
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaVerifySecImg(&sec_info), -OTAERR_IO);
  EXPECT_EQ(otaDeinitLib(), 0);
}

// cases that need to write image
TEST_F(TestOtaHighLevelApi, ota_upgrade_without_verify_sec_img) {
  bool ota_failed = false;
  EXPECT_EQ(otaInitLib(), 0);
  EXPECT_EQ(otaRequestStart(update_img_path, OTA_TOOL), 0);
  for (uint16_t i = 0; i < OTA_TIMEOUT; i++) {
    if (otaGetResult() == OTA_UPGRADE_FAILED) {
      ota_failed = true;
      break;
    }
    sleep(1);
  }
  EXPECT_EQ(ota_failed, true);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_verify_sec_img_and_upgrade_different_sec_image) {
  bool ota_failed = false;
  EXPECT_EQ(otaInitLib(), 0);

  EXPECT_EQ(otaRequestStart(another_img_path, OTA_TOOL), 0);
  for (uint16_t i = 0; i < OTA_TIMEOUT; i++) {
    if (otaGetResult() == OTA_UPGRADE_FAILED) {
      ota_failed = true;
      break;
    }
    sleep(1);
  }
  EXPECT_EQ(ota_failed, true);
  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_upgrade_failed) {
  int32_t progress;
  char image_name[64];
  enum ota_update_owner owner;

  EXPECT_EQ(otaInitLib(), 0);

  EXPECT_EQ(otaRequestStart(no_img_path, OTA_TOOL), 0);
  while (otaGetResult() != OTA_UPGRADE_FAILED) {
  }
  // failed state
  progress = otaGetProgress();
  EXPECT_TRUE(progress >= 0 && progress < 100);
  EXPECT_EQ(otaGetUpdatingImageName(image_name, 64), 0);
  EXPECT_STREQ(image_name, "");

  EXPECT_EQ(otaGetOwnerFlag(&owner), 0);
  EXPECT_EQ(owner, OTA_TOOL);

  EXPECT_EQ(otaMarkOTASuccessful(), 0);

  EXPECT_EQ(otaCheckUpdate(), 0);
  otaClearFlags();

  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_upgrade_succeed) {
  int32_t progress, result;
  char image_name[64];
  enum ota_update_owner owner;
  bool image_name_found = false;

  EXPECT_EQ(otaInitLib(), 0);

  EXPECT_EQ(otaRequestStart(update_img_path, OTA_TOOL), 0);

  while (otaGetResult() != OTA_UPGRADE_IN_PROGRESS) {
  }

  sleep(20);

  // in progress state
  EXPECT_EQ(otaGetResult(), OTA_UPGRADE_IN_PROGRESS);
  progress = otaGetProgress();
  EXPECT_TRUE(progress >= 0 && progress < 100);
  EXPECT_EQ(otaGetOwnerFlag(&owner), 0);
  EXPECT_EQ(owner, OTA_TOOL);
  EXPECT_EQ(otaCheckUpdate(), -OTAERR_STAGE);
  EXPECT_EQ(otaMarkOTASuccessful(), 0);
  EXPECT_EQ(otaPartitionSync(), -OTAERR_REPEAT);

  while (1) {
    result = otaGetResult();
    if (result != OTA_UPGRADE_IN_PROGRESS) {
      break;
    }
    EXPECT_EQ(otaGetUpdatingImageName(image_name, 64), 0);
    if (strstr(image_name, ".img") != NULL) {
      image_name_found = true;
    }
  }
  EXPECT_TRUE(image_name_found);

  // succeeded state
  EXPECT_EQ(otaGetResult(), OTA_UPGRADE_SUCCESS);
  EXPECT_EQ(otaGetProgress(), 100);
  EXPECT_EQ(otaGetUpdatingImageName(image_name, 64), 0);
  EXPECT_STREQ(image_name, "all_img_finish");

  EXPECT_EQ(otaCheckUpdate(), 0);
  EXPECT_EQ(otaMarkOTASuccessful(), 0);
  otaClearFlags();

  EXPECT_EQ(otaDeinitLib(), 0);
}

TEST_F(TestOtaHighLevelApi, ota_upgrade_multiple_times) {
  int32_t result, i;
  char image_name[64];

  EXPECT_EQ(otaInitLib(), 0);

  for (i = 0; i < 2; i++) {
    EXPECT_EQ(otaRequestStart(no_img_path, OTA_TOOL), 0);
    while (otaGetResult() != OTA_UPGRADE_FAILED) {
    }

    EXPECT_EQ(otaRequestStart(update_img_path, OTA_TOOL), 0);
    sleep(5);
    while (1) {
      result = otaGetResult();
      if (result != OTA_UPGRADE_IN_PROGRESS) {
        break;
      }
    }
    EXPECT_EQ(otaGetResult(), OTA_UPGRADE_SUCCESS);
    EXPECT_EQ(otaGetUpdatingImageName(image_name, 64), 0);
    EXPECT_STREQ(image_name, "all_img_finish");
  }
  otaMarkOTASuccessful();
  otaClearFlags();

  EXPECT_EQ(otaDeinitLib(), 0);
}

}  // namespace ota_hl_api
