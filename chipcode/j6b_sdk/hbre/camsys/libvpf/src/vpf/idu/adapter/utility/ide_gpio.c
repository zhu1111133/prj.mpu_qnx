//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#include "ide_gpio.h"
#include "vpf_log.h"
#include "hbn_idu_vnode.h"
#define SYSFS_GPIO_DIR "/sys/class/gpio"
#define IDE_GPIO_MAX_BUF	64
#ifdef __QNX__
#include <libgpio.h>

/****************************************************************
 * gpio_export
 ****************************************************************/
int32_t ide_gpio_export(uint32_t gpio)
{
	int32_t ret;

	ret = gpio_request(gpio);
	if (ret) {
		vpf_err("gpio %d request failed\n", gpio);
	}

	return ret;
}

/****************************************************************
 * gpio_unexport
 ****************************************************************/
int32_t ide_gpio_unexport(uint32_t gpio)
{
	int32_t ret;

	ret = gpio_free(gpio);
	if (ret) {
		vpf_err("gpio %d free failed\n", gpio);
	}

	return ret;
}

/****************************************************************
 * gpio_set_dir
 ****************************************************************/
int32_t ide_gpio_set_dir(uint32_t gpio, uint32_t out_flag)
{
	int32_t ret;

	if (out_flag == 0U) {
		ret = gpio_direction_input(gpio);
		if (ret) {
			vpf_err("gpio %d set input driection failed\n", gpio);
		}
	} else {
		ret = gpio_direction_output(gpio, (int32_t)GPIO_LOW);
		if (ret) {
			vpf_err("gpio %d set output driection failed\n", gpio);
		}
	}

	return ret;
}

/****************************************************************
 * gpio_set_value
 ****************************************************************/
int32_t ide_gpio_set_value(uint32_t gpio, uint32_t value)
{
	int32_t ret;

	ret = gpio_set_value(gpio, (int32_t)value);
	if (ret) {
		vpf_err("gpio %d set output %d failed\n", gpio, value);
	}

	return ret;
}

/****************************************************************
 * gpio_get_value
 ****************************************************************/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ide_gpio_get_value(uint32_t gpio, uint32_t *value)
{
	int32_t ret;

	ret = gpio_get_value(gpio);
	if (ret < 0) {
		vpf_err("gpio %d get output failed\n", gpio);
		return -HB_DISP_FAILED;
	}

	*value = (uint32_t)ret;

	return HB_DISP_SUCCESS;
}

/****************************************************************
 * gpio_set_edge
 ****************************************************************/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ide_gpio_set_edge(uint32_t gpio, char *edge)
{
	vpf_err("gpio %d set edge no implement\n", gpio);

	return HB_DISP_SUCCESS;
}

#elif __linux__
/****************************************************************
 * gpio_export
 ****************************************************************/
int32_t ide_gpio_export(uint32_t gpio)
{
	int32_t fd, len;
	char buf[IDE_GPIO_MAX_BUF];

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_log("export gpio %d\n", gpio);
	return HB_DISP_SUCCESS;
#endif
	fd = open(SYSFS_GPIO_DIR "/export", O_WRONLY);
	if (fd < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("gpio/export\n");
		return fd;
	}

	len = snprintf(buf, sizeof(buf), "%d", gpio);
	write(fd, buf, (size_t)len);
	close(fd);

	return HB_DISP_SUCCESS;
}

/****************************************************************
 * gpio_unexport
 ****************************************************************/
int32_t ide_gpio_unexport(uint32_t gpio)
{
	int32_t fd, len;
	char buf[IDE_GPIO_MAX_BUF];

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_log("unexport gpio %d\n", gpio);
	return HB_DISP_SUCCESS;
#endif
	fd = open(SYSFS_GPIO_DIR "/unexport", O_WRONLY);
	if (fd < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("gpio/export\n");
		return fd;
	}

	len = snprintf(buf, sizeof(buf), "%d", gpio);
	write(fd, buf, (size_t)len);
	close(fd);

	return HB_DISP_SUCCESS;
}

/****************************************************************
 * gpio_set_dir
 ****************************************************************/
int32_t ide_gpio_set_dir(uint32_t gpio, uint32_t out_flag)
{
	int32_t fd;
	char buf[IDE_GPIO_MAX_BUF];

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_log("set gpio %d dir %d\n", gpio, out_flag);
	return HB_DISP_SUCCESS;
#endif
	(void)snprintf(buf, sizeof(buf), SYSFS_GPIO_DIR  "/gpio%d/direction", gpio);

	fd = open(buf, O_WRONLY);
	if (fd < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("gpio/direction\n");
		return fd;
	}

	if (out_flag)
		write(fd, "out", strlen("out"));
	else
		write(fd, "in", strlen("in"));

	close(fd);

	return HB_DISP_SUCCESS;
}

/****************************************************************
 * gpio_set_value
 ****************************************************************/
int32_t ide_gpio_set_value(uint32_t gpio, uint32_t value)
{
	int32_t fd;
	char buf[IDE_GPIO_MAX_BUF];

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_log("set gpio %d value %d\n", gpio, value);
	return HB_DISP_SUCCESS;
#endif
	(void)snprintf(buf, sizeof(buf), SYSFS_GPIO_DIR "/gpio%d/value", gpio);

	fd = open(buf, O_WRONLY);
	if (fd < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("gpio/set-value\n");
		return fd;
	}

	if (value)
		write(fd, "1", 2);
	else
		write(fd, "0", 2);

	close(fd);

	return HB_DISP_SUCCESS;
}

/****************************************************************
 * gpio_get_value
 ****************************************************************/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ide_gpio_get_value(uint32_t gpio, uint32_t *value)
{
	int32_t fd;
	char buf[IDE_GPIO_MAX_BUF];
	char ch;

#ifdef DEBUG_ONLY
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	disp_log("get gpio %d value\n", gpio);
	return HB_DISP_SUCCESS;
#endif
	(void)snprintf(buf, sizeof(buf), SYSFS_GPIO_DIR "/gpio%d/value", gpio);

	fd = open(buf, O_RDONLY);
	if (fd < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("gpio/get-value\n");
		return fd;
	}

	if (read(fd, &ch, 1)) {
		int _errno = errno;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("read gpio%d file err %s\n", gpio, strerror(_errno));
		close(fd);
		return -HB_DISP_FAILED;
	}

	if (ch != '0') {
		*value = 1;
	} else {
		*value = 0;
	}

	close(fd);

	return HB_DISP_SUCCESS;
}

/****************************************************************
 * gpio_set_edge
 ****************************************************************/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ide_gpio_set_edge(uint32_t gpio, char *edge)
{
	int32_t fd;
	char buf[IDE_GPIO_MAX_BUF];

	(void)snprintf(buf, sizeof(buf), SYSFS_GPIO_DIR "/gpio%d/edge", gpio);

	fd = open(buf, O_WRONLY);
	if (fd < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("gpio/set-edge\n");
		return fd;
	}

	write(fd, edge, (size_t)(strlen(edge) + 1U));
	close(fd);

	return HB_DISP_SUCCESS;
}

#endif