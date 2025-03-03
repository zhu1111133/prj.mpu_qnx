#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>
extern "C" {
	#include <hb_crypto.h>
	#include <common_log.h>
}
#define TAG "[HwrngTest]"
using namespace ::testing;
class HbHwrngTest:public testing::Test {
protected:
	static void SetUpTestCase(){
        std::cout << "SetUp HbHwrngTest API Test case" << std::endl;
	}
	static void TearDownTestCase(){
        std::cout << "TearDown HbHwrngTest API Test case" << std::endl;
	}
	virtual void SetUp(){
		buffer = NULL;
		buf = NULL;
	}
	virtual void TearDown(){
		free(buffer);
		free(buf);
	}
public:
	unsigned char *buffer;
 	unsigned char *buf;

	void *nop;
};
//case id QT-S06-API-30001
TEST_F (HbHwrngTest, GetHwrngTest)
{
	size_t test_len = 32;
	int result;
	buffer = (unsigned char*)malloc(test_len);
	EXPECT_NE(buffer, (unsigned char *)NULL);
        result = hb_get_hwrng((char*)buffer, test_len);
	EXPECT_EQ(result, 0);
}
//case id QT-S06-API-30002
TEST_F (HbHwrngTest, GetHwrngLenSmallTest)
{
	size_t test_len = 32;
	int result;
	buffer = (unsigned char*)malloc(test_len);
	EXPECT_NE(buffer, (unsigned char *)NULL);
        result = hb_get_hwrng((char*)buffer, 16);
	EXPECT_EQ(result, 0);
}
//case id QT-S06-API-30003
TEST_F (HbHwrngTest, GetHwrngLenLargeTest)
{
	size_t test_len = 32;
	int result;
	buffer = (unsigned char*)malloc(test_len);
	EXPECT_NE(buffer, (unsigned char *)NULL);
        result = hb_get_hwrng((char*)buffer, 64);
	EXPECT_EQ(result, 0);
}
//case id QT-S06-API-30004
TEST_F (HbHwrngTest, GetHwrngBufNullTest)
{
	size_t test_len = 32;
	int result;
	buffer = (unsigned char*)malloc(test_len);
	EXPECT_NE(buffer, (unsigned char *)NULL);
        result = hb_get_hwrng(NULL, test_len);
	EXPECT_EQ(result, -1);
}
//case id QT-S06-API-30005
TEST_F (HbHwrngTest, GetHwrngRetryTest)
{
	size_t test_len = 32;
	int result;
	buf = (unsigned char*)malloc(test_len);
	EXPECT_NE(buf, (unsigned char *)NULL);
	result = hb_get_hwrng((char*)buf, test_len);
	EXPECT_EQ(result, 0);
	for(int i = 0;i < 100;i++){
   		result = hb_get_hwrng((char*)buffer, test_len);
		EXPECT_EQ(result, 0);
		EXPECT_NE(buffer, buf);
	}
}
//case id QT-S06-API-30006
TEST_F (HbHwrngTest, GetHwrngForkTest)
{
	size_t test_len = 32;
	int result;
	pid_t pid;
	pid = fork();
	buf = (unsigned char*)malloc(test_len);
	EXPECT_NE(buf, (unsigned char *)NULL);
	result = hb_get_hwrng((char*)buf, test_len);
	EXPECT_EQ(result, 0);	
	if (pid > 0) {
		result = hb_get_hwrng((char*)buffer, test_len);
		EXPECT_EQ(result, 0);
		EXPECT_NE(buffer, buf);
	}
	else if (pid == 0) {
		pid=fork();
		if(pid == 0){
			result = hb_get_hwrng((char*)buffer, test_len);
			EXPECT_EQ(result, 0);
			EXPECT_NE(buffer, buf);
			exit(0);
		}
		else if (pid > 0){
			result = hb_get_hwrng((char*)buffer, test_len);
			EXPECT_EQ(result, 0);
			EXPECT_NE(buffer, buf);
			exit(0);
		}
	}
	else {
        test_err(TAG, "fork error\n");
		exit(0);
	}
}
