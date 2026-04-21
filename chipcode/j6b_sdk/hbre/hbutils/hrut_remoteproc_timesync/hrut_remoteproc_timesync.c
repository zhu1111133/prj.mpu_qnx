//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2025, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <fcntl.h>
#include <time.h>
#include <sys/time.h>
#include <getopt.h>
#if defined __QNX__
#include <logging.h>
#endif

/**
 * this is a simple timesync service for vdsp mcu and other core
 */

static int32_t timesync_interval = 1000; // unit: msec

#ifndef TS_TAG
#define TS_TAG "rproc-timesync"
#endif
#ifndef pr_info
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_info(fmt, ...) printf("[I]%s: "fmt, TS_TAG, ##__VA_ARGS__)
#endif
#ifndef pr_error
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_error(fmt, ...) fprintf(stderr, "[E]%s: "fmt, TS_TAG, ##__VA_ARGS__)
#endif

struct timesync_ts {
	uint32_t sec;
	uint32_t ns;
	int32_t sec_diff;
};

typedef void (*timesync_handler)(int fd, struct timesync_ts *ts);

struct timesync_node {
	int fd;
	const char *node_path;
	timesync_handler ts_handler;
};

struct timesync_ctx {
	bool need_quit;
	int32_t tz_diff;
};

static void timesync_handler_type1(int fd, struct timesync_ts *ts)
{
	ssize_t ret;
	uint32_t timestamp[3];

	timestamp[0] = ts->sec;
	timestamp[1] = ts->ns;
	timestamp[2] = (uint32_t)ts->sec_diff;

	ret = write(fd,  timestamp, (size_t)sizeof(timestamp));
	if (ret < 0) {
		(void)pr_error("write fd(%d) node fail with ret:%ld\n", fd, ret);
	}
}

static struct timesync_node timesynx_nodes [] = {
	{
		.node_path = "/sys/class/remoteproc/remoteproc1/timesync",
		.ts_handler = timesync_handler_type1,
	},
	{
		.node_path = "/sys/class/remoteproc/remoteproc2/timesync",
		.ts_handler = timesync_handler_type1,
	},
};

static struct timesync_ctx g_timesync_ctx = {
	.need_quit = false,
	.tz_diff = 0,
};

static int32_t timesync_node_init()
{
	for (uint32_t i = 0; i < sizeof(timesynx_nodes)/sizeof(timesynx_nodes[0]); i++) {
		struct timesync_node *node = &timesynx_nodes[i];
		node->fd = open(node->node_path, O_RDWR);
		if (node->fd >= 0) {
			pr_info("open %s success\n", node->node_path);
		}
	}

	return 0;
}

static int32_t timesync_node_deinit()
{
	for (uint32_t i = 0; i < sizeof(timesynx_nodes)/sizeof(timesynx_nodes[0]); i++) {
		struct timesync_node *node = &timesynx_nodes[i];
		if (node->fd < 0) {
			continue;
		}
		(void)close(node->fd);
	}
	return 0;
}

static int32_t timesync_stoi(char *p)
{
	int32_t val = 0;
	if (NULL != p) {
		(void)sscanf(p, "%d", &val);
	}
	return val;
}

static int32_t timesync_get_tz_diff()
{
	const char *profile = "/etc/profile";

	FILE *stream;
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;
	int32_t tz_diff = 0;

	stream = fopen(profile, "r");
	if (stream == NULL) {
		return tz_diff;
	}

	while ((nread = getline(&line, &len, stream)) != -1) {
		// TZ="[+|-]hh[:mm[:ss]]", man timezone to get more details
		char *p_TZ = strstr(line, "TZ=");
		if (NULL == p_TZ) {
			break;
		}
		char *p_h = strchr(p_TZ, (int)':');
		if (NULL == p_h) {
			break;
		}
		char *p_symbol_pos = strchr(p_TZ, (int)'+');
		char *p_symbol_neg = strchr(p_TZ, (int)'-');
		if (NULL != p_symbol_pos) {
			tz_diff = timesync_stoi(p_symbol_pos);
		} else if (NULL != p_symbol_neg) {
			tz_diff = timesync_stoi(p_symbol_neg);
		} else {
			//
		}
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(line);
	(void)fclose(stream);

	return tz_diff;
}

static void timesync_get_cur_ts(struct timesync_ts *ts)
{
	struct timespec cur_time;
	clock_gettime(CLOCK_REALTIME, &cur_time);
	ts->sec = (uint32_t)cur_time.tv_sec;
	ts->ns = (uint32_t)cur_time.tv_nsec;
	ts->sec_diff = g_timesync_ctx.tz_diff * 3600; // hour to sec
}

static void timesync_sig_alrm_handler(int signo)
{
	struct timesync_ts ts;

	timesync_get_cur_ts(&ts);

	for (uint32_t i = 0; i < sizeof(timesynx_nodes)/sizeof(timesynx_nodes[0]); i++) {
		struct timesync_node *node = &timesynx_nodes[i];
		if (node->fd < 0) {
			continue;
		}
		node->ts_handler(node->fd, &ts);
	}
}

static int32_t timesync_timer_init()
{
	// register SIGALRM signal
	struct sigaction sa = {};
	sa.sa_handler = timesync_sig_alrm_handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGALRM, &sa, NULL);

	// config TIMER
	struct itimerval value;
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	value.it_value.tv_sec = timesync_interval / 1000;
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	value.it_value.tv_usec = (timesync_interval % 1000) * 1000;
	value.it_interval = value.it_value;
	setitimer((int)ITIMER_REAL, &value, NULL);

	// get tz diff
	g_timesync_ctx.tz_diff = timesync_get_tz_diff();

	pr_info("tz_diff: %d\n", g_timesync_ctx.tz_diff);

	return 0;
}

static int32_t timesync_loop_start()
{
	for (; !g_timesync_ctx.need_quit;) {
		pause(); // wait signal
	}

	return 0;
}

static void timesync_getopt(int argc, char **argv)
{
	int opt;

	while ((opt = getopt(argc, argv, "i:h")) != -1) {
		switch (opt) {
		case (int)'i':
			timesync_interval = timesync_stoi(optarg);
			break;
		case (int)'h': // continue
		default: /* '?' */
			fprintf(stderr, "Usage: %s [-i n, unit: msec]\n", argv[0]);
			//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
			exit(EXIT_FAILURE);
		}
	}
}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t main(int argc, char **argv)
{
	int32_t ret = 0;

	timesync_getopt(argc, argv);

	ret = timesync_node_init();
	if (ret != 0) {
		pr_error("init node failed with ret:%d\n", ret);
		return -1;
	}

	ret = timesync_timer_init();
	if (ret != 0) {
		pr_error("init timer failed with ret:%d\n", ret);
		return -2;
	}

	ret = timesync_loop_start();
	if (ret != 0) {
		pr_error("start loop failed with ret:%d\n", ret);
		return -3;
	}

	(void)timesync_node_deinit();

	return ret;
}
