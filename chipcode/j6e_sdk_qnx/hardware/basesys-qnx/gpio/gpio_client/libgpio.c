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
#include <hw/gpio_common.h>
#include <libgpio.h>
#include "osal.h"

#define PLACE_HOLDER_PARM (0x0)
#undef LOG_TAG
#define LOG_TAG "libgpio_j6"

struct gpio_irq {
    void *attach;
    int gpio_num;
	void (*handle)(void *);
	void *arg;
};

static pthread_mutex_t g_fd_lock = PTHREAD_MUTEX_INITIALIZER;
static int32_t g_fd = -1;

static int32_t gpio_control_function(uint32_t gpio, int32_t val, int32_t cmd)
{
	int32_t ret = 0;
	gpio_packet_t gpio_info;

	if ((DCMD_GPIO_INTR_TRIGGER_MODE_CFG == cmd) || (DCMD_GPIO_INTR_ENABLE == cmd)
			|| (DCMD_GPIO_INTRNUM_GET == cmd)) {
		if (!check_intr_gpio_validity(gpio)) {
			GPIO_ALOGE("Interrupt GPIO is invalid");
			return -EINVAL;
		}
	}

	if (DCMD_GPIO_INTR_TRIGGER_MODE_CFG == cmd) {
		if (!check_intr_gpio_mode_validity(val)) {
			GPIO_ALOGE("Interrupt mode is invalid");
			return -EINVAL;
		}
	}

	if (DCMD_GPIO_INTR_ENABLE == cmd) {
		if (!check_intr_gpio_enable_flag_validity(val)) {
			GPIO_ALOGE("Interrupt enable flag is invalid");
			return -EINVAL;
		}
	}

	if ((DCMD_GPIO_SET_VALUE == cmd) || (DCMD_GPIO_DIRECTION_OUT == cmd)) {
		if ((val < GPIO_LOW) || (val > GPIO_HIGH)) {
			GPIO_ALOGE("GPIO value is invalid");
			return -EINVAL;
		}
	}

	(void)pthread_mutex_lock(&g_fd_lock);
	if (g_fd < 0) {
		g_fd = open(GPIO_NAME, O_RDWR);
		if (g_fd < 0) {
			(void)pthread_mutex_unlock(&g_fd_lock);
			GPIO_ALOGE("GPIO driver open fail");
			return -EAGAIN;
		}
	}
	
	memset(&gpio_info, 0, sizeof(gpio_packet_t));
	gpio_info.gpio = gpio;
	gpio_info.val = val;

	switch (cmd) {
		case DCMD_GPIO_GET_DIRECTION:
			ret = ioctl(g_fd, DCMD_GPIO_GET_DIRECTION, &gpio_info);
			break;
		case DCMD_GPIO_GET_VALUE:
			ret = ioctl(g_fd, DCMD_GPIO_GET_VALUE, &gpio_info);
			break;
		case DCMD_GPIO_SET_VALUE:
			ret = ioctl(g_fd, DCMD_GPIO_SET_VALUE, &gpio_info);
			break;
		case DCMD_GPIO_DIRECTION_IN:
			ret = ioctl(g_fd, DCMD_GPIO_DIRECTION_IN, &gpio_info);
			break;
		case DCMD_GPIO_DIRECTION_OUT:
			ret = ioctl(g_fd, DCMD_GPIO_DIRECTION_OUT, &gpio_info);
			break;
		case DCMD_GPIO_INTR_TRIGGER_MODE_CFG:
			ret = ioctl(g_fd, DCMD_GPIO_INTR_TRIGGER_MODE_CFG, &gpio_info);
			break;
		case DCMD_GPIO_INTR_ENABLE:
			ret = ioctl(g_fd, DCMD_GPIO_INTR_ENABLE, &gpio_info);
			break;
		case DCMD_GPIO_INTRNUM_GET:
			ret = ioctl(g_fd, DCMD_GPIO_INTRNUM_GET, &gpio_info);
			break;
		case DCMD_GPIO_REQUEST:
			ret = ioctl(g_fd, DCMD_GPIO_REQUEST, &gpio_info);
			break;
		case DCMD_GPIO_FREE:
			ret = ioctl(g_fd, DCMD_GPIO_FREE, &gpio_info);
			break;
		case DCMD_GPIO_CLEAR_INTR:
			ret = ioctl(g_fd, DCMD_GPIO_CLEAR_INTR, &gpio_info);
			break;
		case DCMD_GPIO_IRQ_STATUS:
			ret = ioctl(g_fd, DCMD_GPIO_IRQ_STATUS, &gpio_info);
			break;
		default:
			GPIO_ALOGE("not switched cmd");
			(void)pthread_mutex_unlock(&g_fd_lock);
			return -ENOSYS;
	}
	(void)pthread_mutex_unlock(&g_fd_lock);
	/*
	 * If the server is killed, set @g_fd -1 in order to reopen it.
	 */
	if (EBADF == ret) {
		g_fd = -1;
		GPIO_ALOGE("Bad file descriptor");
		ret = -EAGAIN;
	}
	return ret;
}

int32_t gpio_get_direction(uint32_t gpio)
{
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_GET_DIRECTION);
}

int32_t gpio_get_value(uint32_t gpio)
{
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_GET_VALUE);
}

int32_t gpio_set_value(uint32_t gpio, int32_t value)
{
	return gpio_control_function(gpio, value, DCMD_GPIO_SET_VALUE);
}

int32_t gpio_direction_input(unsigned gpio)
{
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_DIRECTION_IN);
}

int32_t gpio_direction_output(unsigned gpio, int32_t value)
{
	return gpio_control_function(gpio, value, DCMD_GPIO_DIRECTION_OUT);
}

int32_t gpio_config_intr_trigger_mode(uint32_t gpio, int32_t mode)
{
	return gpio_control_function(gpio, mode, DCMD_GPIO_INTR_TRIGGER_MODE_CFG);
}

int32_t gpio_enable_intr(unsigned gpio, uint32_t enable_flag)
{
	return gpio_control_function(gpio, enable_flag, DCMD_GPIO_INTR_ENABLE);
}

int32_t gpio_to_irq(uint32_t gpio)
{
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_INTRNUM_GET);
}

int32_t gpio_request(uint32_t gpio)
{
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_REQUEST);
}

int32_t gpio_free(uint32_t gpio)
{
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_FREE);
}

int32_t gpio_clear_interrupt(uint32_t gpio)
{
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_CLEAR_INTR);
}

int32_t gpio_irq_status(uint32_t gpio)
{
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_IRQ_STATUS);
}

void *gpio_irq_thread(void *data)
{
	struct gpio_irq *irq = (struct gpio_irq *)data;
	int32_t rcvid;
	int32_t num;
	name_attach_t *attach;
	attach = irq->attach;
	while(1) {
		rcvid = MsgReceive(attach->chid, &num, sizeof(num), NULL);
		if (rcvid == -1) {
			GPIO_ALOGE("MsgReceive failed\n");
			break;
		}
		if (num == 1) {
            if(irq->handle != NULL)
				irq->handle(irq->arg);
			MsgReply(rcvid, EOK, 0, 0);
		} else if (num == SELF_CHECK_RECEIVE) {
			num = SELF_CHECK_REPLY;
			MsgReply(rcvid, EOK, &num, sizeof(num));
		} else {
			MsgError(rcvid, EINVAL);
		}
	}
	name_detach(attach, 0);
	return NULL;
}

int32_t gpio_irq_register(uint32_t gpio_num, int mode, void (*handle)(void *), void *__arg)
{
	struct gpio_irq *gpio_irq;
	int32_t ret;
	gpio_packet_t gpio_info;
	name_attach_t *attach;
	char name[16];

 	ret = gpio_direction_input(gpio_num);
	if(ret != 0) {
        printf("gpio_direction_input  ret %d\n", ret);
        return ret;
	}

	ret = gpio_config_intr_trigger_mode(gpio_num, mode);
	if(ret != 0) {
		printf("gpio_config_intr_trigger_mode failed\n");
		return ret;
	}

    ret = gpio_enable_intr(gpio_num, INTR_ENABLE);
    if(ret != 0) {
		printf("gpio_enable_intr failed\n");
		return ret;
	}

	if (-1 == ThreadCtl(_NTO_TCTL_IO, 0)) {
		GPIO_ALOGE("[%s]: ThreadCtl failed\n", __func__);
		return -EIO;
	}
	sprintf(name, "gpio%d_irq", gpio_num);
	attach = name_attach(NULL, name, 0);
	if (attach == NULL) {
		GPIO_ALOGE("ChannelCreate failed\n");
		return -EIO;
	}

	gpio_irq = malloc(sizeof (struct gpio_irq));
	if (gpio_irq == NULL) {
		printf("gpio_irq malloc failed\n");
		return ret;
	}

	GPIO_ALOGI("gpio create %s success\n", name);
	gpio_irq->gpio_num = gpio_num;
	gpio_irq->attach = attach;
	gpio_irq->handle = handle;
	gpio_irq->arg = __arg;

	ret = pthread_create(NULL, NULL, gpio_irq_thread, gpio_irq);
	if(ret != 0) {
		printf("pthread_create failed\n");
		free(gpio_irq);
		return ret;
	}

	memset(&gpio_info, 0, sizeof(gpio_packet_t));
	gpio_info.gpio = gpio_num;
	ret = ioctl(g_fd, DCMD_GPIO_ATTACH, &gpio_info);
	if (EBADF == ret) {
		g_fd = -1;
		GPIO_ALOGE("Bad file descriptor");
		return ret;
	}
	return 0;
}
