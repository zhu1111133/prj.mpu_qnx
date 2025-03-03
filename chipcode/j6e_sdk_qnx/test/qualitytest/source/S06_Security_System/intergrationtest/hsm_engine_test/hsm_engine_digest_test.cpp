#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmDigestTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm Digest API Test case1\n");
		test_dynamic_load_hsm_engine(&testEngine);
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm Digest API Test case\n");
		test_dynamic_free_hsm_engine(testEngine);
		testEngine = NULL;
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

#ifndef SHORT_CICD_TEST_TIME
static size_t length[] = {0, 1, 256, 717, 5000, 16384};
#else
static size_t length[] = {1, 128, 717};
#endif

//size_t length[] = {1, 128, 717};
//size_t large_length[] = {SZ_16M, SZ_100M, SZ_1G};
static size_t large_length[] = {SZ_1M-4,	SZ_1M};

#define HASH_TEST_COUNT				8
#define HASH_LARGE_TEST_COUNT		5

static int hsm_engine_digest_test(const EVP_MD *md)
{
	int ret;
	int i;
	size_t len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(length); i++) {
		ret = test_digest(md, testEngine, length[i]);
		EXPECT_EQ(ret, 0);
	}

	for(i = 0; i < HASH_TEST_COUNT; i++) {
		len = get_random_number(1, 5000);
		ret = test_digest(md, testEngine, len);
		EXPECT_EQ(ret, 0);
	}

	return ret;
}

TEST_F (HsmDigestTest, SHA224Test)
{
	int ret;

	ret = hsm_engine_digest_test(EVP_sha224());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA256Test)
{
	int ret;

	ret = hsm_engine_digest_test(EVP_sha256());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA384Test)
{
	int ret;

	ret = hsm_engine_digest_test(EVP_sha384());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA512Test)
{
	int ret;

	ret = hsm_engine_digest_test(EVP_sha512());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA3_224Test)
{
	int ret;

	ret = hsm_engine_digest_test(EVP_sha3_224());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA3_256Test)
{
	int ret;

	ret = hsm_engine_digest_test(EVP_sha3_256());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA3_384Test)
{
	int ret;

	ret = hsm_engine_digest_test(EVP_sha3_384());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA3_512Test)
{
	int ret;

	ret = hsm_engine_digest_test(EVP_sha3_512());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SM3Test)
{
	int ret;

	ret = hsm_engine_digest_test(EVP_sm3());
	EXPECT_EQ(ret, 0);

	return;
}

static int hsm_engine_digest_large_test(const EVP_MD *md)
{
	int ret;
	int i;
	size_t len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(large_length); i++) {
		ret = test_digest(EVP_sha224(), testEngine, large_length[i]);
		EXPECT_EQ(ret, 0);
	}

	for(i = 0; i < HASH_LARGE_TEST_COUNT; i++) {
		len = get_random_number(SZ_64K, SZ_1M);
		ret = test_digest(md, testEngine, len);
		EXPECT_EQ(ret, 0);
	}

	return ret;
}


TEST_F (HsmDigestTest, SHA224LargeTest)
{
	int ret;

	ret = hsm_engine_digest_large_test(EVP_sha224());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA256LargeTest)
{
	int ret;

	ret = hsm_engine_digest_large_test(EVP_sha256());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA384LargeTest)
{
	int ret;

	ret = hsm_engine_digest_large_test(EVP_sha384());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA512LargeTest)
{
	int ret;

	ret = hsm_engine_digest_large_test(EVP_sha512());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA3_224LargeTest)
{
	int ret;

	ret = hsm_engine_digest_large_test(EVP_sha3_224());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA3_256LargeTest)
{
	int ret;

	ret = hsm_engine_digest_large_test(EVP_sha3_256());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA3_384LargeTest)
{
	int ret;

	ret = hsm_engine_digest_large_test(EVP_sha3_384());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SHA3_512LargeTest)
{
	int ret;

	ret = hsm_engine_digest_large_test(EVP_sha3_512());
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmDigestTest, SM3LargeTest)
{
	int ret;

	ret = hsm_engine_digest_large_test(EVP_sm3());
	EXPECT_EQ(ret, 0);

	return;
}

