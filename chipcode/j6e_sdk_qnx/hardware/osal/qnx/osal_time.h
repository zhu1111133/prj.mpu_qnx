/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_TIME_H__
#define __OSAL_QNX_TIME_H__

#include <sys/time.h>
#include <sys/syspage.h>
#include <sys/neutrino.h>

#include <stdint.h>
#include <inttypes.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <errno.h>

#define NS_PER_SEC  (1000000000ULL)

#define OSAL_TIMER_NORESTART (uint32_t)0
#define OSAL_TIMER_RESTART   (uint32_t)1

typedef uint32_t osal_timer_fn_ret_t;

typedef struct {
	timer_t timer;
	struct sigevent se;
	struct sigaction sa;
	struct itimerspec its;
	osal_timer_fn_ret_t (*cb_func)(void *);
	void *data;
	bool is_active;
} osal_timer_t;

typedef struct {
	int64_t tv_sec;
	uint64_t tv_nsec;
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
    t->tv_nsec = ts.tv_nsec;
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
       return (delta.tv_sec * 1000000 + delta.tv_nsec/1000);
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
    t->tv_nsec = ts.tv_nsec;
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
static inline void osal_msleep(uint32_t ms)
{
     (void)usleep((useconds_t)ms * 1000);;
}

/**
 * @brief busyloop in microseconds
 *
 * @param[in] microseconds to busyloop
 */
static inline void osal_udelay(uint32_t us)
{
    nanospin_ns(us * 1000);
}

/**
 * @brief busyloop in milliseconds
 *
 * @param[in] milliseconds to busyloop
 */
static inline void osal_mdelay(uint32_t ms)
{
    nanospin_ns(ms * 1000 * 1000);
}

static inline void _osal_sigev_notify_function(union sigval uv)
{
	osal_timer_t *timer = (osal_timer_t *)uv.sival_ptr;

	timer->cb_func(timer->data);
	timer->is_active = false;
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
	if (timer == NULL || func == NULL)
	    return -EINVAL;

	timer->se.sigev_notify = SIGEV_THREAD;
	timer->se.sigev_notify_function = _osal_sigev_notify_function;
	timer->se.sigev_value.sival_ptr = timer;
	timer->cb_func = func;
	timer->data = data;

	if (timer_create(CLOCK_REALTIME, &timer->se, &timer->timer) == -1) {
		osal_pr_err("failed to create timer\n");
		return -ENOMEM;
	}
	timer->is_active = false;

	return 0;
}

/**
 * @brief start a timer with expired time in microseconds
 *
 * @param[in]       timer: timer instance
 * @param[in] interval_us: timer expired time in microseconds
 *
 */
static inline void osal_timer_start(osal_timer_t *timer, uint32_t interval_us)
{
	if (timer == NULL || interval_us == 0)
		return;

	timer->its.it_value.tv_sec = interval_us / 1000000;
	timer->its.it_value.tv_nsec = (interval_us % 1000000) * 1000;
	timer_settime(timer->timer, 0, &timer->its, NULL);
	timer->is_active = true;
}

/**
 * @brief start a timer with expired time in microseconds
 *
 * @param[in]       timer: timer instance
 * @param[in] interval_us: timer expired time in microseconds
 *
 */
static inline osal_timer_fn_ret_t osal_timer_restart(osal_timer_t *timer, uint32_t interval_ms)
{
	osal_timer_start(timer, interval_ms);
	timer->is_active = true;
	return OSAL_TIMER_RESTART;
}


/**
 * @brief delete a timer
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

	timer->its.it_value.tv_sec = 0;
	timer->its.it_value.tv_nsec = 0;
	timer->its.it_interval.tv_sec = 0;
	timer->its.it_interval.tv_nsec = 0;
	timer_settime(timer->timer, 0, &timer->its, NULL);
	timer->is_active = false;

	return ret;
}

static inline bool osal_timer_active(osal_timer_t *timer)
{
    return timer->is_active;
}
#endif
