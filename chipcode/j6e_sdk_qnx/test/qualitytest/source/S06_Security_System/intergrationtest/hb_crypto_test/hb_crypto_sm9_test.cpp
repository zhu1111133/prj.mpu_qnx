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
class HsmSm9Test:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm Sm9 API Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm Sm9 API Test case\n");
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

size_t id_length[] = {1, 256, 500, 1024, 5000, 8192};

typedef struct {
	size_t 		id_length;	
	size_t 		msg_length;
	int 		derive_key_length;
} SM9_TEST_VECTOR;

SM9_TEST_VECTOR sm9_enc_vector[] = {
	{1,			128,	0},
	{128,		1,		0},
	{256,		1024,	0},	
	{500,		512,	0},
	{1024,		128,	0},
	{4096,		128,	0},
	{8191,		8192,	0},
	{1024,		1024,		0},
	{512,		10000,		0},
	{1024,		1024,	0},
	{128,		128,		0},
	{8191,		16288,		0},
};

SM9_TEST_VECTOR sm9_sign_vector[] = {
	{1,			128,	0},
	{128,		1,		0},
	{256,		64,		0},	
	{500,		512,	0},
	{1024,		128,	0},
	{4096,		256,	0},
	{8191,		1024,	0},
	{1024,		1024,	0},
	{512,		100,		0},
	{1024,		888,	0},
	{128,		100,		0},
};

SM9_TEST_VECTOR sm9_kpp_vector[] = {
	{1,			1024,	8},
	{128,		1,		16},
	{256,		512,	32},	
	{500,		10,		16},
	{1024,		20,		9},
	{4096,		400,	32},
	{8191,		8191,	24},
	{1024,		300,	16},
	{512,		100,	17},
	{1024,		888,	18},
	{128,		100,	19},
};

uint8_t sm9_msg[16384];
uint8_t sm9_id[8192];
uint8_t sm9_id_2[8192];

TEST_F (HsmSm9Test, Sm9EncryptDecryptTest)
{
	int ret;
	int i;	
	size_t pt_len;
	size_t id_len;

	for(i = 0; i < ARRAY_SIZE(sm9_enc_vector); i++) {
		id_len = sm9_enc_vector[i].id_length;
		pt_len = sm9_enc_vector[i].msg_length;

		get_random((void *)sm9_msg, pt_len);
		get_random((void *)sm9_id, id_len);

		ret = test_sm9_encrypt_decrypt(sm9_id, id_len, sm9_msg, pt_len);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSm9Test, Sm9SignVerifyTest)
{
	int ret;
	int i;	
	size_t pt_len;
	size_t id_len;

	for(i = 0; i < ARRAY_SIZE(sm9_sign_vector); i++) {
		id_len = sm9_sign_vector[i].id_length;
		pt_len = sm9_sign_vector[i].msg_length;

		get_random((void *)sm9_msg, pt_len);
		get_random((void *)sm9_id, id_len);

		ret = test_sm9_sign_verify(sm9_id, id_len, sm9_msg, pt_len);

		EXPECT_EQ(ret, 0);
	}

	return;
}


TEST_F (HsmSm9Test, Sm9KppTest)
{
	int ret;
	int i;	
	size_t id1_len;
	size_t id2_len;

	for(i = 0; i < ARRAY_SIZE(sm9_kpp_vector); i++) {
		id1_len = sm9_kpp_vector[i].id_length;
		id2_len = sm9_kpp_vector[i].msg_length;

		get_random((void *)sm9_id, id1_len);
		get_random((void *)sm9_id_2, id2_len);

		ret = test_sm9_keyexchange(sm9_id, id1_len, sm9_id_2, id2_len, sm9_kpp_vector[i].derive_key_length);

		EXPECT_EQ(ret, 0);
	}

	return;
}


