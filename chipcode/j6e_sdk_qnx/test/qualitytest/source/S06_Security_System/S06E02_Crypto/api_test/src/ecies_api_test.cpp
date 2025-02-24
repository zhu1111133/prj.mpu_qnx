/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>

extern "C" {
#include <common.h>
//#include <hsm_engine.h>
#include <hb_crypto.h>
}

using namespace ::testing;

class EciesApiTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase() {
		printf("SetUp ECIES API Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown ECIES API Test case\n");
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

TEST_F (EciesApiTest, EciesEncryptTest)
{
	TEEC_Result ret = 0;
	hb_ecies_config ecies_config;
	key_serial_t keyid = -1;
	uint8_t		share_info1[] = {0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53};
	uint32_t	share_info1_len;
	uint8_t		share_info2[] = {0x2f,0xcf,0x0e,0x24,0x49,0xa6,0xb5,0x25};
	uint32_t	share_info2_len;
	uint8_t 	pt[] = {0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53,0x2f,0xcf,0x0e,0x24,0x49,0xa6,0xb5,0x25};
	size_t 		pt_len;
	uint8_t 	ct[200] = { 0 };
	size_t 		ct_len;
	uint8_t 	ct2[200] = { 0 };
	size_t 		ct2_len;

	pt_len = sizeof(pt);
	ct_len = sizeof(ct);
	share_info1_len = sizeof(share_info1);
	share_info2_len = sizeof(share_info2);

	keyid = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, 256);
	EXPECT_GT(keyid, 0);

	memset(&ecies_config, 0, sizeof(ecies_config));
	ecies_config.key = (uint8_t *)&keyid;
	ecies_config.keylen = sizeof(keyid);
	ecies_config.algo = TA_ALGO_ECIES_P256;
	ecies_config.mode = EN_MODE_ENCRYPT;

	ecies_config.ecies_param.hmac_key_len = 16;
	ecies_config.ecies_param.hmac_hash_mode = TA_ALGO_SHA256;
	ecies_config.ecies_param.kdf_hash_mode = TA_ALGO_SHA256;

	ecies_config.ecies_param.kdf_share_info_data = share_info1;
	ecies_config.ecies_param.kdf_share_info_len = share_info1_len;
	ecies_config.ecies_param.hmac_share_info_data = share_info2;
	ecies_config.ecies_param.hmac_share_info_len = share_info2_len;

	/* 传参正确 */
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 参数ecies_config结构体中algo取超范围值 */
	ecies_config.algo = 0xff;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_config结构体中mode取超范围值 */
	ecies_config.algo = TA_ALGO_ECIES_P256;
	ecies_config.mode = (enum op_mode)0xff;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_config结构体中key为NULL */
	ecies_config.mode = EN_MODE_ENCRYPT;
	ecies_config.key = NULL;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_config结构体中keylen为0 */
	ecies_config.key = (uint8_t *)&keyid;
	ecies_config.keylen = 0;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中kdf_hash_mode取超范围值 */
	ecies_config.keylen = sizeof(keyid);
	ecies_config.ecies_param.kdf_hash_mode = (enum hash_algo)(TA_ALGO_SM3 + 1);
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_hash_mode取超范围值 */
	ecies_config.ecies_param.hmac_hash_mode = (enum hash_algo)(TA_ALGO_SM3 + 1);
	ecies_config.ecies_param.kdf_hash_mode = TA_ALGO_SHA256;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中kdf_share_info_data为NULL */
	ecies_config.ecies_param.hmac_hash_mode = TA_ALGO_SHA256;
	ecies_config.ecies_param.kdf_share_info_data = NULL;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_share_info_data为NULL */
	ecies_config.ecies_param.kdf_share_info_data = share_info1;
	ecies_config.ecies_param.hmac_share_info_data = NULL;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中kdf_share_info_len为-1 */
	ecies_config.ecies_param.hmac_share_info_data = share_info2;
	ecies_config.ecies_param.kdf_share_info_len = -1;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中kdf_share_info_len为1025 */
	ecies_config.ecies_param.kdf_share_info_len = 1025;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_share_info_len为-1 */
	ecies_config.ecies_param.kdf_share_info_len = share_info1_len;
	ecies_config.ecies_param.hmac_share_info_len = -1;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_share_info_len为1025 */
	ecies_config.ecies_param.hmac_share_info_len = 1025;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_key_len为0 */
	ecies_config.ecies_param.hmac_share_info_len = share_info2_len;
	ecies_config.ecies_param.hmac_key_len = 0;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_key_len为129 */
	ecies_config.ecies_param.hmac_key_len = 129;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数in为NULL */
	ecies_config.ecies_param.hmac_key_len = 16;
	ret = hb_crypto_ecies_encrypt(&ecies_config, NULL, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数inlen为0 */
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, 0, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数inlen为16385 */
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, 16385, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数out为NULL */
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, NULL, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数outlen为NULL */
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, NULL);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 密文的长度大于outlen */
	ct_len = pt_len;
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_SHORT_BUFFER);

	/* 传参一样，重复调用 */
	ct_len = sizeof(ct);
	ct2_len = sizeof(ct2);

	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct2, &ct2_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = memcmp(ct, ct2, ct_len);
	EXPECT_NE(ret, 0U);

	crypto_invalidate_key(keyid);

	return;
}

TEST_F (EciesApiTest, EciesDecryptTest)
{
	TEEC_Result ret = 0;
	hb_ecies_config ecies_config;
	key_serial_t keyid = -1;
	uint8_t		share_info1[] = {0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53};
	uint32_t	share_info1_len;
	uint8_t		share_info2[] = {0x2f,0xcf,0x0e,0x24,0x49,0xa6,0xb5,0x25};
	uint32_t	share_info2_len;
	uint8_t 	pt[] = {0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53,0x2f,0xcf,0x0e,0x24,0x49,0xa6,0xb5,0x25};
	size_t 		pt_len;
	uint8_t 	ct[200] = { 0 };
	size_t 		ct_len;
	uint8_t 	dec_pt[20] = { 0 };
	size_t 		dec_pt_len;
	uint8_t 	dec_pt2[20] = { 0 };
	size_t 		dec_pt2_len;

	pt_len = sizeof(pt);
	ct_len = sizeof(ct);
	dec_pt_len = sizeof(dec_pt);
	share_info1_len = sizeof(share_info1);
	share_info2_len = sizeof(share_info2);

	keyid = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, 256);
	EXPECT_GT(keyid, 0);

	memset(&ecies_config, 0, sizeof(ecies_config));
	ecies_config.key = (uint8_t *)&keyid;
	ecies_config.keylen = sizeof(keyid);
	ecies_config.algo = TA_ALGO_ECIES_P256;
	ecies_config.mode = EN_MODE_ENCRYPT;

	ecies_config.ecies_param.hmac_key_len = 16;
	ecies_config.ecies_param.hmac_hash_mode = TA_ALGO_SHA256;
	ecies_config.ecies_param.kdf_hash_mode = TA_ALGO_SHA256;

	ecies_config.ecies_param.kdf_share_info_data = share_info1;
	ecies_config.ecies_param.kdf_share_info_len = share_info1_len;
	ecies_config.ecies_param.hmac_share_info_data = share_info2;
	ecies_config.ecies_param.hmac_share_info_len = share_info2_len;

	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		printf("%s %d: ecies encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ecies_config.mode = EN_MODE_DECRYPT;

	/* 传参正确 */
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 参数in为NULL */
	ret = hb_crypto_ecies_decrypt(&ecies_config, NULL, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数inlen为0 */
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, 0, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数inlen为16582 */
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, 16582, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数out为NULL */
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, NULL, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数outlen为NULL */
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, NULL);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 解密后的数据长度大于outlen */
	dec_pt_len = pt_len - 1;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_SHORT_BUFFER);

	/* 传参一样，重复调用，期望成功，解密后的数据一样 */
	dec_pt_len = sizeof(dec_pt);
	dec_pt2_len = sizeof(dec_pt2);
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt2, &dec_pt2_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = memcmp(dec_pt, dec_pt2, dec_pt_len);
	EXPECT_EQ(ret, 0U);

	/* 参数ecies_config结构体中algo取超范围值 */
	ecies_config.algo = 0xff;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_config结构体中mode取超范围值 */
	ecies_config.algo = TA_ALGO_ECIES_P256;
	ecies_config.mode = (enum op_mode)0xff;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_config结构体中key为NULL */
	ecies_config.mode = EN_MODE_DECRYPT;
	ecies_config.key = NULL;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_config结构体中keylen为0 */
	ecies_config.key = (uint8_t *)&keyid;
	ecies_config.keylen = 0;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中kdf_hash_mode取超范围值 */
	ecies_config.keylen = sizeof(keyid);
	ecies_config.ecies_param.kdf_hash_mode = (enum hash_algo)(TA_ALGO_SM3 + 1);
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_hash_mode取超范围值 */
	ecies_config.ecies_param.hmac_hash_mode = (enum hash_algo)(TA_ALGO_SM3 + 1);
	ecies_config.ecies_param.kdf_hash_mode = TA_ALGO_SHA256;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中kdf_share_info_data为NULL */
	ecies_config.ecies_param.hmac_hash_mode = TA_ALGO_SHA256;
	ecies_config.ecies_param.kdf_share_info_data = NULL;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_share_info_data为NULL */
	ecies_config.ecies_param.kdf_share_info_data = share_info1;
	ecies_config.ecies_param.hmac_share_info_data = NULL;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中kdf_share_info_len为-1 */
	ecies_config.ecies_param.hmac_share_info_data = share_info2;
	ecies_config.ecies_param.kdf_share_info_len = -1;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中kdf_share_info_len为1025 */
	ecies_config.ecies_param.kdf_share_info_len = 1025;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_share_info_len为-1 */
	ecies_config.ecies_param.kdf_share_info_len = share_info1_len;
	ecies_config.ecies_param.hmac_share_info_len = -1;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_share_info_len为1025 */
	ecies_config.ecies_param.hmac_share_info_len = 1025;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_key_len为0 */
	ecies_config.ecies_param.hmac_share_info_len = share_info2_len;
	ecies_config.ecies_param.hmac_key_len = 0;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数ecies_param_t结构体中hmac_key_len为129 */
	ecies_config.ecies_param.hmac_key_len = 129;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 密文数据被篡改，格式保持一致 */
	ecies_config.ecies_param.hmac_key_len = 16;
	ct[1] = ct[1] + 1;
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_GENERIC);

	/* 初始化后未调用hb_crypto_ecies_encrypt，即输入数据的格式不正确，直接调用 */
	get_random(ct, ct_len);
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		printf("%s %d: ecies decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_GENERIC);

	crypto_invalidate_key(keyid);

	return;
}

