/**
 * Copyright 2023 <Copyright hobot>
 * @brief test armce aes/hash with gtest
 * @date 17/10/2023
 * @author jiawei01.wang、wei01.yao
 */
#include <errno.h>
#include <gtest/gtest.h>
#include <openssl/evp.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>
#include <iostream>

#include "com_crypto.h"
#include "common_mem.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "TESTKpp"

class CryptoKppTest : public testing::Test {
 protected:
  static void SetUpTestCase() {
    test_info(TAG, "SetUp KPP Test case");
  }
  static void TearDownTestCase() {
    test_info(TAG, "TearDown KPP Test case");
  }

  virtual void SetUp() {}

  virtual void TearDown() {}
};

TEST_F(CryptoKppTest, ecdh_3rd_hobot) {
  int ret = 0;
	size_t i = 0;
	int keylen = 0;
  ENGINE * testEngine = NULL;

  //load engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  // 循环测试
	for(i = 0; i < sizeof(ecdh_length); i++) {
		keylen = ecdh_length[i];
    if(key_type == 3 ){
      ret = test_ecx_derive_gen(testEngine, P_CURVE_256, keylen);
    } else if(key_type == 4 ){
      ret = test_ecx_derive_gen(testEngine, P_CURVE_384, keylen);
    } else if(key_type == 5 ){
      ret = test_ecx_derive_gen(testEngine, P_CURVE_521, keylen);
    }
    EXPECT_EQ(ret, 0);
	}
  free_hsm_engine_dynamic(testEngine);
}

TEST_F(CryptoKppTest, ecx_3rd_hobot) {
  int ret = 0;
  size_t i = 0;
  int keylen = 0;
  ENGINE *testEngine = NULL;
  //load engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);
  
  // 循环测试
  for(i = 0; i < sizeof(ecdh_length); i++) {
		keylen = ecdh_length[i];
    if (key_type == 1) {
      ret = test_ecx_derive_gen(testEngine, EVP_PKEY_X25519, keylen);
    } else if (key_type == 2) {
      ret = test_ecx_derive_gen(testEngine, EVP_PKEY_X448, keylen);
    }
    EXPECT_EQ(ret, 0);
  }

  free_hsm_engine_dynamic(testEngine);
}

TEST_F (CryptoKppTest, Sm9_Kpp_hobot)
{
	int ret;
	size_t i;	
  uint8_t sm9_id_2[8192];
  uint8_t sm9_id[8192];  
	size_t id1_len;
	size_t id2_len;
  ENGINE *testEngine = NULL;

  // load dynamic engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  // 循环测试
	for(i = 0; i <  sizeof(sm9_kpp_vector) / sizeof(sm9_kpp_vector[0]); i++) {

    id1_len = sm9_kpp_vector[i].id_length;
		id2_len = sm9_kpp_vector[i].msg_length;

    ret = hb_get_hwrng(sm9_id, id1_len);
		EXPECT_EQ(ret, 0);
		ret = hb_get_hwrng(sm9_id_2, id2_len);
		EXPECT_EQ(ret, 0);
		ret = test_sm9_keyexchange(sm9_id, id1_len, sm9_id_2, id2_len, testEngine);
		EXPECT_EQ(ret, 0);
	}
}

TEST_F (CryptoKppTest, Sm2_Kpp_hobot)
{
	int ret =0;
	size_t i;
  unsigned char *initiator_id = NULL;
	unsigned char *responder_id = NULL;
	int initiator_id_len;
	int responder_id_len;
  hb_mem_common_buf_t tmp_buf, tmp_buf1;
	int keylen;
  ENGINE *testEngine = NULL;

  // load dynamic engine
  ret = load_hsm_engine_dynamic(&testEngine);
  EXPECT_EQ(ret, 1);

  // 循环测试 
	for(i = 0; i < 1; i++) {
		initiator_id_len = sm2_kep_vector[i].digest_len;
		responder_id_len = sm2_kep_vector[i].usr_id_len;
		keylen = sm2_kep_vector[i].msg_len;

		if (initiator_id_len) {
      tmp_buf = malloc_hbmem(initiator_id_len);
      initiator_id = (uint8_t *)tmp_buf.virt_addr;
      EXPECT_NE(initiator_id , nullptr);
      EXPECT_EQ(0, hb_get_hwrng(initiator_id , initiator_id_len));
		} 

		if (responder_id_len) {
			tmp_buf1 = malloc_hbmem(responder_id_len);
      responder_id = (uint8_t *)tmp_buf1.virt_addr;
      EXPECT_NE(responder_id , nullptr);
      EXPECT_EQ(0, hb_get_hwrng(responder_id , responder_id_len));
		}

		ret = test_sm2_derive_gen(testEngine, initiator_id, initiator_id_len, 
                            responder_id, responder_id_len, keylen);
		EXPECT_EQ(ret, 0);
		
		if (initiator_id) {
			free_hbmem(tmp_buf);
		}
		if (responder_id) {
			free_hbmem(tmp_buf1);
		}
	}
  free_hsm_engine_dynamic(testEngine);
}
