/**
 * Copyright 2023 <Copyright hobot>
 * @brief openssl interface to implement skcipher algorithm
 * @date 20/12/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <openssl/bio.h>
#include <openssl/conf.h>
#include <openssl/engine.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <gtest/gtest.h>
#include <string.h>
#include "hsm_engine.h"

#include "com_crypto.h"

#ifdef TAG
#undef TAG
#endif
#define TAG "ComSkcipher"

/*
 * @brief aes encrypt.
 * @param [in] const EVP_CIPHER *cipher
 * @param [in] const unsigned char *src_data
 * @param [in] int data_len
 * @param [in] const unsigned char *key
 * @param [in] const unsigned char *iv
 * @return >0 success,otherwise 0 fail
 */
static int aes_encrypt_openssl(ENGINE *e, unsigned char* src_data, 
                               int data_len, const unsigned char* key,
                               const unsigned char* iv, unsigned char* out, 
                               int *out_len, int pad) {
  int len = 0;
  int ret = 0;
  int ciphertext_len;
  unsigned char block[32];
  const EVP_CIPHER* cipher_tmp;
  if (key_type == 2) {
    cipher_tmp = EVP_sm4_xts();
  } else {
    cipher_tmp =  EVP_get_cipherbyname(aes_mode);
  }

  // 初始化CTX
  EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
  EXPECT_NE(nullptr, ctx);
  if (!ctx) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_CIPHER_CTX_new failed");
    return -1;
  }

  // 设置加密算法及key和iv
  ret = EVP_EncryptInit_ex(ctx, cipher_tmp, e, key, iv);
  if (ret != 1) {
    test_err(TAG, "EVP_EncryptInit_ex failed, ret=%d", ret);
    EVP_CIPHER_CTX_free(ctx);
  }

  ret = EVP_CIPHER_CTX_set_padding(ctx, pad);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "skcipher set padding fail");
    EVP_CIPHER_CTX_free(ctx);
  }
  // 进行加密操作
  ret = EVP_EncryptUpdate(ctx, out, &len, src_data, data_len);
  if (ret != 1) {
    test_err(TAG, "EVP_EncryptUpdate failed, ret=%d", ret);
    goto end;
  }
  test_info(TAG, "EVP_EncryptUpdate outlen, %d",len);
  ciphertext_len = len;
  out = out + len;
  len = sizeof(block);
  // 结束加密操作
  ret = EVP_EncryptFinal_ex(ctx, block, &len);
  if (ret != 1) {
    test_err(TAG, "EVP_EncryptFinal_ex failed, ret=%d", ret);
    goto end;
  }

  ciphertext_len += len;
  test_info(TAG, "EVP_EncryptFinal_ex retlen, %d",ciphertext_len);
  // BIO_dump_fp(stdout, (const char*)enc_out, retlen);
  memcpy(out, block, len);
  *out_len = ciphertext_len;

end:
  // 释放CTX
  EVP_CIPHER_CTX_free(ctx);
  return ret;
}

/*
 * @brief aes decrypt.
 * @param [in] const EVP_CIPHER *cipher
 * @param [in] const unsigned char *enc_data
 * @param [in] int data_len
 * @param [in] const unsigned char *key
 * @param [in] const unsigned char *iv
 * @return >0 success,otherwise 0 fail
 */
static int aes_decrypt_openssl(ENGINE *e, const unsigned char* enc_data, 
                               int data_len,const unsigned char* key,
                               const unsigned char* iv, unsigned char* out, 
                               int *out_len, int pad) {
  int len, plaintext_len;
  int ret;
  unsigned char block[32];
  const EVP_CIPHER* cipher_tmp;
  if (key_type == 2) {
    cipher_tmp = EVP_sm4_xts();
  } else {
    cipher_tmp =  EVP_get_cipherbyname(aes_mode);
  }
  
  // 初始化CTX
  EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
  EXPECT_NE(nullptr, ctx);
  if (!ctx) {
    ERR_print_errors_fp(stderr);
    return -1;
  }
  // 设置解密算法及key和iv
  ret = EVP_DecryptInit_ex(ctx, cipher_tmp, e, key, iv);
  if (ret != 1) {
    test_err(TAG, "EVP_DecryptInit_ex failed, ret=%d", ret);
    goto end;
  }

  ret = EVP_CIPHER_CTX_set_padding(ctx, pad);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "skcipher set padding fail");
    goto end;
  }

  // 进行解密操作
  ret = EVP_DecryptUpdate(ctx, out, &len, enc_data, data_len);
  if (ret != 1) {
    test_err(TAG, "EVP_DecryptUpdate failed, ret=%d", ret);
    goto end;
  }
  plaintext_len = len;
  out = out + len;
  len = sizeof(block);
  // 结束解密操作
  ret = EVP_DecryptFinal_ex(ctx, block, &len);
  if (ret != 1) {
    test_err(TAG, "EVP_DecryptFinal_ex failed, ret=%d", ret);
    goto end;
  }
  plaintext_len += len;
  memcpy(out, block, len);
  *out_len = plaintext_len;
end:
  // 释放CTX
  EVP_CIPHER_CTX_free(ctx);
  return ret;
}

/*
 * @brief aes enctry and decrypt.
 * @param [in] bool enc,true:encrypt,false: decrypt
 * @param [in] int type
 * @return >0 success,otherwise =0 fail
 */
int aes_crypto_openssl(void* arg, ENGINE *e, int pad, bool enc) 
{
  AesParams* params = (AesParams*)arg;
  int ret = -1;
  unsigned char *cipher_text = NULL;
  int cipher_len = 0;
  unsigned char *re_plain_text = NULL;
  int re_plain_len = 0;

  cipher_len = params->data_len + 16;
  cipher_text = (unsigned char *)malloc(cipher_len);
  if (enc) { 
    ret = aes_encrypt_openssl(NULL, params->src_data, params->data_len, 
                    params->in, params->iv, cipher_text, &cipher_len, pad);
  } else {
    ret = aes_encrypt_openssl(e, params->src_data, params->data_len, 
                    params->key, params->iv, cipher_text, &cipher_len, pad);
  }
  EXPECT_EQ(ret, 1);

  re_plain_len = params->data_len;
  re_plain_text = (unsigned char *)malloc(cipher_len);
  ret = aes_decrypt_openssl(e, cipher_text, cipher_len, params->key,  
                  params->iv, re_plain_text, &re_plain_len, pad);
  EXPECT_EQ(ret, 1);

  ret = memcmp(re_plain_text, params->src_data, params->data_len);
  EXPECT_EQ(ret, 0);
 
  return ret;
}

int aes_crypto_openssl_armce(void* arg, ENGINE *e, int pad) 
{
  AesParams* params = (AesParams*)arg;
  int ret = -1;
  unsigned char *cipher_text = NULL;
  int cipher_len = 0;

  cipher_len = params->data_len + 16;
  cipher_text = (unsigned char *)malloc(cipher_len);

  ret = aes_encrypt_openssl(e, params->src_data, params->data_len, 
                    params->key, params->iv, cipher_text, &cipher_len, pad);
  params->enc_out = cipher_text;
  return ret;
}

/*
 * @brief gcm/ccm encrypt.
 * @param [in] ENGINE *e
 * @param [in] char *aead_mode
 * @return 1 success,otherwise 0 fail
 */
static int test_aead_encrypt(ENGINE *e, char *aead_mode) {
  int ret = 0;
  uint32_t ciphertext_len;
  int len;
  unsigned char block[16];
  AeadParams aead_p;

  aead_p.ctx = EVP_CIPHER_CTX_new();
  EXPECT_NE(nullptr, aead_p.ctx);
  if (aead_p.ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s cipher new ctx fail", aead_mode);
    ret = -1;
    goto err;
  }

  ret = EVP_EncryptInit_ex(aead_p.ctx, aead_p.cipher, e, NULL, NULL);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s encrypt init fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }

  if (aead_mode == (char *)"ccm") {
    ret = EVP_CIPHER_CTX_ctrl(aead_p.ctx, EVP_CTRL_CCM_SET_IVLEN, 
                              aead_p.iv_len, NULL);
  } else if (aead_mode == (char *)"gcm") {
    ret = EVP_CIPHER_CTX_ctrl(aead_p.ctx, EVP_CTRL_GCM_SET_IVLEN, 
                              aead_p.iv_len,NULL);
  }

  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s EVP_CIPHER_CTX_ctrl ivlen fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }

  if (aead_mode == (char *)"ccm") {
    ret = EVP_CIPHER_CTX_ctrl(aead_p.ctx, EVP_CTRL_CCM_SET_TAG, 
                              aead_p.tag_len,NULL);
  } else if (aead_mode == (char *)"gcm") {
    ret = EVP_CIPHER_CTX_ctrl(aead_p.ctx, EVP_CTRL_GCM_SET_TAG, 
                              aead_p.tag_len,NULL);
  }
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s EVP_CIPHER_CTX_ctrl taglen fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }

  ret = EVP_EncryptInit_ex(aead_p.ctx, NULL, e, aead_p.key, aead_p.iv);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s Encrypt init fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }

  ret = EVP_EncryptUpdate(aead_p.ctx, NULL, &len, NULL, aead_p.src_len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s EVP_EncryptUpdate len fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }

  ret = EVP_EncryptUpdate(aead_p.ctx, NULL, &len, aead_p.aad, aead_p.aad_len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s EVP_EncryptUpdate aad fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }

  if (aead_p.src_len != 0) {
    ret = EVP_EncryptUpdate(aead_p.ctx, aead_p.out, &len, aead_p.src,
                            aead_p.src_len);
    if (ret != 1) {
      ERR_print_errors_fp(stderr);
      test_err(TAG, "%s EVP_EncryptUpdate src_len 0x%x", aead_mode, ret);
      ret = -1;
      goto err;
    }
    ciphertext_len = len;
    aead_p.out = aead_p.out + len;
    test_info(TAG, "%s update src len 0x%x out len 0x%x", aead_mode,
              aead_p.src_len, len);
  }

  len = sizeof(block);
  ret = EVP_EncryptFinal_ex(aead_p.ctx, block, &len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s encrypt final fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }
  test_info(TAG, "%s final out len 0x%x", aead_mode, len);
  ciphertext_len += len;

  // check
  if (aead_p.out_len < ciphertext_len) {
    test_err(TAG, "%s encrypt outlen %d lt ciphertext len %d",
             aead_mode, aead_p.out_len, ciphertext_len);
    ret = -1;
    goto err;
  } else {
    memcpy(aead_p.out, block, len);
    aead_p.out_len = ciphertext_len;
    ret = 0;
  }

  ret = EVP_CIPHER_CTX_ctrl(aead_p.ctx, EVP_CTRL_AEAD_GET_TAG, aead_p.tag_len,
                            aead_p.tag);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s encrypt EVP_CIPHER_CTX_ctrl fail 0x%x", aead_mode, ret);
    ret = -1;
  } else {
    print_hash((char *)"Encrypted out", aead_p.out_len, aead_p.out);
    print_hash((char *)"Encrypted Tag", aead_p.tag_len, aead_p.tag);
    ret = 0;
  }

err:
  EVP_CIPHER_CTX_free(aead_p.ctx);

  return ret;
}

/*
 * @brief gcm/ccm decrypt.
 * @param [in] ENGINE *e
 * @param [in] char *aead_mode
 * @return 1 success,otherwise 0 fail
 */
static int test_aead_decrypt(ENGINE *e, char *aead_mode) {
  int ret = 0;
  int len;
  unsigned char block[16];
  int plaintext_len;
  AeadParams aead_p;

  aead_p.ctx = EVP_CIPHER_CTX_new();
  EXPECT_NE(nullptr, aead_p.ctx);
  if (aead_p.ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s cipher new ctx fail", aead_mode);
    ret = -1;
    goto err;
  }

  ret = EVP_DecryptInit_ex(aead_p.ctx, aead_p.cipher, e, NULL, NULL);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s decrypt init fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }

  ret = EVP_CIPHER_CTX_ctrl(aead_p.ctx, EVP_CTRL_CCM_SET_IVLEN, aead_p.iv_len,
                            NULL);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s decrypt EVP_CIPHER_CTX_ctrl fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }
  ret = EVP_CIPHER_CTX_ctrl(aead_p.ctx, EVP_CTRL_CCM_SET_TAG, aead_p.tag_len,
                            aead_p.tag);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s decrypt taglen fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }
  ret = EVP_DecryptInit_ex(aead_p.ctx, NULL, e, aead_p.key, aead_p.iv);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s init fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }
  ret = EVP_DecryptUpdate(aead_p.ctx, NULL, &len, NULL, aead_p.src_len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s set EVP_DecryptUpdate len fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }
  ret = EVP_DecryptUpdate(aead_p.ctx, NULL, &len, aead_p.aad, aead_p.aad_len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s update aad fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }

  if (aead_p.src_len != 0) {
    ret = EVP_DecryptUpdate(aead_p.ctx, aead_p.out, &len, aead_p.src,
                            aead_p.src_len);
    if (ret != 1) {
      ERR_print_errors_fp(stderr);
      test_err(TAG, "%s update src_len 0x%x", aead_mode, ret);
      ret = -1;
      goto err;
    }
    plaintext_len = len;
    aead_p.out = aead_p.out + len;
    test_info(TAG, "%s update src len 0x%x out len 0x%x", aead_mode,
              aead_p.src_len, len);
  }

  len = sizeof(block);
  ret = EVP_DecryptFinal_ex(aead_p.ctx, block, &len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "%s decrypt final fail 0x%x", aead_mode, ret);
    ret = -1;
    goto err;
  }
  test_info(TAG, "%s final out len 0x%x", aead_mode, len);
  plaintext_len += len;
  // check
  if (aead_p.out_len < (uint32_t)plaintext_len) {
    test_err(TAG, "%s decrypt outlen %d lt plaintext len %d",
             aead_mode, aead_p.out_len, plaintext_len);
    ret = -1;
    goto err;
  } else {
    memcpy(aead_p.out, block, len);
    aead_p.out_len = plaintext_len;
    ret = 0;
  }
  if (ret == 1) {
    print_hash((char *)"Decrypted out", aead_p.out_len, aead_p.out);
    print_hash((char *)"Decrypted Tag", aead_p.tag_len, aead_p.tag);
    ret = 0;
  }
err:
  EVP_CIPHER_CTX_free(aead_p.ctx);

  return ret;
}

/*
 * @brief aead hobot enctry hobot dectry.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise -1 fail
 */
int test_aead_hobot_openssl(ENGINE *e) {
  hb_mem_common_buf_t tmp_buf;
  hb_mem_common_buf_t tmp_buf1;
  int ret = -1;
  uint32_t keytype;
  key_serial_t keyid = -1;
  unsigned char *cipher_text = NULL;
  int cipher_len = 0;
  unsigned char *re_plain_text = NULL;
  uint32_t re_plain_len = 0;
  const char *key_payload = NULL;
  char *key_des = key_desc;
  AeadParams aead_p;
  memset(&aead_p, 0, sizeof(aead_p));

  if ((aead_p.cipher == EVP_aes_128_ccm() && aead_p.key_len != 128) ||
      (aead_p.cipher == EVP_aes_192_ccm() && aead_p.key_len != 192) ||
      (aead_p.cipher == EVP_aes_256_ccm() && aead_p.key_len != 256) ||
      (aead_p.cipher == EVP_sm4_ccm() && aead_p.key_len != 128) || 
      (aead_p.cipher == EVP_aes_128_gcm() && aead_p.key_len != 128) ||
      (aead_p.cipher == EVP_aes_192_gcm() && aead_p.key_len != 192) ||
      (aead_p.cipher == EVP_aes_256_gcm() && aead_p.key_len != 256) ||
      (aead_p.cipher == EVP_sm4_gcm() && aead_p.key_len != 128)) {
    test_err(TAG, " key len error");
    goto err;
  }
  print_hash((char *)"aead aad", aead_p.aad_len, aead_p.aad);

  if (aead_p.cipher == EVP_aes_128_ccm() || 
     aead_p.cipher == EVP_aes_128_gcm()) {
    key_payload = payload_aead_128;
    keytype = TEE_TYPE_AES;
  } else if (aead_p.cipher == EVP_aes_192_ccm() || 
    aead_p.cipher == EVP_aes_192_gcm()) {
    key_payload = payload_aead_192;
    keytype = TEE_TYPE_AES;
  } else if (aead_p.cipher == EVP_aes_256_ccm() || 
    aead_p.cipher == EVP_aes_256_ccm()) {
    key_payload = payload_aead_256;
    keytype = TEE_TYPE_AES;
  } else if (aead_p.cipher == EVP_sm4_ccm() || 
    aead_p.cipher == EVP_sm4_ccm()) {
    key_payload = payload_aead_sm4;
    keytype = TEE_TYPE_SM4;
  } else {
    test_err(TAG, "cipher not found, key_payload is wrong"); 
    goto err;
  }

  keyid =
      hb_st_key_add(NULL, key_des, key_payload, strlen(key_payload), 0);
  EXPECT_GE(keyid, 0);
  aead_p.key = (uint8_t *)&keyid;
  if (keyid < 0) {
    test_err(TAG, "hb_st_key_add type %d len %d fail",keytype,aead_p.key_len);
    goto err;
  }

  //load engine
  ret = load_hsm_engine_dynamic(&e);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "load_hsm_engine_dynamic fail");
    goto err;
  }

  cipher_len = aead_p.src_len;
  tmp_buf = malloc_hbmem(cipher_len);
  cipher_text = (unsigned char *)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, cipher_text);
  if (cipher_text == NULL) {
    test_err(TAG, "malloc cipher_text len %d fail", cipher_len);
    goto err;
  }
  ret = test_aead_encrypt(e, aead_p.aead_mode);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "test_aead_encrypt fail");
    goto err;
  }

  re_plain_len = aead_p.src_len;
  tmp_buf1 = malloc_hbmem(re_plain_len);
  re_plain_text = (unsigned char *)tmp_buf1.virt_addr;
  EXPECT_NE(nullptr, re_plain_text);
  if (re_plain_text == NULL) {
    test_err(TAG, "malloc  re_plain_text len %d fail", re_plain_len);
    goto err;
  }
  ret = test_aead_decrypt(e, aead_p.aead_mode);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "test_aead_decrypt fail");
    goto err;
  }

  if (re_plain_len != aead_p.src_len) {
    test_err(TAG,"decrypt plainlen %d srclen %d",re_plain_len,aead_p.src_len);
    goto err;
  }
  if (memcmp(re_plain_text, aead_p.src, aead_p.src_len)) {
    test_err(TAG, "re_plain_text and src not match");
    goto err;
  }

  free_hsm_engine_dynamic(e);

err:
  /* 注销密钥 */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);

  if (cipher_text) {
    free_hbmem(tmp_buf);
  }
  if (re_plain_text) {
    free_hbmem(tmp_buf1);
  }
  return ret;
}

/*
 * @brief aead third enctry hobot dectry.
 * @param [in] ENGINE *e
 */
int test_aead_3rd_openssl(ENGINE *e) {
  int ret = -1;
  uint32_t keytype;
  key_serial_t keyid = -1;
  unsigned char *cipher_text = NULL;
  uint32_t cipher_len = 0;
  unsigned char *re_plain_text = NULL;
  uint32_t re_plain_len = 0;
  AeadParams aead_p;
  memset(&aead_p, 0, sizeof(aead_p));
  hb_mem_common_buf_t tmp_buf;
  hb_mem_common_buf_t tmp_buf1;

  if (aead_p.cipher == EVP_aes_128_ccm() || 
      aead_p.cipher == EVP_aes_128_gcm() ||
      aead_p.cipher == EVP_aes_192_ccm() || 
      aead_p.cipher == EVP_aes_192_gcm() ||
      aead_p.cipher == EVP_aes_256_ccm() || 
      aead_p.cipher == EVP_aes_256_gcm()) {
    keytype = TEE_TYPE_AES;
  } else if (aead_p.cipher == EVP_sm4_ccm()) {
    keytype = TEE_TYPE_SM4;
  } else {
    test_err(TAG, "unsupport cipher, aead key type None");
    return -2;
  }

  if ((aead_p.cipher == EVP_aes_128_ccm() && (aead_p.key_len != 128)) ||
      (aead_p.cipher == EVP_aes_192_ccm() && (aead_p.key_len != 192)) ||
      (aead_p.cipher == EVP_aes_256_ccm() && (aead_p.key_len != 256)) ||
      (aead_p.cipher == EVP_sm4_ccm() && (aead_p.key_len != 128)) || 
      (aead_p.cipher == EVP_aes_128_gcm() && (aead_p.key_len != 128)) ||
      (aead_p.cipher == EVP_aes_192_gcm() && (aead_p.key_len != 192)) ||
      (aead_p.cipher == EVP_aes_256_gcm() && (aead_p.key_len != 256)) ||
      (aead_p.cipher == EVP_sm4_gcm() && (aead_p.key_len != 128))) {
    test_err(TAG, "aead key len error");
    goto err;
  }

  test_info(TAG, "Encrypt with OpenSSL");
  cipher_len = aead_p.src_len;
  tmp_buf = malloc_hbmem(cipher_len);
  cipher_text = (unsigned char *)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, cipher_text);
  if (cipher_text == NULL) {
    test_err(TAG, "malloc cipher_text len %d fail", cipher_len);
    goto err;
  }
  ret = test_aead_encrypt(NULL, aead_p.aead_mode);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "test_aead_encrypt fail");
    goto err;
  }

  keyid = import_key_4_skcipher(keytype, aead_p.key, aead_p.key_len);
  EXPECT_GE(keyid, 0);
  aead_p.key = (uint8_t *)&keyid;
  if (keyid < 0) {
    test_err(TAG, "import aead type %d len %d fail", keytype, aead_p.key_len);
    goto err;
  }

  //load engine
  ret = load_hsm_engine_dynamic(&e);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "load_hsm_engine_dynamic fail");
    goto err;
  }

  re_plain_len = aead_p.src_len;
  tmp_buf1 = malloc_hbmem(re_plain_len);
  re_plain_text = (unsigned char *)tmp_buf1.virt_addr;
  EXPECT_NE(nullptr, re_plain_text);
  if (re_plain_text == NULL) {
    test_err(TAG, "malloc re_plain_text len %d fail", re_plain_len);
    goto err;
  }
  ret = test_aead_decrypt(e, aead_p.aead_mode);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "test_aead_decrypt fail");
    goto err;
  }

  if (re_plain_len != aead_p.src_len) {
    test_err(TAG,"decrypt plainlen %d srclen %d",re_plain_len,aead_p.src_len);
    goto err;
  }
  if (memcmp(re_plain_text, aead_p.src, aead_p.src_len)) {
    test_err(TAG, "re_plain_text and src not match");
    goto err;
  }

  free_hsm_engine_dynamic(e);

err:
  /* 注销密钥 */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);
  if (cipher_text) {
    free_hbmem(tmp_buf);
  }
  if (re_plain_text) {
    free_hbmem(tmp_buf1);
  }

  return ret;
}
