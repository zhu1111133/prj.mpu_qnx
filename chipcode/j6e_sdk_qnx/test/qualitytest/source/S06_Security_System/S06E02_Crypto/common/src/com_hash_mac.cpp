/**
 * Copyright 2023 <Copyright hobot>
 * @brief openssl interface to implement hash/mac algorithm
 * @date 20/12/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/obj_mac.h>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <stdio.h>
#include <string.h>
#include <gtest/gtest.h>

#include "com_crypto.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "ComHashMac"
/*
 * @brief Using openssl api for sha2/sha3/sm3 algorithm.
 * @param [in]ENGINE *e
 * @return >0 success ,otherwise =0 fail
 */
int do_sha_algo(void* arg, ENGINE *e) {
  HashParams* params = (HashParams*)arg;
  EVP_MD_CTX* mdctx;
  const char *digest_name;

  digest_name = algo_name;
  const EVP_MD* md = EVP_get_digestbyname(digest_name);
  int ret;
  OpenSSL_add_all_digests();

  // creat
  mdctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, mdctx);
  if (!mdctx) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_MD_CTX_new failed");
    return -1;
  }

  ret = EVP_DigestInit_ex(mdctx, md, e);
  if (ret != 1) {
    test_err(TAG, "EVP_DigestInit_ex failed, ret=%d", ret);
    goto end;
  }

  ret = EVP_DigestUpdate(mdctx, params->src_data, params->data_len);
  if (ret != 1) {
    test_err(TAG, "EVP_DigestUpdate failed, ret=%d", ret);
    goto end;
  }

  ret = EVP_DigestFinal_ex(mdctx, params->hash, &params->hash_len);
  if (ret != 1) {
    test_err(TAG, "EVP_DigestFinal_ex failed, ret=%d", ret);
    goto end;
  }
  
end:
  EVP_MD_CTX_free(mdctx);
  print_hash((char *)"EVP_DigestFinal_ex",params->hash_len, params->hash);
  return ret;
}

/*
 * @brief Using openssl api for hmac(sha2/sha3/sm3) algorithm.
 * @return >0 success ,otherwise =0 fail
 */
int do_hmac_algo(void* arg) {
  HashParams* params = (HashParams*)arg;
  int ret;

  HMAC_CTX* ctx = HMAC_CTX_new();
  EXPECT_NE(nullptr, ctx);
  if (!ctx) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_MD_CTX_new failed");
    return -1;
  }

  ret = HMAC_Init_ex(ctx, params->key, params->key_len, params->md, NULL);
  if (ret != 1) {
    test_err(TAG, "HMAC_Init_ex failed, ret=%d", ret);
    goto end;
  }

  // update data
  ret = HMAC_Update(ctx, (uint8_t*)params->src_data,sizeof(params->src_data));
  if (ret != 1) {
    test_err(TAG, "HMAC_Update failed, ret=%d", ret);
    goto end;
  }

  // get hash len
  ret = HMAC_Final(ctx, params->hash, &params->hash_len);
  if (ret != 1) {
    test_err(TAG, "HMAC_Final failed, ret=%d", ret);
    goto end;
  }

end:
  HMAC_CTX_free(ctx);

  print_hash(params->algo_name, (int)params->hash_len, params->hash);
  return 0;
}

/*
 * @brief Using openssl api for hmac(sha2/sha3/sm3) algorithm steps.
 * @param [in] ENGINE *e
 * @return >0 success ,otherwise =0 fail
 */
static int test_hmac_steps(const EVP_MD *md, ENGINE *e, uint8_t *key,
                          unsigned char *msg, size_t len, unsigned char *prev,
                          unsigned int *prevLen) {
  int ret = -1;
  uint32_t keylen = sizeof(key);
  EVP_MD_CTX *ctx = NULL;
  EVP_PKEY* pkey = NULL;
  unsigned char mac[64] = {0};
  size_t mac_len = sizeof(mac);
  // MacParams hmac_p;

  ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, ctx);
  if (ctx == NULL) {
    test_err(TAG, "new md ctx fail");
    ret = -1;
    goto err;
  }

  pkey = EVP_PKEY_new_mac_key(EVP_PKEY_HMAC, e, key, keylen);
  if (pkey == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "new hmac pkey ctx fail");
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignInit(ctx, NULL, md, e, pkey);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "hmac init fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignUpdate(ctx, msg, len / 2);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "hmac update first half fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignUpdate(ctx, msg + len / 2, len - len / 2); 
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "hmac update the left fail 0x%x", ret);
    ret = -1;
    goto err;
  }
  test_info(TAG, "EVP_DigestSignFinal enter");

  ret = EVP_DigestSignFinal(ctx, mac, &mac_len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "digest final fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  if (*prevLen == 0) {
    /* store the result */
    memcpy(prev, mac, mac_len);
    *prevLen = mac_len;
    ret = 0;
  } else {
    /* compare the result */
    ret = memcmp(mac, prev, *prevLen);
    EXPECT_EQ(ret, 0);
    if (ret != 0) {
      test_err(TAG, "digest result mismatch");
      print_hash((char*)"expect", *prevLen, prev);
      print_hash((char*)"actual", mac_len, mac);
      ret = -1;
    } else {
      ret = 0;
    }
  }

err:
  EVP_MD_CTX_free(ctx);
  EVP_PKEY_free(pkey);
  return ret;
}

/*
 * @brief Using openssl api for hmac(sha2/sha3/sm3) algorithm oneshot.
 * @param [in] ENGINE *e
 * @return >0 success ,otherwise =0 fail
 */
int test_hmac_oneshot(const EVP_MD *md, ENGINE *e, uint8_t *key,
                        unsigned char *msg, size_t len, unsigned char *prev, 
                        unsigned int *prevLen) {
  int ret;
  EVP_MD_CTX *ctx = NULL;
  EVP_PKEY* pkey = NULL;
  uint32_t keylen = sizeof(key);
  unsigned char mac[64] = {0};
  size_t mac_len = sizeof(mac);

  ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, ctx);
  if (ctx == NULL) {
    test_err(TAG, "new md ctx fail");
    ret = -1;
    goto err;
  }

  pkey = EVP_PKEY_new_mac_key(EVP_PKEY_HMAC, e, key, keylen);
  if (pkey == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "new hmac pkey ctx fail");
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignInit(ctx, NULL, md, e, pkey);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "digest final fail 0x%x", ret);
    goto err;
  }

  ret = EVP_DigestSign(ctx, mac, &mac_len, msg, len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "digest final fail 0x%x", ret);
    goto err;
  }

  if (*prevLen == 0) {
    /* store the result */
    memcpy(prev, mac, mac_len);
    *prevLen = mac_len;
    ret = 0;
  } else {
    /* compare the result */
    ret = memcmp(mac, prev, *prevLen);
    EXPECT_EQ(ret, 0);
    if (ret != 0) {
      test_err(TAG, "hmac result mismatch");
      print_hash((char*)"expect", *prevLen, prev);
      print_hash((char*)"actual", mac_len, mac);
      ret = -1;
    } else {
      ret = 0;
    }
  }

err:
  EVP_MD_CTX_free(ctx);
  EVP_PKEY_free(pkey);
  return ret;
}

/*
 * @brief Using openssl api for hmac(sha2/sha3/sm3) algorithm.
 * @param [in] const EVP_MD *md
 * @param [in] ENGINE *e
 * @param [in] uint8_t *key
 * @param [in] uint32_t keylen
 * @param [in] uint32_t len
 * @return >0 success ,otherwise =0 fail
 */
int test_hmac(const EVP_MD* md, ENGINE* e, uint32_t len,
              uint8_t* key,uint32_t keylen) {
  int ret = 0;
  hb_mem_common_buf_t tmp_buf;
  unsigned char digest[64];
  unsigned int dLen = 0;
  uint8_t* msg;
  key_serial_t keyid = -1;
  char *key_payload = NULL;

  tmp_buf = malloc_hbmem(len);
  msg = (uint8_t*)tmp_buf.virt_addr;
  EXPECT_NE(msg, nullptr);
  EXPECT_EQ(0, hb_get_hwrng(msg, len));
  
  if (key_type == 1){
    key_payload = (char *)"new 224 keytype=0xA0000003";
  } else if (key_type == 2){
    key_payload = (char *)"new 256 keytype=0xA0000004";
  } else if (key_type == 3){
    key_payload = (char *)"new 384 keytype=0xA0000005";
  } else if (key_type == 4){
    key_payload = (char *)"new 512 keytype=0xA0000006";
  } else if (key_type == 5){
    key_payload = (char *)"new 256 keytype=0xA0000007";
  } else if (key_type == 6){
    key_payload = (char *)"new 224 keytype=0xA0000008";
  } else if (key_type == 7){
    key_payload = (char *)"new 256 keytype=0xA0000009";
  } else if (key_type == 8){
    key_payload = (char *)"new 384 keytype=0xA000000A";
  } else if (key_type == 9){
    key_payload = (char *)"new 512 keytype=0xA000000B";
  }
  
  keyid = hb_st_key_add("secure-key", key_desc, key_payload,
                                  strlen(key_payload), KEY_SPEC_USER_KEYRING);
  EXPECT_GT(keyid, 0);
  // sprintf(key_str, "%ld", keyid);

  ret = test_hmac_steps(md, e, (uint8_t *)&keyid, msg, len, digest, &dLen);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "steps hmac with hsm engine fail");
    goto err;
  }
  // sprintf(key_str, "%ld", keyid);

  ret = test_hmac_oneshot(md, e, (uint8_t *)&keyid, msg, len, digest, &dLen);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "one shot hmac with hsm engine fail");
    goto err;
  }

err:
  /* invalidate key */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);

  if (msg) {
    free_hbmem(tmp_buf);
  }
  return ret;
}

/*
 * @brief Using openssl api for cmac algorithm steps.
 * @param [in] ENGINE *e
 * @return >0 success ,otherwise =0 fail
 */
static int test_cmac_steps(const EVP_CIPHER *c, ENGINE *e, 
                    uint8_t *key,uint32_t keylen,
                    unsigned char *msg, size_t len, 
                    unsigned char *prev, unsigned int *prevLen) {
  int ret = -1;
  EVP_PKEY* pkey = NULL;
  EVP_MD_CTX *ctx = NULL;
  EVP_PKEY_CTX* pkey_ctx = NULL;
  unsigned char mac[16] = {0};
  size_t mac_len = sizeof(mac);

  ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, ctx);
  if (ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "new md ctx fail");
    ret = -1;
    goto err;
  }

  pkey_ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_CMAC, e);
  if (pkey_ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "new cmac pkeyctx fail");
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_keygen_init(pkey_ctx);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "cmac pkey keygen init fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_CTX_ctrl(pkey_ctx, -1, EVP_PKEY_OP_KEYGEN,
                          EVP_PKEY_CTRL_CIPHER, 0, (void*)c);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "cmac set cipher fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  test_info(TAG, "EVP_PKEY_CTX_ctrl keylen:%d", keylen);

  ret = EVP_PKEY_CTX_ctrl(pkey_ctx, -1, EVP_PKEY_OP_KEYGEN,
                        EVP_PKEY_CTRL_SET_MAC_KEY, keylen, key);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "cmac set key fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_keygen(pkey_ctx, &pkey);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "cmac pkey gen fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignInit(ctx, NULL, NULL, e, pkey);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "hmac init fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignUpdate(ctx, msg, len / 2);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "hmac update first half fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignUpdate(ctx, msg + len / 2, len - len / 2);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "hmac update the left fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignFinal(ctx, mac, &mac_len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "digest final fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  if (*prevLen == 0) {
    /* store the result */
    memcpy(prev, mac, mac_len);
    *prevLen = mac_len;
    ret = 0;
  } else {
    /* compare the result */
    ret = memcmp(mac, prev, *prevLen);
    EXPECT_EQ(ret, 0);
    if ( ret != 0) {
      test_err(TAG, "cmac result mismatch");
      print_hash((char*)"expect", *prevLen, prev);
      print_hash((char*)"actual", mac_len, mac);
      ret = -1;
    } else {
      ret = 0;
    }
  }

err:
  EVP_MD_CTX_free(ctx);
  EVP_PKEY_free(pkey);
  EVP_PKEY_CTX_free(pkey_ctx);
  return ret;
}

/*
 * @brief Using openssl api for cmac algorithm oneshot.
 * @param [in] ENGINE *e
 * @return >0 success ,otherwise =0 fail
 */
static int test_cmac_oneshot(const EVP_CIPHER *c, ENGINE *e, 
              uint8_t *key, uint32_t keylen,
              unsigned char *msg, size_t len, unsigned char *prev, 
              unsigned int *prevLen) {
  int ret;
  EVP_PKEY* pkey = NULL;
   EVP_MD_CTX *ctx = NULL;
  EVP_PKEY_CTX* pkey_ctx = NULL;
  unsigned char mac[16] = {0};
  size_t mac_len = sizeof(mac);

  ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, ctx);
  if (ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "new md ctx fail");
    ret = -1;
    goto err;
  }

  pkey_ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_CMAC, e);
  if (pkey_ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "new cmac pkey ctx fail");
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_keygen_init(pkey_ctx);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "cmac pkey keygen init fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_CTX_ctrl(pkey_ctx, -1, EVP_PKEY_OP_KEYGEN,
                          EVP_PKEY_CTRL_CIPHER, 0, (void*)c);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "cmac set cipher fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret =
      EVP_PKEY_CTX_ctrl(pkey_ctx, -1, EVP_PKEY_OP_KEYGEN,
                        EVP_PKEY_CTRL_SET_MAC_KEY, keylen, key);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "cmac set key fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_keygen(pkey_ctx, &pkey);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "cmac pkey gen fail 0x%x", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignInit(ctx, NULL, NULL, e, pkey);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "digest final fail 0x%x", ret);
    return -1;
  }

  ret = EVP_DigestSign(ctx, mac, &mac_len, msg, len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "digest final fail 0x%x", ret);
    return -1;
  }

  print_hash((char*)"CMAC", mac_len, mac);

  if (*prevLen == 0) {
    /* store the result */
    memcpy(prev, mac, mac_len);
    *prevLen = mac_len;
    ret = 0;
  } else {
    /* compare the result */
    ret = memcmp(mac, prev, *prevLen);
    EXPECT_EQ(ret, 0);
    if ( ret != 0) {
      test_err(TAG, "cmac result mismatch");
      print_hash((char*)"expect", *prevLen, prev);
      print_hash((char*)"actual", mac_len, mac);
      ret = -1;
    } else {
      ret = 0;
    }
  }

err:
  EVP_MD_CTX_free(ctx);
  EVP_PKEY_free(pkey);
  EVP_PKEY_CTX_free(pkey_ctx);
  return ret;
}

/*
 * @brief Using openssl api for cmac algorithm.
 * @param [in] const EVP_CIPHER *c
 * @param [in] ENGINE *e
 * @param [in] uint32_t len
 * @param [in] uint8_t *key
 * @param [in] uint32_t keylen
 * @return >0 success ,otherwise =0 fail
 */
int test_cmac(const EVP_CIPHER* c,
              ENGINE* e,
              uint32_t len,
              uint8_t* key,
              uint32_t keylen) {
  int ret = 0;
  hb_mem_common_buf_t tmp_buf;
  unsigned char digest[64];
  unsigned int dLen = 0;
  uint8_t* msg = NULL;
  const char *key_payload = NULL;
  key_serial_t keyid = -1;

  if (key_type == 1) {
    key_payload = payload_aes_128;
  } else if (key_type == 2) {
    key_payload = payload_aes_192;
  } else if (key_type == 3) {
    key_payload = payload_aes_256;
  } else if (key_type == 4) {
    key_payload = payload_sm4_128;
  } 

  tmp_buf = malloc_hbmem(len);
  msg = (uint8_t*)tmp_buf.virt_addr;
  EXPECT_NE(msg, nullptr);
  EXPECT_EQ(0, hb_get_hwrng(msg, len));

  keyid = hb_st_key_add("secure-key", key_desc, key_payload,
                          strlen(key_payload), KEY_SPEC_USER_KEYRING);
  EXPECT_GT(keyid, 0);

  ret = test_cmac_steps(c, e, (uint8_t *)&keyid, sizeof(keyid), 
                        msg, len, digest, &dLen);
  if (ret != 0) {
    test_err(TAG, "steps cmac with hsm engine fail");
    goto err;
  }

  ret = test_cmac_oneshot(c, e, (uint8_t *)&keyid, sizeof(keyid), 
                          msg, len, digest, &dLen);
  if (ret != 0) {
    test_err(TAG, "one shot cmac with hsm engine fail");
    goto err;
  }

err:
  /* invalidate key */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);

  if (msg) {
    free_hbmem(tmp_buf);
  }
  return ret;
}
