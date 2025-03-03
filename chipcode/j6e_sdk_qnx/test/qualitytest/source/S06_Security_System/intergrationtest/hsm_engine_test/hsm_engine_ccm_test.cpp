#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmCcmTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm CCM API Test case\n");
		test_dynamic_load_hsm_engine(&testEngine);
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm CCM API Test case\n");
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

const uint8_t std_ccm_iv[16] = {0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88,0xfe,0xff,0xe9,0x92};
const uint8_t std_ccm_tag[32]= {0xfe,0xff,0xe9,0x92,0x86,0x65,0x73,0x1c,0x6d,0x6a,0x8f,0x94,0x67,0x30,0x83,0x08};

typedef struct {
	uint32_t pt_len;
	uint32_t iv_len;
	uint32_t aad_len;
	uint32_t tag_len;
} ccm_test_vector;

ccm_test_vector ccm_vector[] = {
	{1, 	7, 		0, 		4},
	{16, 	9, 		16, 	8},
	{101, 	10, 	128, 	10},
	{4096, 	11, 	256, 	12},
	{5000, 	12, 	1024, 	14},
	{16384, 13, 	800, 	16},
};

ccm_test_vector ccm_vector_large[] = {
	{SZ_1M-5, 	7, 		128, 	8},
	{SZ_1M, 	9, 		100, 	10},
};

//TEST_F (HsmCcmTest, CcmAes128OpensslAad0Test)
//{
//	int ret;
//
//	ret = test_ccm_openssl_aad_0(EVP_aes_128_ccm());
//
//	EXPECT_EQ(ret, 0);
//
//	return;
//}

#define CCM_TEST_COUNT				6
#define CCM_LARGE_TEST_COUNT		4
#define CCM_COMPARE_TEST_COUNT		8

static unsigned char aad[1024];

static int hsm_engine_ccm_test(const EVP_CIPHER *cipher, uint32_t key_length)
{
	int ret = 0;
	int i;
	unsigned char *pt = NULL;
	int pt_len;
	int aad_len;
	int tag_len;
	int iv_len;
	int L;
	int tmp;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	pt = (unsigned char *)malloc(16384);
	if (pt == NULL) {
		return -1;
	}

	for (i = 0; i < ARRAY_SIZE(ccm_vector); i++) {
		pt_len = ccm_vector[i].pt_len;
		aad_len = ccm_vector[i].aad_len;
		tag_len = ccm_vector[i].tag_len;
		iv_len = ccm_vector[i].iv_len;

		RAND_bytes(pt, pt_len);
		RAND_bytes(aad, aad_len);

		ret = test_ccm_no_openssl(testEngine, cipher, pt, pt_len, aad, aad_len, NULL, key_length, 
						std_ccm_iv, iv_len, std_ccm_tag, tag_len, 0);
		EXPECT_EQ(ret, 0);
	}

	for (i = 0; i < CCM_TEST_COUNT; i++) {
		pt_len = get_random_number(1, 16384);
		aad_len = get_random_number(0, 1024);
		tag_len = get_random_number(2, 8) * 2;
		iv_len = get_random_number(7, 13);

		L = 0;
		tmp = pt_len;
		while(0U != tmp) {
			L++;
			tmp >>= 8;
		}

		if(L > (15-iv_len)) {
			printf("warning: ccm payload_len %d L(%d)\n", pt_len, 15-iv_len);
			continue;
		}

		RAND_bytes(pt, pt_len);
		RAND_bytes(aad, aad_len);

		ret = test_ccm_no_openssl(testEngine, cipher, pt, pt_len, aad, aad_len, NULL, key_length, 
						std_ccm_iv, iv_len, std_ccm_tag, tag_len, 1);
		EXPECT_EQ(ret, 0);
	}

	free(pt);
	pt = NULL;

	return ret;
}

TEST_F (HsmCcmTest, CcmAes128Test)
{
	int ret;

	ret = hsm_engine_ccm_test(EVP_aes_128_ccm(), 16);	
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmCcmTest, CcmAes192Test)
{
	int ret;

	ret = hsm_engine_ccm_test(EVP_aes_192_ccm(), 24);	
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmCcmTest, CcmAes256Test)
{
	int ret;

	ret = hsm_engine_ccm_test(EVP_aes_256_ccm(), 32);	
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmCcmTest, CcmSm4Test)
{
	int ret;

	ret = hsm_engine_ccm_test(EVP_sm4_ccm(), 16);	
	EXPECT_EQ(ret, 0);

	return;
}

static int hsm_engine_ccm_large_test(const EVP_CIPHER *cipher, uint32_t key_length)
{
	int ret = 0;
	int i;
	unsigned char *pt = NULL;
	int pt_len;
	int aad_len;
	int tag_len;
	int iv_len;
	int L;
	int tmp;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	pt = (unsigned char *)malloc(SZ_1M);
	if (pt == NULL) {
		return -1;
	}

	for (i = 0; i < CCM_LARGE_TEST_COUNT; i++) {
		pt_len = get_random_number(SZ_64K, SZ_1M);
		aad_len = get_random_number(0, 1024);
		tag_len = get_random_number(2, 8) * 2;
		iv_len = get_random_number(7, 13);

		L = 0;
		tmp = pt_len;
		while(0U != tmp) {
			L++;
			tmp >>= 8;
		}

		if(L > (15-iv_len)) {
			printf("warning: ccm payload_len %d L(%d)\n", pt_len, 15-iv_len);
			continue;
		}

		RAND_bytes(pt, pt_len);
		RAND_bytes(aad, aad_len);

		ret = test_ccm_no_openssl(testEngine, cipher, pt, pt_len, aad, aad_len, NULL, key_length, 
						std_ccm_iv, iv_len, std_ccm_tag, tag_len, 1);
		EXPECT_EQ(ret, 0);
	}

	free(pt);
	pt = NULL;

	return ret;
}

TEST_F (HsmCcmTest, CcmAes128LargeTest)
{
	int ret;

	ret = hsm_engine_ccm_large_test(EVP_aes_128_ccm(), 16);	
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmCcmTest, CcmAes192LargeTest)
{
	int ret;

	ret = hsm_engine_ccm_large_test(EVP_aes_192_ccm(), 24);	
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmCcmTest, CcmAes256LargeTest)
{
	int ret;

	ret = hsm_engine_ccm_large_test(EVP_aes_256_ccm(), 32);	
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmCcmTest, CcmSm4LargeTest)
{
	int ret;

	ret = hsm_engine_ccm_large_test(EVP_sm4_ccm(), 16);	
	EXPECT_EQ(ret, 0);

	return;
}

static int hsm_engine_ccm_openssl_compare_test(const EVP_CIPHER *cipher, uint32_t key_length)
{
	int ret = 0;
	int i;
	unsigned char *pt = NULL;
	int pt_len;
	int aad_len;
	int tag_len;
	int iv_len;
	uint8_t key[32];
	int L;
	int tmp;

	EXPECT_NE(testEngine, (ENGINE *)NULL);
	RAND_bytes(key, key_length);

	pt = (unsigned char *)malloc(SZ_128K);
	if (pt == NULL) {
		return -1;
	}

	for (i = 0; i < CCM_COMPARE_TEST_COUNT; i++) {
		pt_len = get_random_number(1, SZ_128K);
		aad_len = get_random_number(0, 1024);
		tag_len = get_random_number(2, 8) * 2;
		iv_len = get_random_number(7, 13);

		L = 0;
		tmp = pt_len;
		while(0U != tmp) {
			L++;
			tmp >>= 8;
		}

		if(L > (15-iv_len)) {
			printf("warning: ccm payload_len %d L(%d)\n", pt_len, 15-iv_len);
			ret = 0;
			continue;
		}

		RAND_bytes(pt, pt_len);
		RAND_bytes(aad, aad_len);

		ret = test_ccm_compare_with_openssl(testEngine, cipher, pt, pt_len, aad, aad_len, key, key_length, 
						std_ccm_iv, iv_len, std_ccm_tag, tag_len, 0);
		EXPECT_EQ(ret, 0);

		ret = test_ccm_compare_with_openssl(testEngine, cipher, pt, pt_len, aad, aad_len, key, key_length, 
						std_ccm_iv, iv_len, std_ccm_tag, tag_len, 1);
		EXPECT_EQ(ret, 0);

	}

	free(pt);
	pt = NULL;

	return ret;
}

TEST_F (HsmCcmTest, CcmAes128TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_ccm_openssl_compare_test(EVP_aes_128_ccm(), 16);	
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmCcmTest, CcmAes192TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_ccm_openssl_compare_test(EVP_aes_192_ccm(), 24);	
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmCcmTest, CcmAes256TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_ccm_openssl_compare_test(EVP_aes_256_ccm(), 32);	
	EXPECT_EQ(ret, 0);

	return;
}

