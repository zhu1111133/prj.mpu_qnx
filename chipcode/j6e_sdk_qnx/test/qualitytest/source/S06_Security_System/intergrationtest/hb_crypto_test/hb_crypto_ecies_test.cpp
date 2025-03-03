#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <gtest/gtest.h>

extern "C" {
#include "common_test.h"
}

using namespace ::testing;
class HsmEciesTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm Ecies API Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm Ecies API Test case\n");
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

size_t pt_length[] = {1, 128, 250, 500, 1024, 4096, 16384};
//size_t pt_length[] = {1, 128, 500, 16384};

ECIES_TEST_VECTOR ecies_vector[] = {
	{TA_ALGO_SHA3_384, 	TA_ALGO_SHA512,		10,		0,		0},
	{TA_ALGO_SHA224, 	TA_ALGO_SM3,		11,		0,		128},
	{TA_ALGO_SHA256, 	TA_ALGO_SHA3_256,	16,		128,	0},
	{TA_ALGO_SHA3_224, 	TA_ALGO_SHA384,		96,		512,	512},
	{TA_ALGO_SHA256, 	TA_ALGO_SHA3_512,	128,	1024,	1024},
};

TEST_F (HsmEciesTest, EciesP256Test)
{
	int ret;
	int i;
	int j;
	uint8_t *pt = NULL;
	uint32_t pt_len;
	ECIES_TEST_VECTOR test_vector;

	for(i = 0; i < ARRAY_SIZE(pt_length); i++) {
		pt_len = pt_length[i];
		pt = (uint8_t *)malloc(pt_len);
		EXPECT_NE(pt, (uint8_t *)NULL);

		get_random((void *)pt, pt_len);

		for (j = 0; j < ARRAY_SIZE(ecies_vector); j++) {
			test_vector.hmac_hash_type = ecies_vector[j].hmac_hash_type;
			test_vector.kdf_hash_type = ecies_vector[j].kdf_hash_type;
			test_vector.hmac_key_len = ecies_vector[j].hmac_key_len;
			test_vector.kdf_share_info_len = ecies_vector[j].kdf_share_info_len;
			test_vector.hmac_share_info_len = ecies_vector[j].hmac_share_info_len;

			ret = test_ecies_encrypt_decrypt(&test_vector, P_CURVE_256, pt, pt_len);
			EXPECT_EQ(ret, 0);
		}

		if (pt)
			free(pt);
	}

	return;
}

TEST_F (HsmEciesTest, EciesP384Test)
{
	int ret;
	int i;
	int j;
	uint8_t *pt = NULL;
	uint32_t	pt_len;
	ECIES_TEST_VECTOR test_vector;

	for(i = 0; i < ARRAY_SIZE(pt_length); i++) {
		pt_len = pt_length[i];
		pt = (uint8_t *)malloc(pt_len);
		EXPECT_NE(pt, (uint8_t *)NULL);
		get_random((void *)pt, pt_len);

		for (j = 0; j < ARRAY_SIZE(ecies_vector); j++) {
			test_vector.hmac_hash_type = ecies_vector[j].hmac_hash_type;
			test_vector.kdf_hash_type = ecies_vector[j].kdf_hash_type;
			test_vector.hmac_key_len = ecies_vector[j].hmac_key_len;
			test_vector.kdf_share_info_len = ecies_vector[j].kdf_share_info_len;
			test_vector.hmac_share_info_len = ecies_vector[j].hmac_share_info_len;

			ret = test_ecies_encrypt_decrypt(&test_vector, P_CURVE_384, pt, pt_len);
			EXPECT_EQ(ret, 0);
			
		}

		if (pt)
			free(pt);
	}

	return;
}

TEST_F (HsmEciesTest, EciesP521Test)
{
	int ret;
	int i;
	int j;
	uint8_t *pt = NULL;
	uint32_t	pt_len;
	ECIES_TEST_VECTOR test_vector;

	for(i = 0; i < ARRAY_SIZE(pt_length); i++) {
		pt_len = pt_length[i];
		pt = (uint8_t *)malloc(pt_len);
		EXPECT_NE(pt, (uint8_t *)NULL);
		get_random((void *)pt, pt_len);

		for (j = 0; j < ARRAY_SIZE(ecies_vector); j++) {
			test_vector.hmac_hash_type = ecies_vector[j].hmac_hash_type;
			test_vector.kdf_hash_type = ecies_vector[j].kdf_hash_type;
			test_vector.hmac_key_len = ecies_vector[j].hmac_key_len;
			test_vector.kdf_share_info_len = ecies_vector[j].kdf_share_info_len;
			test_vector.hmac_share_info_len = ecies_vector[j].hmac_share_info_len;

			ret = test_ecies_encrypt_decrypt(&test_vector, P_CURVE_521, pt, pt_len);
			EXPECT_EQ(ret, 0);
			
		}

		if (pt)
			free(pt);
	}

	return;
}

