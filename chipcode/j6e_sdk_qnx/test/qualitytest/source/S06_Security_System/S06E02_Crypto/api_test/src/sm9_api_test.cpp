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

class Sm9ApiTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase() {
		printf("SetUp SM9 API Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown SM9 API Test case\n");
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

TEST_F (Sm9ApiTest, Sm9InitTest)
{
	hb_sm9_config sm9_init_config;
	struct hb_crypto_st context;
	struct hb_crypto_st context_2;
	key_serial_t keyid = -1;
	uint8_t id[] = {0x12, 0x34, 0x56, 0x78};
	size_t id_len;
	TEEC_Result ret;

	id_len = sizeof(id);

	/* 传参正确 */
	memset(&sm9_init_config, 0, sizeof(sm9_init_config));
	sm9_init_config.algo = TA_ALGO_SM9_PKE;
	sm9_init_config.mode = EN_MODE_ENCRYPT;
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.master_keylen = sizeof(keyid);
	sm9_init_config.id = id;
	sm9_init_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }

	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	hb_crypto_sm9_destroy(&context);

	/* 参数context为NULL */
	ret = hb_crypto_sm9_init(NULL, &sm9_init_config);
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sm9_config为NULL */
	ret = hb_crypto_sm9_init(&context, NULL);
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* context不一样，config一样，重复调用 */
	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_sm9_init(&context_2, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	hb_crypto_sm9_destroy(&context);
	hb_crypto_sm9_destroy(&context_2);

	/* 传参一样，重复调用 */
	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);	//?

	hb_crypto_sm9_destroy(&context);

	/* 参数sm9_config中algo取值不支持的模式 */
	sm9_init_config.algo = 0xFF;
	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sm9_config中mode为-1 */
	sm9_init_config.algo = TA_ALGO_SM9_PKE;
	sm9_init_config.mode = (enum op_mode)-1;
	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sm9_config中master_key为NULL */
	sm9_init_config.algo = TA_ALGO_SM9_PKE;
	sm9_init_config.mode = EN_MODE_ENCRYPT;
	sm9_init_config.master_key = NULL;
	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sm9_config中id为NULL */
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.id = NULL;
	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sm9_config中master_keylen与keyid长度不匹配（比如为0） */
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.master_keylen = 0;
	sm9_init_config.id = id;
	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sm9_config中id_len为0 */
	sm9_init_config.master_keylen = sizeof(keyid);
	sm9_init_config.id_len = 0;
	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sm9_config中id_len为8193 */
	sm9_init_config.id_len = 8193;
	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	return;
}

TEST_F (Sm9ApiTest, Sm9EncryptTest)
{
	hb_sm9_config sm9_init_config;
	struct hb_crypto_st context;
	key_serial_t keyid = -1;
	uint8_t id[] = {0x12, 0x34, 0x56, 0x78};
	size_t id_len;
	TEEC_Result ret;
	uint8_t pt[] = {0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53,0x2f,0xcf,0x0e,0x24,0x49,0xa6,0xb5,0x25};
	size_t 	pt_len;
	uint8_t ct[200] = { 0 };
	size_t 	ct_len;
	uint8_t ct_2[200] = { 0 };
	size_t 	ct2_len;

	keyid = crypto_generate_key(TEE_TYPE_SM9_PKE_KEYPAIR, 256);
	EXPECT_GT(keyid, 0);

	id_len = sizeof(id);
	pt_len = sizeof(pt);
	ct_len = sizeof(ct);

	memset(&context, 0, sizeof(context));

	/* 未初始化，直接调用 */
	ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, ct, &ct_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 传参正确 */
	memset(&sm9_init_config, 0, sizeof(sm9_init_config));
	sm9_init_config.algo = TA_ALGO_SM9_PKE;
	sm9_init_config.mode = EN_MODE_ENCRYPT;
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.master_keylen = sizeof(keyid);
	sm9_init_config.id = id;
	sm9_init_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, ct, &ct_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 参数context为NULL */
	ret = hb_crypto_sm9_encrypt(NULL, pt, pt_len, ct, &ct_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数in明文数据为NULL */
	ret = hb_crypto_sm9_encrypt(&context, NULL, pt_len, ct, &ct_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数inlen明文数据长度超过16KB */
	ret = hb_crypto_sm9_encrypt(&context, pt, 17000, ct, &ct_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数out为NULL */
	ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, NULL, &ct_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数outlen为NULL */
	ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, ct, NULL);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 生成的密文长度小大于outlen */
	ct_len = pt_len - 1;
	ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, ct, &ct_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_SHORT_BUFFER);

	/* 传参正确，重复调用，返回成功，输出密文不一样 */
	ct_len = sizeof(ct);
	ct2_len = sizeof(ct_2);

	ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, ct, &ct_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, ct_2, &ct2_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = memcmp(ct, ct_2, ct_len);
	EXPECT_NE((int)ret, 0);

	hb_crypto_sm9_destroy(&context);

	crypto_invalidate_key(keyid);

	return;
}

TEST_F (Sm9ApiTest, Sm9DecryptTest)
{
	hb_sm9_config sm9_init_config;
	struct hb_crypto_st context;
	key_serial_t keyid = -1;
	uint8_t id[] = {0x12, 0x34, 0x56, 0x78};
	size_t id_len;
	TEEC_Result ret;
	uint8_t pt[] = {0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53,0x2f,0xcf,0x0e,0x24,0x49,0xa6,0xb5,0x25};
	size_t 	pt_len;
	uint8_t dec_pt[100] = { 0 };
	size_t 	dec_pt_len;
	uint8_t ct[120] = { 0 };
	size_t 	ct_len;
	uint8_t dec_pt_2[100] = { 0 };
	size_t 	dec_pt_2_len;

	keyid = crypto_generate_key(TEE_TYPE_SM9_PKE_KEYPAIR, 256);
	EXPECT_GT(keyid, 0);

	id_len = sizeof(id);
	pt_len = sizeof(pt);
	ct_len = sizeof(ct);
	dec_pt_len = sizeof(dec_pt);

	memset(&context, 0, sizeof(context));

	/* 未初始化，直接调用 */
	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	memset(&sm9_init_config, 0, sizeof(sm9_init_config));
	sm9_init_config.algo = TA_ALGO_SM9_PKE;
	sm9_init_config.mode = EN_MODE_ENCRYPT;
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.master_keylen = sizeof(keyid);
	sm9_init_config.id = id;
	sm9_init_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, ct, &ct_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	hb_crypto_sm9_destroy(&context);

	memset(&sm9_init_config, 0, sizeof(sm9_init_config));
	sm9_init_config.algo = TA_ALGO_SM9_PKE;
	sm9_init_config.mode = EN_MODE_DECRYPT;
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.master_keylen = sizeof(keyid);
	sm9_init_config.id = id;
	sm9_init_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 传参正确 */
	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);
	EXPECT_EQ(pt_len, dec_pt_len);
	ret = memcmp(pt, dec_pt, pt_len);
	EXPECT_EQ(ret, 0U);

	dec_pt_len = sizeof(dec_pt);

	/* 参数context为NULL */
	ret = hb_crypto_sm9_decrypt(NULL, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数in密文数据为NULL */
	ret = hb_crypto_sm9_decrypt(&context, NULL, ct_len, dec_pt, &dec_pt_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数inlen密文数据长度超过16KB+97 */
	ret = hb_crypto_sm9_decrypt(&context, ct, 16384 + 98, dec_pt, &dec_pt_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数out为NULL */
	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, NULL, &dec_pt_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数outlen为NULL */
	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt, NULL);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 解密后的数据长度小大于outlen */
	dec_pt_len = pt_len - 1;
	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_SHORT_BUFFER);

	/* 传参正确，重复调用，返回成功，校验值的一致性 */
	dec_pt_len = sizeof(dec_pt);
	dec_pt_2_len = sizeof(dec_pt_2);

	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);
	EXPECT_EQ(pt_len, dec_pt_len);
	ret = memcmp(pt, dec_pt, pt_len);
	EXPECT_EQ(ret, 0U);

	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt_2, &dec_pt_2_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);
	EXPECT_EQ(pt_len, dec_pt_2_len);
	ret = memcmp(pt, dec_pt_2, pt_len);
	EXPECT_EQ(ret, 0U);

	dec_pt_len = sizeof(dec_pt);

	/* 传入的密文格式一致，数据被篡改 */
	ct[2] = ct[2] + 1;
	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_GENERIC);

	get_random(ct, ct_len);

	/* 初始化后未调用hb_sm9_encrypt加密，（直接传明文，格式不一致） */
	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_GENERIC);

	hb_crypto_sm9_destroy(&context);

	crypto_invalidate_key(keyid);

	return;
}

TEST_F (Sm9ApiTest, Sm9SignTest)
{
	hb_sm9_config sm9_init_config;
	struct hb_crypto_st context;
	key_serial_t keyid = -1;
	uint8_t id[] = {0x12, 0x34, 0x56, 0x78};
	size_t id_len;
	TEEC_Result ret;
	uint8_t msg[] = {0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53,0x2f,0xcf,0x0e,0x24,0x49,0xa6,0xb5,0x25};
	size_t 	msg_len;
	uint8_t sign[97] = { 0 };
	size_t 	sign_len;
	uint8_t sign_2[97] = { 0 };
	size_t 	sign2_len;

	keyid = crypto_generate_key(TEE_TYPE_SM9_DSA_KEYPAIR, 256);
	EXPECT_GT(keyid, 0);

	id_len = sizeof(id);
	msg_len = sizeof(msg);
	sign_len = sizeof(sign);

	memset(&context, 0, sizeof(context));

	/* 未初始化，直接调用 */
	ret = hb_crypto_sm9_sign(&context, msg, msg_len, sign, &sign_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	memset(&sm9_init_config, 0, sizeof(sm9_init_config));
	sm9_init_config.algo = TA_ALGO_SM9_DSA;
	sm9_init_config.mode = EN_MODE_SIGN;
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.master_keylen = sizeof(keyid);
	sm9_init_config.id = id;
	sm9_init_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 传参正确 */
	ret = hb_crypto_sm9_sign(&context, msg, msg_len, sign, &sign_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 参数context为NULL */
	ret = hb_crypto_sm9_sign(NULL, msg, msg_len, sign, &sign_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数data待签名消息为NULL */
	ret = hb_crypto_sm9_sign(&context, NULL, 0, sign, &sign_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数data_len待签名消息长度超过1K */
	ret = hb_crypto_sm9_sign(&context, msg, 1025, sign, &sign_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sig为NULL */
	ret = hb_crypto_sm9_sign(&context, msg, msg_len, NULL, &sign_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sig_len为NULL */
	ret = hb_crypto_sm9_sign(&context, msg, msg_len, sign, NULL);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 得到的签名数据长度大于sig_len */
	sign_len = sizeof(sign) - 10;
	ret = hb_crypto_sm9_sign(&context, msg, msg_len, sign, &sign_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_SHORT_BUFFER);

	/* 传参正确，重复调用，返回成功，输出签名不一致 */
	sign_len = sizeof(sign);
	sign2_len = sizeof(sign_2);
	ret = hb_crypto_sm9_sign(&context, msg, msg_len, sign, &sign_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_sm9_sign(&context, msg, msg_len, sign_2, &sign2_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = memcmp(sign, sign_2, sign_len);
	EXPECT_NE((int)ret, 0);

	hb_crypto_sm9_destroy(&context);

	crypto_invalidate_key(keyid);

	return;
}

TEST_F (Sm9ApiTest, Sm9VerifyTest)
{
	hb_sm9_config sm9_init_config;
	struct hb_crypto_st context;
	key_serial_t keyid = -1;
	uint8_t id[] = {0x12, 0x34, 0x56, 0x78};
	size_t id_len;
	TEEC_Result ret;
	uint8_t msg[] = {0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53,0x2f,0xcf,0x0e,0x24,0x49,0xa6,0xb5,0x25};
	size_t 	msg_len;
	uint8_t sign[97] = { 0 };
	size_t 	sign_len;
	uint8_t result = 1;

	keyid = crypto_generate_key(TEE_TYPE_SM9_DSA_KEYPAIR, 256);
	EXPECT_GT(keyid, 0);

	id_len = sizeof(id);
	msg_len = sizeof(msg);
	sign_len = sizeof(sign);

	memset(&context, 0, sizeof(context));

	/* 未初始化，直接调用 */
	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sign, sign_len, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 veify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	memset(&sm9_init_config, 0, sizeof(sm9_init_config));
	sm9_init_config.algo = TA_ALGO_SM9_DSA;
	sm9_init_config.mode = EN_MODE_SIGN;
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.master_keylen = sizeof(keyid);
	sm9_init_config.id = id;
	sm9_init_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_sm9_sign(&context, msg, msg_len, sign, &sign_len);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 sign fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	hb_crypto_sm9_destroy(&context);

	memset(&sm9_init_config, 0, sizeof(sm9_init_config));
	sm9_init_config.algo = TA_ALGO_SM9_DSA;
	sm9_init_config.mode = EN_MODE_VERIFY;
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.master_keylen = sizeof(keyid);
	sm9_init_config.id = id;
	sm9_init_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify init fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 传参正确 */
	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sign, sign_len, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 参数context为NULL */
	ret = hb_crypto_sm9_verify(NULL, msg, msg_len, sign, sign_len, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数data待验签消息为NULL */
	ret = hb_crypto_sm9_verify(&context, NULL, msg_len, sign, sign_len, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数data_len待验签消息长度超过1K */
	ret = hb_crypto_sm9_verify(&context, msg, 1025, sign, sign_len, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sig消息签名为NULL */
	ret = hb_crypto_sm9_verify(&context, msg, msg_len, NULL, sign_len, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数sig_len消息签名长度不是97 */
	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sign, 96, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数result为NULL */
	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sign, sign_len, NULL);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 传参正确，重复调用，返回成功，校验值的一致性 */
	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sign, sign_len, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sign, sign_len, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	/* 签名数据被篡改，格式一致 */
	sign[1] = sign[1] + 1;
	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sign, sign_len, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_GENERIC);

	/* 初始化后但未调用hb_sm9_sign签名，签名格式不正确 */	
	sign_len = sizeof(sign);
	get_random(sign, sign_len);
	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sign, sign_len, &result);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 verify fail 0x%x\n", __func__, __LINE__, ret);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_GENERIC);

	hb_crypto_sm9_destroy(&context);

	crypto_invalidate_key(keyid);

	return;
}

TEST_F (Sm9ApiTest, Sm9KeyexchangeTest)
{
	hb_sm9_config sm9_init_config;
	sm9_kep_param sm9_params;
	struct hb_crypto_st context;
	key_serial_t keyid;
	key_serial_t own_eph_keyid = -1;
	key_serial_t peer_eph_keyid = -1;	
	key_serial_t eph_keyid1 = -1;
	key_serial_t eph_keyid2 = -1;
	uint8_t ida[] = {0x12, 0x34, 0x56, 0x78};
	size_t ida_len;
	uint8_t idb[] = {0x95, 0x95, 0x68, 0x09};
	size_t idb_len;
	TEEC_Result ret;
	key_serial_t 	derived_key1 = -1;
	key_serial_t 	derived_key2 = -1;
	uint32_t 	out_len1;
	uint32_t 	out_len2;

	keyid = crypto_generate_key(TEE_TYPE_SM9_KEP_KEYPAIR, 256);
	EXPECT_GT(keyid, 0);

	ida_len = sizeof(ida);
	idb_len = sizeof(idb);

	eph_keyid1 = sm9_generate_tmp_key(keyid, idb, idb_len);
	EXPECT_GT(eph_keyid1, 0);

	eph_keyid2 = sm9_generate_tmp_key(keyid, ida, ida_len);
	EXPECT_GT(eph_keyid2, 0);

	out_len1 = 32;
	out_len2 = 32;

	memset(&sm9_init_config, 0, sizeof(sm9_init_config));
	sm9_init_config.algo = TA_ALGO_SM9_KEP;
	sm9_init_config.mode = EN_MODE_DERIVE;
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.master_keylen = sizeof(keyid);
	sm9_init_config.id = ida;
	sm9_init_config.id_len = ida_len;

	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }

	own_eph_keyid = eph_keyid1;
	peer_eph_keyid = eph_keyid2;

	/* 传参正确 */
	sm9_params.role = SM9_INITIATOR;
	sm9_params.peer_id = idb;
	sm9_params.peer_idlen = idb_len;
	sm9_params.own_eph_key = (uint8_t *)&own_eph_keyid;
	sm9_params.own_eph_keylen = sizeof(own_eph_keyid);
	sm9_params.peer_eph_key = (uint8_t *)&peer_eph_keyid;
	sm9_params.peer_eph_keylen = sizeof(peer_eph_keyid);

	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);
	crypto_invalidate_key(derived_key1);

	/* 参数context为NULL */
	ret = hb_crypto_sm9_keyexchange(NULL, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数param为NULL */
	ret = hb_crypto_sm9_keyexchange(&context, NULL, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数params结构体中role为2 */
	sm9_params.role = 2;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数params结构体中own_eph_key为NULL */
	sm9_params.role = SM9_INITIATOR;
	sm9_params.own_eph_key = NULL;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数params结构体中peer_eph_key为NULL */
	sm9_params.own_eph_key = (uint8_t *)&own_eph_keyid;
	sm9_params.peer_eph_key = NULL;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数params结构体中own_eph_keylen与keyid长度不匹配（如取值0） */
	sm9_params.own_eph_keylen = 0;
	sm9_params.peer_eph_key = (uint8_t *)&peer_eph_keyid;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数params结构体中peer_eph_keylen与keyid长度不匹配（如取值0） */
	sm9_params.own_eph_keylen = sizeof(own_eph_keyid);
	sm9_params.peer_eph_keylen = 0;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数params结构体中peer_id为NULL */
	sm9_params.peer_eph_keylen = sizeof(peer_eph_keyid);
	sm9_params.peer_id = NULL;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数params结构体中peer_idlen为0 */
	sm9_params.peer_id = idb;
	sm9_params.peer_idlen = 0;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数params结构体中peer_idlen为8193 */
	sm9_params.peer_idlen = 8193;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数out_keyid_data为NULL */
	sm9_params.peer_idlen = idb_len;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, NULL, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 参数out_keyid_len为NULL */
	sm9_params.peer_idlen = idb_len;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, NULL);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	/* 返回的keyid长度大于out_keyid_len */
	out_len1 = 6;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_SHORT_BUFFER);

	/* 传参一样，重复调用，期望成功，keyid不一样 */
	out_len1 = 32;
	out_len2 = 32;

	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key2, &out_len2);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	EXPECT_NE(derived_key1, derived_key2);
	crypto_invalidate_key(derived_key1);
	crypto_invalidate_key(derived_key2);

	hb_crypto_sm9_destroy(&context);

	memset(&context, 0, sizeof(context));

	/* 未初始化，直接调用 */
	out_len1 = 32;
	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
    if (ret != 0) {
		printf("%s %d: sm9 exchange fail\n", __func__, __LINE__);
    }
	EXPECT_EQ(ret, (TEEC_Result)TEEC_ERROR_BAD_PARAMETERS);

	crypto_invalidate_key(keyid);
	crypto_invalidate_key(eph_keyid1);
	crypto_invalidate_key(eph_keyid2);

	return;

}

TEST_F (Sm9ApiTest, Sm9DestroyTest)
{
	hb_sm9_config sm9_init_config;
	struct hb_crypto_st context;
	key_serial_t keyid = -1;
	uint8_t id[] = {0x12, 0x34, 0x56, 0x78};
	size_t id_len;
	TEEC_Result ret;

	id_len = sizeof(id);

	/* 参数context为NULL */
	hb_crypto_sm9_destroy(NULL);

	/* 传参正确 */
	memset(&sm9_init_config, 0, sizeof(sm9_init_config));
	sm9_init_config.algo = TA_ALGO_SM9_PKE;
	sm9_init_config.mode = EN_MODE_ENCRYPT;
	sm9_init_config.master_key = (uint8_t *)&keyid;
	sm9_init_config.master_keylen = sizeof(keyid);
	sm9_init_config.id = id;
	sm9_init_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_init_config);
    if (ret != TEEC_SUCCESS) {
		printf("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
    }

	EXPECT_EQ(ret, (TEEC_Result)TEEC_SUCCESS);

	hb_crypto_sm9_destroy(&context);

	/* 传参一样，重复调用 */
	hb_crypto_sm9_destroy(&context);

	return;
}

TEST_F (Sm9ApiTest, Sm9DestroyNoInitTest)
{
	struct hb_crypto_st context_2;

	/* 未初始化，直接调用 */
	hb_crypto_sm9_destroy(&context_2);

	return;
}

