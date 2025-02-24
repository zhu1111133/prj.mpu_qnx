#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

class HsmSkcipherTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm skcipher API Test case\n");
		test_dynamic_load_hsm_engine(&testEngine);
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm skcipher API Test case\n");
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


const uint8_t std_iv[16] = {0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88,0x73,0x1c,0x6d,0x6a};

size_t key_len[] = {16, 24, 32};

typedef struct {
	size_t length;
	int  pad;
} skcipher_test_vector;

skcipher_test_vector block_length_test[] = {
	{1, 		1},
	{32, 		0},
	//{17, 		1},
	{32, 		1},
	{128, 		0},
	{200, 		1},
	//{1024, 		0},
	{16384, 	0},
	//{SZ_1M, 	0},
};

skcipher_test_vector stream_length_test[] = {
	{2, 		0},
	//{16, 		0},
	{32, 		0},
	{40, 		0},
	{260, 		0},
	{1024, 		0},
	//{5001, 		0},
};

#define SKCIPHER_TEST_COUNT				6
#define SKCIPHER_LARGE_TEST_COUNT		4
#define SKCIPHER_COMPARE_TEST_COUNT		10


//TEST_F (HsmSkcipherTest, OpensslXtsAesStdTest)
//{
//	int ret;
//
//	EXPECT_NE(testEngine, (ENGINE *)NULL);
//
//	ret = test_skcipher_xts_with_openssl(EVP_aes_128_xts(), 16);
//	EXPECT_EQ(ret, 0);
//	ret = test_skcipher_xts_with_openssl(EVP_aes_128_xts(), 17);
//	EXPECT_EQ(ret, 0);
//	ret = test_skcipher_xts_with_openssl(EVP_aes_128_xts(), 65);
//	EXPECT_EQ(ret, 0);
//	ret = test_skcipher_xts_with_openssl(EVP_aes_128_xts(), 120);
//	EXPECT_EQ(ret, 0);
//	ret = test_skcipher_xts_with_openssl(EVP_aes_128_xts(), 256);
//	EXPECT_EQ(ret, 0);
//
//	return;
//}
//
//TEST_F (HsmSkcipherTest, HsmXtsAesStdTest)
//{
//	int ret;
//
//	EXPECT_NE(testEngine, (ENGINE *)NULL);
//
//	ret = test_skcipher_xts_with_hsm(testEngine, EVP_aes_128_xts(), 16);
//	EXPECT_EQ(ret, 0);
//	ret = test_skcipher_xts_with_hsm(testEngine, EVP_aes_128_xts(), 17);
//	EXPECT_EQ(ret, 0);
//	ret = test_skcipher_xts_with_hsm(testEngine, EVP_aes_128_xts(), 65);
//	EXPECT_EQ(ret, 0);
//	ret = test_skcipher_xts_with_hsm(testEngine, EVP_aes_128_xts(), 120);
//	EXPECT_EQ(ret, 0);
//	ret = test_skcipher_xts_with_hsm(testEngine, EVP_aes_128_xts(), 256);
//	EXPECT_EQ(ret, 0);
//
//	return;
//}

TEST_F (HsmSkcipherTest, CbcAes128Test)
{
	int ret;
	const EVP_CIPHER *cipher;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	cipher = EVP_get_cipherbyname("aes-128-cbc");
	if (cipher == NULL) {
		printf("get cipher name fail\n");
		return;
	} else {
		printf("get cipher name success\n");
	}

	ret = test_skcipher_aes_128(NULL, cipher, 0);
	EXPECT_EQ(ret, 0);

	ret = test_skcipher_aes_128(testEngine, cipher, 0);
	EXPECT_EQ(ret, 0);

	ret = test_skcipher_aes_128(NULL, EVP_aes_128_cbc(), 1);
	EXPECT_EQ(ret, 0);

	ret = test_skcipher_aes_128(testEngine, EVP_aes_128_cbc(), 1);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmSkcipherTest, CfbAes128Test)
{
	int ret;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	ret = test_skcipher_aes_128(NULL, EVP_aes_128_cfb(), 0);
	EXPECT_EQ(ret, 0);

	ret = test_skcipher_aes_128(testEngine, EVP_aes_128_cfb(), 0);
	EXPECT_EQ(ret, 0);

	ret = test_skcipher_aes_128(NULL, EVP_aes_128_cfb(), 1);
	EXPECT_EQ(ret, 0);

	ret = test_skcipher_aes_128(testEngine, EVP_aes_128_cfb(), 1);
	EXPECT_EQ(ret, 0);

	return;
}

static int hsm_engine_skcipher_block_test(const EVP_CIPHER *cipher, uint32_t key_length)
{
	int ret = 0;
	int i;	
	int pad;
	unsigned char *pt = NULL;
	int pt_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	pt = (unsigned char *)malloc(16384);
	if (pt == NULL) {
		return -1;
	}

	for(i = 0; i < ARRAY_SIZE(block_length_test); i++) {
		pt_len = block_length_test[i].length;
		pad = block_length_test[i].pad;

		RAND_bytes(pt, pt_len);
	
		ret = test_skcipher_no_openssl(testEngine, cipher, pt, pt_len, key_length, 
							std_iv, 0, pad, 0);
		EXPECT_EQ(ret, 0);

	}

	for(i = 0; i < SKCIPHER_TEST_COUNT; i++) {
		pt_len = get_random_number(1, 16384);
		if (pt_len % 16) {
			pad = 1;
		} else {
			pad = get_random_number(0, 1);
		}

		RAND_bytes(pt, pt_len);
	
		ret = test_skcipher_no_openssl(testEngine, cipher, pt, pt_len, key_length, 
							std_iv, 0, pad, 1);
		EXPECT_EQ(ret, 0);

	}

	free(pt);
	pt = NULL;

	return ret;
}

TEST_F (HsmSkcipherTest, EcbAesTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_ecb();
		else if (key_length == 24)
			cipher = EVP_aes_192_ecb();
		else if (key_length == 32)
			cipher = EVP_aes_256_ecb();

		ret = hsm_engine_skcipher_block_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmSkcipherTest, CbcAesTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_cbc();
		else if (key_length == 24)
			cipher = EVP_aes_192_cbc();
		else if (key_length == 32)
			cipher = EVP_aes_256_cbc();

		ret = hsm_engine_skcipher_block_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}

static int hsm_engine_skcipher_stream_test(const EVP_CIPHER *cipher, uint32_t key_length)
{
	int ret = 0;
	int i;	
	int pad;
	unsigned char *pt = NULL;
	int pt_len;
	int mode;

	mode = EVP_CIPHER_mode(cipher);

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	pt = (unsigned char *)malloc(16384);
	if (pt == NULL) {
		return -1;
	}

	for(i = 0; i < ARRAY_SIZE(stream_length_test); i++) {
		pt_len = stream_length_test[i].length;
		pad = stream_length_test[i].pad;

		if (pt_len < 16 && (mode == EVP_CIPH_XTS_MODE)) {
			continue;
		}

		RAND_bytes(pt, pt_len);
	
		ret = test_skcipher_no_openssl(testEngine, cipher, pt, pt_len, key_length, 
							std_iv, 0, pad, 0);
		EXPECT_EQ(ret, 0);

	}

	for(i = 0; i < SKCIPHER_TEST_COUNT; i++) {
		pt_len = get_random_number(16, 16384);
		pad = get_random_number(0, 1);

		RAND_bytes(pt, pt_len);
	
		ret = test_skcipher_no_openssl(testEngine, cipher, pt, pt_len, key_length, 
							std_iv, 0, pad, 1);
		EXPECT_EQ(ret, 0);

	}

	free(pt);
	pt = NULL;

	return ret;
}

TEST_F (HsmSkcipherTest, CtrAesTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_ctr();
		else if (key_length == 24)
			cipher = EVP_aes_192_ctr();
		else if (key_length == 32)
			cipher = EVP_aes_256_ctr();

		ret = hsm_engine_skcipher_stream_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmSkcipherTest, CfbAesTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_cfb();
		else if (key_length == 24)
			cipher = EVP_aes_192_cfb();
		else if (key_length == 32)
			cipher = EVP_aes_256_cfb();

		ret = hsm_engine_skcipher_stream_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmSkcipherTest, OfbAesTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_ofb();
		else if (key_length == 24)
			cipher = EVP_aes_192_ofb();
		else if (key_length == 32)
			cipher = EVP_aes_256_ofb();

		ret = hsm_engine_skcipher_stream_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmSkcipherTest, XtsAesTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16) {
			key_length = key_length * 2;	/* xts two key */
			cipher = EVP_aes_128_xts();
		}
		else if (key_length == 24)
			break;
		else if (key_length == 32) {
			key_length = key_length * 2;	/* xts two key */
			cipher = EVP_aes_256_xts();
		}

		ret = hsm_engine_skcipher_stream_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmSkcipherTest, EcbSm4Test)
{
	int ret;

	ret = hsm_engine_skcipher_block_test(EVP_sm4_ecb(), 16);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmSkcipherTest, CbcSm4Test)
{
	int ret;

	ret = hsm_engine_skcipher_block_test(EVP_sm4_cbc(), 16);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmSkcipherTest, CtrSm4Test)
{
	int ret;

	ret = hsm_engine_skcipher_stream_test(EVP_sm4_ctr(), 16);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmSkcipherTest, CfbSm4Test)
{
	int ret;

	ret = hsm_engine_skcipher_stream_test(EVP_sm4_cfb(), 16);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmSkcipherTest, OfbSm4Test)
{
	int ret;

	ret = hsm_engine_skcipher_stream_test(EVP_sm4_ofb(), 16);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (HsmSkcipherTest, XtsSm4Test)
{
	int ret;

	ret = hsm_engine_skcipher_stream_test(EVP_sm4_xts(), 32);
	EXPECT_EQ(ret, 0);

	return;
}

static int hsm_engine_skcipher_large_test(const EVP_CIPHER *cipher, uint32_t key_length)
{
	int ret = 0;
	int i;	
	int pad;
	unsigned char *pt = NULL;
	int pt_len;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	pt = (unsigned char *)malloc(SZ_1M);
	if (pt == NULL) {
		return -1;
	}

	for(i = 0; i < SKCIPHER_LARGE_TEST_COUNT; i++) {
		pt_len = get_random_number(SZ_64K, SZ_1M);
		if (pt_len % 16) {
			pad = 1;
		} else {
			pad = get_random_number(0, 1);
		}

		RAND_bytes(pt, pt_len);
	
		ret = test_skcipher_no_openssl(testEngine, cipher, pt, pt_len, key_length, 
							std_iv, 0, pad, 1);
		EXPECT_EQ(ret, 0);

	}

	free(pt);
	pt = NULL;

	return ret;
}

TEST_F (HsmSkcipherTest, EcbAesLargeTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_ecb();
		else if (key_length == 24)
			cipher = EVP_aes_192_ecb();
		else if (key_length == 32)
			cipher = EVP_aes_256_ecb();

		ret = hsm_engine_skcipher_large_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, CbcAesLargeTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_cbc();
		else if (key_length == 24)
			cipher = EVP_aes_192_cbc();
		else if (key_length == 32)
			cipher = EVP_aes_256_cbc();

		ret = hsm_engine_skcipher_large_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, CtrAesLargeTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_ctr();
		else if (key_length == 24)
			cipher = EVP_aes_192_ctr();
		else if (key_length == 32)
			cipher = EVP_aes_256_ctr();

		ret = hsm_engine_skcipher_large_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, CfbAesLargeTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_cfb();
		else if (key_length == 24)
			cipher = EVP_aes_192_cfb();
		else if (key_length == 32)
			cipher = EVP_aes_256_cfb();

		ret = hsm_engine_skcipher_large_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, OfbAesLargeTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_ofb();
		else if (key_length == 24)
			cipher = EVP_aes_192_ofb();
		else if (key_length == 32)
			cipher = EVP_aes_256_ofb();

		ret = hsm_engine_skcipher_large_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, XtsAesLargeTest)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16) {
			key_length = key_length * 2;	/* xts two key */
			cipher = EVP_aes_128_xts();
		}
		else if (key_length == 24)
			break;
		else if (key_length == 32) {
			key_length = key_length * 2;	/* xts two key */
			cipher = EVP_aes_256_xts();
		}

		ret = hsm_engine_skcipher_large_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, EcbSm4LargeTest)
{
	int ret;

	ret = hsm_engine_skcipher_large_test(EVP_sm4_ecb(), 16);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmSkcipherTest, CbcSm4LargeTest)
{
	int ret;

	ret = hsm_engine_skcipher_large_test(EVP_sm4_cbc(), 16);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmSkcipherTest, CtrSm4LargeTest)
{
	int ret;

	ret = hsm_engine_skcipher_large_test(EVP_sm4_ctr(), 16);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmSkcipherTest, CfbSm4LargeTest)
{
	int ret;

	ret = hsm_engine_skcipher_large_test(EVP_sm4_cfb(), 16);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmSkcipherTest, OfbSm4LargeTest)
{
	int ret;

	ret = hsm_engine_skcipher_large_test(EVP_sm4_ofb(), 16);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmSkcipherTest, XtsSm4LargeTest)
{
	int ret;

	ret = hsm_engine_skcipher_large_test(EVP_sm4_xts(), 32);
	EXPECT_EQ(ret, 0);

	return;
}

static int hsm_engine_skcipher_openssl_compare_test(const EVP_CIPHER *cipher, uint32_t key_length)
{
	int ret = 0;
	int i;	
	int pad;
	unsigned char *pt = NULL;
	int pt_len;
	int mode;

	mode = EVP_CIPHER_mode(cipher);

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	pt = (unsigned char *)malloc(SZ_128K);
	if (pt == NULL) {
		return -1;
	}

	for(i = 0; i < SKCIPHER_COMPARE_TEST_COUNT; i++) {
		pt_len = get_random_number(1, SZ_128K);
		if (pt_len % 16) {
			pad = 1;
		} else {
			pad = get_random_number(0, 1);
		}

		if (pt_len < 16 && (mode == EVP_CIPH_XTS_MODE)) {
			continue;
		}

		RAND_bytes(pt, pt_len);
		//memcpy(pt, plain, pt_len);
	
		ret = test_skcipher_compare_with_openssl(testEngine, cipher, pt, pt_len, key_length, 
							std_iv, 16, pad, 0);
		EXPECT_EQ(ret, 0);

		ret = test_skcipher_compare_with_openssl(testEngine, cipher, pt, pt_len, key_length, 
							std_iv, 16, pad, 1);
		EXPECT_EQ(ret, 0);
	}

	free(pt);
	pt = NULL;

	return ret;
}

TEST_F (HsmSkcipherTest, EcbAesTestCompareWithOpenssl)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_ecb();
		else if (key_length == 24)
			cipher = EVP_aes_192_ecb();
		else if (key_length == 32)
			cipher = EVP_aes_256_ecb();

		ret = hsm_engine_skcipher_openssl_compare_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, CbcAesTestCompareWithOpenssl)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_cbc();
		else if (key_length == 24)
			cipher = EVP_aes_192_cbc();
		else if (key_length == 32)
			cipher = EVP_aes_256_cbc();

		ret = hsm_engine_skcipher_openssl_compare_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, CtrAesTestCompareWithOpenssl)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_ctr();
		else if (key_length == 24)
			cipher = EVP_aes_192_ctr();
		else if (key_length == 32)
			cipher = EVP_aes_256_ctr();

		ret = hsm_engine_skcipher_openssl_compare_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, CfbAesTestCompareWithOpenssl)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_cfb();
		else if (key_length == 24)
			cipher = EVP_aes_192_cfb();
		else if (key_length == 32)
			cipher = EVP_aes_256_cfb();

		ret = hsm_engine_skcipher_openssl_compare_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, OfbAesTestCompareWithOpenssl)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16)
			cipher = EVP_aes_128_ofb();
		else if (key_length == 24)
			cipher = EVP_aes_192_ofb();
		else if (key_length == 32)
			cipher = EVP_aes_256_ofb();

		ret = hsm_engine_skcipher_openssl_compare_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, XtsAesTestCompareWithOpenssl)
{
	int ret;
	int i;	
	int key_length;
	const EVP_CIPHER *cipher = NULL;

	for (i = 0; i < ARRAY_SIZE(key_len); i++) {
		key_length = key_len[i];

		if (key_length == 16) {
			key_length = key_length * 2;	/* xts two key */
			cipher = EVP_aes_128_xts();
		}
		else if (key_length == 24)
			break;
		else if (key_length == 32) {
			key_length = key_length * 2;	/* xts two key */
			cipher = EVP_aes_256_xts();
		}

		ret = hsm_engine_skcipher_openssl_compare_test(cipher, key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSkcipherTest, EcbSm4TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_skcipher_openssl_compare_test(EVP_sm4_ecb(), 16);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmSkcipherTest, CbcSm4TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_skcipher_openssl_compare_test(EVP_sm4_cbc(), 16);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmSkcipherTest, CtrSm4TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_skcipher_openssl_compare_test(EVP_sm4_ctr(), 16);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmSkcipherTest, CfbSm4TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_skcipher_openssl_compare_test(EVP_sm4_cfb(), 16);
	EXPECT_EQ(ret, 0);

	return;
}


TEST_F (HsmSkcipherTest, OfbSm4TestCompareWithOpenssl)
{
	int ret;

	ret = hsm_engine_skcipher_openssl_compare_test(EVP_sm4_ofb(), 16);
	EXPECT_EQ(ret, 0);

	return;
}

