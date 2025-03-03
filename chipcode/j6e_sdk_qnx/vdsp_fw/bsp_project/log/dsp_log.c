/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <stdint.h>
#include <string.h>
#include <sys/time.h>
#include <stdio.h>
#include <unistd.h>
#include <xtensa/xos.h>
#include <xtensa/xtutil.h>
#include "platform.h"
#include "hb_hardware_cfg.h"
#include "hb_vdsp_log.h"
#include "hb_time_sync.h"
#include "hb_hwspinlock.h"

#define HOBOT_LOG_BUFFER (256U)
#define DSP_FORMAT       "[DSP%d-%c]["
#define ROUNDUP_VAL      (32)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define HB_SECTION_T(S)  __attribute__((__section__(#S)))
#define HB_LOGMEM        HB_SECTION_T(.logbuffer)

/**
 * Purpose: Store log data in the logbuffer section
 * Value: NA
 * Range: NA
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint8_t HB_LOGMEM log_shmem[DSP_LOG_SIZE] = {0};

/**
 * Purpose: Key word for different log level
 * Value: NA
 * Range: NA
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
static uint8_t type_tab[] = {UINT8_C('E'), UINT8_C('W'), UINT8_C('I'), UINT8_C('D')};

/**
 * Purpose: Default console log level
 * Value: NA
 * Range: NA
 * Attention: NA
 */
static int32_t current_console_level = INFO_TYPE_LEVEL;

static inline uint32_t vdsp_log_round_up(uint32_t n_div_round_up, uint32_t dcount)
{
	return ((((uint32_t)n_div_round_up) + ((uint32_t)dcount) - 1u) / ((uint32_t)dcount)) * ((uint32_t)dcount);
}

static inline void vdsp_log_send_to_acore(const uint8_t *data, uint32_t num)
{
	uint8_t *p;
	uint32_t write_index = 0, pos, free_log, ps;
	uint32_t len, need_write;
	uint32_t dsp_id;
	int32_t ret;

	ps = xos_disable_interrupts();
	if (xthal_get_prid() == NUM_VDSP0) {
		hb_hwspinlock_lock(HW_SPINLOCK_ID_VDSP0_SHM_LOG, 50, (uint32_t)SWLOCK_MODE);
	} else {
		hb_hwspinlock_lock(HW_SPINLOCK_ID_VDSP1_SHM_LOG, 50, (uint32_t)SWLOCK_MODE);
	}
	write_index = mbox_log_get_idx();
	write_index = vdsp_log_round_up(write_index, ROUNDUP_VAL);

	// free_log = DSP_LOG_SIZE;
	pos = write_index % DSP_LOG_SIZE;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	p = (uint8_t *)(log_shmem + pos);
	len = num;
	if (((len + write_index) / DSP_LOG_SIZE) == (write_index / DSP_LOG_SIZE)) {
		hobot_memcpy(p, data, len);
		free_log = vdsp_log_round_up(len, ROUNDUP_VAL) - len;
		if (free_log != 0U) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			hobot_memset(p + len, 0, free_log);
		}
	} else {
		need_write = DSP_LOG_SIZE - (write_index % DSP_LOG_SIZE);
		hobot_memcpy(p, data, need_write);
		p = (uint8_t *)(log_shmem);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		data = data + need_write;
		need_write = len - need_write;
		hobot_memcpy(p, data, need_write);

		free_log = vdsp_log_round_up(len, ROUNDUP_VAL) - len;
		if (free_log != 0U) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			hobot_memset(p + need_write, 0, free_log);
		}
	}
	free_log = vdsp_log_round_up(write_index + len, ROUNDUP_VAL);

	if (xthal_get_prid() == NUM_VDSP0) {
		hb_hwspinlock_unlock(HW_SPINLOCK_ID_VDSP0_SHM_LOG);
	} else {
		hb_hwspinlock_unlock(HW_SPINLOCK_ID_VDSP1_SHM_LOG);
	}

	mbox_log_set_idx(free_log);
	xos_restore_interrupts(ps);

	if (mbox_log_ready()) {
		dsp_id = xthal_get_prid();
		ret = vdsp_vic_int_to_acore(dsp_id, IPI_REASON_LOG);
		if(ret) {
			printf("vdsp_vic_int_to_acore failed, ret = %d\n", ret);
		}
	}
}

void log_change_console_level(int32_t type)
{
	if ((type >= ERR_TYPE_LEVEL) && (type <= DBG_TYPE_LEVEL)) {
		current_console_level = type;
	}
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_log_get_console_level(void)
{
	return current_console_level;
}

void vdsp_log_print(uint8_t type, const char *format, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list args;
	uint32_t size, count, time_s = 0, time_us = 0;
	int32_t p = 0;

	uint32_t *p_s = &time_s, *p_us = &time_us;
	char hobot_log_buf[HOBOT_LOG_BUFFER] = {0};

	if (format == NULL) {
		printf("[DSP%d-E]HOBOT_LOG IS NULL !!!\n", xthal_get_prid());
		return;
	}

	if (current_console_level < (int32_t)type) {
		return;
	}

	hb_get_timestamp_us(p_s, p_us, (uint32_t)TIMESTAMP_REMOTE_BOOTTIME);

	p += snprintf(&hobot_log_buf[p], sizeof(hobot_log_buf), DSP_FORMAT,
		xthal_get_prid(), type_tab[type]);

	p += snprintf(&hobot_log_buf[p], HOBOT_LOG_BUFFER - (uint32_t)p, "%5u.%06u] ", time_s, time_us);

	count = HOBOT_LOG_BUFFER - (uint32_t)p;

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(args, format);/*PRQA S 5140*/
	size = (uint32_t)vsnprintf(&hobot_log_buf[p], count, format, args);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(args);
	if (size >= count) {
		printf("[DSP%d-W]HOBOT_LOG HAS BEEN TRUNCATED !!!\n", xthal_get_prid());
		size = count;
	}

	// output to acore log buffer
	vdsp_log_send_to_acore((const uint8_t *)hobot_log_buf, ((uint32_t)p + size));

	// output to uart
	printf("%s", hobot_log_buf);
}
