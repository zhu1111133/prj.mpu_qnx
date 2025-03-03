#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmGcmTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm GCM API Test case\n");
		test_dynamic_load_hsm_engine(&testEngine);
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm GCM  API Test case\n");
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

const uint8_t std_gcm_iv[12] = {0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88};
const uint8_t std_gcm_tag[32]= {0xfe,0xff,0xe9,0x92,0x86,0x65,0x73,0x1c,0x6d,0x6a,0x8f,0x94,0x67,0x30,0x83,0x08};

typedef struct {
	uint32_t pt_len;
	uint32_t iv_len;
	uint32_t aad_len;
	uint32_t tag_len;
} gcm_test_vector;

gcm_test_vector gcm_vector[] = {
	{2, 	12, 	0, 		16},
	{16, 	12, 	16, 	16},
	{101, 	12, 	128, 	14},
	{4096, 	12, 	0, 		16},
	{16384, 12, 	1024, 	13},
};

gcm_test_vector gcm_vector_large[] = {
	{SZ_1M-10, 	12, 	256, 	15},
	{SZ_1M, 	12, 	512, 	14},
};

#define GCM_TEST_COUNT				6
#define GCM_LARGE_TEST_COUNT		4
#define GCM_COMPARE_TEST_COUNT		10

static unsigned char aad[1024];

static int hsm_engine_gcm_test(const EVP_CIPHER *cipher, uint32_t key_length)
{
	int ret = 0;
	int i;
	unsigned char *pt = NULL;
	int pt_len;
	int aad_len;
	int tag_len;
	int iv_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	pt = (unsigned char *)malloc(16384);
	if (pt == NULL) {
		return -1;
	}

	for (i = 0; i < ARRAY_SIZE(gcm_vector); i++) {
		pt_len = gcm_vector[i].pt_len;
		aad_len = gcm_vector[i].aad_len;
		tag_len = gcm_vector[i].tag_len;
		iv_len = gcm_vector[i].iv_len;

		RAND_bytes(pt, pt_len);
		RAND_bytes(aad, aad_len);

		ret = test_gcm_no_openssl(testEngine, cipher, pt, pt_len, aad, aad_len, NULL, key_length, 
						std_gcm_iv, iv_len, std_gcm_tag, tag_len, 0);
		EXPECT_EQ(ret, 0);
	}

	for (i = 0; i < GCM_TEST_COUNT; i++) {
		pt_len = get_random_number(1, 16384);
		aad_len = get_random_number(0, 1024);
		tag_len = get_random_number(12, 16);
		iv_len = 12;

		RAND_bytes(pt, pt_len);
		RAND_bytes(aad, aad_len);

		ret = test_gcm_no_openssl(testEngine, cipher, pt, pt_len, aad, aad_len, NULL, key_length, 
						std_gcm_iv, iv_len, std_gcm_tag, tag_len, 1);
		EXPECT_EQ(ret, 0);
	}

	free(pt);
	pt = NULL;

	return ret;
}

TEST_F (HsmGcmTest, GcmAes128Test)
{
	int ret;

	ret = hsm_engine_gcm_test(EVP_aes_128_gcm(), 16);	
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmGcmTest, GcmAes192Test)
{
	int ret;

	ret = hsm_engine_gcm_test(EVP_aes_192_gcm(), 24);	
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmGcmTest, GcmAes256Test)
{
	int ret;

	ret = hsm_engine_gcm_test(EVP_aes_256_gcm(), 32);	
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmGcmTest, GcmSm4Test)
{
	int ret;

	ret = hsm_engine_gcm_test(EVP_sm4_gcm(), 16);	
	EXPECT_EQ(ret, 0);

	return;
}

static int hsm_engine_gcm_large_test(const EVP_CIPHER *cipher, uint32_t key_length)
{
	int ret = 0;
	int i;
	unsigned char *pt = NULL;
	int pt_len;
	int aad_len;
	int tag_len;
	int iv_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	pt = (unsigned char *)malloc(SZ_1M);
	if (pt == NULL) {
		return -1;
	}

	for (i = 0; i < GCM_LARGE_TEST_COUNT; i++) {
		pt_len = get_random_number(SZ_64K, SZ_1M);
		aad_len = get_random_number(0, 1024);
		tag_len = get_random_number(12, 16);
		iv_len = 12;

		RAND_bytes(pt, pt_len);
		RAND_bytes(aad, aad_len);

		ret = test_gcm_no_openssl(testEngine, cipher, pt, pt_len, aad, aad_len, NULL, key_length, 
						std_gcm_iv, iv_len, std_gcm_tag, tag_len, 1);
		EXPECT_EQ(ret, 0);
	}

	free(pt);
	pt = NULL;

	return ret;
}


TEST_F (HsmGcmTest, GcmAes128LargeTest)
{
	int ret;

	ret = hsm_engine_gcm_large_test(EVP_aes_128_gcm(), 16);	
	EXPECT_EQ(ret, 0);

	return;
}



TEST_F (HsmGcmTest, GcmAes192LargeTest)
{
	int ret;

	ret = hsm_engine_gcm_large_test(EVP_aes_192_gcm(), 24);	
	EXPECT_EQ(ret, 0);

	return;
}



TEST_F (HsmGcmTest, GcmAes256LargeTest)
{
	int ret;

	ret = hsm_engine_gcm_large_test(EVP_aes_256_gcm(), 32);	
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmGcmTest, GcmSm4LargeTest)
{
	int ret;

	ret = hsm_engine_gcm_large_test(EVP_sm4_gcm(), 16);	
	EXPECT_EQ(ret, 0);

	return;
}

static int hsm_engine_gcm_openssl_compare_test(const EVP_CIPHER *cipher, uint32_t key_length)
{
	int ret = 0;
	int i;	
	unsigned char *pt = NULL;
	int pt_len;
	int aad_len;
	int tag_len;
	int iv_len;
	uint8_t key[32];

	EXPECT_NE(testEngine, (ENGINE *)NULL);
	RAND_bytes(key, key_length);

	pt = (unsigned char *)malloc(SZ_128K);
	if (pt == NULL) {
		return -1;
	}

	for(i = 0; i < GCM_COMPARE_TEST_COUNT; i++) {
		pt_len = get_random_number(1, SZ_128K);
		aad_len = get_random_number(0, 1024);
		tag_len = 16;
		iv_len = 12;

		RAND_bytes(pt, pt_len);
		RAND_bytes(aad, aad_len);

		ret = test_gcm_compare_with_openssl(testEngine, cipher, pt, pt_len, aad, aad_len, key, key_length, 
						std_gcm_iv, iv_len, std_gcm_tag, tag_len, 0);
		EXPECT_EQ(ret, 0);

		ret = test_gcm_compare_with_openssl(testEngine, cipher, pt, pt_len, aad, aad_len, key, key_length, 
						std_gcm_iv, iv_len, std_gcm_tag, tag_len, 1);
		EXPECT_EQ(ret, 0);
	}

	free(pt);
	pt = NULL;

	return ret;
}


TEST_F (HsmGcmTest, GcmAes128TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_gcm_openssl_compare_test(EVP_aes_128_gcm(), 16);	
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmGcmTest, GcmAes192TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_gcm_openssl_compare_test(EVP_aes_192_gcm(), 24);	
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmGcmTest, GcmAes256TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_gcm_openssl_compare_test(EVP_aes_256_gcm(), 32);	
	EXPECT_EQ(ret, 0);

	return;
}

