//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_sys.h
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#ifndef __CAMERA_SYS_H__
#define __CAMERA_SYS_H__

#include <stdint.h>
#include <time.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @def CAMERA_TIME_CAL_UNIT_S2MS
 * calculate unit s to ms
 */
#define CAMERA_TIME_CAL_UNIT_S2MS	(1000U)
/**
 * @def CAMERA_TIME_CAL_UNIT_MS2US
 * calculate unit ms to us
 */
#define CAMERA_TIME_CAL_UNIT_MS2US	(1000U)
/**
 * @def CAMERA_TIME_CAL_UNIT_MS2NS
 * calculate unit ms to ns
 */
#define CAMERA_TIME_CAL_UNIT_MS2NS	(1000000U)
/**
 * @def CAMERA_TIME_CAL_UNIT_S2US
 * calculate unit s to us
 */
#define CAMERA_TIME_CAL_UNIT_S2US	(1000000U)
/**
 * @def CAMERA_TIME_CAL_UNIT_S2NS
 * calculate unit s to us
 */
#define CAMERA_TIME_CAL_UNIT_S2NS	(1000000000U)
/**
 * @def CAMERA_USE_MS
 * calculate use_us unit as us to ms
 */
#define CAMERA_USE_MS(us)		((us) / CAMERA_TIME_CAL_UNIT_MS2US)
/**
 * @def CAMERA_USE_RUS
 * calculate use_us unit as us to remained us
 */
#define CAMERA_USE_RUS(us)		((us) % CAMERA_TIME_CAL_UNIT_MS2US)

/**
 * @def camera_mutex_t
 * the mutex type define in camera sys
 */
#define camera_mutex_t		pthread_mutex_t
/**
 * @def camera_mutexattr_t
 * the mutex type define in camera sys
 */
#define camera_mutexattr_t	pthread_mutexattr_t
/**
 * @def CAMERA_MUTEX_INITIALIZER
 * the mutex initializer macro in camera sys
 */
#define CAMERA_MUTEX_INITIALIZER PTHREAD_MUTEX_INITIALIZER

#define camera_mutex_init(m, a) pthread_mutex_init(m, a)
#define camera_mutex_destroy(m) pthread_mutex_destroy(m)
#define camera_mutex_lock(m)	pthread_mutex_lock(m)
#define camera_mutex_unlock(m)	pthread_mutex_unlock(m)

/**
 * @def camera_pthread_t
 * the pthread id type define in camera sys
 */
#include <pthread.h>

#ifdef __linux__
//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_1
typedef unsigned long int  pthread_t;
#endif
//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_1
#define camera_pthread_t        pthread_t

#define camera_pthread_create(id, attr, func, arg) \
                                pthread_create(id, attr, func, arg)
#define camera_pthread_join(id, res) \
				pthread_join(id, res)
#define camera_pthread_cancel(id) \
				pthread_cancel(id)
#define camera_pthread_exit(ret) \
				pthread_exit(ret)
#ifdef HOBOT_MCU_CAMSYS
#include "osal_time.h"

#define usleep(s)			osal_usleep(s)
#define camera_prctl(op, ...)
#define camera_sys_get_board_id()	({int32_t __ret = 0; ret;})
#define camera_sys_gettime_ts(ts)	({int32_t __ret = 0; ret;})
#define camera_sys_gettime_us()		({int64_t __ret = 0; ret;})
#define camera_sys_gettid()		({int64_t __ret = 0; ret;})
#define camera_sys_getpid()		({int64_t __ret = 0; ret;})
#else /* HOBOT_MCU_CAMSYS */
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS], ## violation reason SYSSW_V_20.1_01
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS], ## violation reason SYSSW_V_20.1_01
#include <unistd.h>
#include <sys/time.h>
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS], ## violation reason SYSSW_V_20.1_01
#if defined __linux__
#include <sys/prctl.h>
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#if defined __linux__
#define camera_prctl_setname(name)		prctl(PR_SET_NAME, name)
#elif defined __QNX__
#define camera_prctl_setname(name)		pthread_setname_np(pthread_self(), name)

#ifndef CLOCK_MONOTONIC_RAW
#define CLOCK_MONOTONIC_RAW  CLOCK_MONOTONIC
#endif

static void inline readjust_thread_priority(int32_t sched_policy, int32_t sched_priority)
{
	int32_t cur_policy;
	struct sched_param parm = {0};
	pthread_getschedparam(pthread_self(), &cur_policy, &parm);
	if (sched_policy < cur_policy)
		cur_policy = sched_policy;
	if (sched_priority > parm.sched_priority)
		parm.sched_priority = sched_priority;
	pthread_setschedparam(pthread_self(), cur_policy, &parm);
}
#endif

#define camera_sys_gettid()		pthread_self()
#define camera_sys_getpid()		getpid()

extern int32_t camera_sys_get_board_id(void);
extern int32_t camera_sys_gettime_ts(struct timespec *ts);
extern uint64_t camera_sys_gettime_us(void);
#endif /* HOBOT_MCU_CAMSYS */

#define camera_sys_usleep(s)	usleep(s)
#define camera_sys_sleep(s)	camera_sys_usleep((s) * CAMERA_TIME_CAL_UNIT_S2US)
#define camera_sys_msleep(ms)	camera_sys_usleep((uint32_t)(ms) * (uint32_t)CAMERA_TIME_CAL_UNIT_MS2US)

#ifdef __cplusplus
}
#endif

#endif /* __CAMERA_SYS_H__ */
