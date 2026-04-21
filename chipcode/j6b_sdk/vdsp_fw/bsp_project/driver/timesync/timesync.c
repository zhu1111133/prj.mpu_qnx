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
#define TIME_OFFSET_DEFAULT		(1388534400UL)// ref: xos_timeofday.c

static volatile int32_t g_time_acore_offset_sec = 0;
static volatile int32_t g_time_acore_offset_usec = 0;
static volatile uint64_t g_time_acore_boottime_sec = 0llu;
static volatile uint64_t g_time_acore_boottime_usec = 0llu;
static volatile uint64_t g_tv_timesync_point = 0llu;
static volatile uint64_t g_time_in_secs = 0llu;
static volatile uint64_t g_start_system_cycles = 0llu;

static uint64_t time_cycles_to_usecs(uint64_t cycles)
{
	uint64_t clock_freq = (uint64_t)xos_get_clock_freq();
	uint64_t cyc_per_sec = 0llu;

	if (clock_freq >= TIME_S_TOUS) {
		cyc_per_sec = clock_freq / TIME_S_TOUS;
		return (cycles + cyc_per_sec / 2llu) / cyc_per_sec; // rounding off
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
	uint64_t tv_cur = 0llu;
	uint64_t tv_diff = 0llu;
	uint64_t tv_last = 0llu;
	uint64_t tv_sec = 0llu;
	uint64_t tv_usec = 0llu;
	uint32_t irq_flag = 0u;


	irq_flag = xos_disable_interrupts();
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	tv_sec = g_time_acore_boottime_sec;
	tv_usec = g_time_acore_boottime_usec;
	tv_last = g_tv_timesync_point;
	xos_restore_interrupts(irq_flag);

	tv_cur = xos_get_system_cycles();
	tv_diff = time_cycles_to_usecs(tv_cur - tv_last) + tv_usec;

	*sec = (uint32_t)(tv_sec + tv_diff / TIME_S_TOUS);
	*usec = (uint32_t)(tv_diff % TIME_S_TOUS);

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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void timesync_handler(timesync_event *evt)
{
	static uint64_t s_wait_sec = 0llu, s_wait_usec = 0llu;
	static uint64_t s_wait_syscnt = 0llu;

	uint32_t sec = evt->systime_sec;
	uint32_t nsec = evt->systime_nsec;
	uint32_t diff = evt->systime_diff;

	struct timeval tv;
	uint32_t vdsp_time_last_sec = 0;
	uint32_t vdsp_time_last_usec = 0;
	uint32_t acoretime_sec = sec;
	uint32_t acoretime_usec = nsec / CONST_1000;
	uint64_t offset_us = 0llu;
	uint64_t cur_syscnt = 0llu;

	(void)diff;
	if (1u == evt->systime_enable_flag) {
		get_cur_timeval(&tv);
		vdsp_time_last_sec = (uint32_t)tv.tv_sec;
		vdsp_time_last_usec = (uint32_t)tv.tv_usec;
		g_time_acore_offset_sec = (int32_t)acoretime_sec - (int32_t)vdsp_time_last_sec;
		g_time_acore_offset_usec = (int32_t)acoretime_usec - (int32_t)vdsp_time_last_usec;
	}

	if (1u == evt->boottime_enable_flag) {
		cur_syscnt = xos_get_system_cycles();
		switch (evt->timesync_ctrl_flag) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case TIMESYNC_FORCE_UPDATE :
			g_time_acore_boottime_sec = (uint64_t)evt->boottime_sec;
			g_time_acore_boottime_usec = (uint64_t)evt->boottime_usec;
			g_tv_timesync_point = cur_syscnt;
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case TIMESYNC_WAIT_UPDATE :
			s_wait_syscnt = cur_syscnt;
			s_wait_sec = (uint64_t)evt->boottime_sec;
			s_wait_usec = (uint64_t)evt->boottime_usec;
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case TIMESYNC_DONE_UPDATE :
			offset_us = time_cycles_to_usecs(cur_syscnt - s_wait_syscnt)
					+ (uint64_t)evt->boottime_usec;
			g_time_acore_boottime_sec = s_wait_sec + (offset_us + s_wait_usec) / TIME_S_TOUS;
			g_time_acore_boottime_usec = (offset_us + s_wait_usec) % TIME_S_TOUS;
			g_tv_timesync_point = cur_syscnt;
                    	break;
		default :
			//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
			break;
		}
	}
}

int32_t init_subsys_time()
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	struct timeval tv = { TIME_OFFSET_DEFAULT };
	set_start_timeval(&tv);
	settimeofday(&tv, NULL);

	return 0;
}
