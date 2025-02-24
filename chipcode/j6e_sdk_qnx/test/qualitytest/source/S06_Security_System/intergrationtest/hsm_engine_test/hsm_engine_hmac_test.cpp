#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmHmacTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm Hmac API Test case2\n");
		test_dynamic_load_hsm_engine(&testEngine);
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm Hmac API Test case\n");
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
static size_t length[] = {1, 256, 1000, 5000, 16384};
#else
static size_t length[] = {1, 16, 100};
#endif

//size_t length[] = {256};
static size_t large_length[] = {SZ_1M-3, SZ_1M};

#define HMAC_TEST_COUNT				8
#define HMAC_LARGE_TEST_COUNT		2

static int hsm_engine_hmac_test(const EVP_MD *md, uint32_t keylen)
{
	int ret;
	int i;
	uint8_t key[64];
	size_t len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	RAND_bytes(key, keylen);

	for(i = 0; i < ARRAY_SIZE(length); i++) {
		ret = test_hmac(md, testEngine, length[i], key, keylen);
		EXPECT_EQ(ret, 0);
	}

	for(i = 0; i < HMAC_TEST_COUNT; i++) {
		len = get_random_number(1, 5000);
		ret = test_hmac(md, testEngine, len, key, keylen);
		EXPECT_EQ(ret, 0);
	}

	return ret;
}

TEST_F (HsmHmacTest, HMACSHA224Test)
{
	int ret;

	ret = hsm_engine_hmac_test(EVP_sha224(), 28);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA256Test)
{
	int ret;

	ret = hsm_engine_hmac_test(EVP_sha256(), 32);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA384Test)
{
	int ret;

	ret = hsm_engine_hmac_test(EVP_sha384(), 48);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA512Test)
{
	int ret;

	ret = hsm_engine_hmac_test(EVP_sha512(), 64);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA3_224Test)
{
	int ret;

	ret = hsm_engine_hmac_test(EVP_sha3_224(), 28);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA3_256Test)
{
	int ret;

	ret = hsm_engine_hmac_test(EVP_sha3_256(), 32);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA3_384Test)
{
	int ret;

	ret = hsm_engine_hmac_test(EVP_sha3_384(), 48);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA3_512Test)
{
	int ret;

	ret = hsm_engine_hmac_test(EVP_sha3_512(), 64);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSM3Test)
{
	int ret;

	ret = hsm_engine_hmac_test(EVP_sm3(), 32);
	EXPECT_EQ(ret, 0);

	return;
}

static int hsm_engine_hmac_large_test(const EVP_MD *md, uint32_t keylen)
{
	int ret;
	int i;
	uint8_t key[64];
	size_t len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	RAND_bytes(key, keylen);

	for(i = 0; i < ARRAY_SIZE(large_length); i++) {
		ret = test_hmac(md, testEngine, large_length[i], key, keylen);
		EXPECT_EQ(ret, 0);
	}

	for(i = 0; i < HMAC_LARGE_TEST_COUNT; i++) {
		len = get_random_number(SZ_64K, SZ_1M);
		ret = test_hmac(md, testEngine, len, key, keylen);
		EXPECT_EQ(ret, 0);
	}

	return ret;
}

TEST_F (HsmHmacTest, HMACSHA224LargeTest)
{
	int ret;

	ret = hsm_engine_hmac_large_test(EVP_sha224(), 28);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA256LargeTest)
{
	int ret;

	ret = hsm_engine_hmac_large_test(EVP_sha256(), 32);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA384LargeTest)
{
	int ret;

	ret = hsm_engine_hmac_large_test(EVP_sha384(), 48);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA512LargeTest)
{
	int ret;

	ret = hsm_engine_hmac_large_test(EVP_sha512(), 64);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA3_224LargeTest)
{
	int ret;

	ret = hsm_engine_hmac_large_test(EVP_sha3_224(), 28);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA3_256LargeTest)
{
	int ret;

	ret = hsm_engine_hmac_large_test(EVP_sha3_256(), 32);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA3_384LargeTest)
{
	int ret;

	ret = hsm_engine_hmac_large_test(EVP_sha3_384(), 48);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSHA3_512LargeTest)
{
	int ret;

	ret = hsm_engine_hmac_large_test(EVP_sha3_512(), 64);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmHmacTest, HMACSM3LargeTest)
{
	int ret;

	ret = hsm_engine_hmac_large_test(EVP_sm3(), 32);
	EXPECT_EQ(ret, 0);

	return;
}

