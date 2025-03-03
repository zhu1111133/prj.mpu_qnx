#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <gtest/gtest.h>
#include <pthread.h>

extern "C" {
#include "common_test.h"
}

using namespace ::testing;
class HbCryptoConcurrentTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hobot Crypto Concurrent Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown Hobot Crypto Concurrent Test case\n");
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

#define NUM_FUNCTIONS 6
#define TEST_COUNT 		50

void * sm9_encrypt_multithread(void *arg)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t *sm9_msg;
	uint8_t *sm9_id;
	size_t pt_len;
	size_t id_len;

	sm9_msg = (uint8_t *)malloc(16384);
	if (sm9_msg == NULL) {
		Log_Error("%s %d: malloc sm9 msg fail\n", __func__, __LINE__);
		return 0;
	}

	sm9_id = (uint8_t *)malloc(8192);
	if (sm9_id == NULL) {
		Log_Error("%s %d: malloc sm9 id fail\n", __func__, __LINE__);
		free(sm9_msg);
		return 0;
	}

	while(loop_cnt--) {
		id_len = get_random_number(8191);
		pt_len = get_random_number(16384);

		get_random((void *)sm9_msg, pt_len);
		get_random((void *)sm9_id, id_len);

		ret = test_sm9_encrypt_decrypt(sm9_id, id_len, sm9_msg, pt_len);

		EXPECT_EQ(ret, 0);
		printf("%s %d: %d\n", __func__, __LINE__, loop_cnt);
	}

	free(sm9_msg);
	free(sm9_id);

	return 0;
}

void * sm9_sign_multithread(void *arg)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t *sm9_msg;
	uint8_t *sm9_id;
	size_t msg_len;
	size_t id_len;

	sm9_msg = (uint8_t *)malloc(1024);
	if (sm9_msg == NULL) {
		Log_Error("%s %d: malloc sm9 msg fail\n", __func__, __LINE__);
		return 0;
	}

	sm9_id = (uint8_t *)malloc(8192);
	if (sm9_id == NULL) {
		free(sm9_msg);
		Log_Error("%s %d: malloc sm9 id fail\n", __func__, __LINE__);
		return 0;
	}

	while(loop_cnt--) {
		id_len = get_random_number(8191);
		msg_len = get_random_number(1024);

		get_random((void *)sm9_msg, msg_len);
		get_random((void *)sm9_id, id_len);

		ret = test_sm9_sign_verify(sm9_id, id_len, sm9_msg, msg_len);

		EXPECT_EQ(ret, 0);
		printf("%s %d: %d\n", __func__, __LINE__, loop_cnt);
	}

	free(sm9_msg);
	free(sm9_id);

	return 0;
}

void * sm9_keyexchange_multithread(void *arg)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t *sm9_id1;
	uint8_t *sm9_id2;
	size_t id1_len;
	size_t id2_len;

	sm9_id1 = (uint8_t *)malloc(8192);
	if (sm9_id1 == NULL) {
		Log_Error("%s %d: malloc sm9 id1 fail\n", __func__, __LINE__);
		return 0;
	}

	sm9_id2 = (uint8_t *)malloc(8192);
	if (sm9_id2 == NULL) {
		Log_Error("%s %d: malloc sm9 id2 fail\n", __func__, __LINE__);
		free(sm9_id1);
		return 0;
	}

	while(loop_cnt--) {
		id1_len = get_random_number(8191);
		id2_len = get_random_number(8191);

		get_random((void *)sm9_id1, id1_len);
		get_random((void *)sm9_id2, id2_len);

		ret = test_sm9_keyexchange(sm9_id1, id1_len, sm9_id2, id2_len, 32);

		EXPECT_EQ(ret, 0);
		printf("%s %d: %d\n", __func__, __LINE__, loop_cnt);
	}

	free(sm9_id1);
	free(sm9_id2);

	return 0;
}

void * ecies_encrypt_multithread(void *arg)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t *pt = NULL;
	uint32_t pt_len = 0;
	ECIES_TEST_VECTOR test_vector;
	curve_name curve;

	pt = (uint8_t *)malloc(16384);
	if (pt == NULL) {
		Log_Error("%s %d: malloc ecies msg fail\n", __func__, __LINE__);
		return 0;
	}

	while(loop_cnt--) {
		pt_len = get_random_number(16384);
		get_random((void *)pt, pt_len);

		curve = (curve_name)(get_random_number((uint32_t)P_CURVE_521 + 1) - 1);
		test_vector.hmac_hash_type = get_random_number((uint32_t)TA_ALGO_SM3 + 1) - 1;
		test_vector.kdf_hash_type = get_random_number((uint32_t)TA_ALGO_SM3 + 1) - 1;
		test_vector.hmac_key_len = get_random_number(119)+9;
		test_vector.kdf_share_info_len = get_random_number(1024);
		test_vector.hmac_share_info_len = get_random_number(1024);

		ret = test_ecies_encrypt_decrypt(&test_vector, curve, pt, pt_len);
		EXPECT_EQ(ret, 0);
		printf("%s %d: %d\n", __func__, __LINE__, loop_cnt);
	}

	free(pt);

	return 0;
}

void * gmac_multithread(void *arg)
{
	int ret;
	int loop_cnt = TEST_COUNT*2;
	uint8_t iv[12] = { 0 };
	uint8_t key[32] = { 0 };
	uint8_t *pt = NULL;
	uint32_t pt_len = 0;
	hb_gmac_config gmac_config;
	uint32_t keylen;

	pt = (uint8_t *)malloc(SZ_16K);
	if (pt == NULL) {
		Log_Error("%s %d: malloc ecies msg fail\n", __func__, __LINE__);
		return 0;
	}

	while(loop_cnt--) {
		pt_len = get_random_number(SZ_16K);
		get_random((void *)pt, pt_len);

		get_random((void *)iv, 12);
		get_random((void *)key, 32);

		gmac_config.algo = TA_ALGO_AES_GMAC + (loop_cnt % 2);
		gmac_config.iv = iv;
		gmac_config.ivlen = 12;

		if (gmac_config.algo == TA_ALGO_AES_GMAC) {
			keylen = 8 * (get_random_number(3) + 1);
		} else {
			keylen = 16;
		}

		ret = test_gmac(&gmac_config, key, keylen, pt, pt_len, NULL, 0);
		EXPECT_EQ(ret, 0);
		printf("%s %d: %d\n", __func__, __LINE__, loop_cnt);
	}

	free(pt);

	return 0;
}

void * trng_multithread(void *arg)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t *buf = NULL;
	uint32_t len = 0;

	buf = (uint8_t *)malloc(SZ_64K*2);
	if (buf == NULL) {
		Log_Error("%s %d: malloc ecies msg fail\n", __func__, __LINE__);
		return 0;
	}

	while(loop_cnt--) {
		len = get_random_number(SZ_64K*2);
		ret = test_get_trng(buf, len);
		
		EXPECT_EQ(ret, 0);
		printf("%s %d: %d\n", __func__, __LINE__, loop_cnt);
	}

	free(buf);

	return 0;
}

void* (*functions[NUM_FUNCTIONS])(void *) = {sm9_encrypt_multithread, sm9_sign_multithread, sm9_keyexchange_multithread,
											ecies_encrypt_multithread, gmac_multithread, trng_multithread};

void* test_entry(void* arg)
{
	uint32_t func_num;

	func_num = get_random_number(NUM_FUNCTIONS);
    printf("thread_entry %d\n", func_num-1);
	functions[func_num-1](arg);

    return NULL;
}

TEST_F (HbCryptoConcurrentTest, TrngMulti8Thread)
{
	int ret;
	int i;
    pthread_t threads[8];
	void* thread_return_value;

    // 创建8个线程
	for (int i = 0; i < 8; ++i) {
	    ret = pthread_create(&threads[i], NULL, trng_multithread, (void *)&i);
	    if (ret != 0) {
	        Log_Error("Error creating thread %d\n", i);
			EXPECT_EQ(ret, 0);
	    }
	}

    // 等待所有线程完成并获取返回值
    for (i = 0; i < 8; ++i) {
        ret = pthread_join(threads[i], &thread_return_value);
        if (ret != 0) {
            Log_Error("Error joining thread %d\n", i);
            EXPECT_EQ(ret, 0);
        }
        if (thread_return_value != NULL) {
            Log_Error("Thread %d returned an error\n", i);
			EXPECT_EQ(thread_return_value, (void*)NULL);
        }
    }

    printf("All threads have finished.\n");

	return;
}
TEST_F (HbCryptoConcurrentTest, GmacMulti8Thread)
{
	int ret;
	int i;
    pthread_t threads[8];
	void* thread_return_value;

    // 创建8个线程
	for (int i = 0; i < 8; ++i) {
	    ret = pthread_create(&threads[i], NULL, gmac_multithread, (void *)&i);
	    if (ret != 0) {
	        Log_Error("Error creating thread %d\n", i);
			EXPECT_EQ(ret, 0);
	    }
	}

    // 等待所有线程完成并获取返回值
    for (i = 0; i < 8; ++i) {
        ret = pthread_join(threads[i], &thread_return_value);
        if (ret != 0) {
            Log_Error("Error joining thread %d\n", i);
            EXPECT_EQ(ret, 0);
        }
        if (thread_return_value != NULL) {
            Log_Error("Thread %d returned an error\n", i);
			EXPECT_EQ(thread_return_value, (void*)NULL);
        }
    }

    printf("All threads have finished.\n");

	return;
}


TEST_F (HbCryptoConcurrentTest, Multi8Thread)
{
	int ret;
	int i;
    pthread_t threads[8];
	void* thread_return_value;

    // 创建5个线程
	for (int i = 0; i < 8; ++i) {
	    ret = pthread_create(&threads[i], NULL, test_entry, (void *)&i);
	    if (ret != 0) {
	        Log_Error("Error creating thread %d\n", i);
			EXPECT_EQ(ret, 0);
	    }
	}

    // 等待所有线程完成并获取返回值
    for (i = 0; i < 8; ++i) {
        ret = pthread_join(threads[i], &thread_return_value);
        if (ret != 0) {
            Log_Error("Error joining thread %d\n", i);
            EXPECT_EQ(ret, 0);
        }
        if (thread_return_value != NULL) {
            Log_Error("Thread %d returned an error\n", i);
			EXPECT_EQ(thread_return_value, (void*)NULL);
        }
    }

    printf("All threads have finished.\n");

	return;
}



TEST_F (HbCryptoConcurrentTest, Multi8Process)
{
    int status;
    pid_t wpid;
	//uint32_t func_num;

    // 创建8个进程
    for (int i = 0; i < 8; ++i) {
        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
			// 子进程,随机选择函数进行测试
            //func_num = get_random_number(NUM_FUNCTIONS) - 1;
			Log_Debug("threads %d:\n", i);
			test_entry((void *)NULL);
			exit(EXIT_SUCCESS);
        }
    }

    // 等待所有子进程结束
    while ((wpid = wait(&status)) > 0);

    printf("All process have finished.\n");

	return;
}

