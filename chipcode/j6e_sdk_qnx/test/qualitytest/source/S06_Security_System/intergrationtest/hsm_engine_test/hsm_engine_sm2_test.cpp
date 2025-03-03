#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmSm2Test:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm SM2 API Test case\n");
		test_dynamic_load_hsm_engine(&testEngine);
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm SM2 API Test case\n");
		test_dynamic_free_hsm_engine(testEngine);
		testEngine = NULL;
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
		printf("**********************-*******************************\n");
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

typedef struct {
	size_t msg_len;
	size_t digest_len;
	size_t usr_id_len;
} sm2_sign_test_vector;

typedef struct {
	size_t keylen;
	size_t initiator_id_len;
	size_t responder_id_len;
} sm2_kep_test_vector;

//size_t length[] = {2};
#ifndef SHORT_CICD_TEST_TIME
size_t length[] = {1, 88, 256, 500, 5000, 16287};

sm2_sign_test_vector sm2_sign_vector[] = {
	{1, 		32,		11},
	{16, 		32,		100},	
	{256, 		32,		200},
	{1000, 		32,		0},
	{1024, 		32,		8190},
	{3000, 		32,		5000},
	{4096, 		32,		1024},
	{16384, 	32,		8096},
};

sm2_kep_test_vector sm2_kep_vector[] = {
	{8,		0, 			0},
	{10,	0, 			100},	
	{16,	100, 		0},
	{24,	64, 		128},
	{30,	1024, 		1000},
	{32,	2048, 		4096},	
	{32,	512, 		8191},
	{32,	8191, 		8191},
};

#else
size_t length[] = {1, 128, 16287};

sm2_sign_test_vector sm2_sign_vector[] = {
	{1, 		32,		11},
	{128, 		32,		0},
	{16384, 	32,		8096},
};

sm2_kep_test_vector sm2_kep_vector[] = {
	{8,		0, 			0},
	{24,	0, 			128},
	{32,	2048, 		0},	
	{32,	8191, 		8191},
};

#endif

//TEST_F (HsmSm2Test, Sm2DecryptStdTest)
//{
//	int ret;
//
//	EXPECT_NE(testEngine, (ENGINE *)NULL);
//
//	ret = test_sm2_decrypt_data_std(testEngine);
//	EXPECT_EQ(ret, 0);
//
//	return;
//}

#ifndef SHORT_CICD_TEST_TIME

TEST_F (HsmSm2Test, Sm2EncryptDecryptTest)
{
	int ret;
	int i;	
	unsigned char *pt = NULL;
	int pt_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(length); i++) {
		pt_len = length[i];
		pt = (unsigned char *)malloc(pt_len);
		ASSERT_NE(pt, (uint8_t *)NULL);

		RAND_bytes(pt, pt_len);

		ret = test_sm2_encrypt_decrypt_gen(testEngine, pt, pt_len);

		EXPECT_EQ(ret, 0);
		free(pt);
		pt = NULL;
	}

	return;
}

//TEST_F (HsmSm2Test, Sm2DigestVerifyStdTest)
//{
//	int ret;
//
//	EXPECT_NE(testEngine, (ENGINE *)NULL);
//
//	ret = test_sm2_digest_verify_std(testEngine);
//	EXPECT_EQ(ret, 0);
//
//	return;
//}

TEST_F (HsmSm2Test, Sm2DigestSignVerifyTest)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	unsigned char *id = NULL;
	int msg_len;
	int id_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(sm2_sign_vector); i++) {
		msg_len = sm2_sign_vector[i].msg_len;
		id_len = sm2_sign_vector[i].usr_id_len;

		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);

		if (id_len) {
			id = (unsigned char *)malloc(id_len);
			ASSERT_NE(id, (unsigned char *)NULL);
			RAND_bytes(id, id_len);
		}

		ret = test_sm2_digest_sign_verify_gen(testEngine, msg, msg_len, id, id_len);

		EXPECT_EQ(ret, 0);
		free(msg);
		msg = NULL;
		if (id_len) {
			free(id);
			id = NULL;
		}
	}

	return;
}

//TEST_F (HsmSm2Test, Sm2VerifyStdTest)
//{
//	int ret;
//
//	EXPECT_NE(testEngine, (ENGINE *)NULL);
//
//	ret = test_sm2_verify_std(testEngine);
//	EXPECT_EQ(ret, 0);
//
//	return;
//}

TEST_F (HsmSm2Test, Sm2SignVerifyTest)
{
	int ret;
	int i;
	unsigned char digest[64];
	unsigned char *id = NULL;
	int digest_len;
	int id_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(sm2_sign_vector); i++) {
		digest_len = sm2_sign_vector[i].digest_len;
		id_len = sm2_sign_vector[i].usr_id_len;

		RAND_bytes(digest, digest_len);

		if (id_len) {
			id = (unsigned char *)malloc(id_len);
			ASSERT_NE(id, (unsigned char *)NULL);
			RAND_bytes(id, id_len);
		}

		ret = test_sm2_sign_verify_gen(testEngine, digest, digest_len, id, id_len);

		EXPECT_EQ(ret, 0);
		
		if (id_len) {
			free(id);
			id = NULL;
		}
	}

	return;
}
#endif

TEST_F (HsmSm2Test, Sm2KppTest)
{
	int ret;
	int i;
	unsigned char *initiator_id = NULL;
	unsigned char *responder_id = NULL;
	int initiator_id_len;
	int responder_id_len;
	int keylen;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(sm2_kep_vector); i++) {
		initiator_id_len = sm2_kep_vector[i].initiator_id_len;
		responder_id_len = sm2_kep_vector[i].responder_id_len;
		keylen = sm2_kep_vector[i].keylen;

		if (initiator_id_len) {
			initiator_id = (unsigned char *)malloc(initiator_id_len);
			if (initiator_id == NULL) {
				return;
			}
			RAND_bytes(initiator_id, initiator_id_len);
		} else {
			initiator_id = NULL;
		}

		if (responder_id_len) {
			responder_id = (unsigned char *)malloc(responder_id_len);
			if (responder_id == NULL) {
				if (initiator_id) {
					free(initiator_id);
					initiator_id = NULL;
				}
				return;
			}
			RAND_bytes(responder_id, responder_id_len);
		} else {
			responder_id = NULL;
		}

		ret = test_sm2_derive_gen(testEngine, initiator_id, initiator_id_len, responder_id, responder_id_len, keylen);

		EXPECT_EQ(ret, 0);
		
		if (initiator_id) {
			free(initiator_id);
			initiator_id = NULL;
		}
		if (responder_id) {
			free(responder_id);
			responder_id = NULL;
		}
	}

	return;
}

#ifdef COMPARE_WITH_OPENSSL_TEST
TEST_F (HsmSm2Test, Sm2EncryptDecryptCompareWithOpensslTest)
{
	int ret;
	int i;	
	unsigned char *pt = NULL;
	int pt_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(length); i++) {
		pt_len = length[i];
		if (pt_len < 2) {
			continue;
		}
		pt = (unsigned char *)malloc(pt_len);
		ASSERT_NE(pt, (uint8_t *)NULL);

		RAND_bytes(pt, pt_len);

		ret = test_sm2_encrypt_decrypt_openssl(testEngine, pt, pt_len);

		EXPECT_EQ(ret, 0);
		free(pt);
		pt = NULL;
	}

	return;
}

TEST_F (HsmSm2Test, Sm2SignVerifyTestCompareWithOpenssl)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	unsigned char *id = NULL;
	int msg_len;
	int id_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(sm2_sign_vector); i++) {
		msg_len = sm2_sign_vector[i].digest_len;
		id_len = sm2_sign_vector[i].usr_id_len;

		if (id_len == 0)
			continue;

		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);

		if (id_len) {
			id = (unsigned char *)malloc(id_len);
			EXPECT_NE(id, (unsigned char *)NULL);
			RAND_bytes(id, id_len);
		}

		ret = test_sm2_sign_verify_openssl(testEngine, msg, msg_len, id, id_len);

		EXPECT_EQ(ret, 0);
		
		free(msg);
		msg = NULL;
		if (id_len) {
			free(id);
			id = NULL;
		}
	}

	return;
}


#endif
