/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <devctl.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <errno.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include "osal.h"
#include <libpinctrl.h>

#undef LOG_TAG
#define LOG_TAG "libpinctrl"
#define PINCTL_NAME "/dev/pinctrl"


int32_t devm_pinctrl_set(int32_t index, const char *state)
{
	int32_t fd = -1;
	pinctrl_packet_t *pinctrl_packet;
	int32_t ret;
	pinctrl_packet = (pinctrl_packet_t *)malloc(sizeof(pinctrl_packet_t));
	if (pinctrl_packet == NULL) {
		return -ENOMEM;
	}

	fd = open(PINCTL_NAME, O_RDWR);
	if (fd == -1) {
		osal_pr_err("open %s\n", PINCTL_NAME);
		return -EINVAL;
	}
	pinctrl_packet->index = index;
	strcpy(pinctrl_packet->state, state);
	ret = ioctl(fd, DCMD_PINCTRL_SET, pinctrl_packet);
    if (ret < 0) {
        osal_pr_err("Check interrupt status failed, ret = %d\n", ret);
        return -EINVAL;
    }

	close(fd);
	return ret;
}

// int32_t pinctrl_select_state(const char *state)
// {
// 	int32_t ret = 0;
// 	pinctrl_packet_t pinctrl_state;

// 	// Judging the validity of the participation
// 	if (state == NULL) {
// 		osal_pr_err("state is NULL\n");
// 		return -EFAULT;
// 	}
// 	osal_pr_debug("state: %s\n", state);

// 	(void)pthread_mutex_lock(&g_fd_lock);
// 	if (g_fd < 0) {
// 		g_fd = open(PINCTL_NAME, O_RDWR);
// 		if (g_fd < 0) {
// 			(void)pthread_mutex_unlock(&g_fd_lock);
// 			osal_pr_err("Pinctrl driver open fail");
// 			return g_fd;
// 		}
// 	}
// 	(void)pthread_mutex_unlock(&g_fd_lock);
// 	strncpy(pinctrl_state.state, state, sizeof(pinctrl_state.state));
// 	ret = ioctl(g_fd, DCMD_PINCTRL_SET, &pinctrl_state);
// 	osal_pr_debug("errno: %d, state: %s\n", errno, pinctrl_state.state);
// 	/* 
// 	 * If the server is killed, set @g_fd -1 in order to reopen it.
// 	 */
// 	if (EBADF == ret) {
// 		g_fd = -1;
// 		osal_pr_err("Bad file descriptor\n");
// 		ret = -EAGAIN;
// 	}
// 	return ret;
// }

