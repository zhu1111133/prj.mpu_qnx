// Copyright 2022, Inc.
// All rights reserved.

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/poll.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <poll.h>
#include <errno.h>
#ifdef __linux__
#include <sys/prctl.h>
#endif
#include <signal.h>

// #include "hb_vin_interface.h"
// #include "hb_vin.h"
// #include "hb_vin_common.h"
#include "cam_diag.h"
#include "common_utils.h"

#define vio_test_pr_fmt(fmt) "[VIO TEST CAMDIAG TC]:[%s][%d]" fmt, __func__, __LINE__
#define CAM_FIFO_NAME "/tmp/cam_diag_test"
#define CAM_DIAG_INFO "/tmp/cam_diag_info"

pthread_t g_cam_inj_thid;
int gp_diag_run = 0;
int g_fifo_fd;
char fifo_name[32];
char csvfile[256] = { 0 };

static int vin_handle_key_value(char *line, char *key, char *sval, int *val)
{
	char *tmp = line;
	char sv[128], *pv, *pk = key;
	int is_key = 0, vi = 0;

	if (!line || !pk)
		return -1;

	while (*tmp) {
		if (*tmp == ' ' || *tmp == '\t') {
			tmp++;
			continue;
		} else if (*tmp == '\r' || *tmp == '\n') {
			break;
		}
		if (*tmp == '=') {
			if (!is_key)
				is_key = 1;
			tmp++;
			continue;
		}
		if (!is_key) {
			*pk = *tmp;
			pk++;
		} else if (vi < (int)(sizeof(sv) - 1)) {
			sv[vi] = *tmp;
			vi++;
		}
		tmp++;
	}
	*pk = '\0';
	sv[vi] = '\0';
	pv = (is_key) ? sv : key;
	if (sval)
		strcpy(sval, pv);
	if (val) {
		if (pv[0] == '0' && (pv[1] == 'x' || pv[1] == 'X'))
			*val = strtol(pv, NULL, 16);
		else if (pv[0] >= '0' && pv[0] <= '9')
			*val = strtol(pv, NULL, 10);
	}
	return is_key;
}

static int cam_diag_process_cmd(char *cmdline)
{
	char key[256];
	char sval[256];
	int value = -1;
	int ret;

	ret = vin_handle_key_value(cmdline, key, NULL, &value);
	if (ret > 0) {
		vio_gtest_info("ret %d ... key %s v 0x%X\n", ret, key, value);
		if (strncmp(key, "diag_id", 7) == 0) {
			cam_diag_fault_inject(value, 1);
		} else if (strncmp(key, "sdiag_id", 8) == 0) {
			cam_diag_soft_fault_inject(value, 1);
		} else if (strncmp(key, "diag_port", 9) == 0) {
			cam_diag_fault_inject_by_port(value, 1);
		} else if (strncmp(key, "diag_dtype", 10) == 0) {
			cam_diag_fault_inject_by_dtype(value, 1);
		} else if (strncmp(key, "clean_diag_id", 13) == 0) {
			cam_diag_fault_inject(value, 0);
		} else if (strncmp(key, "clean_sdiag_id", 14) == 0) {
			cam_diag_soft_fault_inject(value, 0);
		} else if (strncmp(key, "diag_show", 9) == 0) {
			cam_diag_show_node_info(value);
		} else if (strncmp(key, "dump", 9) == 0) {
			snprintf(sval, sizeof(sval), CAM_DIAG_INFO "%d.csv", getpid());
			cam_diag_info_dump(sval);
		} else {
			vio_gtest_err("not support key %s v 0x%X\n", key, value);
		}
	} else {
		vio_gtest_info("help for cam diag inject:\n"
			       "echo \"diag_id=$VALUE\" > /tmp/cam_diag_test$PID\n"
			       "echo \"diag_port=$VALUE\" > /tmp/cam_diag_test$PID\n"
			       "echo \"diag_dtype=$VALUE\" > /tmp/cam_diag_test$PID\n"
			       "echo \"clean_diag_id=$VALUE\" > /tmp/cam_diag_test$PID\n");
		vio_gtest_info("current ret %d ... key %s v %d\n", ret, key, value);
	}
	return 0;
}

void cam_inj_thread(void *arg)
{
	int ret, len;
	struct pollfd fdset[1];
	char buf[1024];

	snprintf(csvfile, sizeof(csvfile), CAM_DIAG_INFO "%d.csv", getpid());
	snprintf(fifo_name, sizeof(fifo_name), "%s%d", CAM_FIFO_NAME, getpid());
	mkfifo(fifo_name, 666);
	g_fifo_fd = open(fifo_name, O_RDWR | O_NONBLOCK);
	if (g_fifo_fd < 0) {
		vio_gtest_err("Open %s failed\n", fifo_name);
		pthread_exit(NULL);
		return;
	}

	fdset[0].fd = g_fifo_fd;
	fdset[0].events = POLLIN;
#if defined __linux__
	prctl(PR_SET_NAME, "cam_inj");
#else
	pthread_setname_np(0, "cam_inj");
#endif

	sleep(2);
	cam_diag_soft_fault_inject(-1, 1);
	sleep(2);
	cam_diag_info_dump(csvfile);
	cam_diag_soft_fault_inject(-1, 0);
	sleep(2);
	cam_diag_info_dump(csvfile);

	while (gp_diag_run) {
		ret = poll(fdset, 1, -1);
		if (ret == -1) {
			perror("poll");
			break;
		} else if (ret == 0) {
			vio_gtest_err("Timeout occured\n");
			continue;
		}

		if (fdset[0].revents & POLLIN) {
			len = read(g_fifo_fd, buf, sizeof(buf));
			if (len > 0) {
				vio_gtest_info("Received data: %s\n", buf);
				cam_diag_process_cmd(buf);
			}
		} else if (fdset[0].revents & (POLLERR | POLLHUP | POLLNVAL)) {
			vio_gtest_info("Error occured on file descriptor events 0x%x\n", fdset[0].revents);
			continue;
		}
	}
	pthread_exit(NULL);
	return;
}

int cam_diag_inject_start(void)
{
	int ret;
	gp_diag_run = 1;
	ret = pthread_create(&g_cam_inj_thid, NULL, (void *)cam_inj_thread, NULL); /*PRQA S ALL*/

	return ret;
}

void cam_diag_inject_stop(void)
{
	gp_diag_run = 0;
	vio_gtest_info("gp_diag_run %d\n", gp_diag_run);

	if (g_cam_inj_thid) {
		close(g_fifo_fd);
		vio_gtest_info("unlink fifo_name %s\n", fifo_name);
		vio_gtest_info("remove csvfile %s\n", csvfile);
		unlink(fifo_name);
		remove(csvfile);
		pthread_kill(g_cam_inj_thid, SIGINT);
		vio_gtest_info("g_cam_inj_thid %d\n", g_cam_inj_thid);
		pthread_join(g_cam_inj_thid, NULL);
		vio_gtest_info("g_cam_inj_thid join %d\n", g_cam_inj_thid);
	}
}
