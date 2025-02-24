/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>

extern "C" {
#include <common.h>
#include <hb_crypto.h>
}

using namespace ::testing;

class TrngApiTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase() {
		printf("SetUp TRNG API Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown TRNG API Test case\n");
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

TEST_F (TrngApiTest, TrngTest)
{
	int ret = 0;
	uint8_t msg[200] = {0};
	size_t 	msg_len;
	uint8_t msg2[200] = {0};

	msg_len = 200;

	/* 传参正确 */
	ret = hb_get_hwrng(msg, msg_len);
	if (ret != 0) {
		printf("%s %d: get trng fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, 0);

	/* len小于buf大小 */
	ret = hb_get_hwrng(msg, 100);
	if (ret != 0) {
		printf("%s %d: get trng fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, 0);

	memset(msg, 0, 200);
	/* len大于buf，返回成功，踩内存 */
	ret = hb_get_hwrng(msg, 200);
	if (ret != 0) {
		printf("%s %d: get trng fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, 0);

	/* 参数buf为NULL，期望报错 */
	ret = hb_get_hwrng(NULL, 200);
	if (ret != 0) {
		printf("%s %d: get trng fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, (int)TEEC_ERROR_BAD_PARAMETERS);

	/* 反复获取相同len的随机数，校验buf值不一致 */
	ret = hb_get_hwrng(msg, 200);
	if (ret != 0) {
		printf("%s %d: get trng fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, 0);

	ret = hb_get_hwrng(msg2, 200);
	if (ret != 0) {
		printf("%s %d: get trng fail 0x%x\n", __func__, __LINE__, ret);
	}
	EXPECT_EQ(ret, 0);

	ret = memcmp(msg, msg2, 200);
	EXPECT_NE(ret, 0);

	return;
}

//case id QT-S06-API-30006
TEST_F (TrngApiTest, TrngForkTest)
{
	int ret = 0;
	uint8_t msg[32] = {0};
	size_t 	msg_len;
	uint8_t msg2[32] = {0};
	uint8_t msg3[32] = {0};
	uint8_t msg4[32] = {0};
	pid_t pid;
	pid = fork();

	msg_len = 32;

	ret = hb_get_hwrng((char*)msg, msg_len);
	EXPECT_EQ(ret, 0);
	if (pid > 0) {
		ret = hb_get_hwrng((char*)msg2, msg_len);
		EXPECT_EQ(ret, 0);
		ret = memcmp(msg, msg2, 32);
		EXPECT_NE(ret, 0);
	}
	else if (pid == 0) {
		pid=fork();
		if(pid == 0){
			ret = hb_get_hwrng((char*)msg3, msg_len);
			EXPECT_EQ(ret, 0);
			ret = memcmp(msg, msg3, 32);
			EXPECT_NE(ret, 0);
			exit(0);
		}
		else if (pid > 0){
			ret = hb_get_hwrng((char*)msg4, msg_len);
			EXPECT_EQ(ret, 0);
			ret = memcmp(msg, msg4, 32);
			EXPECT_NE(ret, 0);
			exit(0);
		}
	}
	else {
        printf("fork error\n");
		exit(0);
	}
}

