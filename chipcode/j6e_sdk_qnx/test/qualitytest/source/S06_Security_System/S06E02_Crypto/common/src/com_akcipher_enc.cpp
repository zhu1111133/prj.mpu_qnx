/**
 * Copyright 2023 <Copyright hobot>
 * @brief openssl interface to enc/dec algorithm
 * @date 20/12/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <gtest/gtest.h>
#include <openssl/engine.h>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/objects.h>
#include <openssl/rand.h>
#include <openssl/bio.h>
#include <openssl/sha.h>
#include <stdio.h>
#include <string.h>

#include "com_crypto.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "ComAkcipherEnc"
/*
 * @brief Using for RSA enc.
 *
 * @return >0 success,otherwise -1 fail
 */
static int test_rsa_encrypt(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, 
                      const unsigned char *plain_text, size_t plain_text_len,
                      unsigned char *cipher_text, size_t *cipher_text_len, 
                      int padMode, const unsigned char *label, int label_len)
{
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx;

  pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
  EXPECT_NE(pkey_ctx, nullptr);
  if (!pkey_ctx)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_PKEY_CTX_new fail %d", ret);
    return -1;
  }

  ret = EVP_PKEY_encrypt_init(pkey_ctx);
  if (ret != 1)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "rsa pkey encrypt init fail %d", ret);
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "rsa encrypt set padding %d fail", padMode);
    ret = -1;
    goto err;
  }

  if (padMode == RSA_PKCS1_OAEP_PADDING)
  {
    if (EVP_PKEY_CTX_set_rsa_oaep_md(pkey_ctx, md) != 1)
    {
      ERR_print_errors_fp(stderr);
      test_err(TAG, "rsa oaep encrypt set md fail");
      ret = -1;
      goto err;
    }

    if (EVP_PKEY_CTX_set0_rsa_oaep_label(pkey_ctx, label, label_len) != 1)
    {
      ERR_print_errors_fp(stderr);
      test_err(TAG, "rsa oaep encrypt set label fail");
      ret = -1;
      goto err;
    }
  }

  ret = EVP_PKEY_encrypt(pkey_ctx, cipher_text, cipher_text_len, plain_text, plain_text_len);
  if (ret != 1)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "rsa pkey encrypt fail %d", ret);
    ret = -1;
    goto err;
  }

err:
  EVP_PKEY_CTX_free(pkey_ctx);
  return ret;
}

/*
 * @brief Using for RSA dec.
 *
 * @return >0 success,otherwise -1 fail
 */
static int test_rsa_decrypt(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, 
                    const unsigned char *cipher_text, size_t cipher_text_len,
                    unsigned char *plain_text, size_t *plain_text_len, 
                    int padMode, const unsigned char *label, int label_len)
{
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx;

  pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
  if (!pkey_ctx)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_PKEY_CTX_new fail %d", ret);
    return -1;
  }

  ret = EVP_PKEY_decrypt_init(pkey_ctx);
  if (ret != 1)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "pkey decrypt init fail %d", ret);
    ret = -1;
    goto err;
  }
  if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "rsa decrypt set padding %d fail", padMode);
    ret = -1;
    goto err;
  }

  if (padMode == RSA_PKCS1_OAEP_PADDING)
  {
    if (EVP_PKEY_CTX_set_rsa_oaep_md(pkey_ctx, md) != 1)
    {
      ERR_print_errors_fp(stderr);
      test_err(TAG, "rsa oaep decrypt set md fail");
      ret = -1;
      goto err;
    }

    if (EVP_PKEY_CTX_set0_rsa_oaep_label(pkey_ctx, label, label_len) != 1)
    {
      ERR_print_errors_fp(stderr);
      test_err(TAG, "rsa oaep decrypt set label fail");
      ret = -1;
      goto err;
    }
  }

  ret = EVP_PKEY_decrypt(pkey_ctx, plain_text, plain_text_len, 
                        cipher_text, cipher_text_len);
  if (ret != 1)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "pkey decrypt fail %d", ret);
    ret = -1;
    goto err;
  }

err:
  EVP_PKEY_CTX_free(pkey_ctx);
  return ret;
}

int rsa_evp_3rd_enc_dec(void *arg, ENGINE *e, key_serial_t keyid, 
                        EVP_PKEY *openssl_pkey)
{
  RsaParams *orp = (RsaParams *)arg;
  int ret = 0;
  unsigned char dec_plain_text[512];
  unsigned char enc_text[512];
  const EVP_MD *md;
  int padMode = 0;
  EVP_PKEY *engine_pkey = NULL;
  char key_char[16] = {0};
  unsigned char *new_label = NULL;
  size_t enc_text_len = 0;
  size_t dec_plain_text_len = 0;

  if (key_type == 1)
  {
    md = NULL;
    padMode = RSA_PKCS1_PADDING;
  }
  else if (key_type == 2)
  {
    md = EVP_sha256();
    padMode = RSA_PKCS1_OAEP_PADDING;
  }
  else if (key_type == 3)
  {
    md = EVP_sha384();
    padMode = RSA_PKCS1_OAEP_PADDING;
  }
  else if (key_type == 4)
  {
    md = EVP_sha512();
    padMode = RSA_PKCS1_OAEP_PADDING;
  }
  enc_text_len = sizeof(enc_text);

  if (orp->label_len)
  {
    new_label = (unsigned char *)malloc(orp->label_len);
    EXPECT_EQ(hb_get_hwrng(new_label, orp->label_len), 0);
  }

  ret = test_rsa_encrypt(openssl_pkey, NULL, md, orp->plain_text,
                orp->plain_text_len, enc_text, &enc_text_len, padMode,
                new_label, orp->label_len);
  EXPECT_EQ(ret, 1);
  snprintf(key_char, 16, "%ld", keyid);

  if (ENGINE_init(e))
  {
    engine_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "load private key %s fail", key_char);
    ret = -1;
    goto err;
  }

  dec_plain_text_len = sizeof(dec_plain_text);
  ret = test_rsa_decrypt(engine_pkey, e, md, enc_text, enc_text_len,
                         dec_plain_text, &dec_plain_text_len, padMode, 
                         new_label, orp->label_len);
  EXPECT_EQ(ret, 1);

  ret = memcmp(orp->plain_text, dec_plain_text, orp->plain_text_len);
  EXPECT_EQ(ret, 0);

err:
  EVP_PKEY_free(engine_pkey);
  engine_pkey = NULL;

  return ret;
}

int rsa_evp_enc_dec(void *arg, ENGINE *e, key_serial_t keyid)
{
  RsaParams *orp = (RsaParams *)arg;
  int ret = 0;
  EVP_PKEY *engine_pkey = NULL;
  unsigned char *new_label = NULL;
  const EVP_MD *md;
  unsigned char *enc_text = NULL;
  unsigned char *dec_plain_text = NULL;
  size_t enc_text_len = 0;
  size_t dec_plain_text_len = 0;
  int padMode = 0;
  char key_char[16] = {0};

  snprintf(key_char, 16, "%ld", keyid);
  // const char *pri_key = (const char*)orp->keyid_priv;

  if (ENGINE_init(e))
  {
    engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "load public key %s fail", key_char);
    ret = -1;
    goto err;
  }

  if (key_type == 1)
  {
    md = NULL;
    padMode = RSA_PKCS1_PADDING;
  }
  else if (key_type == 2)
  {
    md = EVP_sha256();
    padMode = RSA_PKCS1_OAEP_PADDING;
  }
  else if (key_type == 3)
  {
    md = EVP_sha384();
    padMode = RSA_PKCS1_OAEP_PADDING;
  }
  else if (key_type == 4)
  {
    md = EVP_sha512();
    padMode = RSA_PKCS1_OAEP_PADDING;
  }

  if (orp->label_len)
  {
    new_label = (unsigned char *)malloc(orp->label_len);
    EXPECT_EQ(hb_get_hwrng(new_label, orp->label_len), 0);
  }
  ret = test_rsa_encrypt(engine_pkey, e, md, orp->plain_text,
                orp->plain_text_len, NULL, &enc_text_len, padMode, NULL, 0);
  EXPECT_EQ(ret, 1);

  EVP_PKEY_free(engine_pkey);
  engine_pkey = NULL;

  if (ENGINE_init(e))
  {
    engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "load public key %s fail", key_char);
    ret = -1;
    goto err;
  }

  enc_text = (unsigned char *)malloc(enc_text_len);

  ret = test_rsa_encrypt(engine_pkey, e, md, orp->plain_text, 
                        orp->plain_text_len,enc_text, &enc_text_len, 
                        padMode, new_label, orp->label_len);
  EXPECT_EQ(ret, 1);

  EVP_PKEY_free(engine_pkey);
  engine_pkey = NULL;

  if (ENGINE_init(e))
  {
    engine_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "load private key %s fail", key_char);
    ret = -1;
    goto err;
  }
  test_info(TAG, "test_rsa_decrypt 1");
  ret = test_rsa_decrypt(engine_pkey, e, md, enc_text, enc_text_len,
                         NULL, &dec_plain_text_len,
                         padMode, new_label, orp->label_len);
  EXPECT_EQ(ret, 1);

  EVP_PKEY_free(engine_pkey);
  engine_pkey = NULL;

  if (ENGINE_init(e))
  {
    engine_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "load private key %s fail", key_char);
    ret = -1;
    goto err;
  }
  dec_plain_text = (unsigned char *)malloc(dec_plain_text_len);
  test_info(TAG, "test_rsa_decrypt 2");
  ret = test_rsa_decrypt(engine_pkey, e, md, enc_text, enc_text_len,
                         dec_plain_text, &dec_plain_text_len,
                         padMode, new_label, orp->label_len);
  EXPECT_EQ(ret, 1);

  ret = memcmp(orp->plain_text, dec_plain_text, orp->plain_text_len);
  EXPECT_EQ(ret, 0);

err:
  if (engine_pkey != NULL)
  {
    EVP_PKEY_free(engine_pkey);
    engine_pkey = NULL;
  }
  free(new_label);
  free(enc_text);
  free(dec_plain_text);
  return ret;
}

/*
 * @brief Using third-party open software algorithms for RSA enc/dec.
 * @param void *arg
 * @param [in] bool tmp
 * @return >0 success,otherwise -1 fail
 */
int third_party_rsa_enc_dec(void *arg, bool tmp_rsa)
{
  RsaParams *orp = (RsaParams *)arg;
  RSA *rsa_pub = NULL;
  RSA *rsa_pri = NULL;
  int ret = 0;

  ret = pem_2_RSA(&rsa_pub, true, 0, orp->pubkey_file, orp->privkey_file);
  EXPECT_EQ(ret, 0);
  if (ret < 0)
  {
    test_err(TAG, "Pem convert into RSA pub failed, ret=%d", ret);
    return ret;
  }

  ret = pem_2_RSA(&rsa_pri, false, 0, orp->pubkey_file, orp->privkey_file);
  EXPECT_EQ(ret, 0);
  if (ret < 0)
  {
    test_err(TAG, "Pem convert into RSA pri failed, ret=%d", ret);
    return ret;
  }

  // rsa encrypt or decrypt
  if (tmp_rsa)
  {
    ret =
        RSA_public_encrypt(orp->src_data_len, (uint8_t *)orp->src_data,
                           orp->out_ct, rsa_pub, orp->padMode);
  }
  else
  {
    ret = RSA_private_decrypt(
        orp->key_len, orp->out_ct, orp->out_pt, rsa_pri, orp->padMode);
  }

  if (ret < 0)
  {
    test_err(TAG, "RSA 3rd encrypt or decrypt failed");
    ERR_print_errors_fp(stderr);
    return ret;
  }

  if (rsa_pub != NULL)
    RSA_free(rsa_pub);
  if (rsa_pri != NULL)
    RSA_free(rsa_pri);

  return ret;
}

/*
 * @brief Using hobot algorithms for RSA enc/dev.
 * @param void *arg
 * @param [in] bool tmp
 * @return >0 success,otherwise -1 fail
 */
int hobot_rsa_enc_dec(void *arg, bool tmp_rsa)
{
  RsaParams *orp = (RsaParams *)arg;
  int ret = 0;
  RSA *rsa_pub = NULL;
  RSA *rsa_pri = NULL;
  key_serial_t keyid = -1;

  ret = pem_2_RSA(&rsa_pub, true, orp->keyid_pub, 
                  orp->pubkey_file, orp->privkey_file);
  EXPECT_EQ(ret, 0);
  if (ret < 0)
  {
    test_err(TAG, "Pem convert into RSA pub failed, ret=%d", ret);
    return ret;
  }

  ret = pem_2_RSA(&rsa_pri, false, orp->keyid_priv, 
                  orp->pubkey_file, orp->privkey_file);
  EXPECT_EQ(ret, 0);
  if (ret < 0)
  {
    test_err(TAG, "Pem convert into RSA pri failed, ret=%d", ret);
    return ret;
  }

  // rsa encrypt or decrypt
  if (tmp_rsa)
  {
    ret = RSA_public_encrypt(orp->src_data_len, (uint8_t *)orp->src_data,
                             orp->out_ct, rsa_pub, orp->padMode);
  }
  else
  {
    ret = RSA_private_decrypt(orp->key_len, orp->out_ct, orp->out_pt,
                              rsa_pri, orp->padMode);
  }

  if (ret < 0)
  {
    test_err(TAG, "RSA hobot encrypt or decrypt failed");
    ERR_print_errors_fp(stderr);
    return ret;
  }

  if (keyid >= 0)
    hb_st_key_invalidate(keyid);

  if (rsa_pub != NULL)
    RSA_free(rsa_pub);
  if (rsa_pri != NULL)
    RSA_free(rsa_pri);
  return ret;
}

/*
 * @brief sm2 encrypt.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise -1 fail
 */
static int test_sm2_encrypt(EVP_PKEY *pkey, ENGINE *e,
                      const unsigned char *plain_text, size_t plain_text_len,
                      unsigned char *cipher_text, size_t *cipher_text_len)
{
  int ret = 0;
  EVP_PKEY_CTX *ctx = NULL;

  ret = EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "Encrypt EVP_PKEY_set_alias_type fail %d", ret);
    return -1;
  }

  ctx = EVP_PKEY_CTX_new(pkey, e);
  EXPECT_NE(nullptr, ctx);
  if (!ctx)
  {
    test_err(TAG, "Encrypt EVP_PKEY_CTX_new fail %d", ret);
    EVP_PKEY_CTX_free(ctx);
    return -1;
  }
  ret = EVP_PKEY_encrypt_init(ctx);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "Encrypt pkey encrypt init fail %d", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_encrypt(ctx, cipher_text, cipher_text_len,
                         plain_text, plain_text_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "pkey encrypt fail %d", ret);
    ret = -1;
    goto err;
  }

err:
  EVP_PKEY_CTX_free(ctx);
  return ret;
}

/*
 * @brief sm2 decrypt.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise -1 fail
 */
static int test_sm2_decrypt(EVP_PKEY *pkey, ENGINE *e,
                    const unsigned char *cipher_text, size_t cipher_text_len,
                    unsigned char *plain_text, size_t *plain_text_len)
{
  int ret = 0;
  EVP_PKEY_CTX *ctx = NULL;

  ret = EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "Encrypt EVP_PKEY_set_alias_type fail %d", ret);
    return -1;
  }

  ctx = EVP_PKEY_CTX_new(pkey, e);
  EXPECT_NE(nullptr, ctx);
  if (!ctx)
  {
    test_err(TAG, "Decrypt EVP_PKEY_CTX_new fail %d", ret);
    EVP_PKEY_CTX_free(ctx);
    return -1;
  }

  ret = EVP_PKEY_decrypt_init(ctx);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "pkey decrypt init fail %d", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_decrypt(ctx, plain_text, plain_text_len,
                         cipher_text, cipher_text_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "pkey decrypt fail %d", ret);
    ret = -1;
    goto err;
  }

err:
  EVP_PKEY_CTX_free(ctx);
  return ret;
}

/*
 * @brief sm2 hobot encrypt hobot decrypt.
 * @param [in] ENGINE *e
 * @param [in] uint8_t *plain_text
 * @param [in] size_t plain_text_len
 * @return 0 success,otherwise <0 fail
 */
int test_sm2_hobot_enc_dec(ENGINE *e, uint8_t *plain_text,
                           size_t plain_text_len)
{
  int ret = 0;
  EVP_PKEY *pkey = NULL;
  unsigned char *dec_text = NULL;
  unsigned char *enc_text = NULL;
  size_t dec_text_len = 0;
  size_t enc_text_len = 0;
  key_serial_t keyid = -1;
  hb_mem_common_buf_t tmp_buf;
  hb_mem_common_buf_t tmp_buf1;
  char key_char[16] = {0};

  // add
  const char *key_payload = payload_sm2_enc;
  char *key_des = key_desc;
  keyid = hb_st_key_add("secure-key", key_des, key_payload, 
                  strlen(key_payload), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);
  if (keyid < 0)
  {
    test_err(TAG, "sm2 hb_st_key_add fail keyid %ld", keyid);
    return -1;
  }
  snprintf(key_char, 16, "%ld", keyid);
  test_info(TAG, "sm2 keyid %ld", keyid);

  // sm2 hobot encrypt
  if (ENGINE_init(e))
  {
    pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL)
  {
    test_err(TAG, "engine load public key %s fail", key_char);
    return -2;
  }

  ret = test_sm2_encrypt(pkey, e, plain_text, plain_text_len, 
                        NULL, &enc_text_len);
  if (ret != 1)
  {
    test_err(TAG, "sm2 hobot encrypt fail");
    ret = -3;
    goto err;
  }

  EVP_PKEY_free(pkey);
  pkey = NULL;

  tmp_buf = malloc_hbmem(enc_text_len);
  enc_text = (unsigned char *)tmp_buf.virt_addr;
  if (enc_text == NULL)
  {
    test_err(TAG, "malloc enc_text (enc_text_len) %ld fail", enc_text_len);
    ret = -4;
    goto err;
  }

  if (ENGINE_init(e))
  {
    pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }

  if (pkey == NULL)
  {
    test_err(TAG, "engine load public key %s fail", key_char);
    return -5;
  }

  ret = test_sm2_encrypt(pkey, e, plain_text, plain_text_len, 
                        enc_text, &enc_text_len);
  if (ret != 1)
  {
    test_err(TAG, "sm2 hobot encrypt fail");
    ret = -6;
    goto err;
  }

  EVP_PKEY_free(pkey);
  pkey = NULL;

  // sm2 hobot decrypt
  if (ENGINE_init(e))
  {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL)
  {
    test_err(TAG, "engine load private key %s fail", key_char);
    return -7;
  }

  ret = test_sm2_decrypt(pkey, e, enc_text, enc_text_len,NULL, &dec_text_len);
  if (ret != 1)
  {
    test_err(TAG, "sm2 hobot decrypt fail");
    ret = -8;
    goto err;
  }

  EVP_PKEY_free(pkey);
  pkey = NULL;

  tmp_buf1 = malloc_hbmem(dec_text_len);
  dec_text = (unsigned char *)tmp_buf1.virt_addr;
  if (dec_text == NULL)
  {
    test_err(TAG, "malloc dec_text(plain_text) %ld fail", dec_text_len);
    ret = -9;
    goto err;
  }

  if (ENGINE_init(e))
  {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL)
  {
    test_err(TAG, "engine load private key %s fail", key_char);
    return -10;
  }

  ret = test_sm2_decrypt(pkey, e, enc_text, enc_text_len, 
                        dec_text, &dec_text_len);
  if (ret != 1)
  {
    test_err(TAG, "sm2 hobot decrypt fail");
    ret = -11;
    goto err;
  }

  // compare the decrypted data with the original data
  ret = memcmp(plain_text, dec_text, plain_text_len);
  EXPECT_EQ(ret, 0);
  if ((plain_text_len != dec_text_len) || (ret != 0))
  {
    test_err(TAG, "sm2 plain text check fail");
    ret = -12;
    goto err;
  }

err:

  /* 注销密钥 */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);

  if (enc_text)
  {
    free_hbmem(tmp_buf);
  }
  if (dec_text)
  {
    free_hbmem(tmp_buf1);
  }
  if (pkey != NULL)
  {
    EVP_PKEY_free(pkey);
  }

  return ret;
}

/*
 * @brief sm2 3rd encrypt hobot decrypt.
 * @param [in] ENGINE *e
 * @param [in] uint8_t *plain_text
 * @param [in] size_t plain_text_len
 * @return 0 success,otherwise <0 fail
 */
int test_sm2_3rd_enc_hobot_dec(ENGINE *e, uint8_t *plain_text,
                               size_t plain_text_len)
{
  int ret = 0;
  EVP_PKEY *pkey = NULL;
  EVP_PKEY *openssl_pkey = NULL;
  hb_mem_common_buf_t tmp_buf;
  hb_mem_common_buf_t tmp_buf1;
  unsigned char *dec_text = NULL;
  unsigned char *enc_text = NULL;
  size_t dec_text_len = 0;
  size_t enc_text_len = 0;
  key_serial_t pub_keyid = -1;
  int key_buffer_len;
  char key_char[16] = {0};
  char *key_buffer = NULL;

  // 生成pubkey pem和privkey pem
  ret = openssl_generate_ec_pkey_key(EVP_PKEY_SM2, &openssl_pkey);
  EXPECT_GT(ret, 0);

  enc_text_len = plain_text_len + 120;
  tmp_buf = malloc_hbmem(enc_text_len);
  enc_text = (uint8_t *)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, enc_text);
  if (enc_text == NULL)
  {
    test_err(TAG, "sm2 malloc enc_text fail");
    ret = -1;
    goto err;
  }

  // 加密
  ret = test_sm2_encrypt(openssl_pkey, NULL, plain_text, plain_text_len, 
                        enc_text, &enc_text_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "sm2 3rd encrypt fail");
    ret = -2;
    goto err;
  }

  // 将pem 导入 tee
  key_buffer = create_key_to_pem(openssl_pkey, &key_buffer_len, false);
  EXPECT_NE(key_buffer, nullptr);

  pub_keyid = import_key_4_skcipher(TEE_TYPE_SM2_PKE_KEYPAIR,
                                    (uint8_t *)key_buffer,  key_buffer_len);
  EXPECT_GE(pub_keyid, 0);
  if (pub_keyid < 0)
  {
    test_err(TAG, "import sm2 key to tee fail");
    return -1;
  }
  snprintf(key_char, 16, "%ld", pub_keyid);

  // sm2 hobot decrypt
  if (ENGINE_init(e))
  {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL)
  {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "engine load private key fail");
    ret = -6;
    goto err;
  }

  dec_text_len = plain_text_len;
  tmp_buf1 = malloc_hbmem(dec_text_len);
  dec_text = (uint8_t *)tmp_buf1.virt_addr;
  EXPECT_NE(nullptr, dec_text);
  if (dec_text == NULL)
  {
    test_err(TAG, "malloc dec_text fail");
    ret = -7;
    goto err;
  }

  ret = test_sm2_decrypt(pkey, e, enc_text, enc_text_len, 
                        dec_text, &dec_text_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "sm2 hobot decrypt fail");
    ret = -8;
    goto err;
  }

  // compare the decrypted data with the original data
  ret = memcmp(plain_text, dec_text, plain_text_len);
  EXPECT_EQ(ret, 0);
  if ((plain_text_len != dec_text_len) || (ret != 0))
  {
    test_err(TAG, "sm2 plain text check fail");
    ret = -9;
    goto err;
  }

err:

  /* 注销密钥 */
  if (pub_keyid >= 0)
    hb_st_key_invalidate(pub_keyid);

  if (enc_text)
  {
    free_hbmem(tmp_buf);
  }
  if (dec_text)
  {
    free_hbmem(tmp_buf1);
  }
  if (openssl_pkey != NULL)
  {
    EVP_PKEY_free(openssl_pkey);
  }
  if (pkey != NULL)
  {
    EVP_PKEY_free(pkey);
  }
  return ret;
}
