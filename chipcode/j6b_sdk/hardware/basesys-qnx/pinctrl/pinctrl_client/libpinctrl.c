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
#include "osal_log_ctx.h"

#undef LOG_TAG
#define LOG_TAG "libpinctrl"
#define PINCTL_NAME "/dev/pinctrl"

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t devm_pinctrl_set(int32_t index, const char *state)
{
	int32_t fd = -1;
	pinctrl_packet_t *pinctrl_packet;
	int32_t ret;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	pinctrl_packet = (pinctrl_packet_t *)malloc(sizeof(pinctrl_packet_t));
	if (pinctrl_packet == NULL) {
		return -ENOMEM;
	}

	fd = open(PINCTL_NAME, O_RDWR);
	if (fd == -1) {
		osal_pr_err("%s open /dev/pinctrl failed, %s\n", __func__, strerror(errno));
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(pinctrl_packet);
		return -EINVAL;
	}
	pinctrl_packet->index = index;
	//coverity[cert_str31_c_violation:SUPPRESS]
	strcpy(pinctrl_packet->state, state);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	ret = ioctl(fd, DCMD_PINCTRL_SET, pinctrl_packet);
	if (ret == -ENOENT) {
		osal_pr_info("no pinctrl status %s\n", state);
		close(fd);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(pinctrl_packet);
		return ret;
	}
    if (ret < 0) {
        osal_pr_err("Check pinctrl status failed, ret = %d\n", ret);
		close(fd);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(pinctrl_packet);
        return ret;
    }

	close(fd);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(pinctrl_packet);
	return ret;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
int32_t gpio_pinctrl_request(uint32_t gpio)
{
	int32_t fd = -1;
	int32_t ret;
	fd = open(PINCTL_NAME, O_RDWR);
	if (fd == -1) {
		osal_pr_err("%s open /dev/pinctrl failed, %s\n", __func__, strerror(errno));
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	ret = ioctl(fd, DCMD_GPIO_PINCTRL_REQ, &gpio);
	close(fd);
	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
void gpio_pinctrl_free(uint32_t gpio)
{
	int32_t fd = -1;
	int32_t ret;
	fd = open(PINCTL_NAME, O_RDWR);
	if (fd == -1) {
		osal_pr_err("%s open /dev/pinctrl failed, %s\n", __func__, strerror(errno));
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		return;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	ret = ioctl(fd, DCMD_GPIO_PINCTRL_FREE, &gpio);
	if (ret != 0)
		osal_pr_err("%s ioctl failed: %s\n", __func__, strerror(errno));
	(void)close(fd);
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

