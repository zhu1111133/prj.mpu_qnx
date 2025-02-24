#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmEccTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm ECC API Test case\n");
		test_dynamic_load_hsm_engine(&testEngine);
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm ECC API Test case\n");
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

#define 	ECDSA_SHA224	0X100
#define 	ECDSA_SHA256	0X101
#define 	ECDSA_SHA384	0X102
#define 	ECDSA_SHA512	0X103

#ifndef SHORT_CICD_TEST_TIME
size_t ecdh_length[] = {8, 10, 32, 40, 48, 66};
#else
size_t ecdh_length[] = {16};
#endif

typedef struct {
	size_t msg_len;
	size_t digest_len;
	int    diest_algo;
} ecdsa_sign_test_vector;

ecdsa_sign_test_vector ecdsa_sign_vector[] = {
	{1, 		28,		ECDSA_SHA224},
	{16, 		32,		ECDSA_SHA256},
	{256, 		48,		ECDSA_SHA384},
	{1000, 		64,		ECDSA_SHA512},
	{3001, 		28,		ECDSA_SHA224},	
	{16384, 	48,   	ECDSA_SHA384},
	{66666, 	64,   	ECDSA_SHA512},
};


const EVP_MD* get_evp_md(int digest_algorithm) {
    switch (digest_algorithm) {
        case ECDSA_SHA224:
            return EVP_sha224();

        case ECDSA_SHA256:
            return EVP_sha256();

        case ECDSA_SHA384:
            return EVP_sha384();

        case ECDSA_SHA512:
            return EVP_sha512();

        default:
            printf("Unknown digest encountered");
            return NULL;
    }
}

#ifndef SHORT_CICD_TEST_TIME

TEST_F (HsmEccTest, EcdsaP256DigestSignVerifyGenTest)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	int msg_len;
	const EVP_MD* md = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		msg_len = ecdsa_sign_vector[i].msg_len;
		md = get_evp_md(ecdsa_sign_vector[i].diest_algo);
		EXPECT_NE(md, (EVP_MD *)NULL);

		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);

		ret = test_ecdsa_digest_sign_verify_gen(testEngine, P_CURVE_256, md, msg, msg_len);

		EXPECT_EQ(ret, 0);

		free(msg);
		msg = NULL;
	}

	return;
}

TEST_F (HsmEccTest, EcdsaP384DigestSignVerifyGenTest)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	int msg_len;
	const EVP_MD* md = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		msg_len = ecdsa_sign_vector[i].msg_len;
		md = get_evp_md(ecdsa_sign_vector[i].diest_algo);
		EXPECT_NE(md, (EVP_MD *)NULL);

		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);

		ret = test_ecdsa_digest_sign_verify_gen(testEngine, P_CURVE_384, md, msg, msg_len);

		EXPECT_EQ(ret, 0);

		free(msg);
		msg = NULL;
	}

	return;
}

TEST_F (HsmEccTest, EcdsaP521DigestSignVerifyGenTest)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	int msg_len;
	const EVP_MD* md = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		msg_len = ecdsa_sign_vector[i].msg_len;
		md = get_evp_md(ecdsa_sign_vector[i].diest_algo);
		EXPECT_NE(md, (EVP_MD *)NULL);

		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);

		ret = test_ecdsa_digest_sign_verify_gen(testEngine, P_CURVE_521, md, msg, msg_len);

		EXPECT_EQ(ret, 0);

		free(msg);
		msg = NULL;
	}

	return;
}

TEST_F (HsmEccTest, EcdsaP256SignVerifyGenTest)
{
	int ret;
	int i;
	unsigned char digest[64];
	int digest_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		digest_len = ecdsa_sign_vector[i].digest_len;
		RAND_bytes(digest, digest_len);

		ret = test_ecdsa_pkey_sign_verify_gen(testEngine, P_CURVE_256, digest, digest_len);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmEccTest, EcdsaP384SignVerifyGenTest)
{
	int ret;
	int i;
	unsigned char digest[64];
	int digest_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		digest_len = ecdsa_sign_vector[i].digest_len;

		RAND_bytes(digest, digest_len);

		ret = test_ecdsa_pkey_sign_verify_gen(testEngine, P_CURVE_384, digest, digest_len);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmEccTest, EcdsaP521SignVerifyGenTest)
{
	int ret;
	int i;
	unsigned char digest[64];
	int digest_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		digest_len = ecdsa_sign_vector[i].digest_len;
		RAND_bytes(digest, digest_len);

		ret = test_ecdsa_pkey_sign_verify_gen(testEngine, P_CURVE_521, digest, digest_len);
		EXPECT_EQ(ret, 0);
	}

	return;
}
#endif

TEST_F (HsmEccTest, EcdhP256Test)
{
	int ret;
	int i;
	int keylen;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdh_length); i++) {
		keylen = ecdh_length[i];
		ret = test_ecdh_derive_gen(testEngine, P_CURVE_256, keylen);

		EXPECT_EQ(ret, 0);
	}
	
	return;
}

TEST_F (HsmEccTest, EcdhP384Test)
{
	int ret;
	int i;
	int keylen;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdh_length); i++) {
		keylen = ecdh_length[i];
		ret = test_ecdh_derive_gen(testEngine, P_CURVE_384, keylen);
		EXPECT_EQ(ret, 0);
	}
	
	return;
}


TEST_F (HsmEccTest, EcdhP521Test)
{
	int ret;
	int i;
	int keylen;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdh_length); i++) {
		keylen = ecdh_length[i];
		ret = test_ecdh_derive_gen(testEngine, P_CURVE_521, keylen);
		EXPECT_EQ(ret, 0);
	}

	return;
}

#ifdef COMPARE_WITH_OPENSSL_TEST
TEST_F (HsmEccTest, EcdsaP256DigestSignVerifyOpensslTest)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	int msg_len;
	const EVP_MD* md = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		msg_len = ecdsa_sign_vector[i].msg_len;
		md = get_evp_md(ecdsa_sign_vector[i].diest_algo);
		EXPECT_NE(md, (EVP_MD *)NULL);

		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);

		ret = test_ecdsa_digest_sign_verify_openssl(testEngine, P_CURVE_256, md, msg, msg_len);

		EXPECT_EQ(ret, 0);

		free(msg);
		msg = NULL;
	}

	return;
}

TEST_F (HsmEccTest, EcdsaP384DigestSignVerifyOpensslTest)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	int msg_len;
	const EVP_MD* md = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		msg_len = ecdsa_sign_vector[i].msg_len;
		md = get_evp_md(ecdsa_sign_vector[i].diest_algo);
		EXPECT_NE(md, (EVP_MD *)NULL);

		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);

		ret = test_ecdsa_digest_sign_verify_openssl(testEngine, P_CURVE_384, md, msg, msg_len);

		EXPECT_EQ(ret, 0);

		free(msg);
		msg = NULL;
	}

	return;
}

TEST_F (HsmEccTest, EcdsaP521DigestSignVerifyOpensslTest)
{
	int ret;
	int i;
	unsigned char *msg = NULL;
	int msg_len;
	const EVP_MD* md = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		msg_len = ecdsa_sign_vector[i].msg_len;
		md = get_evp_md(ecdsa_sign_vector[i].diest_algo);
		EXPECT_NE(md, (EVP_MD *)NULL);

		msg = (unsigned char *)malloc(msg_len);
		ASSERT_NE(msg, (unsigned char *)NULL);

		RAND_bytes(msg, msg_len);

		ret = test_ecdsa_digest_sign_verify_openssl(testEngine, P_CURVE_521, md, msg, msg_len);

		EXPECT_EQ(ret, 0);

		free(msg);
		msg = NULL;
	}

	return;
}

TEST_F (HsmEccTest, EcdsaP256SignVerifyOpensslTest)
{
	int ret;
	int i;
	unsigned char digest[64];
	int digest_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		digest_len = ecdsa_sign_vector[i].digest_len;

		RAND_bytes(digest, digest_len);

		ret = test_ecdsa_pkey_sign_verify_openssl(testEngine, P_CURVE_256, digest, digest_len);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmEccTest, EcdsaP384SignVerifyOpensslTest)
{
	int ret;
	int i;
	unsigned char digest[64];
	int digest_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		digest_len = ecdsa_sign_vector[i].digest_len;

		RAND_bytes(digest, digest_len);

		ret = test_ecdsa_pkey_sign_verify_openssl(testEngine, P_CURVE_384, digest, digest_len);
		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmEccTest, EcdsaP521SignVerifyOpensslTest)
{
	int ret;
	int i;
	unsigned char digest[64];
	int digest_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdsa_sign_vector); i++) {
		digest_len = ecdsa_sign_vector[i].digest_len;

		RAND_bytes(digest, digest_len);

		ret = test_ecdsa_pkey_sign_verify_openssl(testEngine, P_CURVE_521, digest, digest_len);
		EXPECT_EQ(ret, 0);
	}

	return;
}

#if 1
TEST_F (HsmEccTest, EcdhP256CompareWithOpensslTest)
{
	int ret;
	int i;
	int keylen;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdh_length); i++) {
		keylen = ecdh_length[i];
		ret = test_ecdh_derive_openssl(testEngine, P_CURVE_256, keylen);
		EXPECT_EQ(ret, 0);
	}
	
	return;
}

TEST_F (HsmEccTest, EcdhP384CompareWithOpensslTest)
{
	int ret;
	int i;
	int keylen;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdh_length); i++) {
		keylen = ecdh_length[i];
		ret = test_ecdh_derive_openssl(testEngine, P_CURVE_384, keylen);
		EXPECT_EQ(ret, 0);
	}
	
	return;
}

TEST_F (HsmEccTest, EcdhP521CompareWithOpensslTest)
{
	int ret;
	int i;
	int keylen;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for(i = 0; i < ARRAY_SIZE(ecdh_length); i++) {
		keylen = ecdh_length[i];
		ret = test_ecdh_derive_openssl(testEngine, P_CURVE_521, keylen);
		EXPECT_EQ(ret, 0);
	}
	
	return;
}
#endif
#endif
