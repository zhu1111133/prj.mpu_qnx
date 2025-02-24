/**
 * Copyright 2023 <Copyright hobot>
 * @brief test armce aes/hash with gtest
 * @date 17/10/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <errno.h>
#include <gtest/gtest.h>
#include <iostream>
#include <openssl/ec.h>
#include <openssl/engine.h>
#include <openssl/evp.h>
#include <openssl/ossl_typ.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#include "com_crypto.h"
#include "common_mem.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "TESTAkcSign"

class CryptoAkcipherSignTest : public testing::Test {
protected:
  static void SetUpTestCase() {
    test_info(TAG, "SetUp Akcipher Sign Test case");
  }
  static void TearDownTestCase() {
    test_info(TAG, "TearDown Akcipher Sign Test case");
  }

  virtual void SetUp() {}

  virtual void TearDown() {}
};


TEST_F(CryptoAkcipherSignTest, rsa_digest_3rd_sign_verify) {
  const EVP_MD* md = NULL;
  int padMode=0;
  hb_mem_common_buf_t tmp_buf;
  int ret = 0; 
  int salt_len = 0;
  ENGINE *testEngine = NULL;
  unsigned char *message = NULL;
  int message_len;

  // load engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  for(size_t i = 0; i < 1; i++) {
    if (key_type == 1)
    {
      padMode = RSA_PKCS1_PADDING;
      md = EVP_sha256();
    } else if (key_type == 2)
    {
      padMode =RSA_PKCS1_PADDING;
      md = EVP_sha384();
    } else if (key_type == 3)
    {
      padMode =RSA_PKCS1_PADDING;
      md = EVP_sha512();
    } else if (key_type == 4)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha256();
      salt_len = rsa_sign_vector[i].salt_len;
    } else if (key_type == 5)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha384();
      salt_len = rsa_sign_vector[i].salt_len;
    } else if (key_type == 6)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha512();
      salt_len = rsa_sign_vector[i].salt_len;
    }

    //构造测试数据
    message_len = rsa_sign_vector[i].msg_len;
    tmp_buf = malloc_hbmem(message_len);
    message = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(message, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(message,message_len));

    ret = test_rsa_digest_sign_verify_3rd(testEngine, md, padMode, salt_len,
                                          message, message_len);
    EXPECT_EQ(ret, 1);
    if (message) {
      free_hbmem(tmp_buf);
    }
  }
  free_hsm_engine_dynamic(testEngine);

}


TEST_F(CryptoAkcipherSignTest, rsa_digest_hobot_sign_verify) {
  const EVP_MD* md = NULL;
  int padMode = 0;
  int salt_len = 0;
  hb_mem_common_buf_t tmp_buf;
  int ret = 0; 
  key_serial_t keyid = -1;
  ENGINE *testEngine = NULL;
  unsigned char *message = NULL;
  int message_len;
  const char *key_payload = payload_rsa_2048;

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

  // load engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  for(size_t i = 0; i < 1; i++) {
    if (key_type == 1)
    {
      padMode = RSA_PKCS1_PADDING;
      md = EVP_sha256();
    } else if (key_type == 2)
    {
      padMode =RSA_PKCS1_PADDING;
      md = EVP_sha384();
    } else if (key_type == 3)
    {
      padMode =RSA_PKCS1_PADDING;
      md = EVP_sha512();
    } else if (key_type == 4)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha256();
      salt_len = rsa_sign_vector[i].salt_len;
    } else if (key_type == 5)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha384();
      salt_len = rsa_sign_vector[i].salt_len;
    } else if (key_type == 6)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha512();
      salt_len = rsa_sign_vector[i].salt_len;
    }

    //构造测试数据
    message_len = rsa_sign_vector[i].msg_len;
    tmp_buf = malloc_hbmem(message_len);
    message = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(message, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(message, message_len));

    ret = test_rsa_digest_sign_verify_hobot(testEngine, md, padMode, salt_len,
                                            message, message_len, keyid);
    EXPECT_EQ(ret, 1);
    if (message) {
      free_hbmem(tmp_buf);
    }
  }
  if (keyid >= 0) {
    hb_st_key_invalidate(keyid);
  }
  free_hsm_engine_dynamic(testEngine);

}

TEST_F(CryptoAkcipherSignTest, rsa_digest_hobot_sign_verify_multi_process) {
  const EVP_MD* md = NULL;
  int padMode = 0;
  int salt_len = 0;
  hb_mem_common_buf_t tmp_buf;
  int ret = 0; 
  ENGINE *testEngine = NULL;
  unsigned char *message = NULL;
  int message_len;
  key_serial_t keyid = -1;

  keyid =  hb_st_key_search(KEY_SPEC_USER_KEYRING, "secure-key", key_desc, 
    KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);

  // load engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  for(size_t i = 0; i < 1; i++) {
    if (key_type == 1)
    {
      padMode = RSA_PKCS1_PADDING;
      md = EVP_sha256();
    } else if (key_type == 2)
    {
      padMode =RSA_PKCS1_PADDING;
      md = EVP_sha384();
    } else if (key_type == 3)
    {
      padMode =RSA_PKCS1_PADDING;
      md = EVP_sha512();
    } else if (key_type == 4)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha256();
      salt_len = rsa_sign_vector[i].salt_len;
    } else if (key_type == 5)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha384();
      salt_len = rsa_sign_vector[i].salt_len;
    } else if (key_type == 6)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha512();
      salt_len = rsa_sign_vector[i].salt_len;
    }

    //构造测试数据
    message_len = rsa_sign_vector[i].msg_len;
    tmp_buf = malloc_hbmem(message_len);
    message = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(message, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(message, message_len));

    ret = test_rsa_digest_sign_verify_hobot(testEngine, md, padMode, salt_len,
                                            message, message_len, keyid);
    EXPECT_EQ(ret, 1);
    if (message) {
      free_hbmem(tmp_buf);
    }
  }
  free_hsm_engine_dynamic(testEngine);

}

TEST_F(CryptoAkcipherSignTest, rsa_digest_3rd_sign_verify_static) {
  const EVP_MD* md = NULL;
  int padMode=0;
  hb_mem_common_buf_t tmp_buf;
  int ret = 0; 
  int salt_len = 0;
  ENGINE *testEngine = NULL;
  unsigned char *message = NULL;
  int message_len;

  // load engine
  ret = load_hsm_engine_static(&testEngine);
  EXPECT_EQ(ret, 0);

  for(size_t i = 0; i < 1; i++) {
    if (key_type == 1)
    {
      padMode = RSA_PKCS1_PADDING;
      md = EVP_sha256();
    } else if (key_type == 2)
    {
      padMode =RSA_PKCS1_PADDING;
      md = EVP_sha384();
    } else if (key_type == 3)
    {
      padMode =RSA_PKCS1_PADDING;
      md = EVP_sha512();
    } else if (key_type == 4)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha256();
      salt_len = rsa_sign_vector[i].salt_len;
    } else if (key_type == 5)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha384();
      salt_len = rsa_sign_vector[i].salt_len;
    } else if (key_type == 6)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha512();
      salt_len = rsa_sign_vector[i].salt_len;
    }

    //构造测试数据
    message_len = rsa_sign_vector[i].msg_len;
    tmp_buf = malloc_hbmem(message_len);
    message = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(message, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(message,message_len));

    ret = test_rsa_digest_sign_verify_3rd(testEngine, md, padMode, salt_len,
                                          message, message_len);
    EXPECT_EQ(ret, 1);
    if (message) {
      free_hbmem(tmp_buf);
    }
  }
  free_hsm_engine_static(testEngine);
}


TEST_F(CryptoAkcipherSignTest, rsa_digest_hobot_sign_verify_static) {
  const EVP_MD* md = NULL;
  int padMode = 0;
  int salt_len = 0;
  hb_mem_common_buf_t tmp_buf;
  int ret = 0; 
  ENGINE *testEngine = NULL;
  unsigned char *message = NULL;
  int message_len;
  const char *key_payload = payload_rsa_2048;
  key_serial_t keyid = -1;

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

  // load engine
  ret = load_hsm_engine_static(&testEngine);
  EXPECT_EQ(ret, 0);

  for(size_t i = 0; i < 1; i++) {
    if (key_type == 1)
    {
      padMode = RSA_PKCS1_PADDING;
      md = EVP_sha256();
    } else if (key_type == 2)
    {
      padMode =RSA_PKCS1_PADDING;
      md = EVP_sha384();
    } else if (key_type == 3)
    {
      padMode =RSA_PKCS1_PADDING;
      md = EVP_sha512();
    } else if (key_type == 4)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha256();
      salt_len = rsa_sign_vector[i].salt_len;
    } else if (key_type == 5)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha384();
      salt_len = rsa_sign_vector[i].salt_len;
    } else if (key_type == 6)
    {
      padMode =RSA_PKCS1_PSS_PADDING;
      md = EVP_sha512();
      salt_len = rsa_sign_vector[i].salt_len;
    }

    //构造测试数据
    message_len = rsa_sign_vector[i].msg_len;
    tmp_buf = malloc_hbmem(message_len);
    message = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(message, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(message, message_len));

    ret = test_rsa_digest_sign_verify_hobot(testEngine, md, padMode, salt_len,
                                            message, message_len, keyid);
    EXPECT_EQ(ret, 1);
    if (message) {
      free_hbmem(tmp_buf);
    }
  }
  if (keyid >= 0) {
    hb_st_key_invalidate(keyid);
  }
  free_hsm_engine_static(testEngine);

}


TEST_F(CryptoAkcipherSignTest, rsa_pkey_3rd_sign_verify) {
  hb_mem_common_buf_t tmp_buf;
  int ret = 0; 
  ENGINE *testEngine = NULL;

  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);
  
  RsaParams rsa_p;
  memset(&rsa_p, 0, sizeof(rsa_p));

  for(size_t i = 0; i < 1; i++) {
    rsa_p.key_bitlen = key_size;
    if (key_type == 1)
    {
      rsa_p.padMode = RSA_PKCS1_PADDING;
      rsa_p.md = EVP_sha256();
      rsa_p.digest_len = 32;
    } else if (key_type == 2)
    {
      rsa_p.padMode =RSA_PKCS1_PADDING;
      rsa_p.md = EVP_sha384();
      rsa_p.digest_len = 48;
    } else if (key_type == 3)
    {
      rsa_p.padMode =RSA_PKCS1_PADDING;
      rsa_p.md = EVP_sha512();
      rsa_p.digest_len = 64;
    } else if (key_type == 4)
    {
      rsa_p.padMode =RSA_PKCS1_PSS_PADDING;
      rsa_p.md = EVP_sha256();
      rsa_p.digest_len = 32;
    } else if (key_type == 5)
    {
      rsa_p.padMode =RSA_PKCS1_PSS_PADDING;
      rsa_p.md = EVP_sha384();
      rsa_p.digest_len = 48;
    } else if (key_type == 6)
    {
      rsa_p.padMode =RSA_PKCS1_PSS_PADDING;
      rsa_p.md = EVP_sha512();
      rsa_p.digest_len = 64;
    }

    //构造测试数据
    rsa_p.salt_len = rsa_sign_vector[i].salt_len;

    tmp_buf = malloc_hbmem(rsa_p.digest_len);
    rsa_p.digest = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(rsa_p.digest, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(rsa_p.digest, rsa_p.digest_len));

    ret = test_rsa_pkey_sign_verify_3rd(&rsa_p, testEngine);
    EXPECT_EQ(ret, 1);
    if (rsa_p.digest) {
          free_hbmem(tmp_buf);
      }
  }
  free_hsm_engine_dynamic(testEngine);
}

TEST_F(CryptoAkcipherSignTest, rsa_pkey_hobot_sign_verify) {
  hb_mem_common_buf_t tmp_buf;
  int ret = 0; 
  ENGINE *testEngine = NULL;
  const char *key_payload = payload_rsa_2048; 
  key_serial_t keyid = -1;
  RsaParams rsa_p;
  memset(&rsa_p, 0, sizeof(rsa_p));

  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  if (key_size == 2048) {
    key_payload = payload_rsa_2048;
  } else if (key_size == 3072) {
    key_payload = payload_rsa_3072;
  } else if (key_size == 4096) {
    key_payload = payload_rsa_4096;
  }
  keyid = hb_st_key_add("secure-key", key_desc, key_payload,
                        strlen(key_payload),KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);

  for(size_t i = 0; i < 1; i++) {
    rsa_p.key_bitlen = key_size;
    if (key_type == 1)
    {
      rsa_p.padMode = RSA_PKCS1_PADDING;
      rsa_p.md = EVP_sha256();
    } else if (key_type == 2)
    {
      rsa_p.padMode =RSA_PKCS1_PADDING;
      rsa_p.md = EVP_sha384();
    } else if (key_type == 3)
    {
      rsa_p.padMode =RSA_PKCS1_PADDING;
      rsa_p.md = EVP_sha512();
    } else if (key_type == 4)
    {
      rsa_p.padMode =RSA_PKCS1_PSS_PADDING;
      rsa_p.md = EVP_sha256();
    } else if (key_type == 5)
    {
      rsa_p.padMode =RSA_PKCS1_PSS_PADDING;
      rsa_p.md = EVP_sha384();
    } else if (key_type == 6)
    {
      rsa_p.padMode =RSA_PKCS1_PSS_PADDING;
      rsa_p.md = EVP_sha512();
    }
    //构造测试数据
    rsa_p.digest_len = rsa_sign_vector[i].digest_len;
    tmp_buf = malloc_hbmem(rsa_p.digest_len);
    rsa_p.digest = (unsigned char *)tmp_buf.virt_addr;
    
    EXPECT_EQ(0, hb_get_hwrng(rsa_p.digest, rsa_p.digest_len));
    EXPECT_NE(rsa_p.digest, nullptr);

    rsa_p.salt_len = rsa_sign_vector[i].salt_len;

    ret = test_rsa_pkey_sign_verify_hobot(&rsa_p, testEngine, keyid);
    EXPECT_EQ(ret, 1);
    if (rsa_p.digest) {
      free_hbmem(tmp_buf);
    }
  }
  free_hsm_engine_dynamic(testEngine);

  if (keyid >= 0)
    hb_st_key_invalidate(keyid);
}

TEST_F(CryptoAkcipherSignTest, ecdsa_3rd_sign_hobot_verify) {
  int ret = 0; 
  key_serial_t keyid_pub = -1;
  hb_mem_common_buf_t tmp_buf;
  int keylen = 0;
  ENGINE *testEngine = NULL;
  EcdsaParams *ecdsa_p;
  memset(&ecdsa_p, 0, sizeof(ecdsa_p));
  
  //生成ecdsa pem文件
  ret = create_ecdsa_keypair_pem(key_type, pubkey_path, privkey_path);
  EXPECT_EQ(ret, 0);

  //将pem导入tee
  keylen = key_size;
  keyid_pub = import_key_2_tee(pubkey_path, keylen, key_desc, 
                              TEE_TYPE_ECDSA_PUBLIC_KEY, keylen);
  EXPECT_GE(keyid_pub, 0);

  ecdsa_p->keyid_pub = keyid_pub;

  //测试数据长度从1B-1M
  for (size_t i = 0; i < sizeof(data_length) / sizeof(data_length[0]); i++) {

    //构造测试数据
    ecdsa_p->src_data_len = data_length[i];
    tmp_buf = malloc_hbmem(ecdsa_p->src_data_len);
    ecdsa_p->src_data = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(ecdsa_p->src_data, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(ecdsa_p->src_data, ecdsa_p->src_data_len));

    //3rd sign
    ret = third_party_ecdsa_sign(&ecdsa_p);
    EXPECT_EQ(ret, 0);

    //load engine
    ret = load_hsm_engine_dynamic(&testEngine);
    EXPECT_EQ(ret, 1);

    //hobot verify
    ret = third_party_ecdsa_verify(&ecdsa_p);
    EXPECT_EQ(ret, 0);

    if (keyid_pub >= 0)
      hb_st_key_invalidate(ecdsa_p->keyid_pub);

    if (ecdsa_p->src_data) {
      free_hbmem(tmp_buf);
    }
  }

}

TEST_F(CryptoAkcipherSignTest, ecdsa_hobot_sign_verify) {
  int ret = 0;
  key_serial_t keyid = -1;
  hb_mem_common_buf_t tmp_buf;
  const char *key_payload = payload_ecies_256;
  ENGINE *testEngine = NULL;
  EcdsaParams *ecdsa_p;
  memset(&ecdsa_p, 0, sizeof(ecdsa_p));

  if (key_type == 1 ) {
    key_payload = payload_ecies_256;
  } else if (key_type == 2) {
    key_payload = payload_ecies_384;
  } else if (key_type == 3) {
    key_payload = payload_ecies_521;
  }
  char *key_des = key_desc;

  keyid = hb_st_key_add("secure-key", key_des, key_payload, 
                        strlen(key_payload), KEY_SPEC_USER_KEYRING);
  EXPECT_GE(keyid, 0);
  if (keyid < 0) {
    test_err(TAG, "ecdsa generate key fail");
    hb_st_key_invalidate(keyid);
  }
  ecdsa_p->keyid_pub = keyid;
  
  //测试数据长度从1B-1M
  for (size_t i = 0; i < 1; i++) {
    //构造测试数据
    ecdsa_p->src_data_len = data_length[i];
    tmp_buf = malloc_hbmem(ecdsa_p->src_data_len);
    ecdsa_p->src_data = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(ecdsa_p->src_data, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(ecdsa_p->src_data, ecdsa_p->src_data_len));

    //load engine
    ret = load_hsm_engine_dynamic(&testEngine);
    EXPECT_EQ(ret, 1);

    //hobot sign
    ret = hobot_ecdsa_sign(&ecdsa_p);
    EXPECT_EQ(ret, 0);

    //hobot verify
    ret = hobot_ecdsa_verify(&ecdsa_p);
    EXPECT_EQ(ret, 0);

    if (keyid >= 0)
      hb_st_key_invalidate(keyid);

    if (ecdsa_p->src_data) {
      free_hbmem(tmp_buf);
    }
  }
}

TEST_F(CryptoAkcipherSignTest, ecdsa_digest_3rd_sign_verify) {
  int ret = -1;
  unsigned char *msg = NULL;
  int msg_len;
  const EVP_MD *md;
  ENGINE *testEngine = NULL;
  hb_mem_common_buf_t tmp_buf;

  // load engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  // 测试数据长度从1B-16K
  for (size_t i = 0; i < 1; i++) {
    msg_len = data_length[i];
    tmp_buf = malloc_hbmem(msg_len);
    msg = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(msg, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(msg, msg_len));

    if (key_type == 1) {
      md = EVP_sha256();
      ret = test_ecdsa_digest_sign_verify_3rd(testEngine, P_CURVE_256,
                                              md, msg, msg_len);
    } else if (key_type == 2 ) {
      md = EVP_sha384();
      ret = test_ecdsa_digest_sign_verify_3rd(testEngine, P_CURVE_384,
                                              md, msg, msg_len);
    } else if (key_type == 3 ) {
      md = EVP_sha512();
      ret = test_ecdsa_digest_sign_verify_3rd(testEngine, P_CURVE_521,
                                              md, msg, msg_len);
    }
    EXPECT_EQ(ret, 0);

    if (msg) {
      free_hbmem(tmp_buf);
    }
  }
  free_hsm_engine_dynamic(testEngine);
}

TEST_F(CryptoAkcipherSignTest, ecdsa_digest_hobot_sign_verify) {
  int ret = -1;
  unsigned char *msg = NULL;
  int msg_len;
  ENGINE *testEngine = NULL;
  hb_mem_common_buf_t tmp_buf;

  // 测试数据长度从1B-16K
  for (size_t i = 0; i < 1; i++) {
    msg_len = pt_length[i];
    tmp_buf = malloc_hbmem(msg_len);
    msg = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(msg, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(msg, msg_len));

    if (key_type == 1) {
      ret = test_ecdsa_digest_sign_verify_hobot(testEngine, P_CURVE_256,
                                                EVP_sha256(), msg, msg_len);
    } else if (key_type == 2 ) {
      ret = test_ecdsa_digest_sign_verify_hobot(testEngine, P_CURVE_384,
                                                EVP_sha384(), msg, msg_len);
    } else if (key_type == 3) {
      ret = test_ecdsa_digest_sign_verify_hobot(testEngine, P_CURVE_521,
                                                EVP_sha512(), msg, msg_len);
    }
    EXPECT_EQ(ret, 0);

    if (msg) {
      free_hbmem(tmp_buf);
    }
  }
}

TEST_F(CryptoAkcipherSignTest, ecdsa_pkey_3rd_sign_verify) {
  int ret = -1;
  size_t i = 0;
  unsigned char *digest = NULL;
  int digest_len;
  ENGINE *testEngine = NULL;
  hb_mem_common_buf_t tmp_buf;
  size_t ecdsa_length[3] = {32, 48, 64};

  // 测试数据长度从1B-16K
  for (i = 0; i < sizeof(ecdsa_length) / sizeof(ecdsa_length[0]); i++) {
    digest_len = ecdsa_length[i];
    tmp_buf = malloc_hbmem(digest_len);
    digest = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(digest, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(digest, digest_len));

    if (key_type == 1 ) {
      ret = test_ecdsa_pkey_sign_verify_3rd(testEngine, P_CURVE_256, digest,
                                            digest_len);
    } else if (key_type == 2) {
      ret = test_ecdsa_pkey_sign_verify_3rd(testEngine, P_CURVE_384, digest,
                                            digest_len);
    } else if (key_type == 3 ) {
      ret = test_ecdsa_pkey_sign_verify_3rd(testEngine, P_CURVE_521, digest,
                                            digest_len);
    }
    EXPECT_EQ(ret, 0);

    if (digest) {
      free_hbmem(tmp_buf);
    }
  }
}

TEST_F(CryptoAkcipherSignTest, ecdsa_pkey_hobot_sign_verify) {
  int ret = -1;
  size_t i = 0;
  unsigned char *digest = NULL;
  int digest_len;
  ENGINE *testEngine = NULL;
  hb_mem_common_buf_t tmp_buf;
  size_t ecdsa_length[3] = {32, 48, 64};

  // 测试数据长度从1B-16K
  for ( i= 0; i < sizeof(ecdsa_length) / sizeof(ecdsa_length[0]); i++) {
    digest_len = ecdsa_length[i];
    tmp_buf = malloc_hbmem(digest_len);
    digest = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(digest, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(digest, digest_len));

    if (key_type == 1) {
      ret = test_ecdsa_pkey_sign_verify_hobot(testEngine, P_CURVE_256, digest,
                                              digest_len);
    } else if (key_type == 2) {
      ret = test_ecdsa_pkey_sign_verify_hobot(testEngine, P_CURVE_384, digest,
                                              digest_len);
    } else if (key_type == 3) {
      ret = test_ecdsa_pkey_sign_verify_hobot(testEngine, P_CURVE_521, digest,
                                              digest_len);
    }
    EXPECT_EQ(ret, 0);

    if (digest) {
      free_hbmem(tmp_buf);
    }
  }
}

TEST_F(CryptoAkcipherSignTest, sm2_3rd_sign_hobot_verify) {
  int ret = -1;
  hb_mem_common_buf_t tmp_buf;
  hb_mem_common_buf_t tmp_buf1;
  unsigned char *digest = NULL;
  unsigned char *user_id = NULL;
  int digest_len = 0;
  int user_id_len = 0;
  ENGINE *testEngine = NULL;

  // load engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  for (size_t i = 0; i < 1; i++) {
    digest_len = sm2_sign_vector[i].digest_len;
    user_id_len = sm2_sign_vector[i].usr_id_len;

    tmp_buf = malloc_hbmem(digest_len);
    digest = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(digest, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(digest,digest_len));

    if (user_id_len) {
      tmp_buf1 = malloc_hbmem(user_id_len);
      user_id = (unsigned char *)tmp_buf1.virt_addr;
      EXPECT_NE(user_id, nullptr);
      EXPECT_EQ(0, hb_get_hwrng(user_id, user_id_len));
    }

    ret = test_sm2_sign_verify_3rd(testEngine, digest, digest_len, 
                                    user_id, user_id_len);

    EXPECT_EQ(ret, 1);

    if (digest) {
      free_hbmem(tmp_buf);
    }
    if (user_id) {
      free_hbmem(tmp_buf1);
    }
  }
  free_hsm_engine_dynamic(testEngine);
}

TEST_F(CryptoAkcipherSignTest, sm2_hobot_sign_verify) {
  int ret = -1;
  hb_mem_common_buf_t tmp_buf;
  hb_mem_common_buf_t tmp_buf1;
  unsigned char *digest = NULL;
  unsigned char *id = NULL;
  int digest_len = 0;
  int id_len = 0;
  ENGINE *testEngine = NULL;

  // load engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  for (size_t i = 0; i < 1; i++) {
    digest_len = sm2_sign_vector[i].digest_len;
    id_len = sm2_sign_vector[i].usr_id_len;

    tmp_buf = malloc_hbmem(digest_len);
    digest = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(digest, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(digest, digest_len));

    if (id_len) {
      tmp_buf1 = malloc_hbmem(id_len);
      id = (unsigned char *)tmp_buf1.virt_addr;
      EXPECT_NE(id, nullptr);
      EXPECT_EQ(0, hb_get_hwrng(id, id_len));
    }

    ret =
      test_sm2_sign_verify_hobot(testEngine, digest, digest_len, id, id_len);

    EXPECT_EQ(ret, 1);

    if (digest) {
      free_hbmem(tmp_buf);
    }
    if (id) {
      free_hbmem(tmp_buf1);
    }
  }
  free_hsm_engine_dynamic(testEngine);
}

TEST_F(CryptoAkcipherSignTest, eddsa_3rd_sign_hobot_verify) {
  int ret = -1;
  size_t i;
  unsigned char *msg = NULL;
  int msg_len;
  hb_mem_common_buf_t tmp_buf;
  ENGINE *testEngine = NULL;

  // load engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  for (i = 0; i < 1; i++) {
    msg_len = eddsa_sign_vector[i].msg_len;
    tmp_buf = malloc_hbmem(msg_len);
    msg = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(msg, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(msg, msg_len));
    test_info(TAG,"msg_len:%d",msg_len);
    if (key_type == 1) {
      ret = test_eddsa_sign_verify_3rd(testEngine, X_CURVE_25519,msg,msg_len);
    } else if (key_type == 2) {
      ret = test_eddsa_sign_verify_3rd(testEngine, X_CURVE_448, msg, msg_len);
    }

    EXPECT_EQ(ret, 0);
    if (msg) {
      free_hbmem(tmp_buf);
    }
  }

  free_hsm_engine_dynamic(testEngine);
}

TEST_F(CryptoAkcipherSignTest, eddsa_hobot_sign_verify) {
  int ret = -1;
  size_t i;
  unsigned char *msg = NULL;
  int msg_len;
  hb_mem_common_buf_t tmp_buf;
  ENGINE *testEngine = NULL;
  // load engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  for (i = 0; i < 1; i++) {
    msg_len = eddsa_sign_vector[i].msg_len;
    tmp_buf = malloc_hbmem(msg_len);
    msg = (unsigned char *)tmp_buf.virt_addr;
    EXPECT_NE(msg, nullptr);
    EXPECT_EQ(0, hb_get_hwrng(msg, msg_len));
    if (key_type == 1 ) {
      ret = test_eddsa_sign_verify_hobot(
          testEngine, X_CURVE_25519, eddsa_sign_vector[i].ph_flag,
          eddsa_sign_vector[i].context_len, msg, msg_len);
    } else if (key_type == 2 ) {
      ret = test_eddsa_sign_verify_hobot(
          testEngine, X_CURVE_448, eddsa_sign_vector[i].ph_flag,
          eddsa_sign_vector[i].context_len, msg, msg_len);
    }

    EXPECT_EQ(ret, 0);
    if (msg) {
      free_hbmem(tmp_buf);
    }
  }

  free_hsm_engine_dynamic(testEngine);
}
