/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef SRC_HARDWARE_GPIO_j6_RESMGR_PUBLIC_HW_GPIO_COMMON_j6_H_
#define SRC_HARDWARE_GPIO_j6_RESMGR_PUBLIC_HW_GPIO_COMMON_j6_H_

#include <devctl.h>
#include <string.h>
#include <stdbool.h>
#include <libgpio.h>
#include <errno.h>
#include "linux_compat.h"

#define GPIO_NAME "/dev/gpio"

#undef LOG_TAG
#define LOG_TAG "gpio_j6"
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define GPIO_ALOGE(fmt, ...)  osal_pr_err("<%s : %d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define GPIO_ALOGD(fmt, ...)  osal_pr_debug("<%s : %d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define GPIO_ALOGI(fmt, ...)  osal_pr_info("<%s : %d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

#define SELF_CHECK_RECEIVE 0xabcd
#define SELF_CHECK_REPLY 0xdcba

#define MAX_NAME_LEN 64
#define MAX_RETRIES 10

typedef struct {
	uint32_t  gpio;// gpio number
	uint32_t  val;// has different meaning in different interface
} gpio_packet_t;

/*
 * One GPIO IP has 4 banks: A, B, C, and D. Parameter 2 represents bank. A, B, C, and D is 1, 2, 3, and 4 respectively.
 * examples:
 * port0_c 21 should be written as GPIO(0, 2, 21), GPIO number is 85
 * port1_c 21 should be written as GPIO(1, 2, 21), GPIO number is 213
 */
#define GPIO_PER_BANK (32)
#define BANK_PER_PORT (4)
#define GPIO_PER_PORT (GPIO_PER_BANK)
#define GPIO(p, b, g) ((p) * GPIO_PER_PORT + (b) * GPIO_PER_BANK + (g))
#define MISSING_GPIO_NUM_IN_PORT1_BANKD (5)

/*
 * Define the actual devctl commands
 * there are four flavors of commands
 * __DIOF      Data IO From the driver
 * __DIOT      Data IO To the driver
 * __DIOTF     Data IO To and From the driver
 * __DION      a command with No associated data
 */
#define DCMD_CMD_CODE               200

#define DCMD_GPIO_GET_DIRECTION      \
		__DIOTF(_DCMD_MISC, DCMD_CMD_CODE + 1, gpio_packet_t)
#define DCMD_GPIO_GET_VALUE          \
		__DIOTF(_DCMD_MISC, DCMD_CMD_CODE + 2, gpio_packet_t)
#define DCMD_GPIO_SET_VALUE          \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 3, gpio_packet_t)
#define DCMD_GPIO_DIRECTION_IN       \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 4, gpio_packet_t)
#define DCMD_GPIO_DIRECTION_OUT      \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 5, gpio_packet_t)
#define DCMD_GPIO_INTR_TRIGGER_MODE_CFG      \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 6, gpio_packet_t)
#define DCMD_GPIO_INTR_ENABLE        \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 7, gpio_packet_t)
#define DCMD_GPIO_INTRNUM_GET      \
	__DIOTF(_DCMD_MISC, DCMD_CMD_CODE + 8, gpio_packet_t)
#define DCMD_GPIO_REQUEST            \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 9, gpio_packet_t)
#define DCMD_GPIO_FREE               \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 10, gpio_packet_t)
#define DCMD_GPIO_CLEAR_INTR               \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 11, gpio_packet_t)
#define DCMD_GPIO_IRQ_STATUS               \
	__DIOTF(_DCMD_MISC, DCMD_CMD_CODE + 12, gpio_packet_t)
#define DCMD_GPIO_ATTACH               \
	__DIOTF(_DCMD_MISC, DCMD_CMD_CODE + 13, gpio_packet_t)
#define DCMD_GPIO_DEATTACH               \
	__DIOTF(_DCMD_MISC, DCMD_CMD_CODE + 14, gpio_packet_t)
/*
 * Only the gpio belonging to the BANKA can be configured as interrupt.
 */
static inline bool check_intr_gpio_validity(uint32_t gpio)
{
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (((gpio >= (unsigned int)GPIO_MIN) && (gpio <= (unsigned int)GPIO_MAX))) {
		return true;
	} else {
		return false;
	}
}

static inline bool check_intr_gpio_mode_validity(int32_t mode)
{
	bool ret = false;

	switch (mode) {
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		case IRQF_TRIGGER_RISING:
			ret = true;
			break;
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		case IRQF_TRIGGER_FALLING:
			ret = true;
			break;
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		case IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING:
			ret = true;
			break;
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		case IRQF_TRIGGER_HIGH:
			ret = true;
			break;
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		case IRQF_TRIGGER_LOW:
			ret = true;
			break;
		default:
			ret = false;
	}
	return ret;
}

static inline bool check_intr_gpio_enable_flag_validity(int32_t enable_flag)
{
	if ((enable_flag != (int)INTR_DISABLE) && (enable_flag != (int)INTR_ENABLE)) {
		return false;
	}
	return true;
}

#endif // SRC_HARDWARE_GPIO_j6_RESMGR_PUBLIC_HW_GPIO_COMMON_j6_H_

