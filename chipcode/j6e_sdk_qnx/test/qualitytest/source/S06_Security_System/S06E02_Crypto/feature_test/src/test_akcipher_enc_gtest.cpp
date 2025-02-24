/**
 * Copyright 2023 <Copyright hobot>
 * @brief test armce aes/hash with gtest
 * @date 17/10/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <errno.h>
#include <gtest/gtest.h>
#include <iostream>
#include <openssl/engine.h>
#include <openssl/evp.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#include "com_crypto.h"
#include "common_mem.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "TESTAkcEnc"

class CryptoAkcEncTest : public testing::Test {
protected:
  static void SetUpTestCase() {
    test_info(TAG, "SetUp Akcipher enc Test case");
  }
  static void TearDownTestCase() {
    test_info(TAG, "TearDown Akcipher enc Test case");
  }

  virtual void SetUp() {}

  virtual void TearDown() {}
};

TEST_F(CryptoAkcEncTest, rsa_enc_3rd_dec_openssl) {
  int ret = 0;
  size_t i = 0;
  hb_mem_common_buf_t tmp_buf;
  ENGINE *test_engine = NULL;
  key_serial_t keyid_pub = -1;
  int *data_tmp = rsa_data_len;
  EVP_PKEY *openssl_pkey = NULL;
  char *key_buffer = NULL;
  int key_buffer_len;

  RsaParams rsa_p;
  memset(&rsa_p, 0x00, sizeof(rsa_p));

  // load dynamic engine
  ret = load_hsm_engine_dynamic(&test_engine);
  EXPECT_EQ(ret, 1);

  for (i = 0; i < 1; i++) {
    rsa_p.plain_text_len = data_tmp[i];
    tmp_buf = malloc_hbmem(rsa_p.plain_text_len);
    rsa_p.plain_text = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_EQ(hb_get_hwrng(rsa_p.plain_text, rsa_p.plain_text_len), 0);

    rsa_p.label_len= 0;

    ret = openssl_generate_rsa_pkey_key(EVP_PKEY_RSA, key_size,&openssl_pkey);
    EXPECT_EQ(ret, 1);

    key_buffer = create_key_to_pem(openssl_pkey, &key_buffer_len, false);
    EXPECT_NE(key_buffer, nullptr);
    keyid_pub = import_key_4_skcipher(TEE_TYPE_RSA_KEYPAIR, 
                                    (uint8_t *)key_buffer, key_size);
    EXPECT_GE(keyid_pub, 0);

    ret = rsa_evp_3rd_enc_dec(&rsa_p, test_engine, keyid_pub, openssl_pkey);
    EXPECT_EQ(ret, 0);

    if (rsa_p.plain_text) {
      free_hbmem(tmp_buf);
    }

    free(key_buffer);
	  key_buffer = NULL;
    if (keyid_pub >= 0)
      hb_st_key_invalidate(keyid_pub);
  }

  free_hsm_engine_dynamic(test_engine);
  /* 注销密钥 */

}

TEST_F(CryptoAkcEncTest, rsa_hobot_enc_dec_openssl) {
  int ret = 0;
  size_t i = 0;
  const char *key_payload = payload_rsa_2048;
  key_serial_t keyid = -1;
  hb_mem_common_buf_t tmp_buf;
  ENGINE *test_engine = NULL;
  // int *data_tmp;

  RsaParams rsa_p;
  memset(&rsa_p, 0x00, sizeof(rsa_p));

  // 派生密钥
  if (key_size == 2048) {
    key_payload = payload_rsa_2048;
  } else if (key_size == 3072) {
    key_payload = payload_rsa_3072;
  } else if (key_size == 4096) {
    key_payload = payload_rsa_4096;
  }

  keyid = hb_st_key_add("secure-key", key_desc, key_payload,
                            strlen(key_payload), KEY_SPEC_USER_KEYRING);

  EXPECT_GE(keyid, 0);
  if (keyid <=  0) {
    test_err(TAG, "rsa hb_st_key_add pub keyid fail");
  }

  for (i = 0; i < 1; i++) {
    rsa_p.plain_text_len = rsa_data_len[i];
    tmp_buf = malloc_hbmem(rsa_p.plain_text_len);
    rsa_p.plain_text = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_EQ(hb_get_hwrng(rsa_p.plain_text, rsa_p.plain_text_len), 0);

    rsa_p.label_len = 0;

    // load dynamic engine
    ret = load_hsm_engine_dynamic(&test_engine);
    EXPECT_EQ(ret, 1);

    ret = rsa_evp_enc_dec(&rsa_p, test_engine, keyid);
    EXPECT_EQ(ret, 0);

    free_hsm_engine_dynamic(test_engine);

    if (rsa_p.plain_text) {
      free_hbmem(tmp_buf);
    }
  }
  /* 注销密钥 */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);
}

TEST_F(CryptoAkcEncTest, rsa_hobot_enc_dec_openssl_multi_start) {
  key_serial_t keyid1 = -1;
  key_serial_t keyid2 = -1;
  key_serial_t keyid3 = -1;
  keyid1 = hb_st_key_add("secure-key", "addkey_rsa2048", payload_rsa_2048,
                            strlen(payload_rsa_2048), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid1,0);
  keyid2 = hb_st_key_add("secure-key", "addkey_rsa3072", payload_rsa_3072,
                            strlen(payload_rsa_3072), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid2,0);
  keyid3 = hb_st_key_add("secure-key", "addkey_rsa4096", payload_rsa_4096,
                            strlen(payload_rsa_4096), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid3,0);
}

TEST_F(CryptoAkcEncTest, rsa_hobot_enc_dec_openssl_multi_process) {
  int ret = 0;
  size_t i = 0;
  key_serial_t keyid = -1;
  hb_mem_common_buf_t tmp_buf;
  ENGINE *test_engine = NULL;
  // int *data_tmp;

  RsaParams rsa_p;
  memset(&rsa_p, 0x00, sizeof(rsa_p));

  // 派生密钥
  keyid =  hb_st_key_search(KEY_SPEC_USER_KEYRING, "secure-key", key_desc, 
    KEY_SPEC_USER_KEYRING);

  EXPECT_GE(keyid, 0);
  if (keyid <=  0) {
    test_err(TAG, "rsa hb_st_key_add pub keyid fail");
  }

  for (i = 0; i < 1; i++) {
    rsa_p.plain_text_len = rsa_data_len[i];
    tmp_buf = malloc_hbmem(rsa_p.plain_text_len);
    rsa_p.plain_text = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_EQ(hb_get_hwrng(rsa_p.plain_text, rsa_p.plain_text_len), 0);

    rsa_p.label_len = 0;

    // load dynamic engine
    ret = load_hsm_engine_dynamic(&test_engine);
    EXPECT_EQ(ret, 1);

    ret = rsa_evp_enc_dec(&rsa_p, test_engine, keyid);
    EXPECT_EQ(ret, 0);

    free_hsm_engine_dynamic(test_engine);

    if (rsa_p.plain_text) {
      free_hbmem(tmp_buf);
    }
  }
}

TEST_F(CryptoAkcEncTest, sm2_hobot_enc_dec_openssl) {
  int ret;
  unsigned char *pt = NULL;
  int pt_len;
  ENGINE *testEngine = NULL;
  hb_mem_common_buf_t tmp_buf;

  // load dynamic engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  for (size_t i = 0; i < 1; i++) {
    pt_len = pt_length[i];
    tmp_buf = malloc_hbmem(pt_len);
    pt = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_EQ(hb_get_hwrng(pt, pt_len), 0);

    ret = test_sm2_hobot_enc_dec(testEngine, pt, pt_len);
    EXPECT_EQ(ret, 0);

    if (pt) {
      free_hbmem(tmp_buf);
    }
  }
  free_hsm_engine_dynamic(testEngine);
}

// sm2 加解密三方加密，hobot解密
TEST_F(CryptoAkcEncTest, sm2_enc_3rd_dec_openssl) {
  int ret;
  unsigned char *pt = NULL;
  int pt_len;
  ENGINE *testEngine = NULL;
  hb_mem_common_buf_t tmp_buf;

  // load dynamic engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  for (size_t i = 0; i < 1; i++) {
    pt_len = pt_length[i];
    tmp_buf = malloc_hbmem(pt_len);
    pt = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(pt, (uint8_t *)NULL);
    EXPECT_EQ(hb_get_hwrng(pt, pt_len), 0);

    ret = test_sm2_3rd_enc_hobot_dec(testEngine, pt, pt_len);
    EXPECT_EQ(ret, 0);

    if (pt) {
      free_hbmem(tmp_buf);
    }
    free_hsm_engine_dynamic(testEngine);
  }
}

TEST_F(CryptoAkcEncTest, crypto_keyid_clean) {
  hb_st_key_clear_all();
}
