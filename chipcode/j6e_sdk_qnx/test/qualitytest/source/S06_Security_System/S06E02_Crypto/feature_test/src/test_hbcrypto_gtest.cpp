/**
 * Copyright 2023 <Copyright hobot>
 * @brief test hbcrypto ecies/gmac/sm9 with gtest
 * @date 12/12/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <errno.h>
#include <gtest/gtest.h>
#include <iostream>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#include "com_crypto.h"
#include "common_mem.h"
#include "hb_st_key_manager.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "TESTHBCRYPTO"

class HbCryptoTest : public testing::Test {
    protected:
  static void SetUpTestCase()
  {
    printf("SetUp crypto hbcrypto Test case\n");
  }

  static void TearDownTestCase()
  {
    printf("TearDown crypto hbcrypto Test case\n");
  }

  virtual void SetUp()
  {
  }

  virtual void TearDown()
  {
  }
};

TEST_F(HbCryptoTest, test_ecies_enc_dec)
{
  int        ret;
  long unsigned int   j;
  uint8_t       *pt = NULL;
  uint32_t      pt_len;
  ECIES_TEST_VECTOR   test_vector;
  hb_mem_common_buf_t tmp_buf;
  memset(&test_vector, 0, sizeof(test_vector));

  // 测试数据长度从1B-1MB
  for (size_t i = 0; i < 1; i++) {
    pt_len = pt_length[i];
    tmp_buf = malloc_hbmem(pt_len);
    pt = (uint8_t *)tmp_buf.virt_addr;
    EXPECT_NE(pt, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(pt, pt_len));

    for (j = 0; j < 1; j++) {
      test_vector.hmac_hash_type =
        ecies_vector[j].hmac_hash_type;
      test_vector.kdf_hash_type =
        ecies_vector[j].kdf_hash_type;
      test_vector.hmac_key_len = ecies_vector[j].hmac_key_len;
      test_vector.kdf_share_info_len =
        ecies_vector[j].kdf_share_info_len;
      test_vector.hmac_share_info_len =
        ecies_vector[j].hmac_share_info_len;
      // ecies 加解密
      ret = test_ecies_enc_dec(&test_vector, pt, pt_len);
      EXPECT_EQ(ret, 0);
    }
    // 释放内存
    if (pt) {
      free_hbmem(tmp_buf);
    }
  }
}

TEST_F(HbCryptoTest, test_gmac_3rd)
{
  int ret;
  long unsigned int i;
  hb_gmac_config *gmac_config = {0, };

  memset(&gmac_config, 0, sizeof(gmac_config));
  if (key_desc == (char *)"aes128_gmac") {
    for (i = 0; i < sizeof(vector_aes128_gmac) /
          sizeof(vector_aes128_gmac[0]);
         i++) {
      gmac_config->algo = vector_aes128_gmac[i].alg;
      gmac_config->keylen = 128;
      gmac_config->iv = vector_aes128_gmac[i].std_iv;
      gmac_config->ivlen = vector_aes128_gmac[i].iv_bytes;
      ret = test_gmac(gmac_config,
          vector_aes128_gmac[i].std_key,
          vector_aes128_gmac[i].key_bytes,
          vector_aes128_gmac[i].std_msg,
          vector_aes128_gmac[i].msg_bytes,
          vector_aes128_gmac[i].std_mac,
          vector_aes128_gmac[i].mac_bytes);
      EXPECT_EQ(ret, 0);
    }
  } else if (key_desc == (char *)"aes192_gmac") {
    for (i = 0; i < sizeof(vector_aes192_gmac) /
          sizeof(vector_aes192_gmac[0]);
         i++) {
      gmac_config->algo = vector_aes192_gmac[i].alg;
      gmac_config->keylen = 192;
      gmac_config->iv = vector_aes192_gmac[i].std_iv;
      gmac_config->ivlen = vector_aes192_gmac[i].iv_bytes;
      ret = test_gmac(gmac_config,
          vector_aes192_gmac[i].std_key,
          vector_aes192_gmac[i].key_bytes,
          vector_aes192_gmac[i].std_msg,
          vector_aes192_gmac[i].msg_bytes,
          vector_aes192_gmac[i].std_mac,
          vector_aes192_gmac[i].mac_bytes);
      EXPECT_EQ(ret, 0);
    }
  } else if (key_desc == (char *)"aes256_gmac") {
    for (i = 0; i < sizeof(vector_aes256_gmac) /
          sizeof(vector_aes256_gmac[0]);
         i++) {
      gmac_config->algo = vector_aes256_gmac[i].alg;
      gmac_config->keylen = 256;
      gmac_config->iv = vector_aes256_gmac[i].std_iv;
      gmac_config->ivlen = vector_aes256_gmac[i].iv_bytes;
      ret = test_gmac(gmac_config,
          vector_aes256_gmac[i].std_key,
          vector_aes256_gmac[i].key_bytes,
          vector_aes256_gmac[i].std_msg,
          vector_aes256_gmac[i].msg_bytes,
          vector_aes256_gmac[i].std_mac,
          vector_aes256_gmac[i].mac_bytes);
      EXPECT_EQ(ret, 0);
    }
  } else if (key_desc == (char *)"sm4_gmac") {
    for (i = 0;
         i < sizeof(vector_sm4_gmac) / sizeof(vector_sm4_gmac[0]);
         i++) {
      gmac_config->algo = vector_sm4_gmac[i].alg;
      gmac_config->keylen = 128;
      gmac_config->iv = vector_sm4_gmac[i].std_iv;
      gmac_config->ivlen = vector_sm4_gmac[i].iv_bytes;
      ret = test_gmac(gmac_config, vector_sm4_gmac[i].std_key,
          vector_sm4_gmac[i].key_bytes,
          vector_sm4_gmac[i].std_msg,
          vector_sm4_gmac[i].msg_bytes,
          vector_sm4_gmac[i].std_mac,
          vector_sm4_gmac[i].mac_bytes);
      EXPECT_EQ(ret, 0);
    }
  }
}

TEST_F(HbCryptoTest, test_gmac_largedata)
{
  int ret;
  hb_gmac_config gmac_config;
  uint8_t *msg = NULL;
  uint32_t msg_len = 16384;
  hb_mem_common_buf_t tmp_buf;

  tmp_buf = malloc_hbmem(msg_len);
  msg = (uint8_t *)tmp_buf.virt_addr;
  EXPECT_NE(msg, nullptr);
  if (msg) {
    memset(&gmac_config, 0, sizeof(gmac_config));
    EXPECT_EQ(0, hb_get_hwrng(msg, msg_len));

    if (key_desc == (char *)"aes128_gmac") {
      gmac_config.algo = vector_aes128_gmac[0].alg;
      gmac_config.iv = vector_aes128_gmac[0].std_iv;
      gmac_config.ivlen = vector_aes128_gmac[0].iv_bytes;
      ret = test_gmac(&gmac_config,
          vector_aes128_gmac[0].std_key,
          vector_aes128_gmac[0].key_bytes, msg,
          msg_len, NULL, 0);
    } else if (key_desc == (char *)"aes192_gmac") {
      gmac_config.algo = vector_aes192_gmac[0].alg;
      gmac_config.iv = vector_aes192_gmac[0].std_iv;
      gmac_config.ivlen = vector_aes192_gmac[0].iv_bytes;
      ret = test_gmac(&gmac_config,
          vector_aes192_gmac[0].std_key,
          vector_aes192_gmac[0].key_bytes, msg,
          msg_len, NULL, 0);
    } else if (key_desc == (char *)"aes256_gmac") {
      gmac_config.algo = vector_aes256_gmac[0].alg;
      gmac_config.iv = vector_aes256_gmac[0].std_iv;
      gmac_config.ivlen = vector_aes256_gmac[0].iv_bytes;
      ret = test_gmac(&gmac_config,
          vector_aes256_gmac[0].std_key,
          vector_aes256_gmac[0].key_bytes, msg,
          msg_len, NULL, 0);
    } else if (key_desc == (char *)"sm4_gmac") {
      gmac_config.algo = vector_sm4_gmac[0].alg;
      gmac_config.iv = vector_sm4_gmac[0].std_iv;
      gmac_config.ivlen = vector_sm4_gmac[0].iv_bytes;
      ret = test_gmac(&gmac_config,
          vector_sm4_gmac[0].std_key,
          vector_sm4_gmac[0].key_bytes, msg,
          msg_len, NULL, 0);
    }

    EXPECT_EQ(ret, 0);
    if (msg) {
      free_hbmem(tmp_buf);
    }
  }
}

TEST_F(HbCryptoTest, test_sm9_enc_hobot)
{
  int      ret;
  long unsigned int i;
  size_t      pt_len;
  size_t      id_len;
  uint8_t sm9_msg[16384];
  uint8_t sm9_id[8192];  

  for (i = 0; i < sizeof(sm9_enc_vector) / sizeof(sm9_enc_vector[0]); i++) {
    id_len = sm9_enc_vector[i].id_length;
    pt_len = sm9_enc_vector[i].msg_length;

    ret = hb_get_hwrng(sm9_msg, pt_len);
    EXPECT_EQ(ret, 0);
    ret = hb_get_hwrng(sm9_id, id_len);
    EXPECT_EQ(ret, 0);

    ret = test_sm9_encrypt_decrypt(sm9_id, id_len, sm9_msg, pt_len);
    EXPECT_EQ(ret, 0);
  }
}

TEST_F(HbCryptoTest, test_sm9_sign_hobot)
{
  int ret;
  long unsigned int i;
  size_t pt_len;
  size_t id_len;
  uint8_t sm9_msg[16384];
  uint8_t sm9_id[8192];

  for (i = 0; i < sizeof(sm9_sign_vector) / sizeof(sm9_sign_vector[0]); i++) {
	
    id_len = sm9_sign_vector[i].id_length;
    pt_len = sm9_sign_vector[i].msg_length;

    ret = hb_get_hwrng(sm9_msg, pt_len);
    EXPECT_EQ(ret, 0);
    ret = hb_get_hwrng(sm9_id, id_len);
    EXPECT_EQ(ret, 0);

    ret = test_sm9_sign_verify(sm9_id, id_len, sm9_msg, pt_len);
    EXPECT_EQ(ret, 0);
  }
}
