/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_TIME_H__
#define __OSAL_QNX_TIME_H__

#include <sys/time.h>
#include <sys/syspage.h>
#include <sys/neutrino.h>

#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <errno.h>
#include <pthread.h>

#include "./osal_mutex.h"

#define NS_PER_SEC  (1000000000ULL)

#define OSAL_TIMER_NORESTART (uint32_t)0
#define OSAL_TIMER_RESTART   (uint32_t)1

typedef uint32_t osal_timer_fn_ret_t;

typedef struct {
	timer_t timer;
	struct sigevent se;
	struct itimerspec its;
	//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
	osal_timer_fn_ret_t (*cb_func)(void *);
	void *data;
	bool is_active;
	osal_mutex_t mlock;
	int32_t chid;
	int32_t coid;
	pthread_t pulse_thread;
	bool thread_running;
} osal_timer_t;

typedef struct {
	int64_t tv_sec;
	uint64_t tv_nsec;
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
} osal_time_t;

/**
 * @brief get monotonic time in nano seconds
 *
 * @return monotonic time in nano seconds
 */
static inline uint64_t osal_time_get_ns(void)
{
	return clock_gettime_mon_ns();
}

/**
 * @brief get monotonic time in sec and nsec
 *
 * @param[out] t: osal_time_t instance to store time
 */
static inline void osal_time_get(osal_time_t *t)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);

    t->tv_sec = ts.tv_sec;
    t->tv_nsec = (uint64_t)ts.tv_nsec;
}

/**
 * @brief get time delta between te and ts
 *
 * @param[out] te: osal_time_t instance to store end time
 * 
 * @param[out] ts: osal_time_t instance to store start time
 */
static inline osal_time_t osal_time_sub(osal_time_t *te, osal_time_t *ts)
{
	osal_time_t delta;

	delta.tv_sec = te->tv_sec - ts->tv_sec;
	if (te->tv_nsec < ts->tv_nsec) {
		te->tv_nsec += NS_PER_SEC;
		delta.tv_sec--;
	}
	delta.tv_nsec = te->tv_nsec - ts->tv_nsec;
	return delta;
}

/**
 * @brief get time delta between te and ts by usecond
 *
 * @param[out] te: osal_time_t instance to store end time
 *
 * @param[out] ts: osal_time_t instance to store start time
 */
static inline uint64_t osal_time_sub_us(osal_time_t *te, osal_time_t *ts)
{
       osal_time_t delta = osal_time_sub(te, ts);
       return (((uint64_t)delta.tv_sec) * 1000000UL + delta.tv_nsec/1000UL);
}

/**
 * @brief get real time in nano seconds
 *
 * @return real time in nano seconds
 */
static inline uint64_t osal_time_get_real_ns(void)
{
    return clock_gettime_rt_ns();
}

/**
 * @brief get real time in sec and nsec
 *
 * @param[out] t: osal_time_t instance to store time
 */
static inline void osal_time_get_real(osal_time_t *t)
{
    struct timespec ts;

    clock_gettime(CLOCK_REALTIME, &ts);

    t->tv_sec = ts.tv_sec;
    t->tv_nsec = (uint64_t)ts.tv_nsec;
}

/**
 * @brief sleep in microseconds
 *
 * @param[in] microseconds to sleep
 */
static inline void osal_usleep(uint32_t us)
{
    (void)usleep((useconds_t)us);
}

/**
 * @brief sleep in milliseconds
 *
 * @param[in] milliseconds to sleep
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline void osal_msleep(uint32_t ms)
{
     (void)usleep((useconds_t)ms * 1000U);;
}

/**
 * @brief busyloop in microseconds
 *
 * @param[in] microseconds to busyloop
 */
static inline void osal_udelay(uint32_t us)
{
    nanospin_ns(((uint64_t)us) * 1000UL);
}

/**
 * @brief busyloop in milliseconds
 *
 * @param[in] milliseconds to busyloop
 */
static inline void osal_mdelay(uint32_t ms)
{
    nanospin_ns(((uint64_t)ms) * 1000UL * 1000UL);
}

static inline void *_osal_timer_pulse_thread(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	osal_timer_t *timer = (osal_timer_t *)arg;
	struct _pulse pulse;
	int32_t rcvid;

	while (timer->thread_running) {
		rcvid = MsgReceivePulse(timer->chid, &pulse, sizeof(pulse), NULL);
		if (rcvid == -1) {
			if (errno == EINTR) {
				continue;
			}
			break;
		}

		osal_mutex_lock(&timer->mlock);

		if (timer->is_active == true) {
			timer->is_active = false;
			timer->cb_func(timer->data);
		}

		osal_mutex_unlock(&timer->mlock);
	}

	return NULL;
}

/**
 * @brief init a timer with callback function
 *
 * @param[in] timer: timer instance
 * @param[in]  func: callback function of the timer
 * @param[in] timer: param to the callback function
 *
 * @return 0 on success, error code when failed
 */
static inline int32_t osal_timer_init(osal_timer_t *timer, osal_timer_fn_ret_t (func)(void *), void *data)
{
	int32_t ret;

	if ((timer == NULL) || (func == NULL))
	    return -EINVAL;

	timer->cb_func = func;
	timer->data = data;
	timer->is_active = false;
	timer->thread_running = false;
	timer->chid = -1;
	timer->coid = -1;

	osal_mutex_init(&timer->mlock);

	/* Create channel for pulse */
	timer->chid = ChannelCreate(0);
	if (timer->chid == -1) {
		osal_pr_err("failed to create channel, %s\n", strerror(errno));
		return -ENOMEM;
	}

	/* Connect to channel */
	timer->coid = ConnectAttach(0, 0, timer->chid, _NTO_SIDE_CHANNEL, 0);
	if (timer->coid == -1) {
		osal_pr_err("failed to connect to channel, %s\n", strerror(errno));
		ChannelDestroy(timer->chid);
		timer->chid = -1;
		return -ENOMEM;
	}

	/* Create pulse receiving thread */
	timer->thread_running = true;
	ret = pthread_create(&timer->pulse_thread, NULL, _osal_timer_pulse_thread, timer);
	if (ret != 0) {
		osal_pr_err("failed to create pulse thread, %s\n", strerror(ret));
		ConnectDetach(timer->coid);
		ChannelDestroy(timer->chid);
		timer->coid = -1;
		timer->chid = -1;
		return -ENOMEM;
	}

	/* Initialize sigevent for pulse */
	SIGEV_PULSE_INIT(&timer->se, timer->coid, SIGEV_PULSE_PRIO_INHERIT, 0, timer);

	if (timer_create(CLOCK_REALTIME, &timer->se, &timer->timer) == -1) {
		osal_pr_err("failed to create timer, %s\n", strerror(errno));
		timer->thread_running = false;
		pthread_join(timer->pulse_thread, NULL);
		ConnectDetach(timer->coid);
		ChannelDestroy(timer->chid);
		timer->coid = -1;
		timer->chid = -1;
		return -ENOMEM;
	}

	return 0;
}

/**
 * @brief start a timer with expired time in microseconds
 *
 * @param[in]       timer: timer instance
 * @param[in] interval_us: timer expired time in microseconds
 *
 */
static inline void osal_timer_start(osal_timer_t *timer, uint64_t interval_us)
{
	struct itimerspec new_timer_tolerance = {0};

	if ((timer == NULL) || (interval_us == 0UL))
		return;

	osal_mutex_lock(&timer->mlock);

	timer->its.it_value.tv_sec = ((long)interval_us) / 1000000L;
	timer->its.it_value.tv_nsec = (((long)interval_us) % 1000000L) * 1000L;
	new_timer_tolerance.it_value.tv_nsec = 1000;
	if (timer_settime(timer->timer, (int)TIMER_TOLERANCE, &new_timer_tolerance, NULL) == -1) {
		osal_pr_warn("failed(%s) to set TIMER_TOLERANCE\n", strerror(errno));
	}
	timer_settime(timer->timer, 0, &timer->its, NULL);
	timer->is_active = true;

	osal_mutex_unlock(&timer->mlock);
}

/**
 * @brief start a timer with expired time in microseconds
 *
 * @param[in]       timer: timer instance
 * @param[in] interval_us: timer expired time in microseconds
 *
 */
static inline osal_timer_fn_ret_t osal_timer_restart(osal_timer_t *timer, uint64_t interval_us)
{
	struct itimerspec new_timer_tolerance = {0};

	if ((timer == NULL) || (interval_us == 0UL))
		return OSAL_TIMER_RESTART;

	timer->its.it_value.tv_sec = ((long)interval_us) / 1000000L;
	timer->its.it_value.tv_nsec = (((long)interval_us) % 1000000L) * 1000L;
	new_timer_tolerance.it_value.tv_nsec = 1000;
	if (timer_settime(timer->timer, (int)TIMER_TOLERANCE, &new_timer_tolerance, NULL) == -1) {
		osal_pr_warn("failed(%s) to set TIMER_TOLERANCE\n", strerror(errno));
	}
	timer_settime(timer->timer, 0, &timer->its, NULL);
	timer->is_active = true;

	return OSAL_TIMER_RESTART;
}


/**
 * @brief stop a timer
 *
 * @param[in] timer: timer instance
 *
 * @return 0 on success, error code when failed
 */
static inline int32_t osal_timer_stop(osal_timer_t *timer)
{
    int32_t ret = 0;

	if (timer == NULL)
		return -EINVAL;

	osal_mutex_lock(&timer->mlock);

	timer->its.it_value.tv_sec = 0;
	timer->its.it_value.tv_nsec = 0;
	timer->its.it_interval.tv_sec = 0;
	timer->its.it_interval.tv_nsec = 0;
	ret = timer_settime(timer->timer, 0, &timer->its, NULL);
	if (ret == -1) {
		osal_pr_err("timer_settime failed: %s\n", strerror(errno));
		ret = -errno;
	}
	timer->is_active = false;

	osal_mutex_unlock(&timer->mlock);

	return ret;
}

/**
 * @brief destroy a timer
 *
 * @param[in] timer: timer instance
 *
 * @return 0 on success, error code when failed
 */
static inline int32_t osal_timer_destroy(osal_timer_t *timer)
{
	int32_t ret = 0;

	if (timer == NULL)
		return -EINVAL;

	if (timer->is_active) {
		ret = osal_timer_stop(timer);
		if (ret < 0)
			return ret;
	}

	ret = timer_delete(timer->timer);
	if (ret == -1) {
		osal_pr_err("timer_delete failed: %s\n", strerror(errno));
		ret = -errno;
	}

	/* Stop pulse thread */
	if (timer->thread_running && timer->coid != -1) {
		timer->thread_running = false;
		/* Send a pulse to wake up the thread */
		MsgSendPulse(timer->coid, 0, 0, 0);
		pthread_join(timer->pulse_thread, NULL);
	}

	/* Cleanup channel and connection */
	if (timer->coid != -1) {
		ConnectDetach(timer->coid);
		timer->coid = -1;
	}

	if (timer->chid != -1) {
		ChannelDestroy(timer->chid);
		timer->chid = -1;
	}

	return ret;
}

static inline int32_t osal_timer_active(osal_timer_t *timer)
{
    return (timer->is_active ? 1 : 0);
}
#endif
