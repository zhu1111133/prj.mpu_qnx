/**
 * Copyright 2023 <Copyright hobot>
 * @brief test armce aes/hash with gtest
 * @date 17/10/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <fcntl.h> 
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

#define TAG "TESTSkcipher"


class CryptoSkcipherTest : public testing::Test {
 protected:
  static void SetUpTestCase() {
    test_info(TAG, "SetUp Skcipher Test case");
  }
  static void TearDownTestCase() {
    test_info(TAG, "TearDown Skcipher Test case"); 
  }

  virtual void SetUp() {}

  virtual void TearDown() {}
};

TEST_F(CryptoSkcipherTest, aes_enc_3rd_dec_armce) {
  int keybit = 0;
  int ret = 0;
  key_serial_t keyid = -1;
  key_serial_t keyid1 = -1;
  unsigned char key_data[64] = {0};
  uint8_t* pt = NULL;
  int pt_len = 0;
  int pad = 1;
  
  ENGINE* test_engine = NULL;
  hb_mem_common_buf_t tmp_buf, tmp_buf2;

  AesParams aes_p;
  memset(&aes_p, 0x00, sizeof(aes_p));

  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    pt_len = data_length[i];

    tmp_buf = malloc_hbmem(pt_len);
    pt = (uint8_t *)tmp_buf.virt_addr;
    EXPECT_NE(nullptr, pt);
    EXPECT_EQ(0, hb_get_hwrng(pt, pt_len));
    aes_p.src_data = pt;
    aes_p.data_len = pt_len;

    tmp_buf2 = malloc_hbmem(16);
    aes_p.iv = (uint8_t *)tmp_buf2.virt_addr;
    EXPECT_NE(nullptr, aes_p.iv);
    EXPECT_EQ(0, hb_get_hwrng(aes_p.iv, 16));

    aes_p.keylen = key_size;  // 需输入参数：key_size(key长度)
    keybit = 64;
    EXPECT_EQ(0, hb_get_hwrng(key_data, keybit));
    aes_p.in = key_data;

    // 根据key长度生成密钥，然后导入tee
    if (key_type == 1)
    {
      unsigned char * hsm_key;
      keyid = import_key_4_skcipher(TEE_TYPE_AES, (uint8_t *)key_data, 
                                    aes_p.keylen);
      EXPECT_GT(keyid, 0);
      keyid1 = import_key_4_skcipher(TEE_TYPE_AES,
                      (uint8_t *)(key_data + aes_p.keylen / 8), aes_p.keylen);
      EXPECT_GT(keyid1, 0);
      hsm_key = (unsigned char *)malloc(sizeof(keyid1) + sizeof(keyid));
      memcpy(hsm_key, &keyid, sizeof(keyid));
      memcpy(hsm_key + sizeof(keyid), &keyid1, sizeof(keyid1));
      aes_p.key = hsm_key;
    } else {
      keyid = import_key_4_skcipher(TEE_TYPE_SM4, key_data, aes_p.keylen);
      EXPECT_GT(keyid, 0);
      aes_p.key = (unsigned char *)&keyid;
    }

    test_info(TAG, "aes keyid=%ld ", keyid);

    // load dynamic engine
    ret = load_hsm_engine_dynamic(&test_engine);
    EXPECT_EQ(ret, 1);

    // aes 解密
    ret = aes_crypto_openssl(&aes_p, test_engine, pad, true);
    EXPECT_EQ(ret, 0);

    free_hsm_engine_dynamic(test_engine);

    if (aes_p.key) {
      hb_st_key_invalidate(keyid);
      hb_st_key_invalidate(keyid1);
    }
    if (aes_p.src_data) {
      free_hbmem(tmp_buf);
    }
    if (aes_p.iv) {
      free_hbmem(tmp_buf2);
    }
    free(aes_p.enc_out);
    free(aes_p.dec_out);
  }
}

TEST_F(CryptoSkcipherTest, aes_enc_dec_armce) {
  int ret = 0;
  key_serial_t keyid = -1;
  key_serial_t keyid2 = -1;
  uint8_t* pt = NULL;
  int pt_len = 0;
  int pad = 0;
  const char* key_payload = NULL;
  ENGINE* test_engine  = NULL;
  hb_mem_common_buf_t tmp_buf;
  hb_mem_common_buf_t tmp_buf1;

  AesParams aes_p;
  memset(&aes_p, 0x00, sizeof(aes_p));

  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    pt_len = data_length[i];

    tmp_buf = malloc_hbmem(pt_len);
    pt = (uint8_t *)tmp_buf.virt_addr;
    EXPECT_NE(nullptr, pt);
    EXPECT_EQ(0, hb_get_hwrng(pt, pt_len));
    aes_p.src_data = pt;
    aes_p.data_len = pt_len;

    tmp_buf1 = malloc_hbmem(16);
    aes_p.iv = (uint8_t *)tmp_buf1.virt_addr;
    EXPECT_NE(nullptr, aes_p.iv);
    EXPECT_EQ(0, hb_get_hwrng(aes_p.iv, 16));

    // load dynamic engine
    ret = load_hsm_engine_dynamic(&test_engine);
    EXPECT_EQ(ret, 1);

    // 需输入参数：key_size
    if ( key_size == 128 ) { 
      key_payload = payload_aes_128;
    } else if ( key_size == 192 ){
      key_payload = payload_aes_192;
    } else if ( key_size == 256 ){
      key_payload = payload_aes_256;
    }

    if(key_type == 1){
      unsigned char *hsm_key = NULL;
      keyid = hb_st_key_add("secure-key", "key_des1", key_payload, 
                            strlen(key_payload), KEY_SPEC_USER_KEYRING);
      keyid2 = hb_st_key_add("secure-key", "key_des2", key_payload, 
                            strlen(key_payload), KEY_SPEC_USER_KEYRING);
      hsm_key = (unsigned char *)malloc(sizeof(keyid) + sizeof(keyid2));
      memcpy(hsm_key, &keyid, sizeof(keyid));
      memcpy(hsm_key + sizeof(keyid), &keyid2, sizeof(keyid2));
      aes_p.key = hsm_key;
    } else{
      keyid = hb_st_key_add("secure-key", key_desc, key_payload, 
                            strlen(key_payload), KEY_SPEC_USER_KEYRING);
      EXPECT_GE(keyid, 0);
      aes_p.key = (unsigned char *)&keyid;
    }
    test_info(TAG, "aes keyid=%ld ", keyid);
    // 需输入参数：key_type(cipher类型)
    ret = aes_crypto_openssl(&aes_p, test_engine, pad, false); 
    EXPECT_EQ(ret, 0);

    free_hsm_engine_dynamic(test_engine);

    if (aes_p.key){
      hb_st_key_invalidate(keyid);
      hb_st_key_invalidate(keyid2);
    }
    if (aes_p.src_data) {
      free_hbmem(tmp_buf);
    }
    if (aes_p.iv) {
      free_hbmem(tmp_buf1);
    }
    free(aes_p.enc_out);
    free(aes_p.dec_out);
  }
}

TEST_F(CryptoSkcipherTest, sm4_enc_3rd_dec_armce) {
   int keybit = 0;
  int ret = 0;
  key_serial_t keyid = -1;
  key_serial_t keyid1 = -1;
  unsigned char key_data[64] = {0};
  uint8_t* pt = NULL;
  int pt_len = 0;
  int pad = 1;
  
  ENGINE* test_engine = NULL;
  hb_mem_common_buf_t tmp_buf, tmp_buf2;

  AesParams sm4_p;
  memset(&sm4_p, 0x00, sizeof(sm4_p));

  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    pt_len = data_length[i];

    tmp_buf = malloc_hbmem(pt_len);
    pt = (uint8_t *)tmp_buf.virt_addr;
    EXPECT_NE(nullptr, pt);
    EXPECT_EQ(0, hb_get_hwrng(pt, pt_len));
    sm4_p.src_data = pt;
    sm4_p.data_len = pt_len;

    tmp_buf2 = malloc_hbmem(16);
    sm4_p.iv = (uint8_t *)tmp_buf2.virt_addr;
    EXPECT_NE(nullptr, sm4_p.iv);
    EXPECT_EQ(0, hb_get_hwrng(sm4_p.iv, 16));

    sm4_p.keylen = key_size;  // 需输入参数：key_size(key长度)
    keybit = 64;
    EXPECT_EQ(0, hb_get_hwrng(key_data, keybit));
    sm4_p.in = key_data;

    // 根据key长度生成密钥，然后导入tee
    if (key_type == 2)
    {
      keyid = import_key_4_skcipher(TEE_TYPE_SM4, 
                                  (uint8_t *)key_data, sm4_p.keylen);
      EXPECT_GT(keyid, 0);
      keyid1 = import_key_4_skcipher(TEE_TYPE_SM4, 
                      (uint8_t *)(key_data + sm4_p.keylen / 8), sm4_p.keylen);
      EXPECT_GT(keyid1, 0);
      sm4_p.key = (unsigned char *)malloc(sizeof(keyid1) + sizeof(keyid));
      memcpy(sm4_p.key, &keyid, sizeof(keyid));
      memcpy(sm4_p.key + sizeof(keyid), &keyid1, sizeof(keyid1));
    } else {
      keyid = import_key_4_skcipher(TEE_TYPE_SM4, 
                                    (uint8_t *)key_data, sm4_p.keylen);
      EXPECT_GT(keyid, 0);
      sm4_p.key = (unsigned char *)&keyid;
    }

    test_info(TAG, "sm4 keyid=%ld ", keyid);

    // load dynamic engine
    ret = load_hsm_engine_dynamic(&test_engine);
    EXPECT_EQ(ret, 1);

    // aes 解密
    ret = aes_crypto_openssl(&sm4_p, test_engine, pad, false);
    EXPECT_EQ(ret, 0);

    free_hsm_engine_dynamic(test_engine);

    if (sm4_p.key) {
      hb_st_key_invalidate(keyid);
      hb_st_key_invalidate(keyid1);
    }
    if (sm4_p.src_data) {
      free_hbmem(tmp_buf);
    }
    if (sm4_p.iv) {
      free_hbmem(tmp_buf2);
    }
    free(sm4_p.enc_out);
    free(sm4_p.dec_out);
  }
}

TEST_F(CryptoSkcipherTest, sm4_enc_dec_armce) {
   int ret = 0;
  key_serial_t keyid = -1;
  key_serial_t keyid2 = -1;
  uint8_t* pt = NULL;
  int pt_len = 0;
  int pad = 0;
  const char* key_payload = NULL;
  ENGINE* test_engine  = NULL;
  hb_mem_common_buf_t tmp_buf;
  hb_mem_common_buf_t tmp_buf1;

  AesParams sm4_p;
  memset(&sm4_p, 0x00, sizeof(sm4_p));

  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    pt_len = data_length[i];

    tmp_buf = malloc_hbmem(pt_len);
    pt = (uint8_t *)tmp_buf.virt_addr;
    EXPECT_NE(nullptr, pt);
    EXPECT_EQ(0, hb_get_hwrng(pt, pt_len));
    sm4_p.src_data = pt;
    sm4_p.data_len = pt_len;

    tmp_buf1 = malloc_hbmem(16);
    sm4_p.iv = (uint8_t *)tmp_buf1.virt_addr;
    EXPECT_NE(nullptr, sm4_p.iv);
    EXPECT_EQ(0, hb_get_hwrng(sm4_p.iv, 16));

    // load dynamic engine
    ret = load_hsm_engine_dynamic(&test_engine);
    EXPECT_EQ(ret, 1);

    // 需输入参数：key_size
    key_payload = payload_sm4_128;

    if(key_type == 2){
      unsigned char *hsm_key = NULL;
      keyid = hb_st_key_add("secure-key", "key_des1", key_payload, 
                            strlen(key_payload), KEY_SPEC_USER_KEYRING);
      keyid2 = hb_st_key_add("secure-key", "key_des2", key_payload, 
                            strlen(key_payload), KEY_SPEC_USER_KEYRING);
      hsm_key = (unsigned char *)malloc(sizeof(keyid) + sizeof(keyid2));
      memcpy(hsm_key, &keyid, sizeof(keyid));
      memcpy(hsm_key + sizeof(keyid), &keyid2, sizeof(keyid2));
      sm4_p.key = hsm_key;
    } else{
      keyid = hb_st_key_add("secure-key", key_desc, key_payload, 
                          strlen(key_payload), KEY_SPEC_USER_KEYRING);
      EXPECT_GE(keyid, 0);
      sm4_p.key = (unsigned char *)&keyid;
    }
    test_info(TAG, "aes keyid=%ld ", keyid);
    // 需输入参数：key_type(cipher类型)
    ret = aes_crypto_openssl(&sm4_p, test_engine, pad, false); 
    EXPECT_EQ(ret, 0);

    free_hsm_engine_dynamic(test_engine);

    if (sm4_p.key){
      hb_st_key_invalidate(keyid);
      hb_st_key_invalidate(keyid2);
    }
    if (sm4_p.src_data) {
      free_hbmem(tmp_buf);
    }
    if (sm4_p.iv) {
      free_hbmem(tmp_buf1);
    }
    free(sm4_p.enc_out);
    free(sm4_p.dec_out);
  }
}

TEST_F(CryptoSkcipherTest, aead_3rd_armce) {
  
  int ret = 0;
  size_t i;
  uint8_t* key = NULL;
  ENGINE *testEngine = NULL;
  hb_mem_common_buf_t tmp_buf, tmp_buf1, tmp_buf2;

  AeadParams aead_p = {0, };
  memset(&aead_p, 0x00, sizeof(aead_p));

  // 构造key
  aead_p.key_len = key_size / 8; // 需输入参数key_size（key长度）
  tmp_buf2 = malloc_hbmem(key_size / 8);
  key = (uint8_t *)tmp_buf2.virt_addr;
  EXPECT_NE(key, nullptr);
  EXPECT_EQ(0, hb_get_hwrng(key, key_size / 8));

  aead_p.key = key;

  if (key_desc == (char *)"aead_128_ccm") {
    aead_p.cipher = EVP_aes_128_ccm();
  } else if (key_desc == (char *)"aead_192_ccm") {
    aead_p.cipher = EVP_aes_192_ccm();
  } else if (key_desc == (char *)"aead_256_ccm") {
    aead_p.cipher = EVP_aes_256_ccm();
  } else if (key_desc == (char *)"aead_sm4_ccm") {
    aead_p.cipher = EVP_sm4_ccm();
  } else if (key_desc == (char *)"aead_128_gcm") {
    aead_p.cipher = EVP_aes_128_gcm();
  } else if (key_desc == (char *)"aead_192_gcm") {
    aead_p.cipher = EVP_aes_192_gcm();
  } else if (key_desc == (char *)"aead_256_gcm") {
    aead_p.cipher = EVP_aes_256_gcm();
  } else if (key_desc == (char *)"aead_sm4_gcm") {
    aead_p.cipher = EVP_sm4_gcm();
  }

  aead_p.aead_mode = algo_name;  // 需输入参数ccm 或者gcm
  if ( aead_p.aead_mode == (char *)"ccm" )
  {
    // 循环测试data长度、iv长度、aad长度、tag长度
    for (i = 0; i < sizeof(ccm_vector) / sizeof(ccm_vector[0]); i++) {
      aead_p.src_len = ccm_vector[i].pt_len;
      aead_p.aad_len = ccm_vector[i].aad_len;
      aead_p.tag_len = ccm_vector[i].tag_len;
      aead_p.iv_len = ccm_vector[i].iv_len;
      aead_p.iv = std_ccm_iv;
      aead_p.tag = std_ccm_tag;

      // 构造测试data
      if (aead_p.src_len) {
        tmp_buf = malloc_hbmem(aead_p.src_len);
        aead_p.src = (uint8_t *)tmp_buf.virt_addr;
        EXPECT_NE(aead_p.src, nullptr);
        EXPECT_EQ(0, hb_get_hwrng(aead_p.src, aead_p.src_len));
      }
      // 构造测试aad
      if (aead_p.aad_len) {
        tmp_buf1 = malloc_hbmem(aead_p.aad_len);
        aead_p.aad = (uint8_t *)tmp_buf1.virt_addr;
        EXPECT_NE(aead_p.aad, nullptr);
        EXPECT_EQ(0, hb_get_hwrng(aead_p.aad, aead_p.aad_len));
      }

      ret = test_aead_3rd_openssl(testEngine);
      EXPECT_EQ(ret, 0);

      if (aead_p.src) {
        free_hbmem(tmp_buf);
      }
      if (aead_p.aad) {
        free_hbmem(tmp_buf1);
      }
    }
  } else if ( aead_p.aead_mode == (char *)"gcm" )
  {
    // 循环测试data长度、iv长度、aad长度、tag长度
    for (i = 0; i < sizeof(gcm_vector) / sizeof(gcm_vector[0]); i++) {
      aead_p.src_len = gcm_vector[i].pt_len;
      aead_p.aad_len = gcm_vector[i].aad_len;
      aead_p.tag_len = gcm_vector[i].tag_len;
      aead_p.iv_len = gcm_vector[i].iv_len;
      aead_p.iv = std_gcm_iv;
      aead_p.tag = std_gcm_tag;

      // 构造测试data
      if (aead_p.src_len) {
        tmp_buf = malloc_hbmem(aead_p.src_len);
        aead_p.src = (uint8_t *)tmp_buf.virt_addr;
        EXPECT_NE(aead_p.src, nullptr);
        EXPECT_EQ(0, hb_get_hwrng(aead_p.src, aead_p.src_len));
      }
      // 构造测试aad
      if (aead_p.aad_len) {
        tmp_buf1 = malloc_hbmem(aead_p.aad_len);
        aead_p.aad = (uint8_t *)tmp_buf1.virt_addr;
        EXPECT_NE(aead_p.aad, nullptr);
        EXPECT_EQ(0, hb_get_hwrng(aead_p.aad, aead_p.aad_len));
      }

      ret = test_aead_3rd_openssl(testEngine);
      EXPECT_EQ(ret, 0);

      if (aead_p.src) {
        free_hbmem(tmp_buf);
      }
      if (aead_p.aad) {
        free_hbmem(tmp_buf1);
      }
    }
  }

  if (aead_p.key) {
    free_hbmem(tmp_buf2);
  }

}

TEST_F(CryptoSkcipherTest, aead_hobot_armce) {
  
  int ret = 0;
  size_t i;
  uint8_t* key = NULL;
  ENGINE *testEngine = NULL;
  hb_mem_common_buf_t tmp_buf, tmp_buf1, tmp_buf2;

  AeadParams aead_p;
  memset(&aead_p, 0x00, sizeof(aead_p));

  // 构造key
  aead_p.key_len = key_size / 8;  // 需输入参数key_size（key长度）
  tmp_buf2 = malloc_hbmem(key_size / 8);
  key = (uint8_t *)tmp_buf2.virt_addr;
  EXPECT_NE(key, nullptr);
  EXPECT_EQ(0, hb_get_hwrng(key, key_size / 8));

  aead_p.key = key;

  if (key_desc == (char *)"aead_128_ccm") {
    aead_p.cipher = EVP_aes_128_ccm();
  } else if (key_desc == (char *)"aead_192_ccm") {
    aead_p.cipher = EVP_aes_192_ccm();
  } else if (key_desc == (char *)"aead_256_ccm") {
    aead_p.cipher = EVP_aes_256_ccm();
  } else if (key_desc == (char *)"aead_sm4_ccm") {
    aead_p.cipher = EVP_sm4_ccm();
  } else if (key_desc == (char *)"aead_128_gcm") {
    aead_p.cipher = EVP_aes_128_gcm();
  } else if (key_desc == (char *)"aead_192_gcm") {
    aead_p.cipher = EVP_aes_192_gcm();
  } else if (key_desc == (char *)"aead_256_gcm") {
    aead_p.cipher = EVP_aes_256_gcm();
  } else if (key_desc == (char *)"aead_sm4_gcm") {
    aead_p.cipher = EVP_sm4_gcm();
  }

  aead_p.aead_mode = algo_name; // 需输入参数ccm 或者gcm
  if ( aead_p.aead_mode == (char *)"ccm" )
  {
    // 循环测试data长度、iv长度、aad长度、tag长度
    for (i = 0; i < sizeof(ccm_vector) / sizeof(ccm_vector[0]); i++) {
      aead_p.src_len = ccm_vector[i].pt_len;
      aead_p.aad_len = ccm_vector[i].aad_len;
      aead_p.tag_len = ccm_vector[i].tag_len;
      aead_p.iv_len = ccm_vector[i].iv_len;
      aead_p.iv = std_ccm_iv;
      aead_p.tag = std_ccm_tag;

      // 构造测试data
      if (aead_p.src_len) {
        tmp_buf = malloc_hbmem(aead_p.src_len);
        aead_p.src = (uint8_t *)tmp_buf.virt_addr;
        EXPECT_NE(aead_p.src, nullptr);
        EXPECT_EQ(0, hb_get_hwrng(aead_p.src, aead_p.src_len));
      }
      // 构造测试aad
      if (aead_p.aad_len) {
        tmp_buf1 = malloc_hbmem(aead_p.aad_len);
        aead_p.aad = (uint8_t *)tmp_buf1.virt_addr;
        EXPECT_NE(aead_p.aad, nullptr);
        EXPECT_EQ(0, hb_get_hwrng(aead_p.aad, aead_p.aad_len));
      }

      ret = test_aead_hobot_openssl(testEngine);
      EXPECT_EQ(ret, 0);

      if (aead_p.src) {
        free_hbmem(tmp_buf);
      }
      if (aead_p.aad) {
        free_hbmem(tmp_buf1);
      }
    }
  } else if ( aead_p.aead_mode == (char *)"gcm" )
  {
    // 循环测试data长度、iv长度、aad长度、tag长度
    for (i = 0; i < sizeof(gcm_vector) / sizeof(gcm_vector[0]); i++) {
      aead_p.src_len = gcm_vector[i].pt_len;
      aead_p.aad_len = gcm_vector[i].aad_len;
      aead_p.tag_len = gcm_vector[i].tag_len;
      aead_p.iv_len = gcm_vector[i].iv_len;
      aead_p.iv = std_gcm_iv;
      aead_p.tag = std_gcm_tag;

      // 构造测试data
      if (aead_p.src_len) {
        tmp_buf = malloc_hbmem(aead_p.src_len);
        aead_p.src = (uint8_t *)tmp_buf.virt_addr;
        EXPECT_NE(aead_p.src, nullptr);
        EXPECT_EQ(0, hb_get_hwrng(aead_p.src, aead_p.src_len));
      }
      // 构造测试aad
      if (aead_p.aad_len) {
        tmp_buf1 = malloc_hbmem(aead_p.aad_len);
        aead_p.aad = (uint8_t *)tmp_buf1.virt_addr;
        EXPECT_NE(aead_p.aad, nullptr);
        EXPECT_EQ(0, hb_get_hwrng(aead_p.aad, aead_p.aad_len));
      }

      ret = test_aead_hobot_openssl(testEngine);
      EXPECT_EQ(ret, 0);

      if (aead_p.src) {
        free_hbmem(tmp_buf);
      }
      if (aead_p.aad) {
        free_hbmem(tmp_buf1);
      }
    }
  }

  if (aead_p.key) {
    free_hbmem(tmp_buf2);
  }

}