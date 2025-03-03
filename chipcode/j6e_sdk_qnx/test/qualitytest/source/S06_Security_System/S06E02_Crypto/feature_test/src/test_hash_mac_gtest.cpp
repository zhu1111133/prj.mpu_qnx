/**
 * Copyright 2023 <Copyright hobot>
 * @brief test armce aes/hash with gtest
 * @date 17/10/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <errno.h>
#include <gtest/gtest.h>
#include <openssl/evp.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>
#include <iostream>

#include "com_crypto.h"
#include "common_mem.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "TESTHashMac"

class CryptoHashMacTest : public testing::Test {
 protected:
  static void SetUpTestCase() {
    test_info(TAG, "SetUp HashMac Test case");
  }
  static void TearDownTestCase() {
    test_info(TAG, "TearDown HashMac Test case");
  }

  virtual void SetUp() {}

  virtual void TearDown() {}
};

TEST_F(CryptoHashMacTest, hash_3rd_openssl) {
  uint8_t *hash_3rd = NULL;
  uint8_t *hash_hobot = NULL;
  ENGINE* test_engine = NULL;
  hb_mem_common_buf_t tmp_buf;

  HashParams hash_tee;
  memset(&hash_tee, 0x00, sizeof(hash_tee));
  
  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    hash_tee.data_len = data_length[i];

    tmp_buf = malloc_hbmem(hash_tee.data_len);
    hash_tee.src_data = (char *)tmp_buf.virt_addr;
    EXPECT_NE(hash_tee.src_data, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(hash_tee.src_data, hash_tee.data_len));
 
    int ret = do_sha_algo(&hash_tee, NULL);
    EXPECT_EQ(ret, 1);
    hash_3rd = hash_tee.hash;

    // load dynamic engine
    ret = load_hsm_engine_dynamic(&test_engine);
    EXPECT_EQ(ret, 1);

    ret = do_sha_algo(&hash_tee, test_engine);
    EXPECT_EQ(ret, 1);
    hash_hobot = hash_tee.hash;

    // compare with 3rd and hobot 
    test_info(TAG, "memcmp,hash_len:%d",hash_tee.hash_len);
    ret = memcmp(hash_hobot, hash_3rd, EVP_MAX_MD_SIZE);
    EXPECT_EQ(ret, 0);

    free_hsm_engine_dynamic(test_engine);

    if (hash_tee.src_data) {
      free_hbmem(tmp_buf);
    }
  }

}

TEST_F(CryptoHashMacTest, hash_3rd_openssl_static) {
  char *text = NULL;
  uint8_t *hash_3rd = NULL;
  uint8_t *hash_hobot = NULL;
  ENGINE* test_engine = NULL;
  hb_mem_common_buf_t tmp_buf;

  HashParams hash_tee;
  memset(&hash_tee, 0x00, sizeof(hash_tee));

  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    hash_tee.data_len = data_length[i];

    tmp_buf = malloc_hbmem(hash_tee.data_len);
    text = (char *)tmp_buf.virt_addr;
    EXPECT_NE(text, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(text, hash_tee.data_len));
    hash_tee.src_data = text;
    int ret = do_sha_algo(&hash_tee, NULL);
    EXPECT_EQ(ret, 1);
    hash_3rd = hash_tee.hash;

    // load static engine
    load_hsm_engine_static(&test_engine);

    ret = do_sha_algo(&hash_tee, test_engine);
    EXPECT_EQ(ret, 1);
    hash_hobot = hash_tee.hash;

    // compare with 3rd and hobot 
    ret = memcmp(hash_hobot, hash_3rd, hash_tee.hash_len);
    EXPECT_EQ(ret, 0);

    free_hsm_engine_static(test_engine);

    if (text) {
      free_hbmem(tmp_buf);
    }
  }

}

TEST_F(CryptoHashMacTest, Cmac_test) {
  ENGINE* test_engine = NULL;
  uint8_t key_128[16];
  uint8_t key_192[24];
  uint8_t key_256[32];
  uint8_t key_sm4[16];
  int ret = 0;

  // load dynamic engine
  ret = load_hsm_engine_dynamic(&test_engine);
  EXPECT_EQ(ret, 1);

  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    if (key_type == 1) {
      RAND_bytes(key_128, sizeof(key_128));
      ret = test_cmac(EVP_aes_128_cbc(), test_engine, data_length[i], key_128,
                      sizeof(key_128));
    } else if (key_type == 2) {
      RAND_bytes(key_192, sizeof(key_192));
      ret = test_cmac(EVP_aes_192_cbc(), test_engine, data_length[i], key_192,
                      sizeof(key_192));
    } else if (key_type == 3) {
      RAND_bytes(key_256, sizeof(key_256));
      ret = test_cmac(EVP_aes_256_cbc(), test_engine, data_length[i], key_256,
                      sizeof(key_256));
    } else if (key_type == 4) {
      RAND_bytes(key_sm4, sizeof(key_sm4));
      ret = test_cmac(EVP_sm4_cbc(), test_engine, data_length[i], key_sm4, 
                      sizeof(key_sm4));
    }
    EXPECT_EQ(ret, 0);
  }
  free_hsm_engine_dynamic(test_engine);
}

TEST_F(CryptoHashMacTest, hmac_test) {
  ENGINE* test_engine = NULL;
  uint8_t key_28[28];
  uint8_t key_32[32];
  uint8_t key_48[48];
  uint8_t key_64[64];
  int ret = 0;

  // load dynamic engine
  ret = load_hsm_engine_dynamic(&test_engine);
  EXPECT_EQ(ret, 1);
  
  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    if (key_type == 1) {
      RAND_bytes(key_28, sizeof(key_28));
      ret = test_hmac(EVP_sha224(), test_engine, data_length[i], key_28, 
                      sizeof(key_28));
    } else if (key_type == 2) {
      RAND_bytes(key_32, sizeof(key_32));
      ret = test_hmac(EVP_sha256(), test_engine, data_length[i], key_32, 
                      sizeof(key_32));
    } else if (key_type == 3) {
      RAND_bytes(key_48, sizeof(key_48));
      ret = test_hmac(EVP_sha384(), test_engine, data_length[i], key_48, 
                      sizeof(key_48));
    } else if (key_type == 4) {
      RAND_bytes(key_64, sizeof(key_64));
      ret = test_hmac(EVP_sha512(), test_engine, data_length[i], key_64, 
                      sizeof(key_64));
    } else if (key_type == 6) {
      RAND_bytes(key_28, sizeof(key_28));
      ret = test_hmac(EVP_sha3_224(), test_engine, data_length[i], key_28, 
                      sizeof(key_28));
    } else if (key_type == 7) {
      RAND_bytes(key_32, sizeof(key_32));
      ret = test_hmac(EVP_sha3_256(), test_engine, data_length[i], key_32, 
                      sizeof(key_32));
    } else if (key_type == 8) {
      RAND_bytes(key_48, sizeof(key_48));
      ret = test_hmac(EVP_sha3_384(), test_engine, data_length[i], key_48, 
                      sizeof(key_48));
    } else if (key_type == 9) {
      RAND_bytes(key_64, sizeof(key_64));
      ret = test_hmac(EVP_sha3_512(), test_engine, data_length[i], key_64, 
                      sizeof(key_64));
    } else if (key_type == 5) {
      RAND_bytes(key_32, sizeof(key_32));
      ret = test_hmac(EVP_sm3(), test_engine, data_length[i], key_32, 
                      sizeof(key_32));
    }
    EXPECT_EQ(ret, 0);
  }
  free_hsm_engine_dynamic(test_engine);
}
