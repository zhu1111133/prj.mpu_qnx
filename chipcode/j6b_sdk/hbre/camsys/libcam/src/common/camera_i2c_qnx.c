//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_i2c.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_i2c"

#include <stddef.h>

#include <hw/i2c.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#include "hb_camera_error.h"

#include "camera_sys.h"
#include "camera_i2c.h"
#include "camera_env.h"
#include "camera_log.h"

#include "cam_debug.h"
#include "cam_config.h"

// reference for linux/i2c.h
#define  I2C_RDWR_IOCTL_MAX_MSGS	42
/* Originally defined with a typo, keep it for compatibility */
#define  I2C_RDRW_IOCTL_MAX_MSGS	I2C_RDWR_IOCTL_MAX_MSGS
#define I2C_SMBUS_BLOCK_MAX	32	/* As specified in SMBus standard */


/**
 * @var cam_i2c_mutex
 * global mutex for camera i2c mgr
 */
static camera_mutex_t cam_i2c_mutex = CAMERA_MUTEX_INITIALIZER;

static int32_t cam_fd[CAMERA_I2C_BUS_MAX];
static int32_t cam_bus_cnt[CAMERA_I2C_BUS_MAX] = {0};
static uint32_t cam_i2c_dummy[CAMERA_I2C_BUS_MAX];
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static uint32_t cam_i2c_timeout;

#ifdef CAM_CONFIG_I2C_BUSLOCK_EN
/* i2c driver lock */
static int32_t i2clock_fd[CAMERA_I2C_BUS_MAX];
#else
static uint8_t i2c_mixlock = 0;
/* i2c mutex lock */
typedef struct mutex_package {
	camera_mutex_t lock;
	camera_mutexattr_t lock_attr;
	int shmid;
} mutex_package_t;
static mutex_package_t *i2c_mutex_lock[CAMERA_I2C_BUS_MAX];

static inline mutex_package_t* camera_create_mutex_package(int32_t index)
{
	mutex_package_t *mp = NULL;

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	mp = malloc(sizeof(mutex_package_t));
	if (mp == NULL)
		return NULL;
	memset(mp, 0 ,sizeof(mutex_package_t));
	// Initialize the lock state and set the state to -- process sharing
	pthread_mutexattr_init(&(mp->lock_attr));
	pthread_mutexattr_settype(&(mp->lock_attr), PTHREAD_MUTEX_RECURSIVE);
	pthread_mutex_init(&(mp->lock), &(mp->lock_attr));
	return mp;
}

static inline int camera_destory_mutex_package(mutex_package_t *mp)
{
	if (mp != NULL) {
		pthread_mutex_destroy(&(mp->lock));
		pthread_mutexattr_destroy(&(mp->lock_attr));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(mp);
		mp = NULL;
	}
	return RET_OK;
}
#endif

#define get_size(size)		((size) > 0U ? (size) : 0U)
/**
 * @brief check enable i2c dump flag
 * @return 0: disable, 1: enable
 */
static uint32_t is_enable_dump_i2c_op()
{
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    return camera_env_get_ulong(CAMENV_I2C_OP_DUMP, 0U);
}
#define is_enable_dump()	(((uint32_t)is_enable_dump_i2c_op() & (uint32_t)0x1U) != (uint32_t)0U)
#define is_enable_dump_read()	(((uint32_t)is_enable_dump_i2c_op() & (uint32_t)0x3U) != (uint32_t)0U)
#define is_enable_dump_write()	(((uint32_t)is_enable_dump_i2c_op() & (uint32_t)0x5U) != (uint32_t)0U)

/**
 * @brief init i2c dummy config by env?
 */
static void is_dummy_i2c_init(void)
{
	uint32_t i, i2c_dummy;

	i2c_dummy = camera_env_get_ulong(CAMENV_I2C_DUMMY, 0U);
	if (i2c_dummy == 0U) {
		for (i = 0U; i < CAMERA_I2C_BUS_MAX; i++)
			cam_i2c_dummy[i] = 0U;
	} else if ((i2c_dummy & ~0xFU) == 0U) {
		for (i = 0U; i < CAMERA_I2C_BUS_MAX; i++)
			cam_i2c_dummy[i] = (i2c_dummy & 0xFU);
	} else {
		for (i = 0U; i < CAMERA_I2C_BUS_MAX; i++) {
			if (((i2c_dummy >> 4U) & (0x1U << i)) != 0U)
				cam_i2c_dummy[i] = (i2c_dummy & 0xFU);
			else
				cam_i2c_dummy[i] = 0U;
		}
	}
}
#define is_dummy_i2c_dev(b)	((cam_i2c_dummy[b] & 0x1U) != 0U)
#define is_dummy_i2c_lock(b)	((cam_i2c_dummy[b] & 0x2U) != 0U)

/**
 * @brief init i2c timeout config by env?
 */
static void is_timeout_i2c_init(void)
{
	uint32_t cam_i2c_timeout_def = 0U;

#ifdef CAM_CONFIG_I2C_TIMEOUT_MS
	cam_i2c_timeout_def = CAM_CONFIG_I2C_TIMEOUT_MS;
#endif

	if (cam_i2c_timeout == 0U) {
		cam_i2c_timeout = camera_env_get_ulong(CAMENV_I2C_TIMEOUT, cam_i2c_timeout_def);
		if (cam_i2c_timeout != cam_i2c_timeout_def) {
			cam_info("env default i2c timeout %dms\n", cam_i2c_timeout);
		} else if (cam_i2c_timeout != 0U) {
			cam_info("cam default i2c timeout %dms\n", cam_i2c_timeout);
		} else {
			// do nothing
		}
	}
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c init prepare to work, support multiple call
 *
 * @param[in] bus: i2c bus number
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
int32_t camera_i2c_init(uint32_t bus)
{
	int32_t ret = RET_OK;
	char str[CAMERA_I2C_DEV_PATH_LENGTH] = {0};

	if(bus >= CAMERA_I2C_BUS_MAX) {
		cam_err("i2c bus num %d over %d error\n", bus, CAMERA_I2C_BUS_MAX);
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}

	camera_mutex_lock(&cam_i2c_mutex);
	if(cam_bus_cnt[bus] == 0) {
		is_dummy_i2c_init();
		is_timeout_i2c_init();
		if (!is_dummy_i2c_dev(bus)) {
			(void)snprintf(str, sizeof(str), CAMERA_I2C_BUS_DEV_PATH, bus);
			cam_fd[bus] = open(str, O_RDWR);
			if(cam_fd[bus] < 0) {
				cam_err("open %s failed %d\n", str, cam_fd[bus]);
				camera_mutex_unlock(&cam_i2c_mutex);
				return -HBN_STATUS_CAM_I2C_OP_ERROR;
			}
		}
#ifdef CAM_CONFIG_I2C_BUSLOCK_EN
		if (!is_dummy_i2c_lock(bus)) {
			(void)snprintf(str, sizeof(str), CAMERA_I2C_BUS_LOCK_PATH, bus);
			i2clock_fd[bus] = open(str, O_RDWR);
			if(i2clock_fd[bus] < 0) {
				cam_err("open %s failed %d\n", str, i2clock_fd[bus]);
				close(cam_fd[bus]);
				camera_mutex_unlock(&cam_i2c_mutex);
				return -HBN_STATUS_CAM_I2C_OP_ERROR;
			}
		}
#else
		if (!is_dummy_i2c_lock(bus)) {
			/* create i2c mutex */
			i2c_mutex_lock[bus] = camera_create_mutex_package((int32_t)bus);
			if(i2c_mutex_lock[bus] != NULL) {
				cam_dbg("i2c%d mutex lock %p shmid %d \n", bus, i2c_mutex_lock[bus],
					i2c_mutex_lock[bus]->shmid);
			} else {
				cam_err("i2c%d create_mutex_package error\n", bus);
				if (cam_fd[bus] > 0) {
					close(cam_fd[bus]);
					cam_fd[bus] = -1;
				}
				camera_mutex_unlock(&cam_i2c_mutex);
				return -HBN_STATUS_CAM_I2C_OP_ERROR;
			}
		}
#endif
	}
	cam_bus_cnt[bus]++;
	if (cam_bus_cnt[bus] == 1)
		cam_info("i2c%d init as %s %d\n", bus,
			(is_dummy_i2c_dev(bus)) ? "dummy" : "fd", cam_fd[bus]);
	else
		cam_dbg("i2c%d init cnt %d %s %d\n", bus, cam_bus_cnt[bus],
			(is_dummy_i2c_dev(bus)) ? "as dummy" : "with fd", cam_fd[bus]);
	camera_mutex_unlock(&cam_i2c_mutex);

	return ret;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c deint to exit, support multiple call
 *
 * @param[in] bus: i2c bus num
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
int32_t camera_i2c_deinit(uint32_t bus)
{
	int32_t fd;

	if(bus >= CAMERA_I2C_BUS_MAX) {
		cam_err("i2c bus num %d over %d error\n", bus, CAMERA_I2C_BUS_MAX);
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}
	camera_mutex_lock(&cam_i2c_mutex);
	cam_bus_cnt[bus]--;
	fd = cam_fd[bus];
	if(cam_bus_cnt[bus] == 0) {
		if (cam_fd[bus] >= 0) {
			(void)close(cam_fd[bus]);
			cam_fd[bus] = -1;
		}
#ifdef CAM_CONFIG_I2C_BUSLOCK_EN
		if (i2clock_fd[bus] >= 0) {
			(void)close(i2clock_fd[bus]);
			i2clock_fd[bus] = -1;
		}
#else
		if (i2c_mutex_lock[bus] != NULL) {
			pthread_mutex_lock(&i2c_mutex_lock[bus]->lock);
			pthread_mutex_unlock(&i2c_mutex_lock[bus]->lock);
			camera_destory_mutex_package(i2c_mutex_lock[bus]);
			i2c_mutex_lock[bus] = NULL;
		}
#endif
		cam_info("i2c%d deinit as %s %d\n", bus,
			(is_dummy_i2c_dev(bus)) ? "dummy" : "fd", fd);
	} else {
		cam_dbg("i2c%d deinit cnt %d %s %d\n", bus, cam_bus_cnt[bus],
			(is_dummy_i2c_dev(bus)) ? "as dummy" : "with fd", fd);
	}
	camera_mutex_unlock(&cam_i2c_mutex);

	return RET_OK;
}


#define CHECKLOCK_TIMEOUT 500
#define CHECKLOCK_STEP 20

#ifndef CAM_CONFIG_I2C_BUSLOCK_EN
static int32_t camera_i2c_mixlock_check(uint32_t bus, uint32_t timeout_ms)
{
	int32_t ret;
	uint32_t timeuse = 0;

	while(timeuse <= timeout_ms) {
		//if get lock , try pthread mutex lock
		if(i2c_mixlock & ((uint8_t)0x1 << bus)) {
			ret = pthread_mutex_trylock(&i2c_mutex_lock[bus]->lock);
			if (ret == 0) {
				//trylock success, release lock
				pthread_mutex_unlock(&i2c_mutex_lock[bus]->lock);
				break;
			} else {
				camera_sys_msleep(CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP);
				timeuse += (uint32_t)CHECKLOCK_STEP;
			}
		} else {
			//else try file lock
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			ret = flock(cam_fd[bus], LOCK_EX | LOCK_NB);
			if (ret == 0) {
				flock(cam_fd[bus], LOCK_UN);
				break;
			} else {
				camera_sys_msleep(CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP);
				timeuse += (uint32_t)CHECKLOCK_STEP;
			}
		}
	}
	if (ret < 0)
		cam_warn("i2c%d mixlock check timeout\n", bus);
	return ret;
}
#endif

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief i2c bus operation devctlv
 *
 * @param[in] bus: i2c bus number
 * @param[in] cmd: i2c devctlv operation cmd
 * @param[in] sparts: i2c devctlv send iovs number
 * @param[in] rparts: i2c devctlv recv iovs number
 * @param[in] sv: i2c devctlv send iovs
 * @param[in] rv: i2c devctlv recv iovs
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
static int32_t camera_i2c_devctlv(uint32_t bus, int dcmd, int sparts, int rparts,
                                const iov_t *sv, const iov_t *rv)
{
	int32_t ret = RET_OK;

	if((uint32_t)bus >= CAMERA_I2C_BUS_MAX)
		return -HBN_STATUS_CAM_I2C_OP_ERROR;

	if (!is_dummy_i2c_dev(bus)) {
		if (cam_fd[bus] <= 0) {
			cam_err("i2c%d ioctl but not open\n", bus);
			return -HBN_STATUS_CAM_I2C_OP_ERROR;
		}
#ifndef CAM_CONFIG_I2C_BUSLOCK_EN
		camera_i2c_mixlock_check(bus, CHECKLOCK_TIMEOUT);
		ret = devctlv(cam_fd[bus], dcmd, sparts, rparts, sv, rv, NULL); /* PRQA S ALL */
#else
		uint32_t timeuse = 0;
		while (timeuse < (uint32_t)CHECKLOCK_TIMEOUT) {
			ret = devctlv(cam_fd[bus], dcmd, sparts, rparts, sv, rv, NULL); /* PRQA S ALL */
			if (ret != EAGAIN)
				break;
			camera_sys_msleep(CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP);
			timeuse += (uint32_t)CHECKLOCK_STEP;
		}
#endif
	} else {
		cam_dbg("i2c%d ioctl 0x%x as dummy\n", bus, dcmd);
	}
	return  -ret;
}

#ifdef CAM_CONFIG_I2C_BUSLOCK_EN
static int camera_i2cbus_lock(uint32_t bus)
{

	struct i2c_client_info info;
	int ret = EOK, ret_value;
	iov_t siov;
	info.pid = getpid();
	info.tid = gettid();
	SETIOV(&siov, &info, sizeof(struct i2c_client_info));
	if (!is_dummy_i2c_lock(bus)) {
		if (i2clock_fd[bus] > 0) {
			ret = devctlv(i2clock_fd[bus], I2C_BUSLOCK_LOCK, 1, 0, &siov, NULL, &ret_value);
			ret = (ret == EOK) ? ret_value : -ret;
		} else {
			cam_err("i2c%d buslock not open!!\n", bus);
			ret = -ENODEV;
		}
	}
	return ret;
}

static int camera_i2cbus_unlock(uint32_t bus)
{
	struct i2c_client_info info;
	iov_t siov;
	int ret = EOK, ret_value;
	info.pid = getpid();
	info.tid = gettid();
	SETIOV(&siov, &info, sizeof(struct i2c_client_info));
	if (!is_dummy_i2c_lock(bus)) {
		if (i2clock_fd[bus] > 0) {
			ret = devctlv(i2clock_fd[bus], I2C_BUSLOCK_UNLOCK, 1, 0, &siov, NULL, &ret_value);
			ret = (ret == EOK) ? ret_value : -ret;
		} else {
			cam_err("i2c%d buslock not open!!\n", bus);
			ret = -ENODEV;
		}
	}
	return ret;
}
#endif

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c bus lock to support multi-thread
 *
 * @param[in] bus: i2c bus number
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
int32_t camera_i2c_lock(uint32_t bus)
{
	int32_t ret = RET_OK;

	if(bus >= CAMERA_I2C_BUS_MAX) {
		cam_err("i2c bus num %d over %d error\n", bus, CAMERA_I2C_BUS_MAX);
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}

	if (!is_dummy_i2c_lock(bus)) {
#ifdef CAM_CONFIG_I2C_BUSLOCK_EN
		ret = camera_i2cbus_lock(bus);
		if (ret != 0)
			cam_warn("i2c%d buslock lock %d\n", bus, ret);
		else
			cam_dbg("i2c%d buslock lock\n", bus);
		ret = RET_OK;
#else
		if (i2c_mutex_lock[bus] == NULL) {
			cam_err("i2c%d mutex not create\n", bus);
			return -HBN_STATUS_CAM_I2C_OP_ERROR;
		}
		if (cam_fd[bus] <= 0) {
			cam_err("i2c%d not open\n", bus);
			return -HBN_STATUS_CAM_I2C_OP_ERROR;
		}
		ret = pthread_mutex_lock(&i2c_mutex_lock[bus]->lock);
		if (ret != 0) {
			cam_warn("i2c%d mutex lock fail, %d\n", bus, ret);
			return ret;
		}
		ret = flock(cam_fd[bus], LOCK_EX);
		if (ret < 0) {
			cam_warn("i2c%d flock fail, %d\n", bus, ret);
			pthread_mutex_unlock(&i2c_mutex_lock[bus]->lock);
		} else {
			camera_mutex_lock(&cam_i2c_mutex);
			i2c_mixlock |= ((uint8_t)0x1 << bus);
			camera_mutex_unlock(&cam_i2c_mutex);
			cam_dbg("i2c%d mutex+flock lock\n", bus);
		}
#endif
	}
	return ret;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c bus try to lock with timeout for multi-thread
 *
 * @param[in] bus: i2c bus number
 * @param[in] timeout_ms: the timeout time with ms, <= 0 as default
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
int32_t camera_i2c_try_lock(uint32_t bus, int32_t timeout_ms)
{
	int32_t timeover, ret = 0;
	int32_t timeuse = 0;
	const char *lock_name;

	if(bus >= CAMERA_I2C_BUS_MAX) {
		cam_err("i2c bus num %d over %d error\n", bus, CAMERA_I2C_BUS_MAX);
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}

	if (is_dummy_i2c_lock(bus)) {
		return RET_OK;
	}

#ifdef CAM_CONFIG_I2C_BUSLOCK_EN
	lock_name = "buslock";
	timeover = (timeout_ms <= 0) ? CAMERA_I2C_TRY_LOCK_TIMEOUT_DEFAULT : timeout_ms;
	while (timeuse <= timeover) {
		ret = camera_i2cbus_lock(bus);
		if (ret == 0)
			break;
		camera_sys_msleep(CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP);
		timeuse += CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP;
	}
	if (ret == 0)
		cam_dbg("i2c%d %s %dms trylock\n", bus, lock_name, timeuse);
	else
		cam_warn("i2c%d %s %dms trylock %d timeout\n", bus, lock_name, timeuse, ret);
#else
	int32_t retv = 0;
	if (i2c_mutex_lock[bus] == NULL) {
		cam_err("i2c%d mutex not create\n", bus);
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}
	lock_name = "mutex+flock";
	timeover = (timeout_ms <= 0) ? CAMERA_I2C_TRY_LOCK_TIMEOUT_DEFAULT : timeout_ms;
	while (timeuse <= timeover) {
		ret = pthread_mutex_trylock(&i2c_mutex_lock[bus]->lock);
		if (ret == 0) {
			while (timeuse <= timeover) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				retv = flock(cam_fd[bus], LOCK_NB | LOCK_EX);
				if(retv == 0) {
					break;
				} else {
					camera_sys_msleep(CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP);
					timeuse += CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP;
				}
			}
			if (retv < 0)
				pthread_mutex_unlock(&i2c_mutex_lock[bus]->lock);
			break;
		}
		camera_sys_msleep(CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP);
		timeuse += CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP;
	}
	if (ret == 0 && retv == 0) {
		camera_mutex_lock(&cam_i2c_mutex);
		i2c_mixlock |= ((uint8_t)0x1 << bus);
		camera_mutex_unlock(&cam_i2c_mutex);
		cam_dbg("i2c%d %s %dms trylock\n", bus, lock_name, timeuse);
	} else {
		cam_warn("i2c%d %s %dms trylock %d-%d timeout\n", bus, lock_name, timeuse, ret, retv);
	}
#endif
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c unlock to support multi-thread
 *
 * @param[in] bus: i2c bus number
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
int32_t camera_i2c_unlock(uint32_t bus)
{
	int32_t ret = RET_OK;

	if(bus >= CAMERA_I2C_BUS_MAX) {
		cam_err("i2c bus num %d over %d error\n", bus, CAMERA_I2C_BUS_MAX);
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}

	if (!is_dummy_i2c_lock(bus)) {
#ifdef CAM_CONFIG_I2C_BUSLOCK_EN
		ret = camera_i2cbus_unlock(bus);
		if (ret < 0)
			cam_warn("i2c%d buslock unlock %d\n", bus, ret);
		else
			cam_dbg("i2c%d buslock unlock\n", bus);
#else
		if (cam_fd[bus] <= 0) {
			cam_err("i2c%d not open\n", bus);
			return -HBN_STATUS_CAM_I2C_OP_ERROR;
		}
		if (i2c_mutex_lock[bus] == NULL) {
			cam_err("i2c%d mutex not create\n", bus);
			return -HBN_STATUS_CAM_I2C_OP_ERROR;
		}
		//check the if current thread lock bus
		if((i2c_mixlock & ((uint8_t)0x01 << bus)) == (uint8_t)0){
			cam_info("i2c%d not locked, skip unlock\n", bus);
			return RET_OK;
		}else{
			if (pthread_mutex_trylock(&i2c_mutex_lock[bus]->lock)) {
				cam_info("i2c%d not current locked,skip unlock\n", bus);
				return RET_OK;
			} else {
				pthread_mutex_unlock(&i2c_mutex_lock[bus]->lock);
			}
		}
		camera_mutex_lock(&cam_i2c_mutex);
		i2c_mixlock &= ~((uint8_t)0x01 << bus);
		camera_mutex_unlock(&cam_i2c_mutex);
		flock(cam_fd[bus], LOCK_UN);
		pthread_mutex_unlock(&i2c_mutex_lock[bus]->lock);
		cam_dbg("i2c%d mutex unlock\n", bus);
		ret = RET_OK;
#endif
	}
	return ret;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c bus set timeout config
 *
 * @param[in] bus: i2c bus number
 * @param[in] timeout_ms: timeout ms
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
int32_t camera_i2c_timeout_set(uint32_t bus, uint32_t timeout_ms)
{
	return 0;
}
/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c read 16bit value from register of 16bit adderss
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 16bit address of register
 *
 * @return >=0:Success as value of reg, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_i2c_read_reg16_data16(uint32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret;
	int32_t value;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];

	sendbuf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	sendbuf[1] = (uint8_t)(reg_addr & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = 2;
	hdr.recv_len    = 2;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 2);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &readbuf, 2);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = camera_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
	if (ret != 0) {
		cam_warn("ioctl r16d16 read %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	value = (int32_t)((readbuf[0] << 8) | readbuf[1]); /* PRQA S ALL */
	if (is_enable_dump_read())
		cam_dbg("r16d16 R %d@0x%02x: 0x%04x = 0x%04x\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value);
	camera_debug_i2c_rr(bus, i2c_addr, 16U, 16U, reg_addr, value, ret);
	return value;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c read 8bit value from register of 16bit adderss
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 16bit address of register
 *
 * @return >=0:Success as value of reg, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_i2c_read_reg16_data8(uint32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret;
	int32_t value;
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	sendbuf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	sendbuf[1] = (uint8_t)(reg_addr & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = 2;
	hdr.recv_len    = 1;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 2);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &readbuf, 1);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = camera_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
	if (ret != 0) {
		cam_warn("ioctl r16d8 read %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	value = (int32_t)readbuf[0]; /* PRQA S ALL */
	if (is_enable_dump_read())
		cam_dbg("r16d8 R %d@0x%02x: 0x%04x = 0x%02x\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value);
	camera_debug_i2c_rr(bus, i2c_addr, 16U, 8U, reg_addr, value, ret);
	return value;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c read 8bit value from register of 8bit adderss
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 8bit address of register
 *
 * @return >=0:Success as value of reg, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_i2c_read_reg8_data8(uint32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret = RET_OK;
	int32_t value;
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	sendbuf[0] = (uint8_t)((reg_addr) & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = 1;
	hdr.recv_len    = 1;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 1);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &readbuf, 1);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = camera_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
	if (ret != 0) {
        cam_warn("ioctl r8d8 read %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	value = (int32_t)readbuf[0]; /* PRQA S ALL */
	if (is_enable_dump_read())
		cam_dbg("r8d8 R %d@0x%02x: 0x%02x = 0x%02x\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value);
	camera_debug_i2c_rr(bus, i2c_addr, 8U, 8U, reg_addr, value, ret);
	return value;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c read 16bit value from register of 8bit adderss
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 8bit address of register
 *
 * @return >=0:Success as value of reg, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_i2c_read_reg8_data16(uint32_t bus, uint8_t i2c_addr, uint16_t reg_addr)
{
	int32_t ret;
	int32_t value;
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	sendbuf[0] = (uint8_t)((reg_addr) & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = 1;
	hdr.recv_len    = 2;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 1);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], &readbuf, 2);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = camera_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
	if (ret != 0) {
        cam_warn("ioctl r8d16 read %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	value = (int32_t)((readbuf[0] << 8) | readbuf[1]); /* PRQA S ALL */
	if (is_enable_dump_read())
		cam_dbg("r8d16 R %d@0x%02x: 0x%02x = 0x%04x\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value);
	camera_debug_i2c_rr(bus, i2c_addr, 8U, 16U, reg_addr, value, ret);
	return value;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c write 16bit value to register of 16bit adderss
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 16bit address of register
 * @param[in] value: 16bit value to write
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
int32_t camera_i2c_write_reg16_data16(uint32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value)
{
	int32_t ret;
	i2c_send_t  hdr;
	iov_t	siov[3];

	uint8_t send_addr[2] = {0};
	uint8_t send_data[2] = {0};

	send_addr[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	send_addr[1] = (uint8_t)(reg_addr & 0xffu);
	send_data[0] = (uint8_t)((value >> 8u) & 0xffu);
	send_data[1] = (uint8_t)(value & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 4;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &send_addr, 2);
	SETIOV(&siov[2], &send_data, 2);

	ret = camera_i2c_devctlv(bus, DCMD_I2C_SEND, 3, 0, siov, NULL);
	camera_debug_i2c_rw(bus, i2c_addr, 16U, 16U, reg_addr, value, ret);
	if (ret != 0) {
        cam_warn("ioctl r16d16 write %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	if (is_enable_dump_write())
		cam_dbg("r16d16 W %d@0x%02x: 0x%04x = 0x%04x\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value);
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c write 8bit value to register of 16bit adderss
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 16bit address of register
 * @param[in] value: 8bit value to write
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
int32_t camera_i2c_write_reg16_data8(uint32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint8_t value)
{
	int32_t ret;
	i2c_send_t  hdr;
	iov_t	siov[3];

	uint8_t send_addr[2] = {0};

	send_addr[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	send_addr[1] = (uint8_t)(reg_addr & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 3;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &send_addr, 2);
	SETIOV(&siov[2], &value, 1);

	ret = camera_i2c_devctlv(bus, DCMD_I2C_SEND, 3, 0, siov, NULL);
	camera_debug_i2c_rw(bus, i2c_addr, 16U, 8U, reg_addr, value, ret);
	if (ret != 0) {
        cam_warn("ioctl r16d8 write %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	if (is_enable_dump_write())
		cam_dbg("r16d8 W %d@0x%02x: 0x%04x = 0x%02x\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value);
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c write 16bit value to register of 8bit adderss
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 8bit address of register
 * @param[in] value: 16bit value to write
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
int32_t camera_i2c_write_reg8_data16(uint32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value)
{
	int32_t ret;
	i2c_send_t  hdr;
	iov_t	siov[3];

	uint8_t send_addr = 0;
	uint8_t send_data[2] = {0};

	send_addr = (uint8_t)((reg_addr) & 0xffu);
	send_data[0] = (uint8_t)((value >> 8) & 0xffu);
	send_data[1] = (uint8_t)(value & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 3;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &send_addr, 1);
	SETIOV(&siov[2], &send_data, 2);

	ret = camera_i2c_devctlv(bus, DCMD_I2C_SEND, 3, 0, siov, NULL);
	camera_debug_i2c_rw(bus, i2c_addr, 8U, 16U, reg_addr, value, ret);
	if (ret != 0) {
        cam_warn("ioctl r8d16 write %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	if (is_enable_dump_write())
		cam_dbg("r8d16 W %d@0x%02x: 0x%02x = 0x%04x\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value);
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c write 8bit value to register of 8bit adderss
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 8bit address of register
 * @param[in] value: 8bit value to write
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
int32_t camera_i2c_write_reg8_data8(uint32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, uint8_t value)
{
	int32_t ret;
    i2c_send_t  hdr;
    iov_t	siov[3];

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 2;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &reg_addr, 1);
	SETIOV(&siov[2], &value, 1);

	ret = camera_i2c_devctlv(bus, DCMD_I2C_SEND, 3, 0, siov, NULL);
	camera_debug_i2c_rw(bus, i2c_addr, 8U, 8U, reg_addr, value, ret);
	if (ret != 0) {
        cam_warn("ioctl r8d8 write %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
                bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	if (is_enable_dump_write())
		cam_dbg("r8d8 W %d@0x%02x: 0x%02x = 0x%02x\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value);
	return RET_OK;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c write block data(max 4 bytes) to 16bit register list
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 16bit address of register
 * @param[in] value: cnt byte data value to write
 * @param[in] cnt: byte count of value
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t camera_i2c_write_block(uint32_t bus, uint8_t i2c_addr,
	uint16_t reg_addr, uint32_t value, uint8_t cnt)
{
	int32_t ret = 0;
	uint32_t i;
    i2c_send_t  hdr;
    iov_t	siov[I2C_RDRW_IOCTL_MAX_MSGS * 3];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	if (cnt > 4u)
		cnt = 4;

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 3;
	hdr.stop        = 1;

	for (i=0; i < cnt; i++) {
		sendbuf[0] = (uint8_t)((uint8_t)((reg_addr + i) >> 8u) & 0xffu);
		sendbuf[1] = (uint8_t)((uint8_t)(reg_addr + i) & 0xffu);
		sendbuf[2] = (uint8_t)((uint8_t)(value >> i*8U) & 0xffu);
		SETIOV(&siov[0], &hdr, sizeof(hdr));
		SETIOV(&siov[1], &sendbuf, 3);
		ret = camera_i2c_devctlv(bus, DCMD_I2C_SEND, 2, 0, siov, NULL);
		camera_debug_i2c_rw(bus, i2c_addr, 16U, 8U, reg_addr + i, value, ret);
		if (ret != 0) {
			cam_warn("ioctl write %d@0x%02x block%u 0x%x=0x%x ret %d\n", /* PRQA S ALL */ /* print api */
					bus, i2c_addr, cnt, reg_addr, value, ret);
		}
		if (is_enable_dump_write())
			cam_dbg("r8d8 W %d@0x%02x: 0x%02x = 0x%02x\n", /* PRQA S ALL */ /* print api */
					bus, i2c_addr, reg_addr, value);
	}
	return ret;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c read block data from 16bit register list
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 16bit address of register
 * @param[in] buf: read buffer to store
 * @param[in] count: byte count to read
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
int32_t camera_i2c_read_block_reg16(uint32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, unsigned char *buf, uint32_t count)
{
    int32_t ret;
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	sendbuf[0] = (uint8_t)((uint8_t)(reg_addr >> 8u) & 0xffu);
	sendbuf[1] = (uint8_t)((uint8_t)(reg_addr) & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = 2;
	hdr.recv_len    = count;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 2);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], buf, count);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = camera_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
	if (ret != 0) {
		cam_warn("ioctl read %d@0x%02x r16block%u 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, count, reg_addr, ret);
	}
	if (is_enable_dump_read())
		cam_dbg("r16b%d R %d@0x%02x: 0x%04x = 0x%02x ...\n", /* PRQA S ALL */ /* print api */
			count, bus, i2c_addr, reg_addr, buf[0]);
	camera_debug_i2c_rr(bus, i2c_addr, 16U, count * 8U, reg_addr, *((uint32_t*)buf), ret);
	return ret;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c read block data from 8bit register list
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 8bit address of register
 * @param[in] buf: read buffer to store
 * @param[in] count: byte count to read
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
int32_t camera_i2c_read_block_reg8(uint32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, unsigned char *buf, uint32_t count)
{
    int32_t ret;
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	sendbuf[0] = (uint8_t)((reg_addr) & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = 1;
	hdr.recv_len    = count;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 1);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], buf, count);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = camera_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
	if (ret != 0) {
		cam_warn("ioctl read %d@0x%02x r8block%u 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, count, reg_addr, ret);
	}
	if (is_enable_dump_read())
		cam_dbg("r8b%d R %d@0x%02x: 0x%02x = 0x%02x ...\n", /* PRQA S ALL */ /* print api */
			count, bus, i2c_addr, reg_addr, buf[0]);
	camera_debug_i2c_rr(bus, i2c_addr, 8U, count * 8U, reg_addr, *((uint32_t*)buf), ret);
	return ret;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c write block data(max n bytes) to 16bit register list
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 16bit address of register
 * @param[in] buf: buffer to write
 * @param[in] count: byte count to write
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
int32_t camera_i2c_write_block_reg16(uint32_t bus, uint8_t i2c_addr,
	uint16_t reg_addr, const char *buf, uint32_t count)
{
	int32_t ret;
    i2c_send_t  hdr;
    iov_t	siov[3];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	if (count + 2U > (uint32_t)sizeof(sendbuf)) {
		cam_err("count+2 %d larger than max %d\n", count + 2U, (uint32_t)sizeof(sendbuf));
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}

	sendbuf[0] = (uint8_t)((reg_addr >> 8U) & 0xffu);
	sendbuf[1] = (uint8_t)(reg_addr & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 2U + count;
	hdr.stop        = 1U;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 2);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	SETIOV(&siov[2], (void *)buf, count);

	ret = camera_i2c_devctlv(bus, DCMD_I2C_SEND, 3, 0, siov, NULL);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	camera_debug_i2c_rw(bus, i2c_addr, 16U, count * (uint32_t)8, reg_addr, *((uint32_t*)buf), ret);
	if (ret != 0) {
		cam_warn("ioctl write %d@0x%02x r16block%u 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, count, reg_addr, ret);
	}
	if (is_enable_dump_write())
		cam_dbg("r16b%d W %d@0x%02x: 0x%04x = 0x%02x ...\n", /* PRQA S ALL */ /* print api */
			count, bus, i2c_addr, reg_addr, buf[0]);
	return ret;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief i2c read block data(max n bytes) from 8bit register list
 *
 * @param[in] bus: i2c bus number
 * @param[in] i2c_addr: i2c device 7bit address
 * @param[in] reg_addr: 8bit address of register
 * @param[in] buf: read buffer to store
 * @param[in] count: byte count to read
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
int32_t camera_i2c_write_block_reg8(uint32_t bus, uint8_t i2c_addr,
		uint16_t reg_addr, unsigned char *buf, uint32_t count)
{
	int32_t ret;
    i2c_send_t  hdr;
    iov_t	siov[3];

	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};

	if (count + 1U > (uint32_t)sizeof(sendbuf)) {
		cam_err("count+1 %d larger than max %d\n", count + 2U, (uint32_t)sizeof(sendbuf));
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}

	sendbuf[0] = (uint8_t)((reg_addr) & 0xffu);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= 1U + count;
	hdr.stop        = 1U;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &sendbuf, 1);
	SETIOV(&siov[2], buf, count);

	ret = camera_i2c_devctlv(bus, DCMD_I2C_SEND, 3, 0, siov, NULL);
	camera_debug_i2c_rw(bus, i2c_addr, 8U, count * (uint32_t)8, reg_addr, *((uint32_t*)buf), ret);
	if (ret != 0) {
		cam_warn("ioctl write %d@0x%02x r8block%u 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, count, reg_addr, ret);
	}
	if (is_enable_dump_write())
		cam_dbg("r8b%d W %d@0x%02x: 0x%02x = 0x%02x ...\n", /* PRQA S ALL */ /* print api */
			count, bus, i2c_addr, reg_addr, buf[0]);
	return ret;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief write data block via i2c
 *
 * @param [in] bus : I2C bus number
 * @param [in] i2c_addr : I2C slave address
 * @param [in] reg_addr : I2C device's register address
 * @param [in] reg_addr_len : The length of I2C device's register address, unit:byte, e.g: 1,2,...
 * @param [in] buf : the data buffer which will be send out
 * @param [in] buf_len : the length of data buffer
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
int32_t camera_i2c_write(uint32_t bus, uint8_t i2c_addr, const uint8_t *reg_addr,
		int32_t reg_addr_len, const uint8_t *buf, uint8_t buf_len)
{
    int32_t ret = 0;
    i2c_send_t  hdr;
    iov_t	siov[3];
    int32_t msgs_buf_max = reg_addr_len + (int32_t)buf_len;
    if (msgs_buf_max > I2C_SMBUS_BLOCK_MAX) {
        cam_err("unsupport write reg_addr with len %d\n", msgs_buf_max);
	return -HBN_STATUS_CAM_I2C_OP_ERROR;
    }
    // dump write details as i2ctransfer format
    char fmt_buf[512] = {0};
    if (is_enable_dump_write()) {
        int32_t fmt_buf_offset = 0;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
            get_size(sizeof(fmt_buf)-(size_t)fmt_buf_offset),
            "%d w%d@0x%02x", bus, reg_addr_len + (int32_t)buf_len, i2c_addr);
        for (size_t i = 0; i < (size_t)reg_addr_len; i++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
                get_size(sizeof(fmt_buf)-(size_t)fmt_buf_offset), " 0x%02x", reg_addr[i]);
        }
        for (size_t i = 0; i < (size_t)buf_len; i++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
                get_size(sizeof(fmt_buf)-(size_t)fmt_buf_offset), " 0x%02x", buf[i]);
        }
        cam_dbg("%s\n", fmt_buf);
    }

    uint8_t msgs_buf[I2C_SMBUS_BLOCK_MAX] = {0};

    int32_t offset = 0;
    uint8_t *raw_buf = msgs_buf;
    memcpy(raw_buf, reg_addr, (uint32_t)reg_addr_len);
    offset += (int32_t)reg_addr_len;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    memcpy((uint8_t *)raw_buf+offset, buf, buf_len);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.len			= (uint32_t)reg_addr_len + (uint32_t)buf_len;
	hdr.stop        = 1;

	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], raw_buf, (size_t)msgs_buf_max);

	ret = camera_i2c_devctlv(bus, DCMD_I2C_SEND, 2, 0, siov, NULL);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	camera_debug_i2c_rw(bus, i2c_addr, (uint8_t)reg_addr_len * (uint8_t)8, (uint8_t)buf_len * (uint8_t)8, *(reg_addr), *((uint32_t*)buf), ret);
    int32_t errno_ = errno;
    if (ret != 0) {
        cam_warn("i2c ioctl ret: %d, en no:%d(%s), cmd(%s)\n",
            ret, errno_, strerror(errno_), fmt_buf);
    }
    return ret;
}

/**
 * @NO{S10E02C07I}
 * @ASIL{B}
 * @brief read data block via i2c
 *
 * @param [in] bus : I2C bus number
 * @param [in] i2c_addr : I2C slave address
 * @param [in] reg_addr : I2C device's register address
 * @param [in] reg_addr_len : The length of I2C device's register address, unit:byte, e.g: 1,2,...
 * @param [out] buf : the data buffer which will be send in
 * @param [in] buf_len : the length of data buffer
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
int32_t camera_i2c_read(uint32_t bus, uint8_t i2c_addr, const uint8_t *reg_addr,
		int32_t reg_addr_len, uint8_t *buf, uint8_t buf_len)
{
    int32_t ret = 0;
    //const int32_t nmsgs = 2;
    //struct i2c_msg msgs[nmsgs];
	i2c_sendrecv_t  hdr;
	iov_t           siov[2], riov[2];
    uint8_t msgs_buf[I2C_SMBUS_BLOCK_MAX] = {0};

    // dump read details as i2ctransfer format
    char fmt_buf[512] = {0};
    int32_t fmt_buf_offset = 0;
    if (is_enable_dump_read()) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
		    get_size(sizeof(fmt_buf)-(size_t)fmt_buf_offset),
            "%d w%d@0x%02x", bus, reg_addr_len, i2c_addr);
        for (size_t i = 0; i < (size_t)reg_addr_len; i++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
				get_size(sizeof(fmt_buf)-(size_t)fmt_buf_offset),
                " 0x%02x", reg_addr[i]);
        }
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
            get_size(sizeof(fmt_buf)-(size_t)fmt_buf_offset), " r%d", buf_len);
    }
    // build reg_addr msg
    if (reg_addr_len > (int32_t)(sizeof(msgs_buf)/sizeof(msgs_buf[0]))) {
        cam_err("unsupport read reg_addr with len %d\n", (uint32_t)reg_addr_len);
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
    }
    memcpy(msgs_buf, reg_addr, (uint32_t)reg_addr_len);

	hdr.slave.addr  = i2c_addr;
	hdr.slave.fmt   = (uint32_t)I2C_ADDRFMT_7BIT;
	hdr.send_len    = (uint32_t)reg_addr_len;
	hdr.recv_len    = buf_len;
	hdr.stop        = 1;


	SETIOV(&siov[0], &hdr, sizeof(hdr));
	SETIOV(&siov[1], &msgs_buf, (uint32_t)reg_addr_len);
	SETIOV(&riov[0], &hdr, sizeof(hdr));
	SETIOV(&riov[1], buf, buf_len);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = camera_i2c_devctlv(bus, DCMD_I2C_SENDRECV, 2, 2, siov, riov);
    int32_t errno_ = errno;
    if (ret != 0) {
        cam_warn("i2c ioctl ret: %d, en no:%d(%s), cmd(%s)\n",
            ret, errno_, strerror(errno_), fmt_buf);
    }

   if (is_enable_dump_read()) {
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
			get_size(sizeof(fmt_buf)-(size_t)fmt_buf_offset), " ->");
        for (size_t i = 0; i < buf_len; i++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
				get_size(sizeof(fmt_buf)-(size_t)fmt_buf_offset),
                " 0x%02x", buf[i]);
        }
        cam_dbg("%s\n", fmt_buf);
    }
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
    camera_debug_i2c_rr(bus, i2c_addr, (uint32_t)reg_addr_len * 8U, (uint32_t)buf_len * 8U, *((uint32_t*)reg_addr), *((uint32_t*)buf), ret);
    return ret;
}
