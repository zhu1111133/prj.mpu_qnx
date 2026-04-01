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
#include <sys/shm.h>

#include <stdio.h>
#include <unistd.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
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

/**
 * @var cam_i2c_mutex
 * global mutex for camera i2c mgr
 */
static camera_mutex_t cam_i2c_mutex = CAMERA_MUTEX_INITIALIZER;

static int32_t cam_fd[CAMERA_I2C_BUS_MAX];
static int32_t cam_bus_cnt[CAMERA_I2C_BUS_MAX];
static uint32_t cam_i2c_dummy[CAMERA_I2C_BUS_MAX];
static uint32_t cam_i2c_timeout;

#ifndef CAM_CONFIG_I2C_BUSLOCK_EN
/* i2c mutex lock */
typedef struct mutex_package {
	camera_mutex_t lock;
	camera_mutexattr_t lock_attr;
	int shmid;
} mutex_package_t;
static mutex_package_t *i2c_mutex_lock[CAMERA_I2C_BUS_MAX];

static inline int32_t camera_create_flag(int32_t index_of_key, uint32_t length)
{
	const char *file_path = "/tmp";
	int32_t shmid;
	key_t key;

	key = ftok(file_path, index_of_key);
	shmid = shmget(key, length, IPC_CREAT | 0666);

	return shmid;
}

static inline mutex_package_t* camera_create_mutex_package(int32_t index)
{
	mutex_package_t *mp;
	int32_t shmid;

	shmid = camera_create_flag(index, (uint32_t)sizeof(mutex_package_t));
	if (shmid < 0)
		return NULL;
	mp = (mutex_package_t*)shmat(shmid, NULL, SHM_R | SHM_W);
	if (mp == NULL)
		return NULL;

	mp->shmid = shmid;
	// Initialize the lock state and set the state to -- process sharing
	pthread_mutexattr_init(&(mp->lock_attr));
	pthread_mutexattr_setpshared(&(mp->lock_attr), PTHREAD_PROCESS_SHARED);
	// Initialize lock with lock state
	pthread_mutex_init(&(mp->lock), &(mp->lock_attr));
	return mp;
}

static inline int camera_destory_mutex_package(mutex_package_t *mp)
{
	if (mp) {
		pthread_mutex_destroy(&(mp->lock));
		pthread_mutexattr_destroy(&(mp->lock_attr));
#if 0
		ret = shmctl(mp->flag, IPC_RMID, NULL);
		HANDLE_RET_ERR(ret, "shmctl");
#endif
		shmdt(mp);
		mp = NULL;
	}
	return RET_OK;
}
#endif

#define get_size(size)		((size_t)(size) > (size_t)0 ? (size_t)(size) : (size_t)0)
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
		cam_info("env default i2c timeout %dms\n", cam_i2c_timeout);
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
	if(cam_fd[bus] <= 0) {
		is_dummy_i2c_init();
		is_timeout_i2c_init();
		if (!is_dummy_i2c_dev(bus)) {
			cam_bus_cnt[bus] = 0;
			(void)snprintf(str, sizeof(str), CAMERA_I2C_BUS_DEV_PATH, bus);
			cam_fd[bus]= open(str, O_RDWR);
			if(cam_fd[bus] < 0) {
				cam_err("open %s failed %d\n", str, cam_fd[bus]);
				camera_mutex_unlock(&cam_i2c_mutex);
				return -HBN_STATUS_CAM_I2C_OP_ERROR;
			}
		}
#ifndef CAM_CONFIG_I2C_BUSLOCK_EN
		if (!is_dummy_i2c_lock(bus)) {
			/* create i2c mutex */
			i2c_mutex_lock[bus] = camera_create_mutex_package(bus);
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
		if (cam_fd[bus] > 0) {
			(void)close(cam_fd[bus]);
			cam_fd[bus] = -1;
		}
#ifndef CAM_CONFIG_I2C_BUSLOCK_EN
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

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief i2c bus operation ioctl
 *
 * @param[in] bus: i2c bus number
 * @param[in] cmd: i2c ioctl operation cmd
 * @param[in] arg: i2c ioctl operation arg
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
static int32_t camera_i2c_ioctl(uint32_t bus, uint32_t cmd, void *arg)
{
	int32_t ret = RET_OK;


	if(bus >= CAMERA_I2C_BUS_MAX)
		return -HBN_STATUS_CAM_I2C_OP_ERROR;

	if (!is_dummy_i2c_dev(bus)) {
		if (cam_fd[bus] <= 0) {
			cam_err("i2c%d ioctl but not open\n", bus);
			return -HBN_STATUS_CAM_I2C_OP_ERROR;
		}
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		ret = ioctl(cam_fd[bus], cmd, (uint64_t)arg); /* PRQA S ALL */
	} else {
		cam_dbg("i2c%d ioctl 0x%x %p as dummy\n", bus, cmd, arg);
	}

	return ret;
}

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
#ifndef CAM_CONFIG_I2C_BUSLOCK_EN
		if (i2c_mutex_lock[bus] == NULL) {
			cam_err("i2c%d mutex not create\n", bus);
			return -HBN_STATUS_CAM_I2C_OP_ERROR;
		}
		pthread_mutex_lock(&i2c_mutex_lock[bus]->lock);
		cam_dbg("i2c%d mutex lock\n", bus);
#else
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
		ret = camera_i2c_ioctl(bus, HB_I2C_BUSLOCK, (void *)1);
		if (ret < 0)
			cam_warn("i2c%d buslock lock %d\n", bus, ret);
		else
			cam_dbg("i2c%d buslock lock\n", bus);
		ret = RET_OK;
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

	if (!is_dummy_i2c_lock(bus)) {
#ifndef CAM_CONFIG_I2C_BUSLOCK_EN
		if (i2c_mutex_lock[bus] == NULL) {
			cam_err("i2c%d mutex not create\n", bus);
			return -HBN_STATUS_CAM_I2C_OP_ERROR;
		}
		lock_name = "mutex";
#else
		lock_name = "buslock";
#endif
		timeover = (timeout_ms <= 0) ? CAMERA_I2C_TRY_LOCK_TIMEOUT_DEFAULT : timeout_ms;
		while (timeuse <= timeover) {
#ifndef CAM_CONFIG_I2C_BUSLOCK_EN
			ret = pthread_mutex_trylock(&i2c_mutex_lock[bus]->lock);
#else
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
			ret = camera_i2c_ioctl(bus, HB_I2C_BUSLOCK, (void *)1);
#endif
			if (ret == 0)
				break;
			camera_sys_msleep(CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP);
			timeuse += CAMERA_I2C_TRY_LOCK_TIMEOUT_STEP;
		}
		if (ret == 0)
			cam_dbg("i2c%d %s %dms trylock\n", bus, lock_name, timeuse);
		else
			cam_warn("i2c%d %s %dms trylock %d timeout\n", bus, lock_name, timeuse, ret);
	}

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
#ifndef CAM_CONFIG_I2C_BUSLOCK_EN
		if (i2c_mutex_lock[bus] == NULL) {
			cam_err("i2c%d mutex not create\n", bus);
			return -HBN_STATUS_CAM_I2C_OP_ERROR;
		}
		pthread_mutex_unlock(&i2c_mutex_lock[bus]->lock);
		cam_dbg("i2c%d mutex unlock\n", bus);
#else
		ret = camera_i2c_ioctl(bus, HB_I2C_BUSLOCK, (void *)0);
		if (ret < 0)
			cam_warn("i2c%d buslock unlock %d\n", bus, ret);
		else
			cam_dbg("i2c%d buslock unlock\n", bus);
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
	int32_t ret;
	uint64_t timeout_10ms;

	if ((bus >= CAMERA_I2C_BUS_MAX) || (cam_bus_cnt[bus] <= 0)) {
		cam_err("Invalid bus num %d\n", bus); /* PRQA S ALL */
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}

	/* 0: ignore */
	if (timeout_ms == 0UL) {
		timeout_ms = cam_i2c_timeout;
		if (timeout_ms == 0U)
			return RET_OK;
	}
	timeout_10ms = ((uint64_t)timeout_ms + 5U) / 10U;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	ret = camera_i2c_ioctl(bus, I2C_TIMEOUT, (void *)timeout_10ms);
	if (ret < 0) {
		cam_err("i2c%d ioctl timeout %d(%ld)ms fail %d\n", /* PRQA S ALL */ /* print api */
				bus, timeout_ms, timeout_10ms * (uint64_t)10, ret);
		return ret;
	}
	cam_dbg("i2c%d ioctl timeout %d(%ld)ms\n", /* PRQA S ALL */ /* print api */
			bus, timeout_ms, timeout_10ms * (uint64_t)10);
	return ret;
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
	uint32_t value;
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	sendbuf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	sendbuf[1] = (uint8_t)(reg_addr & 0xffu);

	data.msgs = msgs; /*PRQA S 5118*/
	data.nmsgs = 2;

	data.msgs[0].len = 2;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;

	data.msgs[1].len = 2;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 1;
	data.msgs[1].buf = readbuf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	if (ret < 0) {
		cam_warn("ioctl r16d16 read %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	value = ((uint32_t)readbuf[0] << (uint32_t)8) | (uint32_t)readbuf[1];
	if (is_enable_dump_read())
		cam_dbg("r16d16 R %d@0x%02x: 0x%04x = 0x%04x\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value);

	camera_debug_i2c_rr(bus, i2c_addr, 16U, 16U, reg_addr, value, ret);
	return (int32_t)value;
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
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	sendbuf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	sendbuf[1] = (uint8_t)(reg_addr & 0xffu);

	data.msgs = msgs; /*PRQA S 5118*/
	data.nmsgs = 2;

	data.msgs[0].len = 2;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;

	data.msgs[1].len = 1;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 1;
	data.msgs[1].buf = readbuf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	if (ret < 0) {
		cam_warn("ioctl r16d8 read %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	value = (int32_t)readbuf[0];
	if (is_enable_dump_read() != true)
		cam_dbg("r16d8 R %d@0x%02x: 0x%02x = 0x%02x\n", /* PRQA S ALL */ /* print api */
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
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	sendbuf[0] = (uint8_t)reg_addr;

	data.msgs = msgs; /*PRQA S 5118*/
	data.nmsgs = 2;

	data.msgs[0].len = 1;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;

	data.msgs[1].len = 1;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 1;
	data.msgs[1].buf = readbuf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	if (ret < 0) {
		cam_warn("ioctl r8d8 read %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	value = (int32_t)readbuf[0];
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
	uint32_t value;
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t readbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	sendbuf[0] = (uint8_t)reg_addr;

	data.msgs = msgs; /*PRQA S 5118*/
	data.nmsgs = 2;

	data.msgs[0].len = 1;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;

	data.msgs[1].len = 2;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 1;
	data.msgs[1].buf = readbuf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	if (ret < 0) {
		cam_warn("ioctl r8d16 read %d@0x%02x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, ret);
		return ret;
	}
	value = ((uint32_t)readbuf[0] << (uint32_t)8) | (uint32_t)readbuf[1];
	if (is_enable_dump_read())
		cam_dbg("r8d16 R %d@0x%02x: 0x%02x = 0x%04x\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value);

	camera_debug_i2c_rr(bus, i2c_addr, 8U, 16U, reg_addr, value, ret);
	return (int32_t)value;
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
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	sendbuf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	sendbuf[1] = (uint8_t)(reg_addr & 0xffu);
	sendbuf[2] = (uint8_t)((value >> 8u) & 0xffu);
	sendbuf[3] = (uint8_t)(value & 0xffu);

	data.msgs = msgs;
	data.nmsgs = 1;

	data.msgs[0].len = 4;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	camera_debug_i2c_rw(bus, i2c_addr, 16U, 16U, reg_addr, value, ret);
	if (ret < 0) {
		cam_warn("ioctl r16d16 write %d@0x%02x 0x%x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value, ret);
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
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	sendbuf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	sendbuf[1] = (uint8_t)(reg_addr & 0xffu);
	sendbuf[2] = (uint8_t)(value & 0xffu);

	data.msgs = msgs;
	data.nmsgs = 1;

	data.msgs[0].len = 3;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	camera_debug_i2c_rw(bus, i2c_addr, 16U, 8U, reg_addr, value, ret);
	if (ret < 0) {
		cam_warn("ioctl r16d8 write %d@0x%02x 0x%x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value, ret);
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
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	sendbuf[0] = (uint8_t)reg_addr;
	sendbuf[1] = (uint8_t)((value >> 8u) & 0xffu);
	sendbuf[2] = (uint8_t)(value & 0xffu);

	data.msgs = msgs;
	data.nmsgs = 1;

	data.msgs[0].len = 3;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	camera_debug_i2c_rw(bus, i2c_addr, 8U, 16U, reg_addr, value, ret);
	if (ret < 0) {
		cam_warn("ioctl r8d16 write %d@0x%02x 0x%x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value, ret);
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
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	sendbuf[0] = (uint8_t)reg_addr;
	sendbuf[1] = value;

	data.msgs = msgs;
	data.nmsgs = 1;

	data.msgs[0].len = 2;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	camera_debug_i2c_rw(bus, i2c_addr, 8U, 8U, reg_addr, value, ret);
	if (ret < 0) {
		cam_warn("ioctl r8d8 write %d@0x%02x 0x%x 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, reg_addr, value, ret);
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t camera_i2c_write_block(uint32_t bus, uint8_t i2c_addr,
	uint16_t reg_addr, uint32_t value, uint8_t cnt)
{
	int32_t ret;
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	if (cnt > 4u)
		cnt = 4;

	data.msgs = msgs; /*PRQA S 5118*/
	data.nmsgs = cnt;

	data.msgs[0].len = 3;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;
	data.msgs[0].buf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	data.msgs[0].buf[1] = (uint8_t)(reg_addr & 0xffu);
	data.msgs[0].buf[2] = (uint8_t)value & 0xffu;

	data.msgs[1].len = 3;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 0;
	data.msgs[1].buf = &sendbuf[3];
	data.msgs[1].buf[0] = (uint8_t)(((reg_addr+1u) >> 8u) & 0xffu);
	data.msgs[1].buf[1] = (uint8_t)((reg_addr+1u) & 0xffu);
	data.msgs[1].buf[2] = (uint8_t)((value >> 8u) & 0xffu);

	data.msgs[2].len = 3;
	data.msgs[2].addr = i2c_addr;
	data.msgs[2].flags = 0;
	data.msgs[2].buf = &sendbuf[6];
	data.msgs[2].buf[0] = (uint8_t)(((reg_addr+2u) >> 8u) & 0xffu);
	data.msgs[2].buf[1] = (uint8_t)((reg_addr+2u) & 0xffu);
	data.msgs[2].buf[2] = (uint8_t)((value >> 16u) & 0xffu);

	data.msgs[3].len = 3;
	data.msgs[3].addr = i2c_addr;
	data.msgs[3].flags = 0;
	data.msgs[3].buf = &sendbuf[9];
	data.msgs[3].buf[0] = (uint8_t)(((reg_addr+3u) >> 8u) & 0xffu);
	data.msgs[3].buf[1] = (uint8_t)((reg_addr+3u) & 0xffu);
	data.msgs[3].buf[2] = (uint8_t)((value >> 24u) & 0xffu);

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	camera_debug_i2c_rw(bus, i2c_addr, 16U, 32U, reg_addr, value, ret);
	if (ret < 0)
		cam_warn("ioctl write %d@0x%02x block%u 0x%x=0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, cnt, reg_addr, value, ret);
	if (is_enable_dump_write())
		cam_dbg("r16b%d W %d@0x%02x: 0x%04x = 0x%x\n", /* PRQA S ALL */ /* print api */
			cnt, bus, i2c_addr, reg_addr, value);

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
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	data.msgs = msgs;
	data.nmsgs = 2;

	data.msgs[0].len = 2;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;
	data.msgs[0].buf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	data.msgs[0].buf[1] = (uint8_t)(reg_addr & 0xffu);

	data.msgs[1].len = (uint16_t)count;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 1;
	data.msgs[1].buf = buf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	if (ret < 0)
		cam_warn("ioctl read %d@0x%02x r16block%u 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, count, reg_addr, ret);
	if (is_enable_dump_read())
		cam_dbg("r16b%d R %d@0x%02x: 0x%04x = 0x%02x ...\n", /* PRQA S ALL */ /* print api */
			count, bus, i2c_addr, reg_addr, buf[0]);

	camera_debug_i2c_rr(bus, i2c_addr, 16U, count * (uint32_t)8, reg_addr, *((uint32_t*)buf), ret);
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
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	data.msgs = msgs; /*PRQA S 5118*/
	data.nmsgs = 2;

	data.msgs[0].len = 1;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;
	data.msgs[0].buf[0] = (uint8_t)(reg_addr & 0xffu);

	data.msgs[1].len = (uint16_t)count;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 1;
	data.msgs[1].buf = buf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	if (ret < 0)
		cam_warn("ioctl read %d@0x%02x r8block%u 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, count, reg_addr, ret);
	if (is_enable_dump_read())
		cam_dbg("r8b%d R %d@0x%02x: 0x%02x = 0x%02x ...\n", /* PRQA S ALL */ /* print api */
			count, bus, i2c_addr, reg_addr, buf[0]);

	camera_debug_i2c_rr((int32_t)bus, i2c_addr, 8U, count * (uint32_t)8, reg_addr, *((uint32_t*)buf), ret);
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
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	if (count + (uint32_t)2 > (uint32_t)sizeof(sendbuf)) {
		cam_err("count+2 %d larger than max %d\n", count + (uint32_t)2, (uint32_t)sizeof(sendbuf));
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}

	data.msgs = msgs; /*PRQA S 5118*/
	data.nmsgs = 1;

	data.msgs[0].len = (uint16_t)(2u + count);
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;
	sendbuf[0] = (uint8_t)((reg_addr >> 8u) & 0xffu);
	sendbuf[1] = (uint8_t)(reg_addr & 0xffu);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	(void)memcpy((void*)(sendbuf+2), (void*)buf, count);    /* PRQA S ALL */

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	camera_debug_i2c_rw(bus, i2c_addr, 16U, count * (uint32_t)8, reg_addr, *((uint32_t*)buf), ret);
	if (ret < 0)
		cam_warn("ioctl write %d@0x%02x r16block%u 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, count, reg_addr, ret);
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
	struct i2c_rdwr_ioctl_data data;
	uint8_t sendbuf[I2C_SMBUS_BLOCK_MAX] = {0};
	struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

	data.msgs = msgs;
	data.nmsgs = 2;

	data.msgs[0].len = 2;
	data.msgs[0].addr = i2c_addr;
	data.msgs[0].flags = 0;
	data.msgs[0].buf = sendbuf;
	data.msgs[0].buf[0] = (uint8_t)(reg_addr & 0xffu);

	data.msgs[1].len = (uint16_t)count;
	data.msgs[1].addr = i2c_addr;
	data.msgs[1].flags = 0;
	data.msgs[1].buf = buf;

	ret = camera_i2c_ioctl(bus, I2C_RDWR, &data);
	camera_debug_i2c_rw(bus, i2c_addr, 8U, count * (uint32_t)8, reg_addr, *((uint32_t*)buf), ret);
	if (ret < 0)
		cam_warn("ioctl write %d@0x%02x r8block%u 0x%x ret %d\n", /* PRQA S ALL */ /* print api */
			bus, i2c_addr, count, reg_addr, ret);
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_i2c_write(uint32_t bus, uint8_t i2c_addr, const uint8_t *reg_addr,
		int32_t reg_addr_len, const uint8_t *buf, uint8_t buf_len)
{
    int32_t ret = 0;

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
            get_size((size_t)sizeof(fmt_buf)-(size_t)fmt_buf_offset),
            "%d w%d@0x%02x", bus, reg_addr_len + (int32_t)buf_len, i2c_addr);
        for (int32_t i = 0; i < reg_addr_len; i++) {
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
                get_size((size_t)sizeof(fmt_buf)-(size_t)fmt_buf_offset), " 0x%02x", reg_addr[i]);
        }
        for (int32_t i = 0; i < (int32_t)buf_len; i++) {
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
                get_size((size_t)sizeof(fmt_buf)-(size_t)fmt_buf_offset), " 0x%02x", buf[i]);
        }
        cam_dbg("%s\n", fmt_buf);
    }

    //
    uint8_t msgs_buf[I2C_SMBUS_BLOCK_MAX] = {0};
    struct i2c_msg msgs[I2C_RDRW_IOCTL_MAX_MSGS] = {0};

    int32_t offset = 0;
    uint8_t *raw_buf = msgs_buf;
    memcpy(raw_buf, reg_addr, (size_t)reg_addr_len);
    offset += (int32_t)reg_addr_len;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    memcpy((uint8_t *)raw_buf+offset, buf, buf_len);
    msgs[0].addr = i2c_addr;
    msgs[0].flags = 0;
    msgs[0].len = (uint16_t)reg_addr_len+buf_len;
    msgs[0].buf = raw_buf;

    struct i2c_rdwr_ioctl_data data;
    data.msgs = msgs;
    data.nmsgs = 1;
    ret = camera_i2c_ioctl((uint32_t)bus, I2C_RDWR, &data);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    camera_debug_i2c_rw(bus, i2c_addr, (uint8_t)reg_addr_len * (uint8_t)8, (uint8_t)buf_len * (uint8_t)8, *(reg_addr), *((uint32_t*)buf), ret);
    int32_t eno_ = errno;
    if (ret < 0) {
        cam_warn("i2c ioctl ret %d eno %d cmd %s\n", ret, eno_, fmt_buf);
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_i2c_read(uint32_t bus, uint8_t i2c_addr, const uint8_t *reg_addr,
		int32_t reg_addr_len, uint8_t *buf, uint8_t buf_len)
{
    int32_t ret = 0;

    const int32_t nmsgs = 2;
    struct i2c_msg msgs[nmsgs];
    uint8_t msgs_buf[I2C_SMBUS_BLOCK_MAX] = {0};

    // dump read details as i2ctransfer format
    char fmt_buf[512] = {0};
    int32_t fmt_buf_offset = 0;
    if (is_enable_dump_read()) {
        fmt_buf_offset += snprintf(
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            fmt_buf+fmt_buf_offset, get_size((size_t)sizeof(fmt_buf)-(size_t)fmt_buf_offset),
            "%d w%d@0x%02x", bus, reg_addr_len, i2c_addr);
        for (int32_t i = 0; i < reg_addr_len; i++) {
            fmt_buf_offset += snprintf(
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
                fmt_buf+fmt_buf_offset, get_size((size_t)sizeof(fmt_buf)-(size_t)fmt_buf_offset),
                " 0x%02x", reg_addr[i]);
        }
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        fmt_buf_offset += snprintf(fmt_buf+fmt_buf_offset,
            get_size((size_t)sizeof(fmt_buf)-(size_t)fmt_buf_offset), " r%d", buf_len);
    }
    // build reg_addr msg
    if (reg_addr_len > (int32_t)sizeof(msgs_buf)/(int32_t)sizeof(msgs_buf[0])) {
        cam_err("unsupport read reg_addr with len %d\n", (uint32_t)reg_addr_len);
	return -HBN_STATUS_CAM_I2C_OP_ERROR;
    }
    memcpy(msgs_buf, reg_addr, (size_t)reg_addr_len);
    msgs[0].addr = i2c_addr;
    msgs[0].flags = 0;
    msgs[0].len = (uint16_t)reg_addr_len;
    msgs[0].buf = msgs_buf;

    // build read msg
    msgs[1].addr = i2c_addr;
    msgs[1].flags = I2C_M_RD;
    msgs[1].len = buf_len;
    msgs[1].buf = buf;

    // send out read ioctl cmd
    struct i2c_rdwr_ioctl_data data;
    data.msgs = msgs;
    data.nmsgs = (uint32_t)nmsgs;
    ret = camera_i2c_ioctl((uint32_t)bus, I2C_RDWR, &data);
    int32_t eno_ = errno;
    if (ret < 0) {
        cam_warn("i2c ioctl ret %d eno %d cmd %s\n", ret, eno_, fmt_buf);
    }

    if (is_enable_dump_read()) {
        fmt_buf_offset += snprintf(
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            fmt_buf+fmt_buf_offset, get_size((size_t)sizeof(fmt_buf)-(size_t)fmt_buf_offset), " ->");
        for (size_t i = 0; i < buf_len; i++) {
            fmt_buf_offset += snprintf(
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
                fmt_buf+fmt_buf_offset, get_size((size_t)sizeof(fmt_buf)-(size_t)fmt_buf_offset),
                " 0x%02x", buf[i]);
        }
        cam_dbg("%s\n", fmt_buf);
    }
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    camera_debug_i2c_rr(bus, i2c_addr, (uint8_t)reg_addr_len * (uint8_t)8, (uint8_t)buf_len * (uint8_t)8, *((uint32_t*)reg_addr), *((uint32_t*)buf), ret);
    return ret;
}

