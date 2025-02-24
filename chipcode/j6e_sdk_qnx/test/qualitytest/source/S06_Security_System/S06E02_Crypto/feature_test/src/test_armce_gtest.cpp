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
#include <kcapi.h>
#include "com_crypto.h"
#include "common_mem.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "TESTArmCE"

class CryptoKcapiTest : public testing::Test {
 protected:
  static void SetUpTestCase() { test_info(TAG, "SetUp ARMCE Test case"); }
  static void TearDownTestCase() { 
    test_info(TAG, "TearDown ARMCE Test case"); 
  }

  virtual void SetUp() {}

  virtual void TearDown() {}
};


TEST_F(CryptoKcapiTest, hash_3rd_armce) {
  int ret;
  uint32_t dt_len;
  ENGINE *testEngine = NULL;

  HashParams hash_arm;
  memset(&hash_arm, 0x00, sizeof(hash_arm));
  HashParams hash_op;
  memset(&hash_op, 0x00, sizeof(hash_op));

  // load dynamic engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);
  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    // test armce hash
    dt_len = data_length[i];
    hash_arm.kcapi_data = (const uint8_t *)malloc(dt_len);
    ret = hb_get_hwrng((void *)hash_arm.kcapi_data, dt_len);
    EXPECT_NE(hash_arm.kcapi_data, nullptr);
    hash_op.src_data = (char *)hash_arm.kcapi_data;
    uint8_t digst[64];
    hash_arm.digst = digst;
    hash_arm.digst_len = key_size;
    hash_arm.data_len = dt_len;
    ret = kcapi_hash(&hash_arm);
    EXPECT_GT(ret, 0);

    // test openssl hash
    hash_op.data_len = dt_len;
    ret = do_sha_algo(&hash_op, testEngine);
    EXPECT_EQ(ret, 1);

    // compare openssl and armce
    print_hash((char *)"kcapi hash", hash_op.hash_len, hash_arm.digst);
    print_hash((char *)"openssl hash", hash_op.hash_len, hash_op.hash);
    ret = memcmp(hash_op.hash, hash_arm.digst,  hash_op.hash_len);
    EXPECT_EQ(ret, 0);
    if (ret != 0) {
      test_err(TAG, "compare openssl and armce failed");
    }
  }
  free_hsm_engine_dynamic(testEngine);
}

TEST_F(CryptoKcapiTest, aes_enc_3rd_dec_armce) {
  int ret = 0;
  uint8_t* arrin = NULL;
  uint8_t* arriv = NULL;
  uint8_t* arrkey = NULL;
  AesParams aes_p;
  memset(&aes_p, 0x00, sizeof(aes_p));

  hb_mem_common_buf_t arrin_buf;
  hb_mem_common_buf_t arriv_buf;
  hb_mem_common_buf_t arrkey_buf;
  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    arrin_buf = malloc_hbmem(data_length[i]);
    arrin = arrin_buf.virt_addr;
    ret = hb_get_hwrng(arrin, data_length[i]);
    EXPECT_EQ(ret, 0);
    arriv_buf = malloc_hbmem(data_length[i]);
    arriv = arriv_buf.virt_addr;
    ret = hb_get_hwrng(arriv, 16);
    EXPECT_EQ(ret, 0);
    arrkey_buf = malloc_hbmem(data_length[i]);
    arrkey = arrkey_buf.virt_addr;
    ret = hb_get_hwrng(arrkey, data_length[i]);
    EXPECT_EQ(ret, 0);

    aes_p.alg_name = algo_name;
    if(key_type == 1){
      aes_p.keylen = key_size / 4;
    } else {
      aes_p.keylen = key_size / 8;
    }
    aes_p.key = arrkey;
    aes_p.in = arrin;
    aes_p.inlen = data_length[i];
    aes_p.src_data = arrin;
    aes_p.data_len = data_length[i];
    aes_p.iv = arriv;
    aes_p.outlen = aes_p.inlen + 16;
    aes_p.enc_out = (uint8_t *)malloc(aes_p.outlen);
    aes_p.dec_out = (uint8_t *)malloc(aes_p.inlen);
    ret = aes_crypto_openssl_armce(&aes_p, NULL, 0);
    EXPECT_EQ(ret, 1);

    // armce decrypt
    ret = kcapi_aes_crypto(&aes_p, false);
    EXPECT_GT(ret, 0);
    if (ret < 0) {
      test_err(TAG, "kcapi_aes_decrypt failed");
    }

    // compare openssl and armce
    ret = memcmp(aes_p.src_data, aes_p.dec_out, aes_p.inlen);
    EXPECT_EQ(ret, 0);
    if (ret != 0) {
      test_err(TAG, "compare openssl and armce failed");
    }

    if (arrin) {
      free_hbmem(arrin_buf);
    }

    if (arriv) {
      free_hbmem(arriv_buf);
    }
    if (arrkey) {
      free_hbmem(arrkey_buf);
    }
    free(aes_p.enc_out);
    free(aes_p.dec_out);
  }
}

TEST_F(CryptoKcapiTest, aes_enc_dec_armce) {
  int ret = 0;
  uint8_t* arrin = NULL;
  uint8_t* arriv = NULL;
  uint8_t* arrkey = NULL;
  AesParams aes_p;
  memset(&aes_p, 0x00, sizeof(aes_p));

  hb_mem_common_buf_t arrin_buf;
  hb_mem_common_buf_t arriv_buf;
  hb_mem_common_buf_t arrkey_buf;
  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    arrin_buf = malloc_hbmem(data_length[i]);
    arrin = arrin_buf.virt_addr;
    ret = hb_get_hwrng(arrin, data_length[i]);
    EXPECT_EQ(ret, 0);
    arriv_buf = malloc_hbmem(data_length[i]);
    arriv = arriv_buf.virt_addr;
    ret = hb_get_hwrng(arriv, 16);
    EXPECT_EQ(ret, 0);
    arrkey_buf = malloc_hbmem(data_length[i]);
    arrkey = arrkey_buf.virt_addr;
    ret = hb_get_hwrng(arrkey, data_length[i]);
    EXPECT_EQ(ret, 0);

    aes_p.alg_name = algo_name;  //"cbc-aes-neonbs";--三方算法
    aes_p.key = arrkey;
    if (key_type == 1)
    {
      aes_p.keylen = key_size / 4;
    } else {
      aes_p.keylen = key_size / 8;
    }
    
    
    aes_p.in = arrin;
    aes_p.inlen = data_length[i];
    aes_p.iv = arriv;
    aes_p.outlen = data_length[i];
    aes_p.enc_out = (uint8_t *)malloc(aes_p.outlen);
    aes_p.dec_out = (uint8_t *)malloc(aes_p.inlen);

    ret = kcapi_aes_crypto(&aes_p, true);
    EXPECT_GT(ret, 0);
    if (ret <= 0) {
      test_err(TAG, "kcapi_aes_encrypt failed");
    }

    ret = kcapi_aes_crypto(&aes_p, false);
    EXPECT_GT(ret, 0);
    if (ret <= 0) {
      test_err(TAG, "kcapi_aes_decrypt failed");
    }
    // compare armce 
    ret = memcmp(aes_p.in, aes_p.dec_out, aes_p.inlen);
    EXPECT_EQ(ret, 0);
    if (ret != 0) {
      test_err(TAG, "compare armce in and out data failed");
    }

    if (arrin) {
      free_hbmem(arrin_buf);
    }

    if (arriv) {
      free_hbmem(arriv_buf);
    }
    if (arrkey) {
      free_hbmem(arrkey_buf);
    }
    free(aes_p.enc_out);
    free(aes_p.dec_out);
  }
}
