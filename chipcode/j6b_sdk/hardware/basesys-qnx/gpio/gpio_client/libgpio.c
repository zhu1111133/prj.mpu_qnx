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
#include "osal_log_ctx.h"

#define PLACE_HOLDER_PARM (0x0)
#undef LOG_TAG
#define LOG_TAG "libgpio_j6"

struct libgpio_irq {
	osal_list_head_t list;
	pthread_t th;
    void *attach;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
    uint32_t gpio_num;
	int index;
	void (*handle)(void *);
	void *arg;
};

struct gpio_irq_list{
	osal_list_head_t list;
	osal_spinlock_t lock;
};

static struct gpio_irq_list g_gpio_irq_list;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static pthread_mutex_t g_fd_lock = PTHREAD_MUTEX_INITIALIZER;
static int32_t g_fd = -1;

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t gpio_control_function(uint32_t gpio, int32_t val, int32_t cmd)
{
	int32_t ret = 0;
	gpio_packet_t gpio_info;

	if (!check_intr_gpio_validity(gpio)) {
		GPIO_ALOGE("GPIO is invalid");
		return -EIO;
	}

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (DCMD_GPIO_INTR_TRIGGER_MODE_CFG == cmd) {
		if (!check_intr_gpio_mode_validity(val)) {
			GPIO_ALOGE("Interrupt mode is invalid");
			return -EINVAL;
		}
	}

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (DCMD_GPIO_INTR_ENABLE == cmd) {
		if (!check_intr_gpio_enable_flag_validity(val)) {
			GPIO_ALOGE("Interrupt enable flag is invalid");
			return -EINVAL;
		}
	}

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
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
			GPIO_ALOGE("GPIO driver open fail, %s\n", strerror(errno));
			return -EAGAIN;
		}
		osal_list_head_init(&g_gpio_irq_list.list);
		osal_spin_init(&g_gpio_irq_list.lock);
	}

	memset(&gpio_info, 0, sizeof(gpio_packet_t));
	gpio_info.gpio = gpio;
	gpio_info.val = (uint32_t)val;

	switch (cmd) {
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_GET_DIRECTION:
//coverity[CHECKED_RETURN:SUPPRESS], ## violation reason SYSSW_V_CHECKED_RETURN_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			ret = ioctl(g_fd, DCMD_GPIO_GET_DIRECTION, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_GET_VALUE:
//coverity[CHECKED_RETURN:SUPPRESS], ## violation reason SYSSW_V_CHECKED_RETURN_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			ret = ioctl(g_fd, DCMD_GPIO_GET_VALUE, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_SET_VALUE:
//coverity[CHECKED_RETURN:SUPPRESS], ## violation reason SYSSW_V_CHECKED_RETURN_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			ret = ioctl(g_fd, DCMD_GPIO_SET_VALUE, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_DIRECTION_IN:
//coverity[CHECKED_RETURN:SUPPRESS], ## violation reason SYSSW_V_CHECKED_RETURN_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			ret = ioctl(g_fd, DCMD_GPIO_DIRECTION_IN, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_DIRECTION_OUT:
			ret = ioctl(g_fd, DCMD_GPIO_DIRECTION_OUT, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_INTR_TRIGGER_MODE_CFG:
			ret = ioctl(g_fd, DCMD_GPIO_INTR_TRIGGER_MODE_CFG, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_INTR_ENABLE:
			ret = ioctl(g_fd, DCMD_GPIO_INTR_ENABLE, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_INTRNUM_GET:
			ret = ioctl(g_fd, DCMD_GPIO_INTRNUM_GET, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_REQUEST:
			ret = ioctl(g_fd, DCMD_GPIO_REQUEST, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_FREE:
			ret = ioctl(g_fd, DCMD_GPIO_FREE, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DCMD_GPIO_CLEAR_INTR:
			ret = ioctl(g_fd, DCMD_GPIO_CLEAR_INTR, &gpio_info);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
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
//coverity[CHECKED_RETURN:SUPPRESS], ## violation reason SYSSW_V_CHECKED_RETURN_01
	if (EBADF == ret) {
		g_fd = -1;
		GPIO_ALOGE("Bad file descriptor");
		ret = -EAGAIN;
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_get_direction(uint32_t gpio)
{
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_GET_DIRECTION);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_get_value(uint32_t gpio)
{
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_GET_VALUE);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_set_value(uint32_t gpio, int32_t value)
{
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return gpio_control_function(gpio, value, DCMD_GPIO_SET_VALUE);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_direction_input(uint32_t gpio)
{
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_DIRECTION_IN);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_direction_output(uint32_t gpio, int32_t value)
{
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return gpio_control_function(gpio, value, DCMD_GPIO_DIRECTION_OUT);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_config_intr_trigger_mode(uint32_t gpio, int32_t mode)
{
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return gpio_control_function(gpio, mode, DCMD_GPIO_INTR_TRIGGER_MODE_CFG);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_enable_intr(uint32_t gpio, uint32_t enable_flag)
{
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return gpio_control_function(gpio, enable_flag, DCMD_GPIO_INTR_ENABLE);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_to_irq(uint32_t gpio)
{
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_INTRNUM_GET);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_request(uint32_t gpio)
{
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_REQUEST);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_free(uint32_t gpio)
{
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_FREE);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_clear_interrupt(uint32_t gpio)
{
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_CLEAR_INTR);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_irq_status(uint32_t gpio)
{
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	return gpio_control_function(gpio, PLACE_HOLDER_PARM, DCMD_GPIO_IRQ_STATUS);
}


static void *gpio_irq_thread(void *data)
{
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct libgpio_irq *irq = (struct libgpio_irq *)data;
	int32_t rcvid;
	int32_t num;
	name_attach_t *attach;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	attach = (name_attach_t *)irq->attach;
	while(1) {
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		rcvid = MsgReceive(attach->chid, &num, sizeof(num), NULL);
		if (rcvid == -1) {
			GPIO_ALOGE("MsgReceive failed\n");
			break;
		}
		if (num == 1) {
            if(irq->handle != NULL)
				irq->handle(irq->arg);
//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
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

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int32_t create_gpio_irq_path(uint32_t gpio_num, name_attach_t **attach)
{
    char name[MAX_NAME_LEN];

    for (int attempt = 0; attempt <= MAX_RETRIES; ++attempt) {
        (void)snprintf(name, sizeof(name), "gpio%d_%d_irq", gpio_num, attempt);
		GPIO_ALOGD("name_attach name %s\n", name);
        *attach = name_attach(NULL, name, 0);
        if (*attach != NULL) {
            GPIO_ALOGI("Successfully attached to path: %s\n", name);
            return attempt;
        }

        if (errno != EEXIST) {
            GPIO_ALOGE("Failed to create channel for %s: %s\n",
                    name, strerror(errno));
            return -EIO;
        }
    }

    GPIO_ALOGE("Exceeded maximum retries for creating unique path\n");
    return -EIO;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t gpio_set_irq_mode(uint32_t gpio_num, int mode)
{
	int32_t ret;
 	ret = gpio_direction_input(gpio_num);
	if(ret != 0) {
        GPIO_ALOGE("gpio_direction_input  ret %d\n", ret);
        return -EINVAL;
	}

	ret = gpio_config_intr_trigger_mode(gpio_num, mode);
	if(ret != 0) {
		GPIO_ALOGE("gpio_config_intr_trigger_mode failed\n");
		return -EINVAL;
	}
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    ret = gpio_enable_intr(gpio_num, INTR_ENABLE);
    if(ret != 0) {
		GPIO_ALOGE("gpio_enable_intr failed\n");
		return -EINVAL;
	}
	return 0;
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gpio_irq_register(uint32_t gpio_num, int mode, void (*handle)(void *), void *__arg)
{
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	struct libgpio_irq *gpio_irq;
	int32_t ret;
	int32_t index;
	uint64_t flags;
	gpio_packet_t gpio_info;
	name_attach_t *attach = NULL;
	pthread_attr_t attr;
	const size_t stack_size = 32 * 1024;

	ret = gpio_set_irq_mode(gpio_num, mode);
	if (ret) {
		GPIO_ALOGE("gpio set irq mode failed\n");
		return -EIO;
	}
//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (-1 == ThreadCtl(_NTO_TCTL_IO, 0)) {
		GPIO_ALOGE("[%s]: ThreadCtl failed\n", __func__);
		return -EIO;
	}
	index = create_gpio_irq_path(gpio_num, &attach);
	if (index < 0) {
		GPIO_ALOGE("create_gpio_irq_path failed \n");
		return -EIO;
	}
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_irq = (struct libgpio_irq *)malloc(sizeof (struct libgpio_irq));
	if (gpio_irq == NULL) {
		GPIO_ALOGE("gpio_irq malloc failed\n");
		return -ENOMEM;
	}

	gpio_irq->gpio_num = gpio_num;
	gpio_irq->attach = attach;
	gpio_irq->index = index;
	gpio_irq->handle = handle;
	gpio_irq->arg = __arg;

	pthread_attr_init(&attr);
	if (pthread_attr_setstacksize(&attr, stack_size)) {
		GPIO_ALOGE("pthread_attr_setstacksize failed");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_irq);
		return -EINVAL;
	}
	ret = pthread_create(&gpio_irq->th, &attr, gpio_irq_thread, gpio_irq);
	if(ret != 0) {
		GPIO_ALOGE("pthread_create failed\n");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_irq);
		return -EINVAL;
	}

	memset(&gpio_info, 0, sizeof(gpio_packet_t));
	gpio_info.gpio = gpio_num;
	gpio_info.val = (uint32_t)index;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = ioctl(g_fd, DCMD_GPIO_ATTACH, &gpio_info);
	if (EBADF == ret) {
		g_fd = -1;
		GPIO_ALOGE("Bad file descriptor");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_irq);
		return -EBADF;
	}

	osal_list_head_init(&gpio_irq->list);
	osal_spin_lock_irqsave(&g_gpio_irq_list.lock, &flags);
	osal_list_add_tail(&gpio_irq->list, &g_gpio_irq_list.list);
	osal_spin_unlock_irqrestore(&g_gpio_irq_list.lock, &flags);

	return index;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void gpio_irq_unregister(uint32_t gpio_num, uint32_t index)
{
	uint64_t flags;
	gpio_packet_t gpio_info;
	struct libgpio_irq *gpio_irq = NULL, *gpio_irq_cur = NULL, *gpio_irq_next = NULL;
	int32_t ret;
	osal_spin_lock_irqsave(&g_gpio_irq_list.lock, &flags);
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	osal_list_for_each_entry_safe(gpio_irq_cur, gpio_irq_next, &g_gpio_irq_list.list, list) {
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (gpio_irq_cur->gpio_num == gpio_num && gpio_irq_cur->index == index) {
			osal_list_del(&gpio_irq_cur->list);
			gpio_irq = gpio_irq_cur;
			break;
		}
	}
	osal_spin_unlock_irqrestore(&g_gpio_irq_list.lock, &flags);
	if(gpio_irq == NULL) {
		GPIO_ALOGI("can't find gpio\n");
		return;
	}
	memset(&gpio_info, 0, sizeof(gpio_packet_t));
	gpio_info.gpio = gpio_num;
	gpio_info.val = (uint32_t)gpio_irq->index;
	pthread_cancel(gpio_irq->th);
	pthread_join(gpio_irq->th, NULL);
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = ioctl(g_fd, DCMD_GPIO_DEATTACH, &gpio_info);
	if (EBADF == ret) {
		g_fd = -1;
		GPIO_ALOGE("Bad file descriptor");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_irq);
		return ;
	}
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	name_detach((name_attach_t *)gpio_irq->attach, 0);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free((void *)gpio_irq);
}
