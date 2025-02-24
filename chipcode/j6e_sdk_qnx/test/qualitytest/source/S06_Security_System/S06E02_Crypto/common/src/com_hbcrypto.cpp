/**
 * Copyright 2023 <Copyright hobot>
 * @brief hb_crypto interface to implement algorithm
 * @date 20/12/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <fcntl.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "com_crypto.h"
#include "hb_crypto.h"
#include "hb_st_key_manager.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "ComHbcrypto"
/*
 * @brief Test ecies encrypt and decrypt.
 * @param [in] ECIES_TEST_VECTOR *params
 * @param [in] uint8_t* pt
 * @param [in] size_t pt_len
 * @return 0 success,otherwise -1 fail
 */
int test_ecies_enc_dec(ECIES_TEST_VECTOR* params,uint8_t* pt, size_t pt_len) {
  int ret = -1;
  key_serial_t keyid = -1;
  uint32_t  algo;
  hb_ecies_config ecies_config;
  uint8_t* share_info1 = NULL;
  uint32_t share_info1_len;
  uint8_t* share_info2 = NULL;
  uint32_t share_info2_len;
  uint8_t* ct = NULL;
  size_t ct_len;
  uint8_t* dec_pt = NULL;
  const char *key_payload;
  size_t dec_pt_len;
  hb_mem_common_buf_t tmp_buf_1, tmp_buf_2, tmp_buf_3, tmp_buf_4;
  // 生成ecies的密钥
  if (key_size == 256) {
    key_payload = payload_ecies_256;
  	algo = TA_ALGO_ECIES_P256;
  } else if (key_size == 384) {
    key_payload = payload_ecies_384;
  	algo = TA_ALGO_ECIES_P384;
  } else if (key_size == 521) {
    key_payload = payload_ecies_521;
  	algo = TA_ALGO_ECIES_P521;
  }
  keyid = hb_st_key_add("secure-key", key_desc, key_payload, 
                  strlen(key_payload),KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);

  memset(&ecies_config, 0, sizeof(ecies_config));
  ecies_config.key = (uint8_t*)&keyid;
  ecies_config.keylen =sizeof(keyid);
  ecies_config.algo = algo;
  ecies_config.mode = EN_MODE_ENCRYPT;
  ecies_config.ecies_param.hmac_key_len = params->hmac_key_len;
  ecies_config.ecies_param.hmac_hash_mode =
      (enum hash_algo)params->hmac_hash_type;
  ecies_config.ecies_param.kdf_hash_mode =
      (enum hash_algo)params->kdf_hash_type;

  //
  share_info1_len = params->kdf_share_info_len;
  share_info2_len = params->hmac_share_info_len;
  if (share_info1_len > 0) {
    tmp_buf_1 = malloc_hbmem(share_info1_len);
    share_info1 = (uint8_t*)tmp_buf_1.virt_addr;
    EXPECT_NE(nullptr, share_info1);
    EXPECT_EQ(0, hb_get_hwrng(share_info1, share_info1_len));
  }
  if (share_info2_len > 0) {
    tmp_buf_2 = malloc_hbmem(share_info2_len);
    share_info2 = (uint8_t*)tmp_buf_2.virt_addr;
    EXPECT_NE(nullptr, share_info2);
    EXPECT_EQ(0, hb_get_hwrng(share_info2, share_info2_len));
  }
  ecies_config.ecies_param.kdf_share_info_data = share_info1;
  ecies_config.ecies_param.kdf_share_info_len = share_info1_len;
  ecies_config.ecies_param.hmac_share_info_data = share_info2;
  ecies_config.ecies_param.hmac_share_info_len = share_info2_len;

  // ecies 加密
  ct_len = pt_len + 200;
  tmp_buf_3 = malloc_hbmem(ct_len);
  ct = (uint8_t*)tmp_buf_3.virt_addr;
  EXPECT_NE(nullptr, ct);
  
  ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
  EXPECT_EQ(0, ret);
  if (ret != 0) {
    test_err(TAG, "ecies encrypt fail");
    goto exit;
  }

  // ecies 解密
  tmp_buf_4 = malloc_hbmem(pt_len);
  dec_pt = (uint8_t*)tmp_buf_4.virt_addr;
  EXPECT_NE(nullptr, dec_pt);
  dec_pt_len = pt_len;

  ecies_config.mode = EN_MODE_DECRYPT;

  ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len,dec_pt,&dec_pt_len);
  EXPECT_EQ(0, ret);
  if (ret != 0) {
    test_err(TAG, "ecies decrypt fail");
  } else {
    EXPECT_EQ(dec_pt_len, pt_len);
    ret = memcmp(pt, dec_pt, pt_len);
    EXPECT_EQ(0, ret);
    if (ret != 0) {
      test_err(TAG, "ecies plain text check fail");
    }
  }

exit:
  // 删除key
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);
  // 释放内存
  if (share_info1) {
    free_hbmem(tmp_buf_1);
  }
  if (share_info2) {
    free_hbmem(tmp_buf_2);
  }
  if (ct) {
    free_hbmem(tmp_buf_3);
  }
  if (dec_pt) {
    free_hbmem(tmp_buf_4);
  }
  return ret;
}

/*
 * @brief Test gmac.
 * @param [in] hb_gmac_config *gmac_config
 * @param [in] uint8_t *key
 * @param [in] uint32_t keylen
 * @param [in] const uint8_t *message
 * @param [in] size_t msg_len
 * @param [in] uint8_t *std_mac
 * @param [in] size_t std_mac_len
 * @return 0 success,otherwise -1 fail
 */
int test_gmac(hb_gmac_config *gmac_config,const uint8_t *key, uint32_t keylen,
        uint8_t *message, size_t msg_len, uint8_t *std_mac,
        size_t std_mac_len)
{
  int       ret = -1;
  uint8_t       gmac[32];
  size_t       gmac_len = sizeof(gmac);
  key_serial_t keyid = -1;
  uint32_t     keytype = 0;

  if (gmac_config->algo == TA_ALGO_AES_GMAC) {
    keytype = TEE_TYPE_AES;
  } else if (gmac_config->algo == TA_ALGO_SM4_GMAC) {
    keytype = TEE_TYPE_SM4;
  } else {
    test_err(TAG, "wrong gmac algo!");
    return -1;
  }

  keyid = import_key_4_skcipher(keytype, key, keylen);

  gmac_config->key = (uint8_t *)&keyid;

  ret = hb_crypto_gmac_generate(gmac_config, message, msg_len, gmac,
              &gmac_len);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "gmac generate fail");
    EXPECT_EQ(0, hb_st_key_invalidate(keyid));
    return ret;
  }
  test_info(TAG, "gmac generate return len %ld", gmac_len);
  print_hash((char *)"gmac", gmac_len, gmac);

  if (std_mac_len > 0) {
    /* compare the result */
    ret = memcmp(gmac, std_mac, std_mac_len);
    EXPECT_EQ(ret, 0);
    if ( ret != 0) {
      test_err(TAG, "gmac result mismatch");
      print_hash((char*)"standard", std_mac_len, std_mac);
      print_hash((char*)"actual", gmac_len, gmac);
      ret = -1;
    }
  }

  EXPECT_EQ(ret, 0);

  /* 注销密钥 */
  if (keyid >= 0) {
    hb_st_key_invalidate(keyid);
  }

  return ret;
}

/*
 * @brief sm9 encrypt and decrypt.
 * @param [in] uint8_t *id
 * @param [in] size_t id_len
 * @param [in] uint8_t *pt
 * @param [in] size_t pt_len
 * @return 0 success,otherwise < 0 fail
 */
int test_sm9_encrypt_decrypt(uint8_t* id, size_t id_len, uint8_t* pt,
           size_t pt_len)
{
  int ret = 0;
  struct hb_crypto_st context;
  hb_sm9_config sm9_enc_config;
  key_serial_t keyid = -1;
  const char* key_payload = payload_sm9_enc;
  char* key_des = key_desc;
  uint8_t* ct = NULL;
  size_t ct_len;
  uint8_t* dec_pt = NULL;
  size_t dec_pt_len;
  hb_mem_common_buf_t tmp_buf;
    hb_mem_common_buf_t tmp_buf1;

  keyid = hb_st_key_add("secure-key", key_des, key_payload, 
                        strlen(key_payload),KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);
  if (keyid < 0) {
    test_err(TAG, "sm9 hb_st_key_add fail");
    ret = -1;
    goto err;
  }
    
  /* encrypt */
  memset(&sm9_enc_config, 0, sizeof(sm9_enc_config));
  sm9_enc_config.algo = TA_ALGO_SM9_PKE;
  sm9_enc_config.mode = EN_MODE_ENCRYPT;
  sm9_enc_config.master_key = (uint8_t *)&keyid;
  sm9_enc_config.master_keylen = sizeof(keyid);
  sm9_enc_config.id = id;
  sm9_enc_config.id_len = id_len;

  ct_len = pt_len + 100;
  tmp_buf = malloc_hbmem(ct_len);
  ct = (uint8_t *)tmp_buf.virt_addr;
  if (ct == NULL) {
    test_err(TAG, "sm9 malloc ct fail");
    ret = -4;
    goto err;
  }

  ret = hb_crypto_sm9_init(&context, &sm9_enc_config);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 encrypt init fail");
    goto err;
  }

  ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, ct, &ct_len);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 encrypt fail");
    goto err;
  }

  hb_crypto_sm9_destroy(&context);

  /* decrypt */
  memset(&sm9_enc_config, 0, sizeof(sm9_enc_config));
  sm9_enc_config.algo = TA_ALGO_SM9_PKE;
  sm9_enc_config.mode = EN_MODE_DECRYPT;
  sm9_enc_config.master_key = (uint8_t *)&keyid;
  sm9_enc_config.master_keylen = sizeof(keyid);
  sm9_enc_config.id = id;
  sm9_enc_config.id_len = id_len;

  ret = hb_crypto_sm9_init(&context, &sm9_enc_config);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 decrypt init fail");
    goto err;
  }

  tmp_buf1 = malloc_hbmem(pt_len);
  dec_pt = (uint8_t *)tmp_buf1.virt_addr;
  if (dec_pt == NULL) {
    test_err(TAG, "sm9 malloc dec_pt fail");
    ret = -6;
    goto err;
  }
  dec_pt_len = ct_len;

  ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt, &dec_pt_len);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 decrypt fail");
    goto err;
  }

  if ((dec_pt_len != pt_len) || (memcmp(pt, dec_pt, pt_len) != 0)) {
    test_err(TAG, "sm9 plain text check fail %ld %ld", pt_len,
       dec_pt_len);
    ret = -7;
  }

err:
  hb_crypto_sm9_destroy(&context);

  if (keyid >= 0)
    hb_st_key_invalidate(keyid);
  if (ct) {
    free_hbmem(tmp_buf);
  }
  if (dec_pt) {
    free_hbmem(tmp_buf1);
  }
  return ret;
}

/*
 * @brief sm9 sign verify.
 * @param [in] uint8_t *id
 * @param [in] size_t id_len
 * @param [in] uint8_t *msg
 * @param [in] size_t msg_len
 */
int test_sm9_sign_verify(uint8_t* id, size_t id_len, uint8_t* msg,
       size_t msg_len)
{
  int ret = 0;
  struct hb_crypto_st context;
  hb_sm9_config sm9_sig_config;
  key_serial_t keyid = -1;
  const char* key_payload = payload_sm9_sign;
  char *key_des = key_desc;
  uint8_t sig[97] = { 0 };
  size_t sig_len = sizeof(sig);
  uint8_t result;

  keyid = hb_st_key_add("secure-key", key_des, key_payload,
                  strlen(key_payload), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);
  if (keyid < 0) {
    test_err(TAG, "sm9 sign hb_st_key_add fail");
    ret = -1;
    goto err;
  }

  /* sign */
  memset(&sm9_sig_config, 0, sizeof(sm9_sig_config));
  sm9_sig_config.algo = TA_ALGO_SM9_DSA;
  sm9_sig_config.mode = EN_MODE_SIGN;
  sm9_sig_config.master_key = (uint8_t *)&keyid;
  sm9_sig_config.master_keylen = sizeof(keyid);
  sm9_sig_config.id = id;
  sm9_sig_config.id_len = id_len;

  ret = hb_crypto_sm9_init(&context, &sm9_sig_config);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 sign init fail");
  ret = -2;
    goto err;
  }

  ret = hb_crypto_sm9_sign(&context, msg, msg_len, sig, &sig_len);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 sign fail");
  ret = -3;
    goto err;
  }

  hb_crypto_sm9_destroy(&context);
  /* VERIFY */
  memset(&sm9_sig_config, 0, sizeof(sm9_sig_config));
  sm9_sig_config.algo = TA_ALGO_SM9_DSA;
  sm9_sig_config.mode = EN_MODE_VERIFY;
  sm9_sig_config.master_key = (uint8_t *)&keyid;
  sm9_sig_config.master_keylen = sizeof(keyid);
  sm9_sig_config.id = id;
  sm9_sig_config.id_len = id_len;

  ret = hb_crypto_sm9_init(&context, &sm9_sig_config);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 verify init fail");
  ret = -4;
    goto err;
  }

  ret = hb_crypto_sm9_verify(&context, msg, msg_len, sig, sig_len, &result);
  EXPECT_EQ(ret, 0);
  if (ret != 0 || result != 0) {
    test_err(TAG, "sm9 verify fail %d %d", ret, result);
  ret = -5;
    goto err;
  }

err:
  hb_crypto_sm9_destroy(&context);
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);
  return ret;
}
