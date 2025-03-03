/**
 * Copyright 2023 <Copyright hobot>
 * @brief openssl interface to implement ecdh、x25519、x448 algorithm
 * @date 20/12/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <openssl/engine.h>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/objects.h>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <stdio.h>
#include <string.h>
#include <gtest/gtest.h>

#include "com_crypto.h"
#include "hb_crypto.h"
#include "hb_key_manager.h"
#ifdef TAG
#undef TAG
#endif

#define TAG "CommKpp"
#define HSM_KEY_TYPE_HMAC 37
#define TEE_ALG_SHA256 0x50000004

static int openssl_pbkdf2(char *password, int password_len, uint8_t *key)
{
  int result;
  const unsigned char *salt = (const unsigned char *)"my_salt";
  const EVP_MD *digest = EVP_sha256(); // 使用 SHA-256 哈希函数
  // 进行 PBKDF2 密钥派生
  result = PKCS5_PBKDF2_HMAC(password, strlen(password), salt, 
                             strlen((const char *)salt), 1, digest, 32, key);
  // 检查是否派生成功
  if (result != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "PBKDF2 密钥派生失败");
    return -1;
  }
  return result;
}

static int hsm_pbkdf2(key_serial_t password_id, key_serial_t *key_id)
{
  key_serial_t kdf_key;
  const unsigned char *salt = (const unsigned char *)"my_salt";
  hb_key_desc desc = {0};
  hb_key_derive_req *p_req = NULL;

  desc.magic = HB_KM_HEAD_MAGIC;
  p_req = &desc.srv.derive_req;
  p_req->kdf_type = HB_KDF_ALGO_PBKDF2HMAC;
  p_req->Sch.pbkdf_scheme.src_key_id = password_id;
  p_req->Sch.pbkdf_scheme.hash_algo = TEE_ALG_SHA256;
  p_req->Sch.pbkdf_scheme.dst_key_type = HSM_KEY_TYPE_HMAC;
  p_req->Sch.pbkdf_scheme.dst_key_bytes = 32;
  p_req->Sch.pbkdf_scheme.iterations = 1;
  // HSM 进行 PBKDF2 密钥派生
  kdf_key = hb_km_key_derive(&desc, sizeof(hb_key_desc), 
                            (void *)salt, strlen((const char *)salt));
  if (kdf_key < 0) {
    test_err(TAG, "hsm pbkdf2 failed");
    return -1;
  }
  *key_id = kdf_key;
  return 0;
}

/*
* @Compare with hsm.
*/
static int test_share_secret_compare(ENGINE *e, key_serial_t hsm_sc_keyid1, 
                               key_serial_t hsm_sc_keyid2, 
                               char *openssl_sc, int openssl_sc_len)
{
  int ret;
  uint8_t openssl_key[32] = {0};
  key_serial_t hsm_kdf_keyid1 = -1;
  key_serial_t hsm_kdf_keyid2 = -1;
  char *msg = (char *)"abc";
  unsigned char  hmac[32] = {0};
  unsigned int  hmac_len = 0;
  ret = hsm_pbkdf2(hsm_sc_keyid1, &hsm_kdf_keyid1);
  if (ret) {
    test_err(TAG, "hsm pbkdf2 key1 failed");
    return -1;
  }
  
  hmac_len = 0;
  ret = test_hmac_oneshot(EVP_sha256(), e, (uint8_t *)&hsm_kdf_keyid1, 
       (uint8_t *)msg, strlen(msg), hmac, &hmac_len);
  if (ret) {
    test_err(TAG, "hsm key1 hmac fail");
    ret = -1;
    goto exit;
  }
  if (hsm_sc_keyid2) {
    ret = hsm_pbkdf2(hsm_sc_keyid2, &hsm_kdf_keyid2);
    if (ret) {
      test_err(TAG, "hsm pbkdf2 key2 failed");
      ret = -1;
      goto exit;
    }
    ret = test_hmac_oneshot(EVP_sha256(), e, (uint8_t *)&hsm_kdf_keyid2, 
         (uint8_t *)msg, strlen(msg), hmac, &hmac_len);
    if (ret) {
      test_err(TAG, "hsm key2 hmac fail");
      ret = -1;
      goto exit;
    }
  } else if (openssl_sc) {
    ret = openssl_pbkdf2(openssl_sc, openssl_sc_len, openssl_key);
    if (ret) {
      test_err(TAG, "openssl pbkdf2 failed");
      ret = -1;
      goto exit;
    }
  
    ret = test_hmac_oneshot(EVP_sha256(), NULL, openssl_key, 
           (uint8_t *)msg, strlen(msg), hmac, &hmac_len);
    if (ret) {
      test_err(TAG, "openssl hmac fail");
      ret = -1;
      goto exit;
    }
  } 

exit:
  if (hsm_kdf_keyid1 >= 0)
    hb_st_key_invalidate(hsm_kdf_keyid1);
  if (hsm_kdf_keyid2 >= 0)
    hb_st_key_invalidate(hsm_kdf_keyid2);
  return ret;
}


/*
 * @brief ecx derive key.
 * @param [in] ENGINE *e
 * @param [in] EVP_PKEY *local_pkey
 * @param [in] EVP_PKEY *peer_pkey
 * @param [in] unsigned char *outbuf
 * @param [in] size_t *outlen
 * @return 0 success ,otherwise -1 fail
 */
static int test_pkey_ecx_derive(ENGINE *e, EVP_PKEY *local_pkey, 
                EVP_PKEY *peer_pkey,unsigned char *outbuf, size_t *outlen) {
  EVP_PKEY_CTX *pkey_ctx = NULL;
  int ret = 0;

  pkey_ctx = EVP_PKEY_CTX_new(local_pkey, e);
  EXPECT_NE(nullptr, pkey_ctx);
  if (pkey_ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_PKEY_CTX_new fail ");
    return -1;
  }

  if (EVP_PKEY_derive_init(pkey_ctx) != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "ecx derive init ");
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_derive_set_peer(pkey_ctx, peer_pkey) != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "secx derive set peer ");
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_derive(pkey_ctx, outbuf, outlen) != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "ecx derive ");
    ret = -1;
    goto err;
  }
  ret = 0;

err:
  if (pkey_ctx != NULL) {
    EVP_PKEY_CTX_free(pkey_ctx);
    pkey_ctx = NULL;
  }

  return ret;
}

/*
 * @brief test ecx keyexchange 3rd and hobot.
 * @param [in] ENGINE *e
 * @param [in] int nid
 * @return 0 success ,otherwise <0 fail
 */
int test_ecx_derive_gen(ENGINE *e, int nid, int keylen) {
  int ret = 0;
  key_serial_t local_keyid = -1;
  key_serial_t peer_keyid = -1;
  EVP_PKEY *local_pkey = NULL;
  EVP_PKEY *peer_pkey = NULL;
  char key_char[16] = {0};
  char key_des1[16];
  char key_des2[16];
  key_serial_t derived_key1 = -1;
  key_serial_t derived_key2 = -1;
  size_t len1 = keylen;
  size_t len2 = keylen;
  const char *key_payload = payload_x2559;

  if (nid == EVP_PKEY_X25519) {
    key_payload = payload_x2559;
  } else if (nid == EVP_PKEY_X448) {
    key_payload = payload_x448;
  } else if (key_type == 3) {
    key_payload = payload_ecies_256;
  } else if (key_type == 4) {
    key_payload = payload_ecies_384;
  } else if (key_type == 5) {
    key_payload = payload_ecies_521;
  } 
  // 派生 local_keyid
  EXPECT_EQ(hb_get_hwrng(key_des1, 16), 0);
  local_keyid = hb_st_key_add("secure-key", key_des1, key_payload,
                              strlen(key_payload), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(local_keyid, 0);
  if (local_keyid < 0) {
    test_err(TAG, "ecx hb_st_key_add key fail");
    ret = -1;
    goto err;
  }

  snprintf(key_char, 16, "%ld", local_keyid);
  if (ENGINE_init(e)) {
    local_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (local_pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -2;
    goto err;
  }
  // 派生 peer_keyid
  EXPECT_EQ(hb_get_hwrng(key_des2, 16), 0);
  peer_keyid = hb_st_key_add("secure-key", key_des2, key_payload,
                             strlen(key_payload), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(peer_keyid, 0);
  if (peer_keyid < 0) {
    test_err(TAG, "ecx hb_st_key_add key fail");
    ret = -1;
    goto err;
  }

  snprintf(key_char, 16, "%ld", peer_keyid);
  if (ENGINE_init(e)) {
    peer_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (peer_pkey == NULL) {
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -2;
    goto err;
  }
  // 做ecx的共享密钥加密
  len1 = sizeof(derived_key1);
  ret = test_pkey_ecx_derive(e, local_pkey, peer_pkey,
                             (unsigned char *)&derived_key1, &len1);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "ecx derive key fail");
    ret = -3;
    goto err;
  }

  EVP_PKEY_free(local_pkey);
  local_pkey = NULL;
  EVP_PKEY_free(peer_pkey);
  peer_pkey = NULL;

  snprintf(key_char, 16, "%ld", peer_keyid);
  if (ENGINE_init(e)) {
    local_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (local_pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -2;
    goto err;
  }
  snprintf(key_char, 16, "%ld", local_keyid);
  if (ENGINE_init(e)) {
    peer_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (peer_pkey == NULL) {
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -2;
    goto err;
  }
  // hobot 做ecx的共享密钥加密
  len2 = sizeof(derived_key2);
  ret = test_pkey_ecx_derive(e, peer_pkey, local_pkey,
                             (unsigned char *)&derived_key2, &len2);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "ecx derive key fail");
    ret = -3;
    goto err;
  }

  //比较两次密钥
  ret = test_share_secret_compare(e, derived_key1, derived_key2, NULL, 0);
  EXPECT_EQ(ret, 0);

err:
  /* 注销密钥 */
  if (local_keyid >= 0)
    hb_st_key_invalidate(local_keyid);
  if (peer_keyid >= 0)
    hb_st_key_invalidate(peer_keyid);
  if (derived_key1 >= 0)
    hb_st_key_invalidate(derived_key1);
  if (derived_key2 >= 0)
    hb_st_key_invalidate(derived_key2);

  if (local_pkey != NULL) {
    EVP_PKEY_free(local_pkey);
  }
  if (peer_pkey != NULL) {
    EVP_PKEY_free(peer_pkey);
  }

  return ret;
}

static key_serial_t sm9_generate_tmp_key(key_serial_t masterkey_id,
                        uint8_t *id, uint32_t id_len, const char *key_desc)
{
  key_serial_t eph_keyid;
  char sm9_kep_tmp_key_payload[100];

  memset(sm9_kep_tmp_key_payload, 0, sizeof(sm9_kep_tmp_key_payload));
  snprintf(sm9_kep_tmp_key_payload, 100, "%s%s0x%lx%s0x%lx%s0x%x", 
          "new 256 keytype=0xA100004d"," masterkeyid=", masterkey_id, 
          " idaddr=", (int64_t)&id[0], " idsize=", id_len);
  sm9_kep_tmp_key_payload[99] = '\0';

  eph_keyid = hb_st_key_add("secure-key", key_desc, sm9_kep_tmp_key_payload, 
              strlen(sm9_kep_tmp_key_payload), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(eph_keyid, 0);

  return eph_keyid;
}

/*
 * @brief test sm9 keyexchange hobot.
 * @param [in] uint8_t *id1
 * @param [in] size_t id1_len
 * @param [in] uint8_t *id2
 * @param [in] size_t id2_len
 * @return 0 success ,otherwise <0 fail
 */
int test_sm9_keyexchange(uint8_t *id1, size_t id1_len, 
                        uint8_t *id2, size_t id2_len, ENGINE *e)
{
  int ret = 0;
  struct hb_crypto_st context;
  hb_sm9_config sm9_kpp_config = {0, };
  sm9_kep_param sm9_params = {0, };
  key_serial_t keyid;
  key_serial_t own_eph_keyid = -1;
  key_serial_t peer_eph_keyid = -1;
  key_serial_t eph_keyid1 = -1;
  key_serial_t eph_keyid2 = -1;
  key_serial_t   derived_key1 = -1;
  key_serial_t   derived_key2 = -1;
  const char *key_payload = payload_sm9_kpp;
  uint32_t out_len1 = 32;
  uint32_t out_len2 = 32;

  keyid = hb_st_key_add("secure-key", "key_desc1", key_payload, 
                        strlen(key_payload), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);
  if (keyid < 0) {
    test_err(TAG, "sm9 hb_st_key_add fail");
    ret = -1;
    goto err;
  }

  eph_keyid1 = sm9_generate_tmp_key(keyid, id2, id2_len, "key_desc2");
  EXPECT_GE(eph_keyid1, 0);
  eph_keyid2 = sm9_generate_tmp_key(keyid, id1, id1_len, "key_desc3");
  EXPECT_GE(eph_keyid2, 0);
  if (eph_keyid1 < 0 || eph_keyid2 < 0) {
    test_err(TAG, "sm9 hb_st_key_add fail");
    ret = -1;
    goto err;
  }

  /* initiator */
  memset(&sm9_kpp_config, 0, sizeof(sm9_kpp_config));
  sm9_kpp_config.algo = TA_ALGO_SM9_KEP;
  sm9_kpp_config.mode = EN_MODE_DERIVE;
  sm9_kpp_config.master_key = (uint8_t *)&keyid;
  sm9_kpp_config.master_keylen = sizeof(keyid);
  sm9_kpp_config.id = id1;
  sm9_kpp_config.id_len = id1_len;
  ret = hb_crypto_sm9_init(&context, &sm9_kpp_config);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 init fail");
    goto err;
  }

  own_eph_keyid = eph_keyid1;
  peer_eph_keyid = eph_keyid2;

  sm9_params.role = SM9_INITIATOR;
  sm9_params.peer_id = id2;
  sm9_params.peer_idlen = id2_len;
  sm9_params.own_eph_key = (uint8_t *)&own_eph_keyid;
  sm9_params.own_eph_keylen = sizeof(own_eph_keyid);
  sm9_params.peer_eph_key = (uint8_t *)&peer_eph_keyid;
  sm9_params.peer_eph_keylen = sizeof(peer_eph_keyid);
  ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, 
                                (unsigned char *)&derived_key1, &out_len1);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 hb_crypto_sm9_keyexchange fail");
    goto err;
  }
  hb_crypto_sm9_destroy(&context);

  /* responder */
  memset(&sm9_kpp_config, 0, sizeof(sm9_kpp_config));
  sm9_kpp_config.algo = TA_ALGO_SM9_KEP;
  sm9_kpp_config.mode = EN_MODE_DERIVE;
  sm9_kpp_config.master_key = (uint8_t *)&keyid;
  sm9_kpp_config.master_keylen = sizeof(keyid);
  sm9_kpp_config.id = id2;
  sm9_kpp_config.id_len = id2_len;  
  ret = hb_crypto_sm9_init(&context, &sm9_kpp_config);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 hb_crypto_sm9_init fail");
    goto err;
  }

  own_eph_keyid = eph_keyid2;
  peer_eph_keyid = eph_keyid1;

  sm9_params.role = SM9_RESPONDER;
  sm9_params.peer_id = id1;
  sm9_params.peer_idlen = id1_len;
  sm9_params.own_eph_key = (uint8_t *)&own_eph_keyid;
  sm9_params.own_eph_keylen = sizeof(own_eph_keyid);
  sm9_params.peer_eph_key = (uint8_t *)&peer_eph_keyid;
  sm9_params.peer_eph_keylen = sizeof(peer_eph_keyid);
  ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, 
                                (unsigned char *)&derived_key2, &out_len2);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "sm9 hb_crypto_sm9_keyexchange fail");
    goto err;
  }

  hb_crypto_sm9_destroy(&context);
  //比较两次密钥
  ret = test_share_secret_compare(e, derived_key1, derived_key2, NULL, 0);
  EXPECT_EQ(ret, 0);

err:
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);
  
  if (eph_keyid1 >= 0)
    hb_st_key_invalidate(eph_keyid1);
  
  if (eph_keyid2 >= 0)
    hb_st_key_invalidate(eph_keyid2);
  
  if (derived_key1 >= 0)
    hb_st_key_invalidate(derived_key1);
  
  if (derived_key2 >= 0)
    hb_st_key_invalidate(derived_key2);

  return ret;
}

/*
 * @brief sm2 derive key.
 * @param [in] ENGINE *e
 * @param [in] EVP_PKEY *local_pkey
 * @param [in] EVP_PKEY *peer_pkey
 * @param [in] unsigned char *outbuf
 * @param [in] size_t *outlen
 * @return 0 success ,otherwise -1 fail
 */
static int test_pkey_sm2_derive(ENGINE *e, EVP_PKEY *local_pkey, 
            EVP_PKEY *peer_pkey, 
            key_serial_t local_eph_key, key_serial_t peer_eph_key, int role,
            unsigned char *initiator_id, size_t initiator_id_len, 
            unsigned char *responder_id, size_t responder_id_len,
            unsigned char *outbuf, size_t *outlen)
{
  EVP_PKEY_CTX *pkey_ctx = NULL;
  int ret = 0;

  pkey_ctx = EVP_PKEY_CTX_new(local_pkey, e);
  EXPECT_NE(nullptr, pkey_ctx);
  if (pkey_ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_PKEY_CTX_new fail");
    return -1;
  }
  
    /* 设置SM2参数 */
  ret = EVP_PKEY_CTX_set_sm2_derive_role(pkey_ctx, role);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 set role fail");
    ret = -1;
    goto err;
  }
  ret =  EVP_PKEY_CTX_set_sm2_derive_own_eph_keyid(pkey_ctx, 
                        &local_eph_key, sizeof(local_eph_key));
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 set own eph key fail");
    ret = -1;
    goto err;
  }
  ret = EVP_PKEY_CTX_set_sm2_derive_peer_eph_keyid(pkey_ctx, 
                        &peer_eph_key, sizeof(peer_eph_key));
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 set peer eph key fail");
    ret = -1;
    goto err;
  }
  ret = EVP_PKEY_CTX_set_sm2_derive_initiator_id(pkey_ctx, 
                          initiator_id, initiator_id_len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 set initiator id  fail");
    ret = -1;
    goto err;
  }
  ret = EVP_PKEY_CTX_set_sm2_derive_responder_id(pkey_ctx, 
                            responder_id, responder_id_len);
    if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 set responder id  fail");
    ret = -1;
    goto err;
    }
  ret = EVP_PKEY_derive_init(pkey_ctx);
    if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 derive init fail");
    ret = -1;
    goto err;
  }
  ret = EVP_PKEY_derive_set_peer(pkey_ctx, peer_pkey);
    if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 derive set peer fail");
    ret = -1;
    goto err;
  }
  ret = EVP_PKEY_derive(pkey_ctx, outbuf, outlen);
    if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 feribe fail");
    ret = -1;
    goto err;
  }
  ret = 0;

err:
  if (pkey_ctx != NULL) {
      EVP_PKEY_CTX_free(pkey_ctx);
      pkey_ctx = NULL;
  }
  return ret;
}

/*
 * @brief test sm2 derive hobot.
 * @param [in] ENGINE *e
 * @param [in] int keylen
 * @return 0 success ,otherwise <0 fail
 */
int test_sm2_derive_gen(ENGINE *e, unsigned char *initiator_id, 
                      int initiator_id_len, unsigned char *responder_id, 
                      int responder_id_len,int keylen)
{
  int ret = 0;
  int role = 0;
  key_serial_t local_eph_key = -1;
  key_serial_t peer_eph_key = -1;
  key_serial_t local_keyid = -1;
  key_serial_t peer_keyid = -1;
  EVP_PKEY *local_pkey = NULL;
  EVP_PKEY *peer_pkey = NULL;
  char key_char[16] = {0};
  key_serial_t derived_key1 = -1;
  key_serial_t derived_key2 = -1;
  size_t len1;
  size_t len2;
  const char *key_payload = payload_sm2_kpp;

  local_keyid = hb_st_key_add("secure-key", "key_des1", key_payload, 
                            strlen(key_payload),KEY_SPEC_USER_KEYRING);
  EXPECT_GE(local_keyid, 0);
  if (local_keyid < 0) {
    test_err(TAG, "sm2 generate local key fail");
    ret = -1;
    goto err;
  }
  snprintf(key_char, 16, "%ld", local_keyid);
  if (ENGINE_init(e)) {
    local_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (local_pkey == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 engine load private key fail");
    ret = -2;
    goto err;
  }

  peer_keyid = hb_st_key_add("secure-key", "key_des2", key_payload, 
                          strlen(key_payload), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(peer_keyid, 0);
  if (peer_keyid < 0) {
    test_err(TAG, "sm2 generate peer key fail");
    ret = -1;
    goto err;
  }
  snprintf(key_char, 16, "%ld", peer_keyid);
  if (ENGINE_init(e)) {
    peer_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (peer_pkey == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 load public key fail");
    ret = -2;
    goto err;
  }

  local_eph_key = hb_st_key_add("secure-key", "key_des3", key_payload, 
                                    strlen(key_payload),KEY_SPEC_USER_KEYRING);
  EXPECT_GE(local_eph_key, 0);
  if (local_eph_key < 0) {
    test_err(TAG, "sm2 generate local_eph key fail");
    return -1;
  }

  peer_eph_key = hb_st_key_add("secure-key", "key_des4", key_payload, 
                                    strlen(key_payload),KEY_SPEC_USER_KEYRING);
  EXPECT_GE(peer_eph_key, 0);
  if (peer_eph_key < 0) {
    test_err(TAG, "sm2 generate peer_eph key fail");
    return -1;
  }
  role = SM2_INITIATOR;
  len1 = keylen;
  ret = test_pkey_sm2_derive(e, local_pkey, peer_pkey, local_eph_key, 
          peer_eph_key, role,initiator_id, initiator_id_len, responder_id,
          responder_id_len, (unsigned char *)&derived_key1, &len1);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "sm2 derive key fail");
    ret = -3;
    goto err;
  }
  EVP_PKEY_free(local_pkey);
  local_pkey = NULL;
  EVP_PKEY_free(peer_pkey);
  peer_pkey = NULL;

  snprintf(key_char, 16, "%ld", peer_keyid);
  if (ENGINE_init(e)) {
    local_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (local_pkey == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 local_pkey load private key fail");
    ret = -2;
    goto err;
  }
  snprintf(key_char, 16, "%ld", local_keyid);
  if (ENGINE_init(e)) {
    peer_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (peer_pkey == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2  peer_pkey load public key fail");
    ret = -2;
    goto err;
  }

  role = SM2_RESPONDER;
  len2 = keylen;
  ret = test_pkey_sm2_derive(e, local_pkey, peer_pkey,peer_eph_key, 
          local_eph_key,role,initiator_id, initiator_id_len, responder_id, 
          responder_id_len, (unsigned char *)&derived_key2, &len2);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "sm2 derive key fail");
    ret = -3;
    goto err;
  }

  //比较两次密钥
  ret = test_share_secret_compare(e, derived_key1, derived_key2, NULL, 0);
  EXPECT_EQ(ret, 0);

err:
  /* 注销密钥 */
  if (local_keyid >= 0)
    hb_st_key_invalidate(local_keyid);
  if (peer_keyid >= 0)
    hb_st_key_invalidate(peer_keyid);
  if (local_eph_key >= 0)
    hb_st_key_invalidate(local_eph_key);
  if (peer_eph_key >= 0)
    hb_st_key_invalidate(peer_eph_key);
  if (derived_key1 >= 0)
    hb_st_key_invalidate(derived_key1);
  if (derived_key2 >= 0)
    hb_st_key_invalidate(derived_key2);
  if (local_pkey != NULL) {
    EVP_PKEY_free(local_pkey);
    local_pkey = NULL;
  }
  if (peer_pkey != NULL) {
    EVP_PKEY_free(peer_pkey);
    peer_pkey = NULL;
  }

  return ret;
}
