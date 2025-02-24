#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}

using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmEddsaTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm EDDSA API Test case\n");
		test_dynamic_load_hsm_engine(&testEngine);
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm EDDSA API Test case\n");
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

typedef struct {
	size_t msg_len;
	int  ph_flag;
	size_t context_len;
} eddsa_sign_test_vector;

eddsa_sign_test_vector eddsa_sign_vector[] = {
	{1, 		0,		0},
	{16, 		0,		100},
	{110, 		1,		0},
	{200, 		1,		255},
	{256, 		0,		120},
	{512, 		1,		0},
	{1024, 		0,		255},
};

#if 0
static uint8_t ed448_priv[] = {
	0xC4, 0xEA, 0xB0, 0x5D, 0x35, 0x70, 0x07, 0xC6, 0x32, 0xF3, 0xDB, 0xB4,
	0x84, 0x89, 0x92, 0x4D, 0x55, 0x2B, 0x08, 0xFE, 0x0C, 0x35, 0x3A, 0x0D,
	0x4A, 0x1F, 0x00, 0xAC, 0xDA, 0x2C, 0x46, 0x3A, 0xFB, 0xEA, 0x67, 0xC5,
	0xE8, 0xD2, 0x87, 0x7C, 0x5E, 0x3B, 0xC3, 0x97, 0xA6, 0x59, 0x94, 0x9E,
	0xF8, 0x02, 0x1E, 0x95, 0x4E, 0x0A, 0x12, 0x27, 0x4E
};
#endif

#ifndef SHORT_CICD_TEST_TIME

TEST_F (HsmEddsaTest, Ed25519StdTest)
{
	int ret;

	EXPECT_NE(testEngine, (ENGINE *)NULL);
	ret = test_ed25519_std(testEngine);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmEddsaTest, Ed25519GenKeyTest)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	int msg_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(eddsa_sign_vector); i++) {
		msg_len = eddsa_sign_vector[i].msg_len;
		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);
	
		ret = test_eddsa_sign_verify_gen(testEngine, X_CURVE_25519, eddsa_sign_vector[i].ph_flag, eddsa_sign_vector[i].context_len, msg, msg_len);
	
		EXPECT_EQ(ret, 0);
		if (msg) {
			free(msg);
			msg = NULL;
		}
	}

	return;
}

TEST_F (HsmEddsaTest, Ed448GenKeyTest)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	int msg_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(eddsa_sign_vector); i++) {
		msg_len = eddsa_sign_vector[i].msg_len;
		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);
	
		ret = test_eddsa_sign_verify_gen(testEngine, X_CURVE_448, eddsa_sign_vector[i].ph_flag, eddsa_sign_vector[i].context_len, msg, msg_len);
	
		EXPECT_EQ(ret, 0);
		if (msg) {
			free(msg);
			msg = NULL;
		}
	}

	return;
}

#endif

#ifdef COMPARE_WITH_OPENSSL_TEST
TEST_F (HsmEddsaTest, Ed25519TestCompareWithOpenssl)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	int msg_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(eddsa_sign_vector); i++) {
		msg_len = eddsa_sign_vector[i].msg_len;
		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);
	
		ret = test_eddsa_sign_verify_openssl(testEngine, X_CURVE_25519, msg, msg_len);
	
		EXPECT_EQ(ret, 0);
		if (msg) {
			free(msg);
			msg = NULL;
		}
	}

	return;
}

TEST_F (HsmEddsaTest, Ed448TestCompareWithOpenssl)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	int msg_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(eddsa_sign_vector); i++) {
		msg_len = eddsa_sign_vector[i].msg_len;
		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);
	
		ret = test_eddsa_sign_verify_openssl(testEngine, X_CURVE_448, msg, msg_len);
	
		EXPECT_EQ(ret, 0);
		if (msg) {
			free(msg);
			msg = NULL;
		}
	}

	return;
}

#endif
