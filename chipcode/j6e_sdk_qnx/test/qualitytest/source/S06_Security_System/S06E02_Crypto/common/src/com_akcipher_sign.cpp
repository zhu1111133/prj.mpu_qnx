/**
 * Copyright 2023 <Copyright hobot>
 * @brief openssl interface to implement sign rsa、ecdsa、eddsa、sm2 sign
 * algorithm
 * @date 20/12/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <fcntl.h>
#include <gtest/gtest.h>
#include <openssl/ec.h>
#include <openssl/engine.h>
#include <openssl/evp.h>
#include <openssl/ossl_typ.h>
#include <string.h>

#include "com_crypto.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "ComAkcipherSign"

/*
 * @brief get rsa pkey key.
 * @param [in] int nid
 * @param [in] int key_bitlen
 * @param [out] EVP_PKEY *key
 */
int openssl_generate_rsa_pkey_key(int nid, int key_bitlen,
                                         EVP_PKEY **key) {
  EVP_PKEY_CTX *kctx = NULL;
  int ret = 0;

  kctx = EVP_PKEY_CTX_new_id(nid, NULL); /* keygen ctx from NID */
  EXPECT_NE(nullptr, kctx);
  if (kctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "Initial mallocs failed");
    return -1;
  }

  ret = EVP_PKEY_keygen_init(kctx);
  EXPECT_GT(ret, 0);
  if ( ret <= 0) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "keygen_init failed");
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_CTX_set_rsa_keygen_bits(kctx, key_bitlen);
  EXPECT_GT(ret, 0);
  if ( ret <= 0) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "set key bits failed");
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_keygen(kctx, key);
  EXPECT_GT(ret, 0);
  if (ret <= 0) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "keygen key failed");
    ret = -1;
    goto err;
  }

err:
  if (kctx != NULL) {
    EVP_PKEY_CTX_free(kctx);
    kctx = NULL;
  }
  return ret;
}

/*
 * @brief Using hobot algorithms for EDDSA verify.
 * @param [in] int nid
 * @param [in] EVP_PKEY **key
 * @param [out] int
 * @return 0 success,otherwise <0 fail
 */
static int openssl_generate_ecx_pkey_key(EVP_PKEY *key) {
  int ret;
  unsigned char *pub_key_raw = nullptr;
  unsigned char *priv_key_raw;
  size_t pub_key_len, priv_key_len;
  // Get public key
  ret = EVP_PKEY_get_raw_public_key(key, NULL, &pub_key_len);
  if ( ret != 1) {
    test_err(TAG, "Error getting public key length.");
    EVP_PKEY_free(key);
    return -1;
  }

  pub_key_raw = (unsigned char *)malloc(pub_key_len);
  if (pub_key_raw == NULL) {
    test_err(TAG, "Memory allocation error.");
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_get_raw_public_key(key, pub_key_raw, &pub_key_len) != 1) {
    test_err(TAG, "Error getting public key.");
    free(pub_key_raw);
    ret = -1;
    goto err;
  }
  // Get private key
  if (EVP_PKEY_get_raw_private_key(key, NULL, &priv_key_len) != 1) {
    test_err(TAG, "Error getting private key length");
    free(pub_key_raw);
    ret = -1;
    goto err;
  }
  priv_key_raw = (unsigned char *)malloc(priv_key_len);
  if (priv_key_raw == NULL) {
    test_err(TAG, "Memory allocation error.");
    free(pub_key_raw);
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_get_raw_private_key(key, priv_key_raw, &priv_key_len) != 1) {
    test_err(TAG, "Error getting private key.");
    free(pub_key_raw);
    free(priv_key_raw);
    ret = -1;
    goto err;
  }

err:
  free(pub_key_raw);
  free(priv_key_raw);
  // EVP_PKEY_free(key);
  return ret;
}

/*
 * @brief 
 * @param [in] int nid
 * @param [in] EVP_PKEY **key
 * @param [out] int
 * @return 0 success,otherwise <0 fail
 */
int openssl_generate_ec_pkey_key(int nid, EVP_PKEY **key) {
  EVP_PKEY_CTX *kctx = NULL;
  int ret;

  kctx = EVP_PKEY_CTX_new_id(EVP_PKEY_EC, NULL);
  EXPECT_NE(nullptr, kctx);
  if (kctx == NULL) {
    test_err(TAG, "new id %d failed", nid);
    return -1;
  }

  ret = EVP_PKEY_keygen_init(kctx);
  EXPECT_GT(ret, 0);
  if (ret <= 0) {
    test_err(TAG, "key generate init failed");
    EVP_PKEY_CTX_free(kctx);
    kctx = NULL;
    return -1;
  }

  // EVP_PKEY_CTX_set_ec_paramgen_curve_nid
  ret = EVP_PKEY_CTX_set_ec_paramgen_curve_nid(kctx, nid);
  EXPECT_EQ(ret, 1);
  if ( ret != 1) {
    test_err(TAG, "Error setting EC curve,test failed");
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_keygen(kctx, key);
  EXPECT_GT(ret, 0);
  if (ret <= 0) {
    test_err(TAG, "key generate failed");
    ret = -1;
    goto err;
  }

err:
  if (kctx != NULL) {
    EVP_PKEY_CTX_free(kctx);
    kctx = NULL;
  }
  return ret;
}

/*
 * @brief Using third-party open source software algorithms for rsa sign.
 * @param [in]
 * @return 0 success,otherwise <0 fail
 */
int third_party_rsa_sign(void *arg) {
  RsaParams *orp = (RsaParams *)arg;
  RSA *rsa_pri = NULL;
  int ret = 0;

  ret = pem_2_RSA(&rsa_pri, false, 0, pubkey_path, privkey_path);
  EXPECT_EQ(ret, 0);
  if (ret < 0) {
    test_err(TAG, "Get rsa third-party private key failed.");
    goto end1;
  }

  ret = RSA_sign(key_type, (uint8_t *)orp->src_data, orp->src_data_len,
                 orp->signature, (unsigned int *)orp->signature_len, rsa_pri);
  if (ret != 1) {
    test_err(TAG, "Rsa sign third-party failed");
    ret = -1;
    goto end1;
  }
end1:
  if (rsa_pri != NULL)
    RSA_free(rsa_pri);

  return ret;
}

/*
 * @brief Using hobot open source software algorithms for rsa sign.
 * @param [in]
 * @return 0 success,otherwise <0 fail
 */
int hobot_rsa_sign(void *arg) {
  RsaParams *orp = (RsaParams *)arg;
  RSA *rsa_pri = NULL;
  int ret = 0;

  ret = pem_2_RSA(&rsa_pri, false, orp->keyid_priv, pubkey_path, privkey_path);
  EXPECT_EQ(ret, 0);
  if (ret < 0) {
    test_err(TAG, "Get rsa hobot private key failed.");
    goto end1;
  }

  ret = RSA_sign(key_type, (uint8_t *)orp->src_data, orp->src_data_len,
                 orp->signature, (unsigned int *)orp->signature_len, rsa_pri);
  if (ret != 1) {
    test_err(TAG, "Rsa hobot sign failed");
    ret = -1;
    goto end1;
  }

end1:
  if (rsa_pri != NULL)
    RSA_free(rsa_pri);

  return ret;
}

/*
 * @brief Using hobot open source software algorithms for rsa verify.
 * @param [in]
 * @return 0 success,otherwise <0 fail
 */
int hobot_rsa_verify(void *arg) {
  RsaParams *orp = (RsaParams *)arg;
  RSA *rsa_pub = NULL;
  int ret = 0;

  ret = pem_2_RSA(&rsa_pub, true, orp->keyid_pub, pubkey_path, privkey_path);
  EXPECT_EQ(ret, 0);
  if (ret < 0) {
    test_err(TAG, "Get rsa hobot pub key failed.");
    goto end1;
  }

  ret = RSA_verify(key_type, (uint8_t *)orp->src_data, orp->src_data_len,
                   orp->signature, orp->signature_len, rsa_pub);
  if (ret != 1) {
    test_err(TAG, "rsa hobot verify failed.");
    ret = -1;
    goto end1;
  }
end1:
  if (rsa_pub != NULL)
    RSA_free(rsa_pub);
  return ret;
}

/*
 * @brief Using third-party open source software algorithms for ecdsa sign.
 * @param [in]
 * @return 0 success,otherwise <0 fail
 */
int third_party_ecdsa_sign(void *arg) {
  EcdsaParams *orp = (EcdsaParams *)arg;
  int ret = 0;
  EC_KEY *ec_key_pri = NULL;

  ret = pem_2_ECDSA(&ec_key_pri, false, 0, NULL, pubkey_path, privkey_path);
  if (ret < 0) {
    test_err(TAG, "Get ecdsa private key failed.");
    goto end1;
  }

  orp->ecdsa_sig = ECDSA_do_sign(orp->src_data,orp->src_data_len, ec_key_pri);
  if (orp->ecdsa_sig == NULL) {
    test_err(TAG, "Ecdsa sign failed");
    ret = -1;
    goto end1;
  }
end1:
  if (ec_key_pri != NULL)
    EC_KEY_free(ec_key_pri);

  return ret;
}

/*
 * @brief Using third-party open source software algorithms for ecdsa verify.
 * @param [in]
 * @return 0 success,otherwise <0 fail
 */
int third_party_ecdsa_verify(void *arg) {
  EcdsaParams *orp = (EcdsaParams *)arg;
  int ret = 0;
  EC_KEY *ec_key_pub = NULL;
  BIGNUM* keyid_tmp = BN_new();
  if (!keyid_tmp) {
    ret = -1;
    goto end1;
  }
  ret = pem_2_ECDSA(&ec_key_pub, true, orp->keyid_pub, keyid_tmp, 
                    pubkey_path, privkey_path);
  if (ret < 0) {
    test_err(TAG, "Get ecdsa pubkey key failed.");
    goto end1;
  }

  ret = ECDSA_verify(0, orp->src_data, orp->src_data_len, orp->signature,
                    orp->signature_len, ec_key_pub);
  if (ret <= 0) {
    test_err(TAG, "Ecdsa verify failed.");
    ret = -1;
    goto end1;
  }
end1:
  if (ec_key_pub != NULL)
    EC_KEY_free(ec_key_pub);

  return ret;
}

/*
 * @brief Using hobot algorithms for Ecdsa prepare key.
 * @param [in] bool pub
 * @return 0 success,otherwise <0 fail
 */
int hobot_ecdsa_init(void *arg, bool pub) {
  int ret = 0;
  EcdsaParams *oep = (EcdsaParams *)arg;
  oep->keyid = BN_new();
  if (!oep->keyid) {
    test_err(TAG, "Failed to BN New.");
    return -1;
  }

  oep->ec_key = EC_KEY_new_by_curve_name(oep->NID);
  if (oep->ec_key == NULL) {
    test_err(TAG, "Failed to create EC_KEY object.");
  }
  if (pub) {
    if (!BN_set_word(oep->keyid, (BN_ULONG)oep->keyid_pub)) {
      test_err(TAG, "Failed to BN_set_word.");
    }
    // oep->ec_key->pub_key = (EC_POINT *)oep->keyid;
  } else {
    if (!BN_set_word(oep->keyid, (BN_ULONG)oep->keyid_priv)) {
      test_err(TAG, "Failed to BN_set_word.");
    }
    // oep->ec_key->priv_key = oep->keyid;
  }

  oep->eng = ENGINE_by_id("hbpka");
  if (!oep->eng) {
    test_err(TAG, "Load ENGINE hbpka failed.");
    return -1;
  }

  // bind the meth of EC_KEY and engine
  if (!oep->ec_meth) {
    test_err(TAG, "ENGINE EC_KEY_METHOD is empty, test failed.");
    return -1;
  }
  ret = EC_KEY_set_method(oep->ec_key, oep->ec_meth);
  if (ret != 1) {
    test_err(TAG, "Failed to set ECDSA method.");
    return -1;
  }
  return 0;
}

/*
 * @brief Using hobot algorithms for Ecdsa sign.
 * @param [in]
 * @return 0 success,otherwise <0 fail
 */
int hobot_ecdsa_sign(void *arg) {
  int ret = 0;
  EcdsaParams *oep = (EcdsaParams *)arg;

  ret = hobot_ecdsa_init(&oep, false);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "ecdsa sign hobot_ecdsa_init failed.");
    goto end;
  }

  // ecdsa sign
  ret = ECDSA_sign(0, (uint8_t *)oep->src_data, oep->src_data_len, 
              oep->signature,(unsigned int *)oep->signature_len, oep->ec_key);
  if (ret != 1) {
    test_err(TAG, "Failed to ecdsa sign.");
    goto end;
  }

end:
  if (oep->ec_key)
    EC_KEY_free(oep->ec_key);
  if (oep->eng)
    ENGINE_free(oep->eng);
  return ret;
}

/*
 * @brief Using hobot algorithms for Ecdsa verify.
 * @param [in]
 * @return 0 success,otherwise <0 fail
 */
int hobot_ecdsa_verify(void *arg) {
  int ret = 0;
  EcdsaParams *oep = (EcdsaParams *)arg;

  ret = hobot_ecdsa_init(oep, true);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "ecdsa verify hobot_ecdsa_init failed.");
    goto end;
  }
  // ecdsa verify
  ret = ECDSA_verify(0, (uint8_t *)oep->src_data, oep->src_data_len,
                     oep->signature, oep->signature_len, oep->ec_key);
  if (ret != 1) {
    test_err(TAG, "Failed to ecdsa verify.");
  }

end:
  if (oep->ec_key)
    EC_KEY_free(oep->ec_key);
  if (oep->eng)
    ENGINE_free(oep->eng);
  return ret;
}

/*
 * @brief Using hobot algorithms for Eddsa sign.
 * @param [in] ENGINE *e
 * @param [out] int;True:0, others lt 0
 */
static int test_eddsa_sign(EVP_PKEY *pkey, ENGINE *e, int ph_flag,
                  const unsigned char *context, size_t context_len,
                  const unsigned char *message, size_t message_len, 
                  unsigned char *signature, size_t *signature_len, 
                  int openssl_soft) {
  int ret = 0;
  EVP_MD_CTX *md_ctx = NULL;
  EVP_PKEY_CTX *pkey_ctx = NULL;

  md_ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, md_ctx);
  if (md_ctx == NULL) {
    test_err(TAG, "eddsa sign EVP_MD_CTX_new failed");
    return -1;
  }

  pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
  EXPECT_NE(nullptr, pkey_ctx);
  if (pkey_ctx == NULL) {
    test_err(TAG, "eddsa sign EVP_PKEY_CTX_new failed");
    EVP_MD_CTX_free(md_ctx);
    return -2;
  }

  ret = EVP_DigestSignInit(md_ctx, &pkey_ctx, NULL, e, pkey);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "eddsa sign init failed");
    ret = -3;
    goto err;
  }

  if (!openssl_soft) {
    ret = EVP_PKEY_CTX_set_eddsa_ph_flag(pkey_ctx, ph_flag);
    EXPECT_EQ(ret, 1);
    if (ret != 1) {
      test_err(TAG, "eddsa sign set ph failed");
      ret = -4;
      goto err;
    }

    ret = EVP_PKEY_CTX_set_eddsa_context(pkey_ctx, context, context_len);
    EXPECT_EQ(ret, 1);
    if (ret != 1) {
      test_err(TAG, "eddsa sign set context failed");
      ret = -5;
      goto err;
    }
  }
  ret = EVP_DigestSign(md_ctx, signature, signature_len,
                    message,message_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "eddsa sign failed");
    ret = -6;
    goto err;
  }

err:
  EVP_MD_CTX_free(md_ctx);
  return ret;
}

/*
 * @brief Using hobot algorithms for Eddsa verify.
 * @param [in] ENGINE *e
 * @param [out] int;True:0, others lt 0
 */
static int test_eddsa_verify(EVP_PKEY *pkey, ENGINE *e, int ph_flag, 
            const unsigned char *context, size_t context_len,
            const unsigned char *message, size_t message_len, 
            unsigned char *signature, size_t signature_len, int openssl_soft)
{
  int ret = 0;
  EVP_MD_CTX *md_ctx = NULL;
  EVP_PKEY_CTX *pkey_ctx = NULL;

  md_ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, md_ctx);
  if (md_ctx == NULL) {
    test_err(TAG, "eddsa verify EVP_MD_CTX_new failed");
    return -2;
  }

  pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
  if (pkey_ctx == NULL) {
    test_err(TAG, "eddsa verify EVP_PKEY_CTX_new failed");
    EVP_MD_CTX_free(md_ctx);
    return -3;
  }

  if (EVP_DigestVerifyInit(md_ctx, &pkey_ctx, NULL, e, pkey) != 1) {
    test_err(TAG, "eddsa verify init failed");
    ret = -4;
    goto err;
  }

  if (EVP_PKEY_CTX_set_eddsa_ph_flag(pkey_ctx, ph_flag) != 1) {
    test_err(TAG, "eddsa verify set ph flag failed");
    ret = -5;
    goto err;
  }

  if (!openssl_soft) {
    if (EVP_PKEY_CTX_set_eddsa_ph_flag(pkey_ctx, ph_flag) != 1) {
      test_err(TAG, "eddsa verify set ph failed");
      ret = -4;
      goto err;
    }

    if (EVP_PKEY_CTX_set_eddsa_context(pkey_ctx, context, context_len) != 1) {
      test_err(TAG, "eddsa verify set context failed");
      ret = -5;
      goto err;
    }
  }

  if (EVP_DigestVerify(md_ctx, signature,signature_len,
                       message, message_len) != 1) {
    test_err(TAG, "eddsa verify failed");
    ret = -7;
    goto err;
  }

err:
  EVP_MD_CTX_free(md_ctx);
  return ret;
}

/*
 * @brief Using 3rd algorithms for Eddsa sign verify.
 * @param [in] ENGINE *e
 * @param [in] curve_name curve
 * @param [in] unsigned char *msg
 * @param [in] int msg_len
 * @return 0 success,  < 0 fail
 */
int test_eddsa_sign_verify_3rd(ENGINE *e, curve_name curve, 
                          unsigned char *msg, int msg_len) {
  int ret = 0;
  unsigned char signature[114];
  size_t signature_len;
  key_serial_t priv_keyid = -1;
  key_serial_t pub_keyid = -1;
  EVP_PKEY *openssl_pkey = NULL;
  EVP_PKEY *engine_pkey = NULL;
  char key_char[16] = {0};
  char *key_buffer = NULL;
  int key_buffer_len, nid;
  uint32_t pub_keytype;

  if (curve == X_CURVE_25519) {
    nid = EVP_PKEY_ED25519;
    pub_keytype = TEE_TYPE_ED25519_PUBLIC_KEY;
  } else if (curve == X_CURVE_448) {
    nid = EVP_PKEY_ED448;
    pub_keytype = TEE_TYPE_ED448_PUBLIC_KEY;
  }

  EVP_PKEY_CTX *kctx = NULL;
  kctx = EVP_PKEY_CTX_new_id(nid, NULL);
  EXPECT_NE(nullptr, kctx);
  if (kctx == NULL) {
    test_err(TAG, "new id %d failed", nid);
    return -1;
  }
  if (EVP_PKEY_keygen_init(kctx) <= 0 || EVP_PKEY_keygen(kctx, &openssl_pkey) 
    <= 0) {
    test_err(TAG, "key generate init failed");
    EVP_PKEY_CTX_free(kctx);
    kctx = NULL;
    return -1;
  }
  openssl_generate_ecx_pkey_key(openssl_pkey);

  signature_len = sizeof(signature);
  ret = test_eddsa_sign(openssl_pkey, NULL, 0, NULL, 0, msg, msg_len, 
                        signature, &signature_len, 1);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "eddsa curve %d sign fail", curve);
    ret = -2;
    goto err;
  }

  key_buffer = create_key_to_pem(openssl_pkey, &key_buffer_len, true);
  if (key_buffer == NULL) {
    test_err(TAG, "read pem key from eddsa pkey key fail");
    ret = -1;
    goto err;
  }
  // public key导入keymaster
  pub_keyid = import_key_4_skcipher(pub_keytype, (uint8_t *)key_buffer, 
                                    key_buffer_len);
  EXPECT_GE(pub_keyid, 0);
  if (pub_keyid < 0) {
    test_err(TAG, "import eddsa pem key fail");
    ret = -1;
    goto err;
  }
  snprintf(key_char, 16, "%ld", pub_keyid);
  test_debug(TAG, "key id %ld", pub_keyid);

  if (ENGINE_init(e)) {
    engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ret = test_eddsa_verify(engine_pkey, e, 0, NULL, 0, msg, msg_len, 
                          signature, signature_len, 0);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "test_eddsa_verify failed");
    goto err;
  }

err:
  /* 注销密钥 */
  if (kctx != NULL) {
    EVP_PKEY_CTX_free(kctx);
    kctx = NULL;
  }
  if (priv_keyid >= 0)
    hb_st_key_invalidate(priv_keyid);
  if (pub_keyid >= 0)
    hb_st_key_invalidate(pub_keyid);
  if (openssl_pkey != NULL) {
    EVP_PKEY_free(openssl_pkey);
    openssl_pkey = NULL;
  }
  if (key_buffer != NULL) {
    free(key_buffer);
    key_buffer = NULL;
  }
  return ret;
}

/*
 * @brief Using hobot algorithms for Eddsa sign verify.
 * @param [in] ENGINE *e
 * @param [in] curve_name curve
 * @param [in] int ph_flag
 * @param [in] size_t context_len
 * @param [in] unsigned char *msg
 * @param [in] int msg_len
 * @return 0 success,  < 0 fail
 */
int test_eddsa_sign_verify_hobot(ENGINE *e, curve_name curve, int ph_flag,
                                 size_t context_len, unsigned char *msg,
                                 int msg_len) {
  unsigned char *signature = NULL;
  size_t signature_len = 0;
  int ret = 0;
  key_serial_t keyid = -1;
  EVP_PKEY *pkey = NULL;
  char key_char[16] = {0};
  unsigned char context[255];
  unsigned char *eddsa_ctx = NULL;
  char *key_des = NULL;
  const char *key_payload = NULL;
  hb_mem_common_buf_t tmp_buf;

  //load engine
  ret = load_hsm_engine_dynamic(&e);
  EXPECT_EQ(ret, 1);

  if (context_len) {
    RAND_bytes(context, sizeof(context));
    eddsa_ctx = context;
  }
  if (curve == X_CURVE_25519) {
    key_payload = payload_ed2559;
  } else if (curve == X_CURVE_448) {
    key_payload = payload_ed448;
  }
  key_des = key_desc;
  keyid = hb_st_key_add("secure-key", key_des, key_payload, 
                        strlen(key_payload),KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);
  if (keyid < 0) {
    test_err(TAG, "eddsa hb_st_key_add fail");
    return -1;
  }
  snprintf(key_char, 16, "%ld", keyid);

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ret = test_eddsa_sign(pkey, e, ph_flag, eddsa_ctx, context_len, 
                        msg, msg_len, NULL, &signature_len, 0);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "eddsa test_eddsa_sign fail");
    ret = -3;
    goto err;
  }

  EVP_PKEY_free(pkey);
  pkey = NULL;

  tmp_buf = malloc_hbmem(signature_len);
  signature = (unsigned char *)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, signature);
  if (signature == NULL) {
    test_err(TAG, "malloc signature %ld fail", signature_len);
    ret = -4;
    goto err;
  }
  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ret = test_eddsa_sign(pkey, e, ph_flag, eddsa_ctx, context_len, 
                        msg, msg_len, signature, &signature_len, 0);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "eddsa test_eddsa_sign fail");
    ret = -5;
    goto err;
  }

  EVP_PKEY_free(pkey);
  pkey = NULL;

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ret = test_eddsa_verify(pkey, e, ph_flag, eddsa_ctx, context_len, 
                          msg, msg_len, signature, signature_len, 0);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "eddsa test_eddsa_verify fail");
    ret = -6;
    goto err;
  }

  free_hsm_engine_dynamic(e);

err:
  /* 注销密钥 */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);

  if (signature) {
    free_hbmem(tmp_buf);
  }
  if (pkey != NULL) {
    EVP_PKEY_free(pkey);
    pkey = NULL;
  }
  return ret;
}

/*
 * @brief Using EVP Digest interface for Ecdsa sign.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise -1 fail
 */
static int  test_ecdsa_digest_sign(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, 
                          const unsigned char *message, size_t message_len, 
                          unsigned char *signature, size_t *signature_len) {
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx = NULL;
  EVP_MD_CTX *md_ctx = NULL;
  const EVP_MD* md_tmp = EVP_get_digestbyname(algo_name);

  md_ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, md_ctx);
  if (md_ctx == NULL) {
    test_err(TAG, "EVP_MD_CTX_new fail %d", ret);
    return -2;
  }

  if (EVP_DigestSignInit(md_ctx, &pkey_ctx, md_tmp, e, pkey) != 1) {
    test_err(TAG, "ecdsa digest sign init %d", ret);
    ret = -3;
    goto err;
  }

  if (EVP_DigestSignUpdate(md_ctx, message,message_len) != 1) {
    test_err(TAG, "ecdsa digest sign update %d", ret);
    ret = -4;
    goto err;
  }

  /* EVP_DigestSignFinal内部会判断signature_len是否足够存放ASN.1编码后的签名值
   */
  if (EVP_DigestSignFinal(md_ctx, signature, signature_len) !=
      1) {
    test_err(TAG, "ecdsa digest sign final %d", ret);
    ret = -5;
    goto err;
  }

err:
  EVP_MD_CTX_free(md_ctx);
  pkey_ctx = NULL;

  return ret;
}

/*
 * @brief Using EVP Digest interface for Ecdsa verify.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
static int test_ecdsa_digest_verify(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, 
                          const unsigned char *message, size_t message_len, 
                          unsigned char *signature, size_t signature_len) {
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx = NULL;
  EVP_MD_CTX *md_ctx = NULL;
  const EVP_MD* md_tmp = EVP_get_digestbyname(algo_name);

  md_ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, md_ctx);
  if (md_ctx == NULL) {
    test_err(TAG, "ecdsa EVP_MD_CTX_new fail %d", ret);
    return -1;
  }

  if (EVP_DigestVerifyInit(md_ctx, &pkey_ctx, md_tmp, e, pkey) != 1) {
    test_err(TAG, "ecdsa digest Verify init %d", ret);
    ret = -1;
    goto err;
  }

  if (EVP_DigestVerifyUpdate(md_ctx, message, message_len) != 1) {
    test_err(TAG, "ecdsa digest verify Update %d", ret);
    ret = -1;
    goto err;
  }

  if (EVP_DigestVerifyFinal(md_ctx, signature, signature_len) != 1) {
    test_err(TAG, "ecdsa digest verify Final %d", ret);
    ret = -1;
    goto err;
  }

err:
  EVP_MD_CTX_free(md_ctx);
  md_ctx = NULL;
  pkey_ctx = NULL;

  return ret;
}

/*
 * @brief Using EVP PKEY interface for Ecdsa sign.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
static int test_ecdsa_pkey_sign(void *arg, ENGINE *e) {
  int ret = 0;
  EcdsaParams *ecdsa_p = (EcdsaParams *)arg;
  EVP_PKEY_CTX *pkey_ctx = NULL;

  pkey_ctx = EVP_PKEY_CTX_new(ecdsa_p->pkey, e);
  EXPECT_NE(nullptr, pkey_ctx);
  if (pkey_ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_PKEY_CTX_new fail");
    return -1;
  }

  if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "pkey sign init fail");
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_sign(pkey_ctx, ecdsa_p->signature, &ecdsa_p->signature_len,
                    ecdsa_p->digest, ecdsa_p->digest_len) != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "pkey sign fail");
    ret = -1;
    goto err;
  }

err:
  EVP_PKEY_CTX_free(pkey_ctx);
  pkey_ctx = NULL;

  return ret;
}

/*
 * @brief Using EVP PKEY interface for Ecdsa verify.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
static int test_ecdsa_pkey_verify(void *arg, ENGINE *e) {
  int ret = 0;
  EcdsaParams *ecdsa_p = (EcdsaParams *)arg;
  EVP_PKEY_CTX *pkey_ctx = NULL;

  pkey_ctx = EVP_PKEY_CTX_new(ecdsa_p->pkey, e);
  EXPECT_NE(nullptr, pkey_ctx);
  if (pkey_ctx == NULL) {
    test_err(TAG, "EVP_PKEY_CTX_new fail");
    return -1;
  }

  if (EVP_PKEY_verify_init(pkey_ctx) != 1) {
    test_err(TAG, "pkey verify init fail");
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_verify(pkey_ctx, ecdsa_p->signature, ecdsa_p->signature_len,
                      ecdsa_p->digest, ecdsa_p->digest_len) != 1) {
    test_err(TAG, "pkey verify fail");
    ret = -1;
    goto err;
  }

err:
  EVP_PKEY_CTX_free(pkey_ctx);
  pkey_ctx = NULL;

  return ret;
}

int test_ecdsa_digest_sign_verify_3rd(ENGINE *e, curve_name curve,
            const EVP_MD *md,const unsigned char *msg, size_t msg_len) {
  int ret = 0;
  unsigned char signature[200];
  size_t signature_len = sizeof(signature);
  // key_serial_t priv_keyid = -1;
  key_serial_t pub_keyid = -1;
  EVP_PKEY *openssl_pkey = NULL;
  EVP_PKEY *engine_pkey = NULL;
  char key_char[16] = {0};
  char *key_buffer = NULL;
  int key_buffer_len = 0;
  int nid;

  if (curve == P_CURVE_256) {
    nid = NID_X9_62_prime256v1;
  } else if (curve == P_CURVE_384) {
    nid = NID_secp384r1;
  } else if (curve == P_CURVE_521) {
    nid = NID_secp521r1;
  }

  ret = openssl_generate_ec_pkey_key(nid, &openssl_pkey);
  EXPECT_GT(ret, 0);
  
  signature_len = sizeof(signature);
  ret = test_ecdsa_digest_sign(openssl_pkey, NULL, md, msg, msg_len, 
                              signature, &signature_len);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "ecdsa digest %d sign fail", curve);
    ret = -1;
    goto err;
  }
  
  key_buffer = create_key_to_pem(openssl_pkey, &key_buffer_len, true);
  EXPECT_NE(key_buffer, nullptr);

  pub_keyid = import_key_4_skcipher(TEE_TYPE_ECDSA_PUBLIC_KEY, 
                                  (uint8_t *)key_buffer, key_size);
  test_info(TAG, "key id: %ld", pub_keyid);
  snprintf(key_char, 16, "%ld", pub_keyid);

  if (ENGINE_init(e)) {
    engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL) {
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -1;
    goto err;
  }
  ret = test_ecdsa_digest_verify(engine_pkey, e, md, msg, msg_len, 
                                signature, signature_len);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "test_ecdsa_digest_verify failed.");
    goto err;
  }

err:
  /* 注销密钥 */
  if (pub_keyid >= 0)
    hb_st_key_invalidate(pub_keyid);

  if (key_buffer != NULL) {
    free(key_buffer);
  }

  if (engine_pkey != NULL) {
    EVP_PKEY_free(engine_pkey);
  }

  return ret;
}

/*
 * @brief Using Derived key for Ecdsa digest.
 * @param [in] ENGINE *e
 * @param [in] curve_name curve
 * @param [in] const EVP_MD *md
 * @param [in] const unsigned char *msg
 * @param [in] size_t msg_len
 * @return 0 success,otherwise <0 fail
 */
int test_ecdsa_digest_sign_verify_hobot(ENGINE *e, curve_name curve, 
                const EVP_MD *md, const unsigned char *msg, size_t msg_len) 
{
  unsigned char *signature = NULL;
  size_t signature_len = 0;
  int ret = 0;
  key_serial_t keyid = -1;
  EVP_PKEY *pkey = NULL;
  char key_char[16] = {0};
  const char *key_payload = NULL;
  hb_mem_common_buf_t tmp_buf;
  EcdsaParams ecdsa_p;
  memset(&ecdsa_p, 0, sizeof(ecdsa_p));

    if (curve == P_CURVE_256) {
    key_payload = payload_ecies_256;
  } else if (curve == P_CURVE_384) {
    key_payload = payload_ecies_384;
  } else if (curve == P_CURVE_521) {
    key_payload = payload_ecies_521;
  }

  keyid = hb_st_key_add("secure-key", key_desc, key_payload, 
                        strlen(key_payload),KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);
  if (keyid < 0) {
    test_err(TAG, "ecdsa generate key fail");
    return -1;
  }

  snprintf(key_char, 16, "%ld", keyid);

  // load engine
  ret = load_hsm_engine_dynamic(&e);
  EXPECT_EQ(ret, 1);

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ret = test_ecdsa_digest_sign(pkey, e, md, msg, msg_len, 
                              NULL, &signature_len);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "ecdsa digest sign  fail");
    ret = -3;
    goto err;
  }

  EVP_PKEY_free(pkey);
  pkey = NULL;

  tmp_buf = malloc_hbmem(signature_len);
  signature = (unsigned char *)tmp_buf.virt_addr;
  if (signature == NULL) {
    test_err(TAG, "malloc signature %ld fail", signature_len);
    ret = -4;
    goto err;
  }

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -2;
    goto err;
  }

  // ecdsa_p.pkey = pkey;
  ret = test_ecdsa_digest_sign(pkey, e,md, msg, msg_len, 
                              signature, &signature_len);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "ecdsa digest sign fail");
    ret = -5;
    goto err;
  }

  EVP_PKEY_free(pkey);
  pkey = NULL;

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ret = test_ecdsa_digest_verify(pkey, e, md, msg, msg_len, 
                                signature, signature_len);
  EXPECT_EQ(ret, 0);
  if (ret != 0) {
    test_err(TAG, "ecdsa digest verify fail");
    ret = -6;
    goto err;
  }

  free_hsm_engine_dynamic(e);

err:

  /* 注销密钥 */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);
  if (signature) {
    free_hbmem(tmp_buf);
  }

  if (pkey != NULL) {
    EVP_PKEY_free(pkey);
  }

  return ret;
}

/*
 * @brief Using openssl generate key for Ecdsa pkey.
 * @param [in] ENGINE *e
 * @param [in] curve_name curve
 * @param [in] const EVP_MD *digest
 * @param [in] const unsigned char *digest_len
 * @param [in] size_t msg_len
 * @return 0 success,otherwise <0 fail
 */
int test_ecdsa_pkey_sign_verify_3rd(ENGINE *e, curve_name curve,
                          const unsigned char *digest, size_t digest_len) {
  int ret = 0;
  unsigned char signature[200];
  size_t signature_len = sizeof(signature);
  key_serial_t priv_keyid = -1;
  key_serial_t pub_keyid = -1;
  EVP_PKEY *openssl_pkey = NULL;
  EVP_PKEY *engine_pkey = NULL;
  char key_char[16] = {0};
  char *key_buffer = NULL;
  int key_buffer_len;
  int nid;
  EcdsaParams ecdsa_p;
  memset(&ecdsa_p, 0, sizeof(ecdsa_p));

  if (curve == P_CURVE_256) {
    nid = NID_X9_62_prime256v1;
  } else if (curve == P_CURVE_384) {
    nid = NID_secp384r1;
  } else if (curve == P_CURVE_521) {
    nid = NID_secp521r1;
  }

  ret = openssl_generate_ec_pkey_key(nid, &openssl_pkey);
  if (ret) {
    test_err(TAG, "openssl_generate_ec_pkey_key fail");
    ret = -1;
    goto err;
  }

  ecdsa_p.signature = signature;
  ecdsa_p.signature_len = signature_len;
  ecdsa_p.pkey = openssl_pkey;
  ecdsa_p.digest = digest;
  ecdsa_p.digest_len = digest_len;
  ret = test_ecdsa_pkey_sign(&ecdsa_p, NULL);
  if (ret) {
    test_err(TAG, "ecdsa curve %d sign fail", curve);
    ret = -1;
    goto err;
  }

  key_buffer = create_key_to_pem(ecdsa_p.pkey, &key_buffer_len, true);
  if (key_buffer == NULL) {
    test_err(TAG, "read pem key from ecdsa pkey key fail");
    ret = -1;
    goto err;
  }

  // 导入keymaster
  pub_keyid = import_key_4_skcipher(TEE_TYPE_ECDSA_PUBLIC_KEY,
                                    (uint8_t *)key_buffer, strlen(key_buffer));
  if (pub_keyid < 0 || pub_keyid > 0xffff) {
    test_err(TAG, "import ecdsa pem key fail");
    ret = -1;
    goto err;
  }

  snprintf(key_char, 16, "%ld", pub_keyid);
  test_debug(TAG, "pub key id %ld, key char %s", pub_keyid, key_char);

  if (ENGINE_init(e)) {
    engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL) {
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ecdsa_p.pkey = engine_pkey;
  ret = test_ecdsa_pkey_verify(&ecdsa_p,e);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "test_ecdsa_pkey_verify failed.");
    goto err;
  }

  free(key_buffer);
  key_buffer = NULL;

  EVP_PKEY_free(engine_pkey);
  EVP_PKEY_free(ecdsa_p.pkey);
  engine_pkey = NULL;

  key_buffer = create_key_to_pem(openssl_pkey, &key_buffer_len, false);
  if (key_buffer == NULL) {
    test_err(TAG, "read pem key from ecdsa pkey key fail");
    ret = -1;
    goto err;
  }

  // 导入keymaster
  priv_keyid = import_key_4_skcipher(TEE_TYPE_ECDSA_KEYPAIR,
                                  (uint8_t *)key_buffer, strlen(key_buffer));
  if (priv_keyid < 0 || priv_keyid > 0xffff) {
    test_err(TAG, "import ecdsa pem key fail");
    ret = -1;
    goto err;
  }

  snprintf(key_char, 16, "%ld", priv_keyid);
  test_debug(TAG, "priv key id %ld, key char %s", priv_keyid, key_char);

  if (ENGINE_init(e)) {
    engine_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -1;
    goto err;
  }

  ecdsa_p.pkey = engine_pkey;
  ret = test_ecdsa_pkey_sign(&ecdsa_p,e);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "ecdsa curve %d sign fail", curve);
    ret = -1;
    goto err;
  }

  // load engine
  ret = load_hsm_engine_dynamic(&e);
  EXPECT_EQ(ret, 1);

  ecdsa_p.pkey = openssl_pkey;
  ret = test_ecdsa_pkey_verify(&ecdsa_p, NULL);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "test_ecdsa_pkey_verify failed.");
    goto err;
  }
  free_hsm_engine_dynamic(e);

err:
  /* 注销密钥 */
  if (priv_keyid >= 0 && priv_keyid < 0xffff) {
    hb_st_key_invalidate(priv_keyid);
  }

  if (pub_keyid >= 0 && priv_keyid < 0xffff) {
    hb_st_key_invalidate(pub_keyid);
  }

  if (openssl_pkey != NULL) {
    EVP_PKEY_free(openssl_pkey);
  }

  if (engine_pkey != NULL) {
    EVP_PKEY_free(engine_pkey);
  }
  return ret;
}

/*
 * @brief Using Derived key for Ecdsa pkey.
 * @param [in] ENGINE *e
 * @param [in] curve_name curve
 * @param [in] const EVP_MD *digest
 * @param [in] const unsigned char *digest_len
 * @param [in] size_t msg_len
 * @return 0 success,otherwise <0 fail
 */
int test_ecdsa_pkey_sign_verify_hobot(ENGINE *e, curve_name curve,
                                      const unsigned char *digest,
                                      size_t digest_len) {
  unsigned char *signature = NULL;
  size_t signature_len = 0;
  int ret = 0;
  key_serial_t keyid = -1;
  EVP_PKEY *pkey = NULL;
  char key_char[16] = {0};
  hb_mem_common_buf_t tmp_buf;
  char *key_des = NULL;
  const char *key_payload = NULL;
  EcdsaParams ecdsa_p;
  memset(&ecdsa_p, 0, sizeof(ecdsa_p));

  // load engine
  ret = load_hsm_engine_dynamic(&e);
  EXPECT_EQ(ret, 1);

  if (curve == P_CURVE_256) {
    key_payload = payload_ecies_256;
  } else if (curve == P_CURVE_384) {
    key_payload = payload_ecies_384;
  } else if (curve == P_CURVE_521) {
    key_payload = payload_ecies_521;
  }
  key_des = key_desc;

  keyid = hb_st_key_add("secure-key", key_des, key_payload, 
                        strlen(key_payload), KEY_SPEC_USER_KEYRING);
  if (keyid < 0) {
    test_err(TAG, "ecdsa generate key fail");
    return -1;
  }

  snprintf(key_char, 16, "%ld", keyid);
  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -2;
    goto err;
  }
  ecdsa_p.pkey = pkey;
  ecdsa_p.signature = signature;
  ecdsa_p.signature_len = signature_len;
  ecdsa_p.digest = digest;
  ecdsa_p.digest_len = digest_len;
  ret = test_ecdsa_pkey_sign(&ecdsa_p, e);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "ecdsa curve %d get sign len fail", curve);
    ret = -3;
    goto err;
  }

  EVP_PKEY_free(ecdsa_p.pkey);
  pkey = NULL;

  tmp_buf = malloc_hbmem(ecdsa_p.signature_len);
  ecdsa_p.signature = (unsigned char *)tmp_buf.virt_addr;
  if (ecdsa_p.signature == NULL) {
    test_err(TAG, "malloc signature %ld fail", ecdsa_p.signature_len);
    ret = -4;
    goto err;
  }

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -5;
    goto err;
  }

  ecdsa_p.pkey = pkey;
  ret = test_ecdsa_pkey_sign(&ecdsa_p, e);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "ecdsa curve %d sign fail", curve);
    ret = -6;
    goto err;
  }

  EVP_PKEY_free(ecdsa_p.pkey);
  pkey = NULL;

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -7;
    goto err;
  }

  ecdsa_p.pkey = pkey;
  ret = test_ecdsa_pkey_verify(&ecdsa_p, e);
  EXPECT_EQ(ret, 0);
  if (ret) {
    test_err(TAG, "ecdsa curve %d verify fail", curve);
    ret = -8;
    goto err;
  }

  free_hsm_engine_dynamic(e);

err:

  /* 注销密钥 */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);
  if (ecdsa_p.signature) {
    free_hbmem(tmp_buf);
  }

  if (ecdsa_p.pkey != NULL) {
    EVP_PKEY_free(ecdsa_p.pkey);
  }

  return ret;
}

/*
 * @brief Using EVP digest inrterface for rsa sign.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
static int test_rsa_digest_sign(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md,
                            const unsigned char *message, size_t message_len,
                            unsigned char *signature, size_t *signature_len, 
                            int padMode, int salt_len) {
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx = NULL;
  EVP_MD_CTX *md_ctx = NULL;

  md_ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, md_ctx);
  if (md_ctx == NULL) {
    test_err(TAG, "EVP_MD_CTX_new fail %d", ret);
    return -1;
  }

  if (EVP_DigestSignInit(md_ctx, &pkey_ctx, md, e, pkey) != 1) {
    test_err(TAG, "rsa digest sign init %d", ret);
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
    test_err(TAG, "rsa sign set padding %d fail", padMode);
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
    test_err(TAG, "rsa sign set md fail");
    ret = -1;
    goto err;
  }

  if (padMode == RSA_PKCS1_PSS_PADDING) {
    if (EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, salt_len) != 1) {
      test_err(TAG, "rsa pss sign set saltlen %d fail", salt_len);
      ret = -1;
      goto err;
    }
  }

  ret = EVP_DigestSign(md_ctx, signature, signature_len,message, message_len);
  if (ret != 1) {
    test_err(TAG, "rsa digest sign fail %d", ret);
    ret = -1;
    goto err;
  }

err:
  EVP_MD_CTX_free(md_ctx);
  return ret;
}

/*
 * @brief Using EVP digest inrterface for rsa verify.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
static int test_rsa_digest_verify(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md,
                            const unsigned char *message, size_t message_len,
                            unsigned char *signature, size_t signature_len,
                            int padMode, int salt_len) {
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx = NULL;
  EVP_MD_CTX *md_ctx = NULL;

  md_ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, md_ctx);
  if (md_ctx == NULL) {
    test_err(TAG, "EVP_MD_CTX_new fail %d", ret);
    return -1;
  }

  ret = EVP_DigestVerifyInit(md_ctx, &pkey_ctx, md, e, pkey);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa digest verify init %d", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa verify set padding %d fail", padMode);
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_CTX_set_signature_md(pkey_ctx, md);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa verify set md fail");
    ret = -1;
    goto err;
  }

  if (padMode == RSA_PKCS1_PSS_PADDING) {
    if (EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, salt_len) != 1) {
      test_err(TAG, "rsa pss verify set saltlen %d fail", salt_len);
      ret = -1;
      goto err;
    }
  }

  if (EVP_DigestVerify(md_ctx, signature, signature_len,
                       message, message_len) != 1) {
    test_err(TAG, "rsa verify fail %d", ret);
    ret = -1;
    goto err;
  }

err:
  EVP_MD_CTX_free(md_ctx);
  return ret;
}

/*
 * @brief Using EVP pkey inrterface for rsa sign.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
static int test_rsa_pkey_sign(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, 
                            const unsigned char *digest, size_t digest_len, 
                            unsigned char *signature, size_t *signature_len, 
                            int padMode, int salt_len) 
{
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx = NULL;

  pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
  EXPECT_NE(nullptr, pkey_ctx);
  if (pkey_ctx == NULL) {
    test_err(TAG, "EVP_PKEY_CTX_new fail");
    return -1;
  }

  if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
    test_err(TAG, "rsa pkey sign init fail");
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
    test_err(TAG, "rsa sign set padding %d fail", padMode);
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_CTX_set_signature_md(pkey_ctx, md);
  if (ret != 1) {
    test_err(TAG, "rsa sign set md fail");
    ret = -1;
    goto err;
  }

  if (padMode == RSA_PKCS1_PSS_PADDING) {
    if (EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, salt_len) != 1) {
      test_err(TAG, "rsa pss sign set saltlen %d fail", salt_len);
      ret = -1;
      goto err;
    }
  }

  if (EVP_PKEY_sign(pkey_ctx, signature, signature_len,
                    digest, digest_len) != 1) {
    test_err(TAG, "rsa pkey verify fail");
    ret = -1;
    goto err;
  }

err:
  EVP_PKEY_CTX_free(pkey_ctx);

  return ret;
}

/*
 * @brief Using EVP pkey inrterface for rsa verify.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
static int test_rsa_pkey_verify(EVP_PKEY *pkey, ENGINE *e, const EVP_MD *md, 
                              const unsigned char *digest, size_t digest_len, 
                              unsigned char *signature, size_t signature_len, 
                              int padMode, int salt_len)
{
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx = NULL;

  pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
  EXPECT_NE(nullptr, pkey_ctx);
  if (pkey_ctx == NULL) {
    test_err(TAG, "EVP_PKEY_CTX_new fail");
    return -1;
  }

  if (EVP_PKEY_verify_init(pkey_ctx) != 1) {
    test_err(TAG, "rsa pkey verify init fail");
    ret = -1;
    goto err;
  }

  if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx,padMode) != 1) {
    test_err(TAG, "rsa verify set padding %d fail", padMode);
    ret = -1;
    goto err;
  }


  ret = EVP_PKEY_CTX_set_signature_md(pkey_ctx, md);
  if (ret != 1) {
    test_err(TAG, "rsa verify set md fail");
    ret = -1;
    goto err;
  }

  if (padMode == RSA_PKCS1_PSS_PADDING) {
    if (EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, salt_len) != 1) {
      test_err(TAG, "rsa pss verify set saltlen %d fail",salt_len);
      ret = -1;
      goto err;
    }
  }

  if (EVP_PKEY_verify(pkey_ctx, signature, signature_len,
                      digest, digest_len) != 1) {
    test_err(TAG, "rsa pkey verify fail");
    ret = -1;
    goto err;
  }

err:
  EVP_PKEY_CTX_free(pkey_ctx);

  return ret;
}

/*
 * @brief Using openssl generate key for rsa digest.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise -1 fail
 */
int test_rsa_digest_sign_verify_3rd(ENGINE *e, const EVP_MD *md, int padmod, 
                            int salt_len, unsigned char *msg, int msg_len) {
  int ret = -1;  
  unsigned char signature[512];
  size_t signature_len = sizeof(signature);
  key_serial_t   pub_keyid = -1;
  EVP_PKEY   *openssl_pkey = NULL;
  EVP_PKEY   *engine_pkey = NULL;
  char key_char[16] = {0};
  char *key_buffer = NULL;
  int key_buffer_len;

  signature_len = sizeof(signature);
  ret = openssl_generate_rsa_pkey_key(EVP_PKEY_RSA, key_size, &openssl_pkey);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "openssl_generate_rsa_pkey_key fail");
    ret = -1;
    goto err;
  }

  key_buffer = create_key_to_pem(openssl_pkey, &key_buffer_len, true);
  EXPECT_NE(key_buffer, nullptr);

  pub_keyid = import_key_4_skcipher(TEE_TYPE_RSA_PUBLIC_KEY, 
                                    (uint8_t *)key_buffer, key_size);
  EXPECT_GE(pub_keyid, 0);

  snprintf(key_char, 16, "%ld", pub_keyid);

  ret = test_rsa_digest_sign(openssl_pkey, NULL, md, msg, msg_len, 
                            signature, &signature_len, padmod, salt_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa digest sign fail");
    ret = -1;
    goto err;
  }

  if (ENGINE_init(e)) {
    engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL) {
    test_err(TAG, "rsa engine load public key %s fail", key_char);
    ret = -1;
    goto err;
  }

  test_info(TAG, "Digest Verify with hsm engine");
  ret = test_rsa_digest_verify(engine_pkey, e, md, msg, msg_len, 
                              signature, signature_len, padmod, salt_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "test_rsa_digest_sign_verify_openssl failed.");
    ret = -1;
    goto err;
  }
err:
  /*  invalidate key */
  if (pub_keyid >= 0) {
    hb_st_key_invalidate(pub_keyid);
  }

  if (openssl_pkey != NULL) {
    EVP_PKEY_free(openssl_pkey);
  }

  if (engine_pkey != NULL) {
    EVP_PKEY_free(engine_pkey);
  }

  return ret;
}

/*
 * @brief Using Derived key for rsa digest.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
int test_rsa_digest_sign_verify_hobot(ENGINE *e, const EVP_MD *md, int padmod,
                              int salt_len, unsigned char *msg, int msg_len, key_serial_t keyid) {
  int ret = 0;
  unsigned char *signature = NULL;
  size_t signature_len = 0;
  char key_char[16] = {0};
  EVP_PKEY *pkey = NULL;
  hb_mem_common_buf_t tmp_buf;
  
  snprintf(key_char, 16, "%ld", keyid);

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "rsa engine load private key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ret = test_rsa_digest_sign(pkey, e, md, msg, msg_len, NULL, &signature_len, 
                            padmod, salt_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa get max sign len fail");
    ret = -3;
    goto err;
  }

  EVP_PKEY_free(pkey);
  pkey = NULL;

  tmp_buf = malloc_hbmem(signature_len);
  signature = (unsigned char *)tmp_buf.virt_addr;
  if (signature == NULL) {
    test_err(TAG, "malloc signature  %ld fail", signature_len);
    ret = -4;
    goto err;
  }

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "rsa engine load private key %s fail", key_char);
    ret = -5;
    goto err;
  }

  ret = test_rsa_digest_sign(pkey, e, md, msg, msg_len, 
                            signature, &signature_len, padmod, salt_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa digest sign fail");
    ret = -6;
    goto err;
  }

  EVP_PKEY_free(pkey);
  pkey = NULL;

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "rsa engine load private key %s fail", key_char);
    ret = -7;
    goto err;
  }
  ret = test_rsa_digest_verify(pkey, e, md, msg, msg_len, 
                            signature, signature_len, padmod, salt_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa digest verify fail");
    ret = -8;
    goto err;
  }

err:
  if (signature) {
    free_hbmem(tmp_buf);
  }

  if (pkey != NULL) {
    EVP_PKEY_free(pkey);
    pkey = NULL;
  }

  return ret;
}

int test_rsa_pkey_sign_verify_3rd(void *arg, ENGINE *e) {
  int ret = -1;
  RsaParams *rsa_p = (RsaParams *)arg;
  unsigned char signature[512];
  size_t signature_len;
  key_serial_t keyid_pub = -1;
  EVP_PKEY *openssl_pkey = NULL;
  EVP_PKEY *engine_pkey = NULL;
  char key_char[16] = {0};
  int key_buffer_len;
  char *key_buffer = NULL;

  //create key
  ret = openssl_generate_rsa_pkey_key(EVP_PKEY_RSA, key_size, &openssl_pkey);
  EXPECT_EQ(ret, 0);

  key_buffer = create_key_to_pem(openssl_pkey, &key_buffer_len, true);
  EXPECT_NE(key_buffer, nullptr);

  keyid_pub = import_key_4_skcipher(TEE_TYPE_RSA_PUBLIC_KEY, 
                                    (uint8_t *)key_buffer, key_size);
  EXPECT_GE(keyid_pub, 0);

  signature_len = sizeof(signature);
 
  ret = test_rsa_pkey_sign(openssl_pkey, NULL, rsa_p->md, 
                          rsa_p->digest, rsa_p->digest_len,
                          signature, &signature_len, 
                          rsa_p->padMode, rsa_p->salt_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa pkey sign fail");
    ret = -2;
    goto err;
  }

  snprintf(key_char, 16, "%ld", keyid_pub);
  if (ENGINE_init(e)) {
    engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (engine_pkey == NULL) {
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -5;
    goto err;
  }

  test_info(TAG, "Verify with hsm engine");
  ret = test_rsa_pkey_verify(engine_pkey, e, rsa_p->md, rsa_p->digest, 
                          rsa_p->digest_len, signature, signature_len, 
                          rsa_p->padMode, rsa_p->salt_len);
  
err:
  if (keyid_pub >= 0)
    hb_st_key_invalidate(keyid_pub);

  if (openssl_pkey != NULL) {
    EVP_PKEY_free(openssl_pkey);
  }

  if (engine_pkey != NULL) {
    EVP_PKEY_free(engine_pkey);
  }
  return ret;
}

/*
 * @brief Using Derived key for rsa pkey.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
int test_rsa_pkey_sign_verify_hobot(void *arg, ENGINE *e, key_serial_t keyid) 
{
  RsaParams *rsa_p = (RsaParams *)arg;
  unsigned char *signature = NULL;
  size_t signature_len = 0;
  int ret = 0;
  EVP_PKEY   *pkey = NULL;
  char key_char[16] = {0};
  hb_mem_common_buf_t tmp_buf;

  rsa_p->signature = signature;

  snprintf(key_char, 16, "%ld", keyid);
  test_info(TAG, "key_char :%s ", key_char);

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  EXPECT_NE(pkey, nullptr);
  if (pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ret = test_rsa_pkey_sign(pkey, e, rsa_p->md, rsa_p->digest, 
                          rsa_p->digest_len, NULL, &signature_len, 
                          rsa_p->padMode, rsa_p->salt_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa pkey sign get max sig length fail");
    ret = -3;
    goto err;
  }
  EVP_PKEY_free(pkey);
  pkey = NULL;

  tmp_buf = malloc_hbmem(signature_len);
  signature = (unsigned char *)tmp_buf.virt_addr;
  if (signature == NULL) {
    test_err(TAG, "malloc len %ld fail", signature_len);
    ret = -4;
    goto err;
  }

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -5;
    goto err;
  }

  ret = test_rsa_pkey_sign(pkey, e, rsa_p->md, rsa_p->digest, 
                          rsa_p->digest_len, signature, &signature_len, 
                          rsa_p->padMode, rsa_p->salt_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa pkey sign fail");
    ret = -6;
    goto err;
  }

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -7;
    goto err;
  }

  ret = test_rsa_pkey_verify(pkey, e, rsa_p->md, rsa_p->digest, 
                            rsa_p->digest_len, signature, signature_len, 
                            rsa_p->padMode, rsa_p->salt_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "rsa pkey verify fail");
    ret = -8;
    goto err;
  }

err:
  if (signature) {
    free_hbmem(tmp_buf);
  }

  if (pkey != NULL) {
    EVP_PKEY_free(pkey);
    pkey = NULL;
  }
  return ret;
}

/*
 * @brief sm sign.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise -1 fail
 */
static int sm2_digest_sign(EVP_PKEY *pkey, ENGINE *e, 
                  const unsigned char *message, size_t message_len, 
                  unsigned char *signature, size_t *signature_len,
                  const unsigned char *user_id, size_t user_id_len) {
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx = NULL;
  EVP_MD_CTX *md_ctx = NULL;

  if (!EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2)) {
    test_err(TAG, "EVP_PKEY_set_alias_type to EVP_PKEY_SM2 error");
    return -1;
    goto err;
  }

  md_ctx = EVP_MD_CTX_new();
  EXPECT_NE(nullptr, md_ctx);
  if (md_ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_MD_CTX_new fail");
    return -1;
  }

  pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
  EXPECT_NE(nullptr, pkey_ctx);
  if (pkey_ctx == NULL) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_PKEY_CTX_new fail");
    return -1;
  }

  EVP_MD_CTX_set_pkey_ctx(md_ctx, pkey_ctx);

  /* 设置用户ID */
  if (EVP_PKEY_CTX_set1_id(pkey_ctx, user_id, user_id_len) != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "sm2 sign PKEY set id fail %d", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignInit(md_ctx, NULL, EVP_sm3(), e, pkey);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_DigestSignInit fail");
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignUpdate(md_ctx, message, message_len);
  if ( ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_DigestSignUpdate fail");
    ret = -1;
    goto err;
  }

  ret = EVP_DigestSignFinal(md_ctx, signature, signature_len);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "EVP_DigestSignFinal fail");
    ret = -1;
    goto err;
  }

err:
  EVP_PKEY_CTX_free(pkey_ctx);
  EVP_MD_CTX_free(md_ctx);
  pkey_ctx = NULL;
  md_ctx = NULL;
  return ret;
}

/*
 * @brief sm verify.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise -1 fail
 */
static int sm2_pkey_sign(EVP_PKEY *pkey, ENGINE *e, 
              const unsigned char *digest, size_t digest_len, 
              unsigned char *signature, size_t *signature_len,
              const unsigned char *user_id, size_t user_id_len) {
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx = NULL;

  if (!EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2)) {
    test_err(TAG, "EVP_PKEY_set_alias_type to EVP_PKEY_SM2 error");
    return -1;
  }

  pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
  EXPECT_NE(nullptr, pkey_ctx);
  if (pkey_ctx == NULL) {
    test_err(TAG, "EVP_PKEY_CTX_new fail");
    return -1;
  }

  ret = EVP_PKEY_sign_init(pkey_ctx);
  if (ret != 1) {
    test_err(TAG, "pkey init fail");
    ret = -1;
    goto err;
  }

  /* 设置用户ID */
  if (EVP_PKEY_CTX_set1_id(pkey_ctx, user_id, user_id_len) !=1 ) {
    test_err(TAG, "sm2 verify PKEY set id fail %d", ret);
    ret = -1;
    goto err;
  }

  ret = EVP_PKEY_sign(pkey_ctx, signature, signature_len,
                      digest, digest_len);
  if (ret != 1) {
    test_err(TAG, "pkey sign/verify fail");
    ret = -1;
    goto err;
  }
err:
  EVP_PKEY_CTX_free(pkey_ctx);
  pkey_ctx = NULL;
  return ret;
}

static int sm2_pkey_verify(EVP_PKEY *pkey, ENGINE *e, 
              const unsigned char *digest, size_t digest_len, 
              unsigned char *signature, size_t signature_len,
              const unsigned char *user_id, size_t user_id_len) {
  int ret = 0;
  EVP_PKEY_CTX *pkey_ctx = NULL;

  if (!EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2)) {
    test_err(TAG, "EVP_PKEY_set_alias_type to EVP_PKEY_SM2 error");
    return -1;
  }

  pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
  EXPECT_NE(nullptr, pkey_ctx);
  if (pkey_ctx == NULL) {
    test_err(TAG, "EVP_PKEY_CTX_new fail");
    return -1;
  }

  ret = EVP_PKEY_verify_init(pkey_ctx);
  if (ret != 1) {
    test_err(TAG, "pkey init fail");
    ret = -1;
    goto err;
  }

  /* 设置用户ID */
  if (EVP_PKEY_CTX_set1_id(pkey_ctx, user_id, user_id_len) !=
      1) {
    test_err(TAG, "sm2 verify PKEY set id fail %d", ret);
    ret = -1;
    goto err;
  }
  
  ret = EVP_PKEY_verify(pkey_ctx, signature, signature_len,
                      digest, digest_len);
  if (ret != 1) {
    test_err(TAG, "pkey sign/verify fail");
    ret = -1;
    goto err;
  }
err:
  EVP_PKEY_CTX_free(pkey_ctx);
  pkey_ctx = NULL;
  return ret;
}

/*
 * @brief hobot sign ,hobot verify.sign: data -> sign -> (data + sign),verify:
 * data+sign ->verify
 * @param [in] ENGINE *e
 * @param [in] const unsigned char *digest ,to be verify data
 * @param [in] size_t digest_len,to be verify data len
 * @param [in] const unsigned char *user_id
 * @param [in] size_t user_id_len
 * @return 0 success,otherwise <0 fail
 */
int test_sm2_sign_verify_hobot(ENGINE *e, unsigned char *digest, 
                int digest_len,unsigned char *usr, int usr_len) {
  uint8_t *signature = NULL;
  size_t signature_len = 0;
  int ret = 0;
  EVP_PKEY *pkey = NULL;
  key_serial_t keyid = -1;
  char key_char[16] = {0};
  hb_mem_common_buf_t tmp_buf;
  char *key_des = NULL;
  const char *key_paylaod = NULL;

  key_des = key_desc;
  key_paylaod = payload_sm2_sign;
  keyid = hb_st_key_add("secure-key", key_des, key_paylaod, 
                        strlen(key_paylaod), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);
  if (keyid < 0) {
    test_err(TAG, "sm2 hb_st_key_add fail");
    return -1;
  }
  snprintf(key_char, 16, "%ld", keyid);

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ret = sm2_pkey_sign(pkey, e, digest, digest_len, NULL, &signature_len, 
                      usr, usr_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "sm2 sign fail");
    ret = -3;
    goto err;
  }
  EVP_PKEY_free(pkey);
  pkey = NULL;

  tmp_buf = malloc_hbmem(signature_len);
  signature = (unsigned char *)tmp_buf.virt_addr;
  if (signature == NULL) {
    test_err(TAG, "malloc signature %ld fail", signature_len);
    ret = -4;
    goto err;
  }

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -5;
    goto err;
  }

  ret = sm2_pkey_sign(pkey, e, digest, digest_len, signature, &signature_len, 
                      usr, usr_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "sm2 sign fail");
    ret = -6;
    goto err;
  }

  EVP_PKEY_free(pkey);
  pkey = NULL;

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load private key %s fail", key_char);
    ret = -7;
    goto err;
  }

  ret = sm2_pkey_verify(pkey, e, digest, digest_len, signature, signature_len, 
                        usr, usr_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "sm2 verify fail");
    ret = -8;
    goto err;
  }

err:
  /* 注销密钥 */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);

  if (signature) {
    free_hbmem(tmp_buf);
  }

  if (pkey != NULL) {
    EVP_PKEY_free(pkey);
  }

  return ret;
}

/*
 * @brief third sign ,hobot verify.  sign: data -> sign -> (data + sign),verify:
 * data+sign ->verify
 * @param [in] ENGINE *e
 * @param [in] char *pem_pubkey
 * @param [in] int pem_pubkey_len
 * @param [in] char *pem_prikey
 * @param [in] int pem_prikey_len
 * @return 0 success,otherwise <0 fail
 */
int test_sm2_sign_verify_3rd(ENGINE *e, unsigned char *digest, int digest_len,
                               unsigned char *usr, int usr_len) {
  int ret = 0;
  unsigned char signature[72];
  size_t signature_len = 0;
  EVP_PKEY *pkey = NULL;
  char key_char[16] = {0};
  key_serial_t keyid = -1;
  EVP_PKEY   *openssl_pkey = NULL;
  char    *key_buffer = NULL;
  int key_buffer_len;
  
  ret = openssl_generate_ec_pkey_key(EVP_PKEY_SM2, &openssl_pkey);
  EXPECT_EQ(ret, 1);

  signature_len = sizeof(signature);
  ret = sm2_digest_sign(openssl_pkey, NULL, digest, digest_len, 
                        signature, &signature_len, usr, usr_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    EVP_PKEY_free(openssl_pkey);
    test_err(TAG, "sm2 sm2_digest_sign_verify sign fail");
    ret = -1;
  }

  key_buffer = create_key_to_pem(openssl_pkey, &key_buffer_len, true);
  EXPECT_NE(nullptr, key_buffer);
 
  keyid = import_key_4_skcipher(TEE_TYPE_SM2_DSA_PUBLIC_KEY, 
                                (uint8_t *)key_buffer, key_buffer_len);
  EXPECT_GE(keyid, 0);
  if (keyid < 0) {
    test_err(TAG, "sm2 import_key_4_skcipher fail");
    return -1;
  }
  snprintf(key_char, 16, "%ld", keyid);

  if (ENGINE_init(e)) {
    pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
    ENGINE_finish(e);
  }
  if (pkey == NULL) {
    test_err(TAG, "engine load public key %s fail", key_char);
    ret = -2;
    goto err;
  }

  ret = sm2_pkey_verify(pkey, e, digest, digest_len, 
                        signature, signature_len, usr, usr_len);
  EXPECT_EQ(ret, 1);
  if (ret != 1) {
    test_err(TAG, "sm2 sign fail");
    ret = -3;
    goto err;
  }
  
err:
  /* 注销密钥 */
  if (keyid >= 0)
    hb_st_key_invalidate(keyid);

  if (pkey != NULL) {
    EVP_PKEY_free(pkey);
  }
  return ret;
}
