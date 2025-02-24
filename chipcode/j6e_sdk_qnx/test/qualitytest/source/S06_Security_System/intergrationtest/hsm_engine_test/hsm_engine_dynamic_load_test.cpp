#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmLoadEngineTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp dynamic load hsm engine API Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown dynamic load hsm engine API Test case\n");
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

TEST_F (HsmLoadEngineTest, DynamicLoadHsmEngine)
{
	int ret;
    unsigned char msg[32] = {0};
	unsigned int msglen = sizeof(msg);
    unsigned char digest[32] = {0};
    unsigned int dLen = sizeof(digest);

	printf("dynamic load hsm engine\n");
	ret = test_dynamic_load_hsm_engine(&testEngine);
	EXPECT_EQ(ret, 1);
	EXPECT_NE(testEngine, (ENGINE *)NULL);

	RAND_bytes(msg, msglen);

	printf("digest with hsm engine\n");
	ret = EVP_Digest(msg, msglen, digest, &dLen, EVP_sha256(), testEngine);
	EXPECT_EQ(ret, 1);

	PRINT_BUFFER("Digest", digest, dLen);

	memset(digest, 0, dLen);

	printf("digest with openssl\n");
	ret = EVP_Digest(msg, msglen, digest, &dLen, EVP_sha256(), NULL);
	EXPECT_EQ(ret, 1);

	PRINT_BUFFER("Digest", digest, dLen);

	test_dynamic_free_hsm_engine(testEngine);
	testEngine = NULL;

	return;
}

