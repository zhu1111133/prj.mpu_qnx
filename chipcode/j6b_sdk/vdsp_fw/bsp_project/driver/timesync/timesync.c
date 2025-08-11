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

#define TIMESYNC_RTC_RETRY	(3U)
// #define DBG_TIMESYNC

static volatile int32_t g_time_acore_offset_sec = 0;
static volatile int32_t g_time_acore_offset_usec = 0;
static volatile uint32_t g_time_acore_boottime_sec = 0;
static volatile uint32_t g_time_acore_boottime_usec = 0;
static struct timeval g_tv_timesync_point;
// ref: xos_timeofday.c
static uint32_t g_time_offset_s = 1388534400UL;

static int32_t get_timestamp_from_systime(uint32_t *sec, uint32_t *usec)
{
	struct timeval tv;
	int32_t tmp_sec;
	int32_t tmp_usec;
	int32_t usec_add = 0;
	volatile int32_t local_time_acore_offset_sec;
	volatile int32_t local_time_acore_offset_usec;

	gettimeofday(&tv, NULL);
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
	tv.tv_sec = (time_t)tmp_sec;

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
	tv.tv_sec = (time_t)tmp_sec;

	return tv;
}

static int32_t get_timestamp_from_boottime(uint32_t *sec, uint32_t *usec)
{
	struct timeval tv_cur;
	struct timeval tv_diff;
	struct timeval tv;

	tv.tv_sec = (time_t)g_time_acore_boottime_sec;
	tv.tv_usec = (suseconds_t)g_time_acore_boottime_usec;

	gettimeofday(&tv_cur, NULL);
	tv_diff = timeval_sub(tv_cur, g_tv_timesync_point);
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

	(void)diff;

	gettimeofday(&tv, NULL);
	vdsp_time_last_sec = (uint32_t)tv.tv_sec;
	vdsp_time_last_usec = (uint32_t)tv.tv_usec;

	if (1u == evt->systime_enable_flag) {
		g_time_acore_offset_sec = (int32_t)acoretime_sec - (int32_t)vdsp_time_last_sec;
		g_time_acore_offset_usec = (int32_t)acoretime_usec - (int32_t)vdsp_time_last_usec;
	}

	if (1u == evt->boottime_enable_flag) {
		g_time_offset_s = 0;
		g_time_acore_boottime_sec = evt->boottime_sec;
		g_time_acore_boottime_usec = evt->boottime_usec;
	}

	g_tv_timesync_point = tv;
}

int32_t init_subsys_time()
{
	struct timeval tv = { (time_t)g_time_offset_s };
	settimeofday(&tv, NULL);

	return 0;
}
