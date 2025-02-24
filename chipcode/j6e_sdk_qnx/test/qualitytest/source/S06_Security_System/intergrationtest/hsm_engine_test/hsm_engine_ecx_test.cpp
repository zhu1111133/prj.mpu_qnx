#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmEcxTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm Ecx API Test case\n");
		test_dynamic_load_hsm_engine(&testEngine);
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm Ecx API Test case\n");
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

#define ECX_COMPARE_TEST_COUNT		10

size_t x255519_length[] = {8, 10, 20, 32};
size_t x448_length[] = {12, 16, 20, 56};

TEST_F (HsmEcxTest, X25519Test)
{
	int ret;
	int i;
	int keylen;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(x255519_length); i++) {
		keylen = x255519_length[i];

		ret = test_ecx_derive_gen(testEngine, EVP_PKEY_X25519, keylen);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmEcxTest, X448Test)
{
	int ret;
	int i;
	int keylen;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(x448_length); i++) {
		keylen = x448_length[i];

		ret = test_ecx_derive_gen(testEngine, EVP_PKEY_X448, keylen);
		EXPECT_EQ(ret, 0);
	}

	return;
}

#ifdef COMPARE_WITH_OPENSSL_TEST
TEST_F (HsmEcxTest, X25519CompareWithOpensslTest)
{
	int ret;
	int i;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ECX_COMPARE_TEST_COUNT; i++) {
		ret = test_ecx_derive_openssl(testEngine, EVP_PKEY_X25519, 32);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmEcxTest, X448CompareWithOpensslTest)
{
	int ret;
	int i;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ECX_COMPARE_TEST_COUNT; i++) {
		ret = test_ecx_derive_openssl(testEngine, EVP_PKEY_X448, 56);
		EXPECT_EQ(ret, 0);
	}

	return;
}

#endif
