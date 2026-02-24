/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_TIME_H__
#define __OSAL_TIME_H__

#include <linux/delay.h>
#include <linux/timekeeping.h>
#include <linux/hrtimer.h>

#define NS_PER_SEC (1000000000ULL)

#define OSAL_TIMER_NORESTART (u32)0
#define OSAL_TIMER_RESTART   (u32)1

typedef u32 osal_timer_fn_ret_t;

typedef struct {
	struct hrtimer hrt;
	osal_timer_fn_ret_t (*cb_func)(void *);
	void *data;
} osal_timer_t;

typedef struct {
	int64_t tv_sec;
	uint64_t tv_nsec;
} osal_time_t;

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief get time of day in nano seconds
 *
 * @return time of day in nano seconds
 */
static inline uint64_t osal_time_get_ns(void)
{
	return ktime_get_raw_ns();
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief get time of day in sec and nsec
 *
 * @param[out] t: osal_time_t instance to store time
 */
static inline void osal_time_get(osal_time_t *t)
{
	ktime_get_raw_ts64((struct timespec64 *)t);
}

/**
 * @brief get time delta between te and ts
 *
 * @param[out] te: osal_time_t instance to store end time
 *
 * @param[out] ts: osal_time_t instance to store start time
 *
 * @return time delta between te and ts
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
 *
 * @return time delta between te and ts by usecond
 */
static inline uint64_t osal_time_sub_us(osal_time_t *te, osal_time_t *ts)
{
	osal_time_t delta = osal_time_sub(te, ts);
	return (((uint64_t)delta.tv_sec) * 1000000UL + delta.tv_nsec/1000UL);
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief get time of day in nano seconds
 *
 * @return time of day in nano seconds
 */
static inline uint64_t osal_time_get_real_ns(void)
{
	return ktime_get_real_ns();
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief get time of day in sec and nsec
 *
 * @param[out] t: osal_time_t instance to store time
 */
static inline void osal_time_get_real(osal_time_t *t)
{
	*(struct timespec64 *)t = ktime_to_timespec64(ktime_get_real());
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief sleep in microseconds
 *
 * @param[in] microseconds to sleep
 */
static inline void osal_usleep(uint32_t us)
{
	usleep_range((unsigned long)us - (unsigned long)1,
		     (unsigned long)us + (unsigned long)1);
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief sleep in milliseconds
 *
 * @param[in] milliseconds to sleep
 */
static inline void osal_msleep(uint32_t ms)
{
	msleep(ms);
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief busyloop in microseconds
 *
 * @param[in] microseconds to busyloop
 */
static inline void osal_udelay(uint32_t us)
{
	udelay(us);
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief busyloop in milliseconds
 *
 * @param[in] milliseconds to busyloop
 */
static inline void osal_mdelay(uint32_t ms)
{
	mdelay(ms);
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief internal timer worker callback function
 *
 * @param[in] arg timer instance
 *
 * @design
 *
 * @design
 */
static inline enum hrtimer_restart __osal_hrtimer_fn(struct hrtimer * hrt)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_timer_t* timer = container_of(hrt, osal_timer_t, hrt);
	enum hrtimer_restart ret = HRTIMER_NORESTART;

	if (timer != NULL && timer->cb_func != NULL) {
		if (timer->cb_func(timer->data) == OSAL_TIMER_RESTART)
			ret = HRTIMER_RESTART;
	}

	return ret;
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief init a timer with callback function
 *
 * @param[in] timer: timer instance
 * @param[in]  func: callback function of the timer
 * @param[in] timer: param to the callback function
 *
 * @return 0 on success, error code when failed
 *
 * @design
 */
static inline int32_t osal_timer_init(osal_timer_t *timer, osal_timer_fn_ret_t (*func)(void *), void *data)
{
    if (timer == NULL || func == NULL)
		return -EINVAL;

	timer->cb_func = func;
	timer->data = data;
	hrtimer_init(&timer->hrt, CLOCK_MONOTONIC, HRTIMER_MODE_REL_PINNED_SOFT);
	timer->hrt.function = __osal_hrtimer_fn;

    return 0;
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief start a timer with expired time in milliseconds
 *
 * @param[in]       timer: timer instance
 * @param[in] interval_us: timer expired time in microseconds
 *
 * @design
 */
static inline void osal_timer_start(osal_timer_t *timer, uint64_t interval_us)
{
	if (timer == NULL || interval_us == (uint64_t)0)
		return; /* abnormal ret */

	hrtimer_start(&timer->hrt, ns_to_ktime(interval_us * (u64)1000), HRTIMER_MODE_REL_PINNED_SOFT);
}

/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief restart the timer, only called in callback function
 *
 * @param[in] timer: timer instance
 * @param[in] interval_us: timer expired time in microseconds
 *
 * @return 0 on success, error code when failed
 *
 * @design
 */
static inline osal_timer_fn_ret_t osal_timer_restart(osal_timer_t *timer, uint64_t interval_us)
{
	u32 ret = 0;
	if (timer == NULL || interval_us == (uint64_t)0) {
		ret = OSAL_TIMER_NORESTART;
	} else {
		hrtimer_forward_now(&timer->hrt, ns_to_ktime(interval_us * (u64)1000));
		ret = OSAL_TIMER_RESTART;
	}
	return ret;
}


/**
 * @NO{S21E13C14U}
 * @ASIL{B}
 * @brief stop a timer
 *
 * @param[in] timer: timer instance
 *
 * @return 0 on success, error code when failed
 *
 * @design
 */
static inline int32_t osal_timer_stop(osal_timer_t *timer)
{
	if (timer == NULL)
		return -EINVAL;

	(void)hrtimer_cancel(&timer->hrt);

	return 0;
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
	if (timer == NULL)
		return -EINVAL;

	(void)hrtimer_cancel(&timer->hrt);

	timer->cb_func = NULL;
	timer->data = NULL;
	return 0;
}

static inline int32_t osal_timer_active(osal_timer_t *timer)
{
	return	hrtimer_active(&timer->hrt);
}
#endif
