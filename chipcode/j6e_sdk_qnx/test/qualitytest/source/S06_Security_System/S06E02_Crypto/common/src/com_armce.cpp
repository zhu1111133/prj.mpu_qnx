/**
 * Copyright 2023 <Copyright hobot>
 * @brief kcpai interface to implement algorithm
 * @date 20/12/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <gtest/gtest.h>
#include <openssl/conf.h>
#include <openssl/engine.h>
#include <openssl/err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>

#include <kcapi.h>
#include "com_crypto.h"
#include "hb_st_key_manager.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "ComArmCE"

/*
 * @brief Using libkcapi for aes encrypt.
 * @param [in] bool enc_flag
 * @return 0-success, otherwise < 0 fail
 */
int kcapi_aes_crypto(void* arg, bool enc_flag) {
  AesParams* params = (AesParams*)arg;
  struct kcapi_handle* handle = NULL;
  int ret = 0;

  ret = kcapi_cipher_init(&handle, params->alg_name, 0);
  if (ret < 0) {
    test_err(TAG, "kcapi_cipher_init failed, ret=%d", ret);
    goto err;
  }

  ret = kcapi_cipher_setkey(handle, params->key, params->keylen);
  EXPECT_EQ(ret, 0);
  if (ret < 0) {
    test_err(TAG, "kcapi_cipher_setkey failed, ret=%d", ret);
    goto err;
  }

  if (enc_flag) {
    ret = kcapi_cipher_encrypt(handle, params->in, params->inlen,
                                  params->iv, params->enc_out,
                                  params->outlen, 0);
    if (ret < 0) {
      test_err(TAG, "kcapi_cipher_encrypt failed, ret=%d", ret);
      goto err;
    }
    
  } else {
    ret = kcapi_cipher_decrypt(handle, params->enc_out, params->outlen,
                                params->iv, params->dec_out,
                                params->inlen, 0);
    if (ret < 0) {
      test_err(TAG, "kcapi_cipher_decrypt failed, ret=%d", ret);
      goto err;
    }
  }

err:
  kcapi_cipher_destroy(handle);
  return ret;
}

/*
 * @brief Using libkcapi for hash in ree.
 * @param [in]
 * @return 0-success, otherwise < 0 fail
 */
int kcapi_hash(void* arg) {
  HashParams* params = (HashParams*)arg;
  int ret = 0;
  struct kcapi_handle* handle;

  const char *ciphername = algo_name;
  ret = kcapi_md_init(&handle, ciphername, 0);
  if (ret < 0) {
    test_err(TAG, "kcapi_md_init failed");
    kcapi_md_destroy(handle);
    return -1;
  }

  ret = kcapi_md_update(handle, params->kcapi_data, params->data_len);
  if (ret < 0) {
    test_err(TAG, "kcapi_md_update failed");
    kcapi_md_destroy(handle);
    return -1;
  }

  ret = kcapi_md_final(handle, params->digst, params->digst_len);
  if (ret < 0) {
    test_err(TAG, "kcapi_md_final failed");
    kcapi_md_destroy(handle);
    return -1;
  }

  // print hash value
  print_hash((char *)"kcapi_md_digest hash:", params->digst_len, params->digst);
  kcapi_md_destroy(handle);
  return ret;
}
