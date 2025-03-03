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
class HsmTrngTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm Trng API Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm Trng API Test case\n");
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

size_t length[] = {1, 128, 250, 500, 1024, 4096, 16384};
size_t large_length[] = {SZ_1M-5, SZ_1M};

TEST_F (HsmTrngTest, GetTrngTest)
{
	int ret;
	unsigned char *buf = NULL;
	size_t len;
	int i;

	for(i = 0; i < ARRAY_SIZE(length); i++) {
		len = length[i];
		buf = (unsigned char *)malloc(len);
		EXPECT_NE(buf, (unsigned char *)NULL);

		ret = test_get_trng(buf, len);

		EXPECT_EQ(ret, 0);
		free(buf);
	}

	return;
}

TEST_F (HsmTrngTest, GetTrngLargeTest)
{
	int ret;
	unsigned char *buf = NULL;
	size_t len;
	int i;

	for(i = 0; i < ARRAY_SIZE(large_length); i++) {
		len = large_length[i];
		buf = (unsigned char *)malloc(len);
		EXPECT_NE(buf, (unsigned char *)NULL);

		ret = test_get_trng(buf, len);

		EXPECT_EQ(ret, 0);
		free(buf);
	}

	return;
}

