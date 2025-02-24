#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <gtest/gtest.h>

extern "C" {
#include "common_test.h"
#include "test_vector.h"
}

using namespace ::testing;
class HsmGmacTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase() {
		printf("SetUp Hsm Gmac API Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm Gmac API Test case\n");
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

uint32_t large_length_test[] = {10000, 15111, 16384 };

TEST_F (HsmGmacTest, GmacAes128Test)
{
	int ret;
	int i;
	hb_gmac_config gmac_config;

	memset(&gmac_config, 0, sizeof(gmac_config));

	for(i = 0; i < ARRAY_SIZE(vector_aes128_gmac); i++) {
		gmac_config.algo = vector_aes128_gmac[i].alg;
		gmac_config.iv = vector_aes128_gmac[i].std_iv;
		gmac_config.ivlen = vector_aes128_gmac[i].iv_bytes;
		ret = test_gmac(&gmac_config, vector_aes128_gmac[i].std_key, vector_aes128_gmac[i].key_bytes, 
						vector_aes128_gmac[i].std_msg, vector_aes128_gmac[i].msg_bytes, 
						vector_aes128_gmac[i].std_mac, vector_aes128_gmac[i].mac_bytes);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmGmacTest, GmacAes192Test)
{
	int ret;
	int i;
	hb_gmac_config gmac_config;

	memset(&gmac_config, 0, sizeof(gmac_config));

	for(i = 0; i < ARRAY_SIZE(vector_aes192_gmac); i++) {
		gmac_config.algo = vector_aes192_gmac[i].alg;
		gmac_config.iv = vector_aes192_gmac[i].std_iv;
		gmac_config.ivlen = vector_aes192_gmac[i].iv_bytes;
		ret = test_gmac(&gmac_config, vector_aes192_gmac[i].std_key, vector_aes192_gmac[i].key_bytes, 
						vector_aes192_gmac[i].std_msg, vector_aes192_gmac[i].msg_bytes, 
						vector_aes192_gmac[i].std_mac, vector_aes192_gmac[i].mac_bytes);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmGmacTest, GmacAes256Test)
{
	int ret;
	int i;
	hb_gmac_config gmac_config;

	memset(&gmac_config, 0, sizeof(gmac_config));

	for(i = 0; i < ARRAY_SIZE(vector_aes256_gmac); i++) {
		gmac_config.algo = vector_aes256_gmac[i].alg;
		gmac_config.iv = vector_aes256_gmac[i].std_iv;
		gmac_config.ivlen = vector_aes256_gmac[i].iv_bytes;
		ret = test_gmac(&gmac_config, vector_aes256_gmac[i].std_key, vector_aes256_gmac[i].key_bytes, 
						vector_aes256_gmac[i].std_msg, vector_aes256_gmac[i].msg_bytes, 
						vector_aes256_gmac[i].std_mac, vector_aes256_gmac[i].mac_bytes);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmGmacTest, GmacSm4Test)
{
	int ret;
	int i;
	hb_gmac_config gmac_config;

	memset(&gmac_config, 0, sizeof(gmac_config));

	for(i = 0; i < ARRAY_SIZE(vector_sm4_gmac); i++) {
		gmac_config.algo = vector_sm4_gmac[i].alg;
		gmac_config.iv = vector_sm4_gmac[i].std_iv;
		gmac_config.ivlen = vector_sm4_gmac[i].iv_bytes;
		ret = test_gmac(&gmac_config, vector_sm4_gmac[i].std_key, vector_sm4_gmac[i].key_bytes, 
						vector_sm4_gmac[i].std_msg, vector_sm4_gmac[i].msg_bytes, 
						vector_sm4_gmac[i].std_mac, vector_sm4_gmac[i].mac_bytes);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmGmacTest, GmacAes128LargeTest)
{
	int ret;
	hb_gmac_config gmac_config;
	uint8_t *msg = NULL;
	uint32_t msg_len;
	int i;

	for(i = 0; i < ARRAY_SIZE(large_length_test); i++) {
		msg_len = large_length_test[i];
		msg = (uint8_t *)malloc(msg_len);
		EXPECT_NE(msg, (uint8_t *)NULL);

		memset(&gmac_config, 0, sizeof(gmac_config));
		get_random((void *)msg, msg_len);

		gmac_config.algo = vector_aes128_gmac[0].alg;
		gmac_config.iv = vector_aes128_gmac[0].std_iv;
		gmac_config.ivlen = vector_aes128_gmac[0].iv_bytes;
		ret = test_gmac(&gmac_config, vector_aes128_gmac[0].std_key, vector_aes128_gmac[0].key_bytes, 
						msg, msg_len, NULL, 0);
		EXPECT_EQ(ret, 0);
		free(msg);
	}

	return;
}

TEST_F (HsmGmacTest, GmacAes192LargeTest)
{
	int ret;
	hb_gmac_config gmac_config;
	uint8_t *msg = NULL;
	uint32_t msg_len;
	int i;

	for(i = 0; i < ARRAY_SIZE(large_length_test); i++) {
		msg_len = large_length_test[i];

		msg = (uint8_t *)malloc(msg_len);
		EXPECT_NE(msg, (uint8_t *)NULL);

		memset(&gmac_config, 0, sizeof(gmac_config));
		get_random((void *)msg, msg_len);

		gmac_config.algo = vector_aes192_gmac[0].alg;
		gmac_config.iv = vector_aes192_gmac[0].std_iv;
		gmac_config.ivlen = vector_aes192_gmac[0].iv_bytes;
		ret = test_gmac(&gmac_config, vector_aes192_gmac[0].std_key, vector_aes192_gmac[0].key_bytes, 
						msg, msg_len, NULL, 0);
		EXPECT_EQ(ret, 0);
		free(msg);
	}

	return;
}

TEST_F (HsmGmacTest, GmacAes256LargeTest)
{
	int ret;
	hb_gmac_config gmac_config;
	uint8_t *msg = NULL;
	uint32_t msg_len;
	int i;

	for(i = 0; i < ARRAY_SIZE(large_length_test); i++) {
		msg_len = large_length_test[i];

		msg = (uint8_t *)malloc(msg_len);
		EXPECT_NE(msg, (uint8_t *)NULL);

		memset(&gmac_config, 0, sizeof(gmac_config));
		get_random((void *)msg, msg_len);

		gmac_config.algo = vector_aes256_gmac[0].alg;
		gmac_config.iv = vector_aes256_gmac[0].std_iv;
		gmac_config.ivlen = vector_aes256_gmac[0].iv_bytes;
		ret = test_gmac(&gmac_config, vector_aes256_gmac[0].std_key, vector_aes256_gmac[0].key_bytes, 
						msg, msg_len, NULL, 0);
		EXPECT_EQ(ret, 0);
		free(msg);
	}

	return;
}

TEST_F (HsmGmacTest, GmacSm4LargeTest)
{
	int ret;
	hb_gmac_config gmac_config;
	uint8_t *msg = NULL;
	uint32_t msg_len;
	int i;

	for(i = 0; i < ARRAY_SIZE(large_length_test); i++) {
		msg_len = large_length_test[i];

		msg = (uint8_t *)malloc(msg_len);
		EXPECT_NE(msg, (uint8_t *)NULL);

		memset(&gmac_config, 0, sizeof(gmac_config));
		get_random((void *)msg, msg_len);

		gmac_config.algo = vector_sm4_gmac[0].alg;
		gmac_config.iv = vector_sm4_gmac[0].std_iv;
		gmac_config.ivlen = vector_sm4_gmac[0].iv_bytes;
		ret = test_gmac(&gmac_config, vector_sm4_gmac[0].std_key, vector_sm4_gmac[0].key_bytes, 
						msg, msg_len, NULL, 0);
		EXPECT_EQ(ret, 0);
		free(msg);
	}

	return;
}

