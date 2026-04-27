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
#include "dsp_log.h"

#define HB_LOG_LEVEL_DEFAULT INFO_TYPE_LEVEL
#define HB_LOG_BUFFER (256U)
#define ROUNDUP_VAL (32)

/**
 * The safety mode does not support the --whole-archive option.
 * Therefore, some functions or variables need to be called to ensure that the relevant file is properly linked.
 * Currently, only J6B is required to activate the safety mode, while J6EP does not need to do so.
*/
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
extern struct remote_resource_table resources;
void *force_ref_var0 = &resources;
extern const struct xthal_MPU_entry __xt_mpu_init_table[];
void *force_ref_var1 = (void *)&__xt_mpu_init_table;
extern void __reset_hook(void);
void * force_ref_fun0 = &__reset_hook;
extern void uart_init(void);
void * force_ref_fun1 = &uart_init;
#endif

/**
 * Purpose: Key word for different log level
 * Value: NA
 * Range: NA
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
static uint8_t type_tab[] = {UINT8_C('E'), UINT8_C('W'), UINT8_C('I'), UINT8_C('D')};

static struct hb_vdsp_log_attr log_attr = {
	.level = HB_LOG_LEVEL_DEFAULT,
	.uart = { 0, -1, },// default disabled vdsp_fw log to uart, ref: J6PSOLUTIO-1350
	.shm = { 1, -1, },
};

struct hb_vdsp_log_attr* hb_vdsp_get_log_attr()
{
	return &log_attr;
}

static inline bool log_level_policy(uint8_t l, uint8_t r)
{
	return l >= r;
}

/**
 * @NO{S05E03C01U}
 * @ASIL{B}
 * @brief check log whether need output with this level
 *
 * @param[in] level: level of the log want to output
 *
 * @retval true: need output
 * @retval false: don't output
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 */
static inline bool hb_vdsp_log_need_output(uint8_t level)
{
	if (log_attr.uart.state == 0 && log_attr.shm.state == 0) {
		return false;
	}
	if ((log_attr.uart.level == -1 && log_attr.shm.level == -1)
	    && !log_level_policy((uint8_t)log_attr.level, level)) {
		return false;
	}

	return true;
}

static inline uint32_t vdsp_log_round_up(uint32_t n_div_round_up, uint32_t dcount)
{
	return ((((uint32_t)n_div_round_up) + ((uint32_t)dcount) - 1u) / ((uint32_t)dcount)) * ((uint32_t)dcount);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline void vdsp_log_send_to_acore(const uint8_t *data, uint32_t num)
{
	static uint8_t *log_shmem = (uint8_t*)&_logbuffer_start;
	uint8_t *p;
	uint32_t write_index = 0, pos, free_log, ps;
	uint32_t len, need_write;
	uint32_t dsp_id;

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
		(void)vdsp_vic_int_to_acore(dsp_id, IPI_REASON_LOG);
	}
}

void log_change_console_level(int32_t type)
{
	if ((ERR_TYPE_LEVEL <= type) && (type <= DBG_TYPE_LEVEL)) {
		log_attr.level = type;
	}
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_log_get_console_level(void)
{
	return log_attr.level;
}

void vdsp_log_print(uint8_t type, const char *format, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list args;
	uint32_t size = 0, time_s = 0, time_us = 0;
	char hobot_log_buf[HB_LOG_BUFFER] = {0};

	if (format == NULL) {
		printf("[DSP%d-E][%5u.%06u] HOBOT_LOG IS NULL !!!\n", xthal_get_prid(), time_s, time_us);
		return;
	}

	if (!hb_vdsp_log_need_output(type)) {
		return;
	}

	hb_get_timestamp_us(&time_s, &time_us, (uint32_t)TIMESTAMP_REMOTE_BOOTTIME);

	size += (uint32_t)snprintf(&hobot_log_buf[size], sizeof(hobot_log_buf), "[DSP%d-%c][%5u.%06u] ",
		      xthal_get_prid(), type_tab[type], time_s, time_us);

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(args, format);/*PRQA S 5140*/
	size += (uint32_t)vsnprintf(&hobot_log_buf[size], sizeof(hobot_log_buf) - size, format, args);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(args);
	if (size >= sizeof(hobot_log_buf)) {
		printf("[DSP%d-E][%5u.%06u] HOBOT_LOG HAS BEEN TRUNCATED !!! size(%d)>=count(%d) \"%s\"\n",
		       xthal_get_prid(), time_s, time_us, size, sizeof(hobot_log_buf), hobot_log_buf);
		size = sizeof(hobot_log_buf);
	}

	// output to acore log buffer
	if ((0 != log_attr.shm.state)
        && log_level_policy((uint8_t)(log_attr.shm.level != -1 ? log_attr.shm.level : log_attr.level), type)) {
		vdsp_log_send_to_acore((uint8_t*)hobot_log_buf, size);
	}

	// output to uart
	if ((0 != log_attr.uart.state)
        && log_level_policy((uint8_t)(log_attr.uart.level != -1 ? log_attr.uart.level : log_attr.level), type)) {
		printf("%s", hobot_log_buf);
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
__attribute__((noinline, optnone)) void hobot_memcpy(uint8_t *dst, const uint8_t *src,uint32_t len)
{
	volatile uint8_t *p_d;
	const uint8_t *p_s;
	uint32_t tmp = len;

	p_d = dst;
	p_s = src;
	while(tmp != 0U) {
		tmp = tmp-1U;
		*p_d = *p_s;
		(void)*p_d; //readback
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		p_d = p_d+1;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		p_s = p_s+1;
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
__attribute__((noinline, optnone)) void hobot_memset(uint8_t *dst, uint8_t val,uint32_t len)
{
	volatile uint8_t *p_d;
	uint32_t tmp = 0;

	p_d = dst;
	while(tmp != len) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		*(p_d + tmp) = val;
		(void)*(p_d + tmp); //readback
		tmp = tmp + 1U;
	}
}
