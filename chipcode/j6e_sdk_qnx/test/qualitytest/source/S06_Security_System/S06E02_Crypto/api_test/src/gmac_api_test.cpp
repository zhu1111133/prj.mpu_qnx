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
#include <hb_crypto.h>
}

using namespace ::testing;

class GmacApiTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase() {
		printf("SetUp GMAC API Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown GMAC API Test case\n");
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

TEST_F (GmacApiTest, GmacGeneratetTest)
{
	TEEC_Result ret = 0;
	uint8_t msg[] = {0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53,0x2f,0xcf,0x0e};
	size_t 	msg_len;
	uint8_t iv[12] = {0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88};
	uint32_t 	iv_len;
	uint8_t gmac[16];
	size_t gmac_len;
	key_serial_t keyid;
	uint32_t	keytype = 0;
	hb_gmac_config gmac_config;

	iv_len = sizeof(iv);
	msg_len = sizeof(msg);
	gmac_len = sizeof(gmac);

	keytype = TEE_TYPE_AES;
	keyid = crypto_generate_key(keytype, 128);
	EXPECT_GT(keyid, 0);

	gmac_config.algo = TA_ALGO_AES_GMAC;
	gmac_config.iv = iv;
	gmac_config.ivlen = iv_len;
	gmac_config.key = (uint8_t *)&keyid;
	gmac_config.keylen = sizeof(keyid);

	/* 传参正确 */
	ret = hb_crypto_gmac_generate(&gmac_config, msg, msg_len, gmac, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 参数gmac_config为NULL */
	ret = hb_crypto_gmac_generate(NULL, msg, msg_len, gmac, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数gmac_config的结构体中algo取超范围值 */
	gmac_config.algo = 0xff;
	ret = hb_crypto_gmac_generate(&gmac_config, msg, msg_len, gmac, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数gmac_config的结构体中key为NULL */
	gmac_config.algo = TA_ALGO_AES_GMAC;
	gmac_config.key = NULL;
	ret = hb_crypto_gmac_generate(&gmac_config, msg, msg_len, gmac, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数gmac_config的结构体中iv为NULL */
	gmac_config.key = (uint8_t *)&keyid;
	gmac_config.iv = NULL;
	ret = hb_crypto_gmac_generate(&gmac_config, msg, msg_len, gmac, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数gmac_config的结构体中keylen为0 */
	gmac_config.iv = iv;
	gmac_config.keylen = 0;
	ret = hb_crypto_gmac_generate(&gmac_config, msg, msg_len, gmac, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数gmac_config的结构体中ivlen不为12字节 */
	gmac_config.keylen = sizeof(keyid);
	gmac_config.ivlen = 13;
	ret = hb_crypto_gmac_generate(&gmac_config, msg, msg_len, gmac, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数message为NULL */
	gmac_config.ivlen = 12;
	ret = hb_crypto_gmac_generate(&gmac_config, NULL, msg_len, gmac, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数msg_len=0 */
	ret = hb_crypto_gmac_generate(&gmac_config, msg, 0, gmac, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 参数mac为NULL */
	ret = hb_crypto_gmac_generate(&gmac_config, msg, msg_len, NULL, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数mac_len为NULL */
	ret = hb_crypto_gmac_generate(&gmac_config, msg, msg_len, gmac, NULL);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 输出的mac数据长度大于mac_len */
	gmac_len = sizeof(gmac) - 1;
	ret = hb_crypto_gmac_generate(&gmac_config, msg, msg_len, gmac, &gmac_len);
	if (ret != 0) {
		printf("%s %d: gmac generate fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_SHORT_BUFFER);

	crypto_invalidate_key(keyid);

	return;
}

