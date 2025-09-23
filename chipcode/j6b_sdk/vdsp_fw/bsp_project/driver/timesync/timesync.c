/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2020 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdint.h>
#include <platform.h>
#include <time.h>
#include <xtensa/xtutil.h>
#include "hb_vdsp_common.h"
#include "hb_hardware_info.h"
#include "hb_vdsp_log.h"
#include "hb_time_sync.h"

#define TIMESYNC_RTC_RETRY		(3U)
// #define DBG_TIMESYNC
#define TIME_S_TOUS			(1000000llu)

/*timesync filter data, depended on vdsp systemcount and acore systemcount*/
#define COMPENSATE_MBOX_LATENCY		(15llu)//unit: us
#define TIMESTAMP_DIFF_LIMIT		(3llu)//unit: us
#define TIMESYNC_HANDLER_BOOTOK		(11u)
#define TIMESYNC_FILTER_CNT_LIMIT	(2u)
#define TIMESYNC_FILTER_BACK_VAL	(6llu)//unit: us
#define TIMESYNC_FILTER_INVALID_LIMIT	(10u)
#define MBOX_LATENCY_START_CNT		(3u)
#define TIMESYNC_DIFF_WIDTH		(10u)

static volatile int32_t g_time_acore_offset_sec = 0;
static volatile int32_t g_time_acore_offset_usec = 0;
static volatile uint32_t g_time_acore_boottime_sec = 0;
static volatile uint32_t g_time_acore_boottime_usec = 0;
static struct timeval g_tv_timesync_point = {0, 0};
// ref: xos_timeofday.c
static uint32_t g_time_offset_s = 1388534400UL;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t g_timesync_handler_cnt = 0u;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static bool g_timesync_filter_flag = false;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t g_timesync_filter_cnt = 0u;
static uint64_t g_time_in_secs = 0llu;
static uint64_t g_start_system_cycles = 0llu;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint64_t g_mbox_conpensate_us = COMPENSATE_MBOX_LATENCY;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint64_t g_mbox_latency_arry[TIMESYNC_HANDLER_BOOTOK] = {0llu, };

static uint64_t time_cycles_to_usecs(uint64_t cycles)
{
	uint64_t clock_freq = (uint64_t)xos_get_clock_freq();

	if (clock_freq >= TIME_S_TOUS) {
		return cycles / (clock_freq / TIME_S_TOUS);
	} else {
		return cycles * (TIME_S_TOUS / clock_freq);
	}
}

static void set_start_timeval(const struct timeval *tv)
{
	if (tv != NULL) {
		g_time_in_secs = (uint64_t) tv->tv_sec;
		g_start_system_cycles = xos_get_system_cycles();
	}
}

static void get_cur_timeval(struct timeval *tv)
{
	if (tv != NULL) {
		uint64_t delta = xos_get_system_cycles() - g_start_system_cycles;
		uint64_t usecs = time_cycles_to_usecs(delta);
		uint64_t secs  = g_time_in_secs;

		secs += usecs / TIME_S_TOUS;
		usecs = usecs % TIME_S_TOUS;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		tv->tv_sec  = (uint32_t)secs;
		tv->tv_usec = (suseconds_t)usecs;
	}
}

static int32_t get_timestamp_from_systime(uint32_t *sec, uint32_t *usec)
{
	struct timeval tv;
	int32_t tmp_sec;
	int32_t tmp_usec;
	int32_t usec_add = 0;
	volatile int32_t local_time_acore_offset_sec;
	volatile int32_t local_time_acore_offset_usec;

	get_cur_timeval(&tv);
	tmp_sec = tv.tv_sec;
	tmp_usec = tv.tv_usec;

	local_time_acore_offset_sec = g_time_acore_offset_sec;
	local_time_acore_offset_usec = g_time_acore_offset_usec;

	if ((tmp_usec + local_time_acore_offset_usec) > (int32_t)CONST_1000000) {
		usec_add = 1;
	}
	if ((tmp_usec + local_time_acore_offset_usec) < 0) {
		usec_add = -1;
	}

	tmp_usec += local_time_acore_offset_usec - usec_add * (int32_t)US_PER_S;

	tmp_sec += local_time_acore_offset_sec + usec_add;

	*usec = (uint32_t)tmp_usec;
	*sec = (uint32_t)tmp_sec;

	return VDSP_OK;
}

static struct timeval timeval_add(struct timeval tv0, struct timeval tv1)
{
	struct timeval tv;

	uint32_t tmp_sec = (uint32_t)tv0.tv_sec + (uint32_t)tv1.tv_sec;
	uint32_t tmp_usec = (uint32_t)tv0.tv_usec + (uint32_t)tv1.tv_usec;

	if (tmp_usec > 1000000UL) {
		tmp_usec -= 1000000UL;
		tmp_sec += 1u;
	}

	tv.tv_usec = (suseconds_t)tmp_usec;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	tv.tv_sec = (uint32_t)tmp_sec;

	return tv;
}

static struct timeval timeval_sub(struct timeval tv0, struct timeval tv1)
{
	struct timeval tv;

	uint32_t tmp_sec = (uint32_t)tv0.tv_sec;
	uint32_t tmp_usec = (uint32_t)tv0.tv_usec;

	if (tv0.tv_usec < tv1.tv_usec) {
		tmp_usec = 1000000UL + (uint32_t)tv0.tv_usec;
		tmp_sec -= 1u;
	}

	tmp_usec -= (uint32_t)tv1.tv_usec;
	tmp_sec -= (uint32_t)tv1.tv_sec;

	tv.tv_usec = (suseconds_t)tmp_usec;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	tv.tv_sec = (uint32_t)tmp_sec;

	return tv;
}

static int32_t get_timestamp_from_boottime(uint32_t *sec, uint32_t *usec)
{
	struct timeval tv_cur;
	struct timeval tv_diff;
	struct timeval tv;
	struct timeval tv_last;
	uint32_t irq_flag = 0u;


	irq_flag = xos_disable_interrupts();
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	tv.tv_sec = (uint32_t)g_time_acore_boottime_sec;
	tv.tv_usec = (suseconds_t)g_time_acore_boottime_usec;
	tv_last = g_tv_timesync_point;
	xos_restore_interrupts(irq_flag);

	get_cur_timeval(&tv_cur);
	tv_diff = timeval_sub(tv_cur, tv_last);
	tv = timeval_add(tv, tv_diff);

	*sec = (uint32_t)tv.tv_sec - g_time_offset_s;
	*usec = (uint32_t)tv.tv_usec;

	return VDSP_OK;
}

static int32_t get_timestamp_from_rtc(uint32_t *sec, uint32_t *usec)
{
	uint32_t reg_time_val0 = 0;
	uint32_t reg_time_val1 = 0;
	uint32_t tmp_tick = 0;
	uint32_t tmp_nsec = 0;
	uint32_t retry_count = TIMESYNC_RTC_RETRY;
	uint32_t tmp_val1 = 0u;

	if ((NULL == sec) || (NULL == usec)) {
		printf("%s: param invalid: sec=0x%x, usec=0x%x.\n",
			__func__, sec, usec);
		return VDSP_ERR_INVALID_PARAMS;
	}

	while (retry_count) {
		reg_time_val1 = __raw_readl(CPU_RTC_REG_BASE + CPU_RTC_REG_TIME_VAL1);
		reg_time_val0 = __raw_readl(CPU_RTC_REG_BASE + CPU_RTC_REG_TIME_VAL0);
		tmp_val1 = __raw_readl(CPU_RTC_REG_BASE + CPU_RTC_REG_TIME_VAL1);
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
		if (tmp_val1 == reg_time_val1) {
#else
		if ((reg_time_val1 & 0xffffu) == (tmp_val1 & 0xffffu)) {
#endif
			break;
		}
		retry_count--;
	}

	if (retry_count == 0u) {
		printf("%s: read rtc register failed.\n", __func__);
		return -1;
	}
	reg_time_val0 = __raw_readl(CPU_RTC_REG_BASE + CPU_RTC_REG_TIME_VAL0);
	reg_time_val1 = __raw_readl(CPU_RTC_REG_BASE + CPU_RTC_REG_TIME_VAL1);
#ifdef DBG_TIMESYNC
	printf("%s: rtc reg_time_val0=0x%x, reg_time_val1=0x%x.\n",
			__func__, reg_time_val0, reg_time_val1);
#endif

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
	*sec = reg_time_val1;
	tmp_tick = reg_time_val0 & 0xffffu;
#else
	*sec = ((reg_time_val1 & 0xFFFFU) << 16) | ((reg_time_val0 & 0xFFFF0000U) >> 16);
	tmp_tick = (reg_time_val0 & 0xFFFFU);
#endif
	tmp_nsec = tmp_tick * (CONST_1000000000 / CONST_32K);
#ifdef DBG_TIMESYNC
	printf("%s: rtc sec=0x%x, tick=0x%x nsec=0x%x.\n", __func__, *sec, tmp_tick, tmp_nsec);
#endif

	*usec = tmp_nsec / CONST_1000;
#ifdef DBG_TIMESYNC
	printf("%s: sec=0x%x, usec=0x%x.\n", __func__, *sec, *usec);
#endif

	return VDSP_OK;
}

static int32_t get_timestamp_from_phc(uint32_t *sec, uint32_t *usec)
{
	if ((NULL == sec) || (NULL == usec)) {
		printf("%s: param invalid: sec=0x%x, usec=0x%x.\n",
			__func__, sec, usec);
		return VDSP_ERR_INVALID_PARAMS;
	}

#ifdef DBG_TIMESYNC
	printf("%s: sec=0x%x, usec=0x%x.\n", __func__, *sec, *usec);
#endif

	return VDSP_OK;
}

int32_t hb_get_timestamp_us(uint32_t *sec, uint32_t *usec, uint32_t flag)
{
	int32_t ret = VDSP_OK;

	if ((NULL == sec) || (NULL == usec)  || (flag > (uint32_t)MAX_TIMESTAMP)) {
		printf("%s: param invalid: sec=0x%x, usec=0x%x, flag=%d.\n",
			__func__, sec, usec, flag);
		return VDSP_ERR_INVALID_PARAMS;
	}

	switch (flag) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		case TIMESTAMP_REMOTE_SYSTIME:
		ret = get_timestamp_from_systime(sec, usec);
		break;

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		case TIMESTAMP_REMOTE_BOOTTIME:
		ret = get_timestamp_from_boottime(sec, usec);
		break;

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		case TIMESTAMP_RTC:
		ret = get_timestamp_from_rtc(sec, usec);
		break;

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		case TIMESTAMP_PHC:
		ret = get_timestamp_from_phc(sec, usec);
		break;

		default:
		printf("%s: timestamp mode invalid: flag=%d.\n", __func__, flag);
		ret = VDSP_ERR_INVALID_PARAMS;
		break;
	}

	return ret;
}

static uint64_t calculate_mbox_avg_latency(const uint64_t *mbox_latency_arry)
{
	uint64_t mbox_lantency_total = 0llu;
	uint64_t mbox_lantency_avg = 0llu;
	uint64_t mbox_lantency_cnt = 0llu;

	if (mbox_latency_arry == NULL ||
		mbox_latency_arry[TIMESYNC_HANDLER_BOOTOK - 1u] -
		mbox_latency_arry[MBOX_LATENCY_START_CNT] >= TIME_S_TOUS) {
		return COMPENSATE_MBOX_LATENCY;
	}

	for (uint32_t i = MBOX_LATENCY_START_CNT; i < TIMESYNC_HANDLER_BOOTOK - 1u; i++) {
		mbox_lantency_total += mbox_latency_arry[i + 1u] - mbox_latency_arry[i];
		mbox_lantency_cnt++;
	}

	mbox_lantency_avg = mbox_lantency_total / mbox_lantency_cnt;
	mbox_lantency_total = 0llu;
	mbox_lantency_cnt = 0llu;
	for (uint32_t i = MBOX_LATENCY_START_CNT; i < TIMESYNC_HANDLER_BOOTOK - 1u; i++) {
		if (mbox_latency_arry[i + 1u] - mbox_latency_arry[i] < mbox_lantency_avg + COMPENSATE_MBOX_LATENCY) {
			mbox_lantency_total += mbox_latency_arry[i + 1u] - mbox_latency_arry[i];
			mbox_lantency_cnt++;
		}
	}

	return (mbox_lantency_total + mbox_lantency_cnt) / (mbox_lantency_cnt * 2llu);
}

static int64_t calculate_vdsp_acore_diff_avg(uint64_t vdsp_us, uint64_t acore_us, uint64_t interval_sec)
{
	static uint32_t s_w_idx = 0u;
	static uint32_t s_cnt = 0u;
	static int64_t g_vdsp_acore_diff_arry[TIMESYNC_DIFF_WIDTH] = {0ll, };
	int64_t diff_total = 0ll;
	int64_t diff_avg = 0ll;
	int64_t diff_cnt = 0ll;

	if (g_timesync_handler_cnt <= TIMESYNC_HANDLER_BOOTOK || interval_sec != 1llu) {
		return 0ll;
	}

	if (s_cnt < TIMESYNC_DIFF_WIDTH) {
		g_vdsp_acore_diff_arry[s_w_idx] =  (int64_t)vdsp_us - (int64_t)acore_us;
		s_cnt++;//no overflow
		s_w_idx = (s_w_idx + 1u) % TIMESYNC_DIFF_WIDTH;
		diff_avg = (int64_t)TIMESYNC_FILTER_BACK_VAL;
	} else {
		g_vdsp_acore_diff_arry[s_w_idx] =  (int64_t)vdsp_us - (int64_t)acore_us;
		for (uint32_t i = 0u; i < TIMESYNC_DIFF_WIDTH; i++) {
			diff_total += g_vdsp_acore_diff_arry[i];
			diff_cnt++;
		}
		diff_avg = diff_total / diff_cnt;
		diff_total = 0ll;
		diff_cnt = 0ll;
		for (uint32_t i = 0u; i < TIMESYNC_DIFF_WIDTH; i++) {
			if (llabs(g_vdsp_acore_diff_arry[i] - diff_avg) < (int64_t)TIMESTAMP_DIFF_LIMIT * 2ll ||
				llabs(g_vdsp_acore_diff_arry[i] - diff_avg) < llabs(diff_avg)) {
				diff_total += g_vdsp_acore_diff_arry[i];
				diff_cnt++;
			}
		}
		s_w_idx = (s_w_idx + 1u) % TIMESYNC_DIFF_WIDTH;
		diff_avg = (diff_total + diff_cnt / 2ll) / diff_cnt;
	}

	return diff_avg;
}

static uint64_t timesync_boottime_with_filter(uint64_t vdsp_ts, uint64_t acore_ts, struct timeval *tv_begin)
{
	uint64_t target_ts = 0llu;
	uint64_t tv_interval_usec = 0llu;
	uint64_t tv_interval_sec = 1llu;//default 1s
	int64_t ts_diff_avg = 0ll;

	g_time_offset_s = 0u;
	if (g_timesync_handler_cnt >= TIMESYNC_HANDLER_BOOTOK) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		tv_interval_usec = tv_begin->tv_sec * TIME_S_TOUS + tv_begin->tv_usec
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			- g_tv_timesync_point.tv_sec * TIME_S_TOUS - g_tv_timesync_point.tv_usec;//interval usec
		tv_interval_sec = (uint32_t)((tv_interval_usec + TIME_S_TOUS / 2llu) / TIME_S_TOUS);//interval sec, rounding off
		g_timesync_handler_cnt = TIMESYNC_HANDLER_BOOTOK + 1u;
	}

	ts_diff_avg = calculate_vdsp_acore_diff_avg(vdsp_ts, acore_ts, tv_interval_sec);
	if (ts_diff_avg >= 0ll) {
		vdsp_ts = vdsp_ts - (uint64_t)ts_diff_avg;
	} else {
		//coverity[misra_c_2012_directive_4_11_violation:SUPPRESS], ## violation reason SYSSW_V_4.11_01
		vdsp_ts = vdsp_ts + (uint64_t)llabs(ts_diff_avg);
	}
	if (vdsp_ts > acore_ts + TIMESTAMP_DIFF_LIMIT + tv_interval_sec && g_timesync_filter_flag == true) {//filter
		g_timesync_filter_cnt++;// no overflow
		if (g_timesync_filter_cnt >= TIMESYNC_FILTER_INVALID_LIMIT) {//filter invalid, force using acore timestamp
			vdsp_ts = acore_ts;
			g_timesync_filter_cnt = TIMESYNC_FILTER_INVALID_LIMIT;
		}
		target_ts = vdsp_ts;
	} else {//no filter, use acore timestamp
		g_timesync_filter_cnt = 0u;
		g_timesync_handler_cnt++;
		if (vdsp_ts <= acore_ts + TIMESTAMP_DIFF_LIMIT + tv_interval_sec
			&& g_timesync_handler_cnt > TIMESYNC_HANDLER_BOOTOK) {//filter ready
			g_timesync_filter_flag = true;
		}
		target_ts = acore_ts;
		if (g_timesync_handler_cnt < TIMESYNC_HANDLER_BOOTOK) {
			g_mbox_latency_arry[g_timesync_handler_cnt] = acore_ts;
		}
	}

	//Calculate the mailbox average latency
	if (g_timesync_handler_cnt == TIMESYNC_HANDLER_BOOTOK) {
		g_mbox_conpensate_us = calculate_mbox_avg_latency(g_mbox_latency_arry);
	}

	return target_ts;
}

void timesync_handler(timesync_event *evt)
{
	uint32_t sec = evt->systime_sec;
	uint32_t nsec = evt->systime_nsec;
	uint32_t diff = evt->systime_diff;

	struct timeval tv;
	uint32_t vdsp_time_last_sec = 0;
	uint32_t vdsp_time_last_usec = 0;
	uint32_t acoretime_sec = sec;
	uint32_t acoretime_usec = nsec / CONST_1000;
	uint32_t vdsptime_sec = 0u, vdsptime_usec = 0u;
	uint64_t target_ts = 0llu;
	uint64_t vdsp_ts = 0llu, acore_ts = 0llu, ts_end = 0llu;

	(void)diff;

	get_cur_timeval(&tv);
	vdsp_time_last_sec = (uint32_t)tv.tv_sec;
	vdsp_time_last_usec = (uint32_t)tv.tv_usec;

	if (1u == evt->systime_enable_flag) {
		g_time_acore_offset_sec = (int32_t)acoretime_sec - (int32_t)vdsp_time_last_sec;
		g_time_acore_offset_usec = (int32_t)acoretime_usec - (int32_t)vdsp_time_last_usec;
	}

	if (1u == evt->boottime_enable_flag) {
		(void)hb_get_timestamp_us(&vdsptime_sec, &vdsptime_usec, (uint32_t)TIMESTAMP_REMOTE_BOOTTIME);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		vdsp_ts = vdsptime_sec * TIME_S_TOUS + vdsptime_usec;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		acore_ts = evt->boottime_sec * TIME_S_TOUS + evt->boottime_usec + g_mbox_conpensate_us;
		target_ts = timesync_boottime_with_filter(vdsp_ts, acore_ts, &tv);
		(void)hb_get_timestamp_us(&vdsptime_sec, &vdsptime_usec, (uint32_t)TIMESTAMP_REMOTE_BOOTTIME);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		ts_end = vdsptime_sec * TIME_S_TOUS + vdsptime_usec;
		target_ts += (ts_end - vdsp_ts);
		g_time_acore_boottime_sec = (uint32_t)(target_ts / TIME_S_TOUS);
		g_time_acore_boottime_usec = (uint32_t)(target_ts % TIME_S_TOUS);
	}

	g_tv_timesync_point = tv;
}

int32_t init_subsys_time()
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	struct timeval tv = { (uint32_t)g_time_offset_s };
	set_start_timeval(&tv);
	settimeofday(&tv, NULL);

	return 0;
}
