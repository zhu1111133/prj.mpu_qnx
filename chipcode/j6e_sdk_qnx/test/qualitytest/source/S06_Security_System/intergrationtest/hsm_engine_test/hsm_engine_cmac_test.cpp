#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmCmacTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm Cmac API Test case\n");
		test_dynamic_load_hsm_engine(&testEngine);
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm Cmac API Test case\n");
		test_dynamic_free_hsm_engine(testEngine);
		testEngine = NULL;
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
		printf("****************************************************\n");
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};


//size_t length[] = {1, 256, 1024, 5000, 16384, SZ_1M};
//size_t large_length[] = {SZ_16M, SZ_100M};
#ifndef SHORT_CICD_TEST_TIME
static size_t length[] = {0, 2, 16, 17, 48, 256};
#else
static size_t length[] = {0, 2, 16, 17};
#endif
static size_t large_length[] = {SZ_1M-7,	SZ_1M};

//TEST_F (HsmCmacTest, CmacAesOpensslTest)
//{
//	int ret;
//	int i;
//	uint8_t key[16];
//
//	EXPECT_NE(testEngine, (ENGINE *)NULL);
//
//	RAND_bytes(key, sizeof(key));
//
//	for(i = 0; i < ARRAY_SIZE(length); i++) {
//		ret = test_cmac_openssl(EVP_aes_128_cbc(), testEngine, length[i], key, sizeof(key));
//		EXPECT_EQ(ret, 0);
//	}
//
//	return;
//}

#define CMAC_TEST_COUNT				8
#define CMAC_LARGE_TEST_COUNT		5

static int hsm_engine_cmac_test(const EVP_CIPHER *c, uint32_t keylen)
{
	int ret;
	int i;
	uint8_t key[32];
	size_t len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	RAND_bytes(key, keylen);

	for(i = 0; i < ARRAY_SIZE(length); i++) {
		ret = test_cmac(c, testEngine, length[i], key, keylen);
		EXPECT_EQ(ret, 0);
	}

	for(i = 0; i < CMAC_TEST_COUNT; i++) {
		len = get_random_number(1, 5000);
		ret = test_cmac(c, testEngine, len, key, keylen);
		EXPECT_EQ(ret, 0);
	}

	return ret;
}


TEST_F (HsmCmacTest, CmacAes128Test)
{
	int ret;
	ret = hsm_engine_cmac_test(EVP_aes_128_cbc(), 16);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmCmacTest, CmacAes192Test)
{
	int ret;
	ret = hsm_engine_cmac_test(EVP_aes_192_cbc(), 24);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmCmacTest, CmacAes256Test)
{
	int ret;
	ret = hsm_engine_cmac_test(EVP_aes_256_cbc(), 32);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmCmacTest, CmacSm4Test)
{
	int ret;

	ret = hsm_engine_cmac_test(EVP_sm4_cbc(), 16);
	EXPECT_EQ(ret, 0);

	return;
}

static int hsm_engine_cmac_large_test(const EVP_CIPHER *c, uint32_t keylen)
{
	int ret;
	int i;
	uint8_t key[32];
	size_t len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	RAND_bytes(key, sizeof(key));

	for(i = 0; i < ARRAY_SIZE(large_length); i++) {
		ret = test_cmac(c, testEngine, large_length[i], key, keylen);
		EXPECT_EQ(ret, 0);
	}

	for(i = 0; i < CMAC_LARGE_TEST_COUNT; i++) {
		len = get_random_number(SZ_64K, SZ_1M);
		ret = test_cmac(c, testEngine, len, key, keylen);
		EXPECT_EQ(ret, 0);
	}

	return ret;
}


TEST_F (HsmCmacTest, CmacAes128LargeTest)
{
	int ret;
	ret = hsm_engine_cmac_large_test(EVP_aes_128_cbc(), 16);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmCmacTest, CmacAes192LargeTest)
{
	int ret;
	ret = hsm_engine_cmac_large_test(EVP_aes_192_cbc(), 24);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmCmacTest, CmacAes256LargeTest)
{
	int ret;
	ret = hsm_engine_cmac_large_test(EVP_aes_256_cbc(), 32);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmCmacTest, CmacSm4LargeTest)
{
	int ret;

	ret = hsm_engine_cmac_large_test(EVP_sm4_cbc(), 16);
	EXPECT_EQ(ret, 0);

	return;
}

