/*************************************************************************
 *
 * Copyright(C) 2023-2023, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/
#include <gtest/gtest.h>
#include <time.h>
#include <stdio.h>
#include <stdint.h>
#include <pthread.h>
#include <getopt.h>
#include "hb_cgroup.h"
#include <unistd.h>

#define VERSION "v1.0.0"

using namespace ::testing;

class CgroupTest : public ::testing::Test {
public:
};

static uint32_t delay_time_s = 1;
static uint32_t cur_processor_num;

void usage(char *prg)
{
	printf("%s %s - cgroup api test\n", prg, VERSION);
	printf("usage:\n");
	printf("\t -t <delay_time>: test process delay time's, 1's default\n");
	printf("\t -h : help\n");
	printf("\n cur processor num: %u\n", cur_processor_num);
}

void parse_custom_opts(int argc, char *argv[])
{
	int ret;
	static const char short_options[] = "t:h";
	static const struct option long_options[] = {
		{"delay_time", 1, 0, 't'},
		{"help", 0, 0, 'h'},
		{NULL, 0, 0, 0},
	};

	while (1) {
		ret = getopt_long(argc, argv, short_options, long_options, NULL);
		if (ret == -1) {
			break;
		}

		switch (ret) {
			case 't':
				delay_time_s = atoi(optarg);
				break;
			case 'h':
			default:
				usage(argv[0]);
				break;
		}
	}
}

static void loop_for(uint32_t time_s) {
	clock_t current_time;

	current_time = clock();
	while ((clock() - current_time) / CLOCKS_PER_SEC < time_s) {
		/* loop_time s */
	}
}

static void* cpu_limit_test(void* cpu_rate) {
	int ret = 0;

	ret = cpu_limit(*((uint32_t *)cpu_rate));
	if (ret) {
		printf("call cpu_limit api failed, cpu rate %d\n", *((uint32_t *)cpu_rate));
		return NULL;
	}

	loop_for(delay_time_s);

	return NULL;
}

static void* cpuset_limit_test(void* cores) {
	int ret = 0;

	ret = cpuset_limit((char *)cores);
	if (ret) {
		printf("call cpuset_limit api failed\n");
		return NULL;
	}

	loop_for(delay_time_s);

	return NULL;
}

TEST_F(CgroupTest, cpu_normal) {
	ASSERT_EQ(cpu_limit(30), 0);
	loop_for(delay_time_s);
}

TEST_F(CgroupTest, cpu_reset) {
	ASSERT_EQ(cpu_limit(30), 0);
	ASSERT_EQ(cpu_limit(10), 0);
	loop_for(delay_time_s);
}

TEST_F(CgroupTest, cpu_multi_process) {
	pthread_t tid1, tid2;
	uint32_t cpu_rate1 = 20;
	uint32_t cpu_rate2 = 40;

	ASSERT_EQ(pthread_create(&tid1, NULL, cpu_limit_test, (void *)&cpu_rate1), 0);
	ASSERT_EQ(pthread_create(&tid2, NULL, cpu_limit_test, (void *)&cpu_rate2), 0);

	pthread_join(tid1, NULL);
	pthread_join(tid2, NULL);
}

TEST_F(CgroupTest, cpu_arg_0) {
	ASSERT_LT(cpu_limit(0), 0);
}

TEST_F(CgroupTest, cpu_arg_101) {
	ASSERT_LT(cpu_limit(101), 0);
}

TEST_F(CgroupTest, cpuset_normal) {
	char cores[10];

	sprintf(cores, "%d", cur_processor_num -1);
	ASSERT_EQ(cpuset_limit(cores), 0);

	loop_for(delay_time_s);
}

TEST_F(CgroupTest, cpuset_repeat) {
	char cores1[10];
	char cores2[10];

	sprintf(cores1, "%d", 0 % (cur_processor_num));
	sprintf(cores2, "%d", 1 % (cur_processor_num));

	ASSERT_EQ(cpuset_limit(cores1), 0);
	ASSERT_EQ(cpuset_limit(cores2), 0);

	loop_for(delay_time_s);
}

TEST_F(CgroupTest, cpuset_multi_process) {
	pthread_t tid1, tid2;
	char cores1[10];
	char cores2[10];

	sprintf(cores1, "%d", 0 % (cur_processor_num));
	sprintf(cores2, "%d", 1 % (cur_processor_num));

	ASSERT_EQ(pthread_create(&tid1, NULL, cpuset_limit_test, (void *)cores1), 0);
	ASSERT_EQ(pthread_create(&tid2, NULL, cpuset_limit_test, (void *)cores2), 0);

	pthread_join(tid1, NULL);
	pthread_join(tid2, NULL);
}

TEST_F(CgroupTest, cpuset_arg_nullptr) {
	ASSERT_LT(cpuset_limit(NULL), 0);
}

TEST_F(CgroupTest, cpuset_arg_1_) {
	char cores[10] = "-1";

	ASSERT_LT(cpuset_limit(cores), 0);
}

TEST_F(CgroupTest, cpuset_arg_overflow) {
	char cores[10];

	sprintf(cores, "%d", cur_processor_num);
	ASSERT_LT(cpuset_limit(cores), 0);
}

TEST_F(CgroupTest, cpuset_err_repeat) {
	char err1_cores[10] = "1.2.3";
	char err2_cores[10] = "1:2:3";
	char err3_cores[10] = "1：2：3";
	char err4_cores[10] = "1_2_3";
	char err5_cores[10] = "1、2、3";
	char err6_cores[10] = "1;2;3";
	char err7_cores[10] = "1；2；3";
	char err8_cores[10] = "1/2/3";

	ASSERT_LT(cpuset_limit(err1_cores), 0);
	ASSERT_LT(cpuset_limit(err2_cores), 0);
	ASSERT_LT(cpuset_limit(err3_cores), 0);
	ASSERT_LT(cpuset_limit(err4_cores), 0);
	ASSERT_LT(cpuset_limit(err5_cores), 0);
	ASSERT_LT(cpuset_limit(err6_cores), 0);
	ASSERT_LT(cpuset_limit(err7_cores), 0);
	ASSERT_LT(cpuset_limit(err8_cores), 0);
}

int main(int argc, char* argv[]) {
	cur_processor_num = sysconf(_SC_NPROCESSORS_ONLN);
	parse_custom_opts(argc, argv);

	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
