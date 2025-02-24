/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2022 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <getopt.h>
#include <pthread.h>
#include <sys/time.h>
#include <stdio.h>
#include <gtest/gtest.h>



#define VERSION "v0.1"

int32_t g_chip_id			= 0; //-c --chip-id
int32_t g_topic_id			= 0; //-t --topic-id
int32_t g_filter 			= 0; //-g --gfilter

void usage(char *prg)
{
	printf("%s %s - hbpcie api test\n", prg, VERSION);
	printf("usage:\n");
	printf("\t%s <chip_id> <topic_id> \n", prg);
	printf("\t -c <count>: chip id\n");
	printf("\t -t <count>: topic id\n");
}

void parse_custom_opts(int argc, char *argv[])
{
	int ret;
	static const char short_options[] =
		"c:t:f:";
	static const struct option long_options[] = {
		{"chip_id", 1, 0, 'c'},
		{"gtest_filter", 1, 0, 'f'},
		{"topic_id", 1, 0, 't'},
		{NULL, 0, 0, 0},
	};

	while (1) {
		ret = getopt_long(argc, argv, short_options, long_options, NULL);
		if (ret == -1) {
			break;
		}

		switch (ret) {
			case 'c': g_chip_id			= atoi(optarg); break;
			case 't': g_topic_id	= atoi(optarg); break;
			case 'f': g_filter			= 1;break;
			default: break;
		}
	}

	if (g_filter == 0) {
		printf("not support run without gtest_filter\n");
		exit(1);
	}
}

void msleep(unsigned int ms)
{
	struct timeval tval;
	tval.tv_sec = ms / 1000;
	tval.tv_usec = (ms * 1000) % 1000000;
	select(0, NULL, NULL, NULL, &tval);
}


int main(int argc, char* argv[])
{
	if (argc < 3) {
		usage(argv[0]);
		return -1;
	}

	printf("\n\nbpu intergration test finished \r\n\n");

	return 0;
}
