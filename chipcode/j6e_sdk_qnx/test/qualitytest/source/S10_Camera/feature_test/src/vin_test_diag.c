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
#include <sys/prctl.h>
#include <signal.h>

#include "cam_diag.h"
#include "vio_test_utilities.h"
#include "test_vin_src.h"

#define CAM_FIFO_NAME		"/tmp/cam_diag_test"
#define CAM_DIAG_INFO		"/tmp/cam_diag_info"

pthread_t g_cam_inj_thid;
int gp_diag_run;
int g_fifo_fd;
char fifo_name[32];
//char csvfile[256] = {0};
char csvfile[256];

static int cam_diag_process_cmd(char *cmdline)
{
	char key[256];
	char sval[256];
	int value = -1;
	int ret;
	char *endptr; 

	ret = handle_key_value(cmdline, key, NULL, NULL);
	if (ret > 0) {
		test_vio_info("ret %d ... key %s v 0x%X\n", ret, key, value);

            value = strtol(cmdline + strlen(key) + 1, &endptr, 16);  // 16

        test_vio_info("value parsed is 0x%X\n", value);
		if (strncmp(key, "diag_id", 7) == 0)  {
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
			snprintf(sval, sizeof(sval), CAM_DIAG_INFO"%d.csv", getpid());
			cam_diag_info_dump(sval);
		} else {
			test_vio_err("diag not support key %s v 0x%X\n", key, value);
		}
	} else {
		test_vio_err("Cam diag inject parse failed, please try again");
		test_vio_info("help for cam diag inject:\n"
				"echo \"diag_id=$VALUE\" > /tmp/cam_diag_test\n"
				"echo \"diag_port=$VALUE\" > /tmp/cam_diag_test\n"
				"echo \"diag_dtype=$VALUE\" > /tmp/cam_diag_test\n"
				"echo \"clean_diag_id=$VALUE\" > /tmp/cam_diag_test\n"
				);
		test_vio_info("current ret %d ... key %s v %d\n", ret, key, value);
	}
	return 0;
}

static void sigterm_handler(int signo)
{
    test_vio_info("Caught SIGTERM signal\n");
}

static void cam_inj_thread(void *arg)
{
	int ret, len;
	struct pollfd fdset[1];
	char buf[1024];
	struct sigaction sa;

	snprintf(csvfile, sizeof(csvfile), CAM_DIAG_INFO"%d.csv", getpid());
	snprintf(fifo_name, sizeof(fifo_name), "%s%d", CAM_FIFO_NAME, getpid());
	mkfifo(fifo_name, 666);
	g_fifo_fd = open(fifo_name, O_RDWR | O_NONBLOCK);
	if (g_fifo_fd < 0) {
		test_vio_err("Open %s failed\n", fifo_name);
		pthread_exit(NULL);
		return;
	}

	fdset[0].fd = g_fifo_fd;
	fdset[0].events = POLLIN;
	prctl(PR_SET_NAME, "cam_inj");

	sa.sa_handler = sigterm_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGTERM, &sa, NULL) == -1) {
		perror("sigaction");
		return;
	}

	while(gp_diag_run) {
		ret = poll(fdset, 1, -1);
		if (ret == -1) {
			perror("poll");
			break;
		} else if (ret == 0) {
			test_vio_err("Timeout occured\n");
			continue;
		}

		if (fdset[0].revents & POLLIN) {
			len = read(g_fifo_fd, buf, sizeof(buf));
			if (len > 0) {
				test_vio_info("Received data: %s\n", buf);
				cam_diag_process_cmd(buf);
			}
		} else if (fdset[0].revents & (POLLERR | POLLHUP | POLLNVAL)) {
			test_vio_err("Error occured on file descriptor events 0x%x\n", fdset[0].revents);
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
	int pid = getpid();
	printf("cam_diag_inject_start\n");
	test_vio_info("help for cam diag inject:");
	test_vio_info("echo \"diag_id=$VALUE\" > /tmp/cam_diag_test%d", pid);
	test_vio_info("echo \"diag_port=$VALUE\" > /tmp/cam_diag_test%d", pid);
	test_vio_info("echo \"diag_dtype=$VALUE\" > /tmp/cam_diag_test%d", pid);
	test_vio_info("echo \"clean_diag_id=$VALUE\" > /tmp/cam_diag_test%d", pid);
	ret = pthread_create(&g_cam_inj_thid, NULL,
		(void*)cam_inj_thread, NULL); /*PRQA S ALL*/

	return ret;
}

void cam_diag_inject_stop(void)
{
	gp_diag_run = 0;
	if (g_cam_inj_thid) {
		close(g_fifo_fd);
		test_vio_info("unlink fifo_name %s\n", fifo_name);
		unlink(fifo_name);
		pthread_kill(g_cam_inj_thid, SIGTERM);
		test_vio_info("g_cam_inj_thid %ld\n", g_cam_inj_thid);
		pthread_join(g_cam_inj_thid,  NULL);
		test_vio_info("g_cam_inj_thid join %ld\n", g_cam_inj_thid);
	}
}
