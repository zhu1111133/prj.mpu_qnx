/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include <inttypes.h>
#include <devctl.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <errno.h>
#include <string.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include <hw/led_common.h>
#include <libled.h>
#include "osal.h"

#define PLACE_HOLDER_PARM (0x0)
#undef LOG_TAG
#define LOG_TAG "libled_j6"

static pthread_mutex_t g_fd_lock = PTHREAD_MUTEX_INITIALIZER;
static int32_t g_fd = -1;

static int32_t led_control_function(uint32_t dev_id, uint32_t led_n, led_value_t val, int32_t cmd)
{
	int32_t ret = 0;
	led_common_t led_info;
	//char device_name[MAX_NAME_LEN]={'\0'};
	char device_name[20]={'\0'};

	if ((DCMD_LED_SET_VALUE == cmd) || (DCMD_LED_GET_VALUE == cmd)) {
		if ((val != LED_OFF) && (val != LED_ON)) {
			LED_LOGE("LED value is invalid %d\n",val);
			return -EINVAL;
		}
	}
	snprintf(device_name, sizeof(device_name),"/dev/led%d",dev_id);
	(void)pthread_mutex_lock(&g_fd_lock);
	if (g_fd < 0) {
		g_fd = open(device_name, O_RDWR);
		if (g_fd < 0) {
			(void)pthread_mutex_unlock(&g_fd_lock);
			LED_LOGE("LED driver open fail");
			return -EAGAIN;
		}
	}
	
	memset(&led_info, 0, sizeof(led_common_t));
	led_info.led_num = led_n;
	led_info.val = val;

	switch (cmd) {
		case DCMD_LED_REQUEST:
			ret = ioctl(g_fd, DCMD_LED_REQUEST, &led_info);
			break;
		case DCMD_LED_FREE:
			ret = ioctl(g_fd, DCMD_LED_FREE, &led_info);
			break;
		case DCMD_LED_SET_VALUE:
			ret = ioctl(g_fd, DCMD_LED_SET_VALUE, &led_info);
			break;
		case DCMD_LED_GET_VALUE:
			ret = ioctl(g_fd, DCMD_LED_GET_VALUE, &led_info);
			break;
		case DCMD_LED_GET_STATUS:
			ret = ioctl(g_fd, DCMD_LED_GET_STATUS, &led_info);
			break;
		default:
			LED_LOGE("not switched cmd");
			(void)pthread_mutex_unlock(&g_fd_lock);
			return -ENOSYS;
	}
	(void)pthread_mutex_unlock(&g_fd_lock);
	/*
	 * If the server is killed, set @g_fd -1 in order to reopen it.
	 */
	if (EBADF == ret) {
		g_fd = -1;
		LED_LOGE("Bad file descriptor");
		ret = -EAGAIN;
	}
	return ret;
}

uint32_t led_request(uint32_t led_n)
{
	return led_control_function(0, led_n, PLACE_HOLDER_PARM, DCMD_LED_REQUEST);
}
uint32_t led_free(uint32_t led_n)
{
	return led_control_function(0, led_n, PLACE_HOLDER_PARM, DCMD_LED_FREE);
}
uint32_t led_setvalue(uint32_t led_n, led_value_t value)
{
	return led_control_function(0, led_n,  value, DCMD_LED_SET_VALUE);
}
uint32_t led_getvalue(uint32_t led_n)
{
	return led_control_function(0, led_n, LED_OFF, DCMD_LED_GET_VALUE);
}
uint32_t led_getstat()
{
	return led_control_function(0, PLACE_HOLDER_PARM, PLACE_HOLDER_PARM, DCMD_LED_GET_STATUS);
}
