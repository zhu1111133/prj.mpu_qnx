/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_gpio.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_gpio"

#ifdef __linux__
#include <sys/shm.h>
#include <sys/file.h>
#endif
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#include "hb_camera_error.h"

#include "camera_gpio.h"
#include "camera_log.h"
#include "camera_sys.h"
#include "camera_env.h"

#include "cam_config.h"
#include "cam_debug.h"

/**
 * @def CAMERA_SYSFS_GPIO_DIR
 * gpio sysfs dir path
 */
#define CAMERA_SYSFS_GPIO_DIR		"/sys/class/gpio"
/**
 * @def CAMERA_GPIO_PATH_BUFF_LENGTH
 * gpio sysfs operation path buffer length
 */
#define CAMERA_GPIO_PATH_BUFF_LENGTH	(64)
/**
 * @def CAMERA_GPIO_WRITE_TO_OUT_SIZE
 * gpio sysfs write direction as out size
 */
#define CAMERA_GPIO_WRITE_TO_OUT_SIZE	(4)
/**
 * @def CAMERA_GPIO_WRITE_TO_IN_SIZE
 * gpio sysfs write direction as in size
 */
#define CAMERA_GPIO_WRITE_TO_IN_SIZE	(3)
/**
 * @def CAMERA_GPIO_WRITE_LEVEL_SIZE
 * gpio sysfs write value as level size
 */
#define CAMERA_GPIO_WRITE_LEVEL_SIZE	(2)
/**
 * @def CAMERA_GPIO_WRITE_LEVEL_SIZE
 * gpio sysfs write value as level size
 */
#define CAMERA_GPIO_SHM_KEY_INDEX	(16)


/**
 * @var cam_gpio_mutex
 * global mutex for camera gpio mgr
 */
static camera_mutex_t cam_gpio_mutex = CAMERA_MUTEX_INITIALIZER;

/**
 * @var cam_gpio_exfd
 * global gpio export fd for show lock
 */
static int32_t cam_gpio_exfd;



/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio function init
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_init(void)
{
#if defined __linux__
	int32_t fd;

	fd = open(CAMERA_SYSFS_GPIO_DIR "/export", O_WRONLY); /* PRQA S 0339 */ /* fcntl macro */
	if (fd < 0) {
		cam_err("init gpio/export open failed %d\n", fd);/* PRQA S ALL */ /* print api */
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}
	if (cam_gpio_exfd > 0) {
		cam_warn("cam_gpio_exfd %d auto close\n", cam_gpio_exfd);/* PRQA S ALL */ /* print api */
		close(cam_gpio_exfd);
		cam_gpio_exfd = 0;
	}
	cam_gpio_exfd = fd;
	cam_dbg("gpio init cam_gpio_exfd %d open\n", cam_gpio_exfd);
#elif defined __QNX__
	cam_gpio_exfd = open("/dev/gpio", O_WRONLY); /* PRQA S 0339 */ /* fcntl macro */
	if (cam_gpio_exfd < 0) {
		cam_err("init gpio node open failed %d\n", cam_gpio_exfd);/* PRQA S ALL */ /* print api */
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}
#endif
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio function deinit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_gpio_deinit(void)
{
	if (cam_gpio_exfd > 0) {
		cam_dbg("gpio deinit cam_gpio_exfd %d close\n", cam_gpio_exfd);/* PRQA S ALL */ /* print api */
		close(cam_gpio_exfd);
		cam_gpio_exfd = 0;
	}
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio mutex lock
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_gpio_lock(void)
{
	int32_t ret;

	camera_mutex_lock(&cam_gpio_mutex);
	if (cam_gpio_exfd > 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
		do {
			errno = 0;
			ret = flock(cam_gpio_exfd, LOCK_EX);
			/* retry if interrupted by signal */
		} while ((ret < 0) && (errno == EINTR));
		if (ret < 0) {
			cam_err("gpio flock %d lock ret %d\n", cam_gpio_exfd, ret);
		} else {
			cam_dbg("gpio flock %d lock\n", cam_gpio_exfd);
		}
	}
}

#ifdef __QNX__
/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio export to preprae work
 *
 * @param[in] gpio: gpio index
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_export(uint32_t gpio)
{
	int32_t ret;

	ret = gpio_request(gpio);
	// -EBUSY: gpio has request; 0: not error
	if (ret != -EBUSY && ret != 0) {
		cam_warn("t%lx gpio %d  requeset error ret %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}
	cam_info("t%lx gpio/export %d do\n", (uint64_t)camera_sys_gettid(), gpio);/* PRQA S ALL */ /* print api */
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio unexport to restore it's origin staus
 *
 * @param[in] gpio: gpio index
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_unexport(uint32_t gpio)
{
	int32_t ret;

	ret = gpio_free(gpio);
	// -ENODEV: gpio has been free; 0:free success
	if (ret != -ENODEV && ret != 0) {
		cam_warn("t%lx gpio %d free error ret %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}

	cam_info("t%lx gpio/unexport %d do\n", (uint64_t)camera_sys_gettid(), gpio);/* PRQA S ALL */ /* print api */
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio set direction
 *
 * @param[in] gpio: gpio index
 * @param[in] out_flag: direction flag: 0-input, 1-output
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_set_dir(uint32_t gpio, uint32_t out_flag)
{
	int32_t ret;

	if (out_flag == 1u) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ret = gpio_direction_output(gpio, GPIO_LOW);
		if (ret) {
			cam_err("gpio%d/direction out write failed %d\n", gpio, ret);/* PRQA S ALL */ /* print api */
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	} else {
		ret = gpio_direction_input(gpio);
		if (ret) {    /* PRQA S ALL */
			cam_err("gpio%d/direction in write failed %d\n", gpio, ret);/* PRQA S ALL */ /* print api */
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	}
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio get direction
 *
 * @param[in] gpio: gpio index
 * @param[out] out_flag: direction flag to store: 0-input, 1-output
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_gpio_get_dir(uint32_t gpio, uint32_t *out_flag)
{
	int32_t ret;

	if (out_flag == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	ret = gpio_get_direction(gpio);
	if (ret < 0) {
		cam_warn("t%lx gpio%d/direction read ret %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ret = gpio_get_direction(gpio);
		if (ret < 0) {
			cam_err("t%lx gpio%d/direction read failed %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	}
	*out_flag = (uint32_t)ret;

	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio set output value
 *
 * @param[in] gpio: gpio index
 * @param[in] value: gpio output value
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_gpio_set_value(uint32_t gpio, uint32_t value)
{
	int32_t ret;

	if (value == 1u) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ret = gpio_set_value(gpio, GPIO_HIGH);
		if (ret) {    /* PRQA S ALL */
			cam_err("t%lx gpio%d/value 1 write failed %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ret = gpio_set_value(gpio, GPIO_LOW);
		if (ret) {    /* PRQA S ALL */
			cam_err("t%lx gpio%d/value 0 write failed %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	}

	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio get input value
 *
 * @param[in] gpio: gpio index
 * @param[in] value: input value to store
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_gpio_get_value(uint32_t gpio, uint32_t *value)    /* PRQA S 1503 */
{
	int32_t ret;

	if (value == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;



	ret = gpio_get_value(gpio);
	if (ret < 0) {
		cam_warn("t%lx gpio%d/value read error ret %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ret = gpio_get_value(gpio);
		if (ret < 0) {
			cam_err("t%lx gpio%d/value read failed %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	}

	*value = (uint32_t)ret;

	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio set event edge config
 *
 * @param[in] gpio: gpio index
 * @param[in] edge: gpio edge set string
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_set_edge(uint32_t gpio, const char *edge)    /* PRQA S 1503 */
{
	int32_t ret,value;

	if (edge == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	if (strcasecmp(edge, "both") == 0)
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		value = (int32_t)(IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING);
	else if (strcasecmp(edge, "rising") == 0)
		value = (int32_t)IRQF_TRIGGER_RISING;
	else if (strcasecmp(edge, "falling") == 0)
		value = (int32_t)IRQF_TRIGGER_FALLING;
	else
		value = 0;

	ret = gpio_config_intr_trigger_mode(gpio, value);
	if (ret) {    /* PRQA S 1823 */
		cam_err("t%lx gpio%d/edge %s write failed %d\n", (uint64_t)camera_sys_gettid(), gpio, edge, ret);/* PRQA S ALL */ /* print api */
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio control power by set value
 *
 * @param[in] gpio: gpio index
 * @param[in] on_off: gpio value to set
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_gpio_power_ctrl(uint32_t gpio, int32_t on_off)
{
	int32_t ret = RET_OK, exported = 0;
	char buf[CAMERA_GPIO_PATH_BUFF_LENGTH];
	uint32_t ctrl_force = camera_env_get_ulong(CAMENV_POWER_CTRLF, 0U);
	uint32_t v_set, v_get = 0U, d_get = 0U, do_set = 0;
	const char *dexp = "";
	const char *dout = "";
	const char *dset = "";

	/* if has export done ? */
	(void)snprintf(buf, sizeof(buf), CAMERA_SYSFS_GPIO_DIR  "/gpio%d", gpio);
	camera_gpio_lock();
	/* export only if need */
	ret = camera_gpio_export(gpio);
	if(ret < 0) {
		camera_gpio_unlock();
		return ret;
	}
	dexp = (ctrl_force <= 1U) ? "exp " : "export ";
	exported = 1;

	/* set dir only if force or not out */
	if (ctrl_force > 0U) {
		dout = "dir ";
		ret = camera_gpio_set_dir(gpio, 1U);
	} else {
		ret = camera_gpio_get_dir(gpio, &d_get);
		if(ret < 0)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_ctrl_unexport;
		if (d_get != 1U) {
			dout = "dir ";
			ret = camera_gpio_set_dir(gpio, 1U);
		}
	}
	if (ret < 0)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_ctrl_unexport;

	v_set = (CAMERA_GPIO_HIGH == on_off) ? 1U : 0U;
	/* set value only if force or not equ */
	if (ctrl_force > 0U) {
		dset = "set ";
		do_set = 1;
		ret = camera_gpio_set_value(gpio, v_set);
	} else {
		ret =  camera_gpio_get_value(gpio, &v_get);
		if (ret < 0)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_ctrl_unexport;
		if (v_get != v_set) {
			dset = "set ";
			do_set = 1;
			ret = camera_gpio_set_value(gpio, v_set);
		} else {
			dset = "is ";
		}
	}

	if (ret == RET_OK) {
		cam_dbg("t%lx gpio%d %s%sout %s%d\n", (uint64_t)camera_sys_gettid(), gpio, dexp, dout, dset, v_set);
		if (do_set != (uint32_t)0)
			camera_sys_msleep(5);
	}

err_ctrl_unexport:
	/* unexport only if export here */
	if ((ctrl_force <= 1U) && (exported != 0))
		camera_gpio_unexport(gpio);
	camera_gpio_unlock();
	return ret;
}
#endif /* __QNX__ */

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio mutex lock
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_gpio_unlock(void)
{
	int32_t ret;

	if (cam_gpio_exfd > 0) {
		cam_dbg("gpio flock %d unlock\n", cam_gpio_exfd);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
		ret = flock(cam_gpio_exfd, LOCK_UN);
		if (ret < 0) {
			cam_err("gpio flock %d unlock ret %d\n", cam_gpio_exfd, ret);
		}
	}
	camera_mutex_unlock(&cam_gpio_mutex);
}

#ifdef __linux__
/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio export to preprae work
 *
 * @param[in] gpio: gpio index
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_export(uint32_t gpio)
{
	int32_t ret, wait = 0;
	int32_t fd, len;
	char buf[CAMERA_GPIO_PATH_BUFF_LENGTH];
	char bufv[CAMERA_GPIO_PATH_BUFF_LENGTH];

	/* if has export done ? */
	(void)snprintf(buf, sizeof(buf), CAMERA_SYSFS_GPIO_DIR  "/gpio%d", gpio);
	ret = access(buf, F_OK);
	if (ret == 0) {
		return RET_OK;
	}

	fd = open(CAMERA_SYSFS_GPIO_DIR "/export", O_WRONLY); /* PRQA S 0339 */ /* fcntl macro */
	if (fd < 0) {
		cam_err("t%lx gpio/export %d open failed %d\n", (uint64_t)camera_sys_gettid(), gpio, fd);/* PRQA S ALL */ /* print api */
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}

	len = snprintf(bufv, sizeof(bufv), "%d", gpio);
	ret = (int32_t)write(fd, bufv, (size_t)len);    /* PRQA S ALL */
	if (ret != len) {
		cam_err("t%lx gpio/export %d write failed %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
		(void)close(fd);
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}
	(void)close(fd);

	/* wait export take effect */
	do {
		ret = access(buf, F_OK);
		if (ret == 0) {
			cam_dbg("t%lx gpio/export %d w%d done\n", (uint64_t)camera_sys_gettid(), gpio, wait);/* PRQA S ALL */ /* print api */
			return RET_OK;
		}
		camera_sys_usleep(10);
		wait += 10;
	} while (wait <= 1000);

	cam_info("t%lx gpio/export %d w%d do\n", (uint64_t)camera_sys_gettid(), gpio, wait);/* PRQA S ALL */ /* print api */
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio unexport to restore it's origin staus
 *
 * @param[in] gpio: gpio index
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_unexport(uint32_t gpio)
{
	int32_t ret, wait = 0;
	int32_t fd, len;
	char buf[CAMERA_GPIO_PATH_BUFF_LENGTH];
	char bufv[CAMERA_GPIO_PATH_BUFF_LENGTH];

	/* if has unexport done ? */
	(void)snprintf(buf, sizeof(buf), CAMERA_SYSFS_GPIO_DIR  "/gpio%d", gpio);
	ret = access(buf, F_OK);
	if (ret != 0) {
		return RET_OK;
	}

	fd = open(CAMERA_SYSFS_GPIO_DIR "/unexport", O_WRONLY);/* PRQA S 0339 */ /* fcntl macro */
	if (fd < 0) {
		cam_warn("t%lx gpio/unexport %d open ret %d\n", (uint64_t)camera_sys_gettid(), gpio, fd);/* PRQA S ALL */ /* print api */
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}

	len = snprintf(bufv, sizeof(bufv), "%d", gpio);
	ret = (int32_t)write(fd, bufv, (size_t)len);    /* PRQA S ALL */
	if (ret != len) {
		cam_warn("t%lx gpio/unexport %d write ret %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
		(void)close(fd);
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}
	(void)close(fd);

	/* wait unexport take effect */
	do {
		ret = access(buf, F_OK);
		if (ret != 0) {
			cam_dbg("t%lx gpio/unexport %d w%d done\n", (uint64_t)camera_sys_gettid(), gpio, wait);/* PRQA S ALL */ /* print api */
			return RET_OK;
		}
		camera_sys_usleep(10);
		wait += 10;
	} while (wait <= 1000);

	cam_info("t%lx gpio/unexport %d w%d do\n", (uint64_t)camera_sys_gettid(), gpio, wait);/* PRQA S ALL */ /* print api */
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio set direction
 *
 * @param[in] gpio: gpio index
 * @param[in] out_flag: direction flag: 0-input, 1-output
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_set_dir(uint32_t gpio, uint32_t out_flag)
{
	int32_t ret;
	int32_t fd;
	char buf[CAMERA_GPIO_PATH_BUFF_LENGTH];

	(void)snprintf(buf, sizeof(buf), CAMERA_SYSFS_GPIO_DIR  "/gpio%d/direction", gpio);

	fd = open(buf, O_WRONLY);/* PRQA S 0339 */ /* fcntl macro */
	if (fd < 0) {
		cam_err("gpio%d/direction open failed %d\n", gpio, fd);/* PRQA S ALL */ /* print api */
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}

	if (out_flag == 1u) {
		ret = (int32_t)write(fd, "out", CAMERA_GPIO_WRITE_TO_OUT_SIZE);    /* PRQA S ALL */
		if (ret != 4) {
			cam_err("gpio%d/direction out write failed %d\n", gpio, ret);/* PRQA S ALL */ /* print api */
			(void)close(fd);
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	} else {
		ret = (int32_t)write(fd, "in", CAMERA_GPIO_WRITE_TO_IN_SIZE);    /* PRQA S ALL */
		if (ret != 3) {    /* PRQA S ALL */
			cam_err("gpio%d/direction in write failed %d\n", gpio, ret);/* PRQA S ALL */ /* print api */
			(void)close(fd);
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	}

	(void)close(fd);
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio get direction
 *
 * @param[in] gpio: gpio index
 * @param[out] out_flag: direction flag to store: 0-input, 1-output
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_gpio_get_dir(uint32_t gpio, uint32_t *out_flag)
{
	int32_t ret;
	int32_t fd;
	char buf[CAMERA_GPIO_PATH_BUFF_LENGTH];
	char str[CAMERA_GPIO_WRITE_TO_OUT_SIZE] = { 0 };

	if (out_flag == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	(void)snprintf(buf, sizeof(buf), CAMERA_SYSFS_GPIO_DIR  "/gpio%d/direction", gpio);

	fd = open(buf, O_RDONLY);/* PRQA S 0339 */ /* fcntl macro */
	if (fd < 0) {
		cam_err("t%lx gpio%d/direction open failed %d\n", (uint64_t)camera_sys_gettid(), gpio, fd);/* PRQA S ALL */ /* print api */
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}

	ret = (int32_t)read(fd, str, CAMERA_GPIO_WRITE_TO_OUT_SIZE - 1);    /* PRQA S ALL */
	if (ret < 0) {
		cam_warn("t%lx gpio%d/direction read %d ret %d\n", (uint64_t)camera_sys_gettid(), gpio, fd, ret);/* PRQA S ALL */ /* print api */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ret = read(fd, str, CAMERA_GPIO_WRITE_TO_OUT_SIZE - 1);    /* PRQA S ALL */
		if (ret < 0) {
			cam_err("t%lx gpio%d/direction read failed %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
			(void)close(fd);
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	}

	if (strcasecmp(str, "out") == 0) {
		*out_flag = 1U;
	} else {
		*out_flag = 0U;
	}

	(void)close(fd);
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio set output value
 *
 * @param[in] gpio: gpio index
 * @param[in] value: gpio output value
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_gpio_set_value(uint32_t gpio, uint32_t value)
{
	int32_t ret;
	int32_t fd;
	char buf[CAMERA_GPIO_PATH_BUFF_LENGTH];

	(void)snprintf(buf, sizeof(buf), CAMERA_SYSFS_GPIO_DIR "/gpio%d/value", gpio);

	fd = open(buf, O_WRONLY);/* PRQA S 0339 */ /* fcntl macro */
	if (fd < 0) {
		cam_err("t%lx gpio%d/value set open failed %d\n", (uint64_t)camera_sys_gettid(), gpio, fd);/* PRQA S ALL */ /* print api */
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}

	if (value == 1u) {
		ret = (int32_t)write(fd, "1", CAMERA_GPIO_WRITE_LEVEL_SIZE);    /* PRQA S ALL */
		if (ret != 2) {    /* PRQA S ALL */
			cam_err("t%lx gpio%d/value 1 write failed %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
			(void)close(fd);
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	} else {
		ret = (int32_t)write(fd, "0", CAMERA_GPIO_WRITE_LEVEL_SIZE);    /* PRQA S ALL */
		if (ret != 2) {    /* PRQA S ALL */
			cam_err("t%lx gpio%d/value 0 write failed %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
			(void)close(fd);
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	}

	(void)close(fd);
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio get input value
 *
 * @param[in] gpio: gpio index
 * @param[in] value: input value to store
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_gpio_get_value(uint32_t gpio, uint32_t *value)    /* PRQA S 1503 */
{
	int32_t ret;
	int32_t fd;
	char buf[CAMERA_GPIO_PATH_BUFF_LENGTH];
	char ch;

	if (value == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	(void)snprintf(buf, sizeof(buf), CAMERA_SYSFS_GPIO_DIR "/gpio%d/value", gpio);

	fd = open(buf, O_RDONLY);/* PRQA S 0339 */ /* fcntl macro */
	if (fd < 0) {
		cam_err("t%lx gpio%d/value get open failed %d\n", (uint64_t)camera_sys_gettid(), gpio, fd);/* PRQA S ALL */ /* print api */
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}

	ret = (int32_t)read(fd, &ch, 1);    /* PRQA S ALL */
	if (ret < 0) {
		cam_warn("t%lx gpio%d/value read %d ret %d\n", (uint64_t)camera_sys_gettid(), gpio, fd, ret);/* PRQA S ALL */ /* print api */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ret = read(fd, &ch, 1);    /* PRQA S ALL */
		if (ret < 0) {
			cam_err("t%lx gpio%d/value read failed %d\n", (uint64_t)camera_sys_gettid(), gpio, ret);/* PRQA S ALL */ /* print api */
			(void)close(fd);
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
	}

	if (ch != '0') {    /* PRQA S 3123 */
		*value = 1U;
	} else {
		*value = 0U;
	}

	(void)close(fd);
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio set event edge config
 *
 * @param[in] gpio: gpio index
 * @param[in] edge: gpio edge set string
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_set_edge(uint32_t gpio, const char *edge)    /* PRQA S 1503 */
{
	int32_t ret;
	int32_t fd;
	char buf[CAMERA_GPIO_PATH_BUFF_LENGTH];

	if (edge == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	(void)snprintf(buf, sizeof(buf), CAMERA_SYSFS_GPIO_DIR "/gpio%d/edge", gpio);

	fd = open(buf, O_WRONLY);/* PRQA S 0339 */ /* fcntl macro */
	if (fd < 0) {
		cam_err("t%lx gpio%d/edge set open failed %d\n", (uint64_t)camera_sys_gettid(), gpio, fd);/* PRQA S ALL */ /* print api */
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}

	ret = (int32_t)write(fd, edge, strlen(edge) + 1u);    /* PRQA S 0315 */
	if (ret != (int32_t)strlen(edge) + 1) {    /* PRQA S 1823 */
		cam_err("t%lx gpio%d/edge %s write failed %d\n", (uint64_t)camera_sys_gettid(), gpio, edge, ret);/* PRQA S ALL */ /* print api */
		(void)close(fd);
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}
	(void)close(fd);
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio control power by set value
 *
 * @param[in] gpio: gpio index
 * @param[in] on_off: gpio value to set
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_gpio_power_ctrl(uint32_t gpio, int32_t on_off)
{
	int32_t ret = RET_OK, exported = 0;
	char buf[CAMERA_GPIO_PATH_BUFF_LENGTH];
	uint32_t ctrl_force = camera_env_get_ulong(CAMENV_POWER_CTRLF, 0U);
	uint32_t v_set, v_get = 0U, d_get = 0U, do_set = 0;
	const char *dexp = "";
	const char *dout = "";
	const char *dset = "";

	/* if has export done ? */
	(void)snprintf(buf, sizeof(buf), CAMERA_SYSFS_GPIO_DIR  "/gpio%d", gpio);
	camera_gpio_lock();
	ret = access(buf, F_OK);
	if (ret != 0) {
		/* export only if need */
		ret = camera_gpio_export(gpio);
		if(ret < 0) {
			camera_gpio_unlock();
			return ret;
		}
		dexp = (ctrl_force <= 1U) ? "exp " : "export ";
		exported = 1;
	}

	/* set dir only if force or not out */
	if (ctrl_force > 0U) {
		dout = "dir ";
		ret = camera_gpio_set_dir(gpio, 1U);
	} else {
		ret = camera_gpio_get_dir(gpio, &d_get);
		if(ret < 0)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_ctrl_unexport;
		if (d_get != 1U) {
			dout = "dir ";
			ret = camera_gpio_set_dir(gpio, 1U);
		}
	}
	if (ret < 0)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_ctrl_unexport;

	v_set = (CAMERA_GPIO_HIGH == on_off) ? 1U : 0U;
	/* set value only if force or not equ */
	if (ctrl_force > 0U) {
		dset = "set ";
		do_set = 1;
		ret = camera_gpio_set_value(gpio, v_set);
	} else {
		ret =  camera_gpio_get_value(gpio, &v_get);
		if (ret < 0)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_ctrl_unexport;
		if (v_get != v_set) {
			dset = "set ";
			do_set = 1;
			ret = camera_gpio_set_value(gpio, v_set);
		} else {
			dset = "is ";
		}
	}

	if (ret == RET_OK) {
		cam_dbg("t%lx gpio%d %s%sout %s%d\n", (uint64_t)camera_sys_gettid(), gpio, dexp, dout, dset, v_set);
		if (do_set != (uint32_t)0)
			camera_sys_msleep(5);
	}

err_ctrl_unexport:
	/* unexport only if export here */
	if ((ctrl_force <= 1U) && (exported != 0))
		camera_gpio_unexport(gpio);
	camera_gpio_unlock();
	return ret;
}
#endif /* __linux__ */

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief gpio control power by set value with record
 *
 * @param[in] gpio: gpio index
 * @param[in] on_off: gpio value to set
 * @param[in] bus: the i2c bus of this device
 * @param[in] addr: the i2c addr of this device
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_power_ctrl_r(uint32_t gpio, int32_t on_off, uint8_t bus, uint8_t addr)
{
	int32_t ret;

	ret = camera_gpio_power_ctrl(gpio, on_off);

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	camera_debug_gpio_r(bus, addr, gpio, on_off, ret);

	return ret;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief check gpio control power auot on/off by env/config?
 *
 * @param[in] gpio: gpio index
 * @param[in] on_off: gpio value to set
 *
 * @return 0:invalid, 1:valid
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_gpio_power_auto_check(int32_t on_off)
{
	uint32_t power_auto_cfg;
	int32_t ret;

	power_auto_cfg = camera_env_get_ulong(CAMENV_POWER_AUTO, CAM_CONFIG_POWER_AUTO_DEFAULT);


	if (on_off != 0) {
		ret = (((power_auto_cfg & 0x1U) == 0U) ? 0 : 1);
	} else {
		ret = (((power_auto_cfg & 0x2U) == 0U) ? 0 : 1);
	}

	return ret;
}

