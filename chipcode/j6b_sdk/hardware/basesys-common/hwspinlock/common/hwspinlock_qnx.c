/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hwspinlock_qnx.c
 *
 * @NO{S17E09C04U}
 * @ASIL{B}
 */

#include <hobot_diag.h>
#include <hobot_diag_id.h>

#include "hwspinlock_qnx.h"

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define HWLOCK_INS_NUM (2)
#else
#define HWLOCK_INS_NUM (3)
#endif

static struct spinlock_base_info {
	void *pa_base; /**< reg base pa */
	void *va_base; /**< reg base va */
} base_info[HWLOCK_INS_NUM] = {
	{(void *)BPU_INS0_BASE},
	{(void *)CPU_INS0_BASE},
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	{(void *)CPU_INS1_BASE},
#endif
};

static uint16_t fusa_module_id[HWLOCK_INS_NUM] = {
	ModuleId_Hwspinlock0,
	ModuleId_Hwspinlock1,
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	ModuleId_Hwspinlock2,
#endif
};

__attribute__ ((constructor))
static void hw_hwlock_base_init()
{
	for (int i = 0; i < sizeof(base_info)/sizeof(base_info[0]); i++) {
		diag_report_probe_sta(fusa_module_id[i], MODULE_STATE_BEGIN);
		base_info[i].va_base = osal_iomap((uint64_t)base_info[i].pa_base, 0x10000);
		diag_report_probe_sta(fusa_module_id[i], MODULE_STATE_END);
	}
}

__attribute__ ((destructor))
static void hw_hwlock_base_uninit()
{
	for (int i = 0; i < sizeof(base_info)/sizeof(base_info[0]); i++) {
		diag_report_remove_sta(fusa_module_id[i], MODULE_STATE_BEGIN);
		osal_iounmap(base_info[i].va_base);
		diag_report_remove_sta(fusa_module_id[i], MODULE_STATE_END);
	}
}

void* hw_get_hwlock_base_qnx(uint32_t lock_id)
{
	void *lock_id_va_base = NULL;

	if ((lock_id >= BPU_INS0_BASE_ID) &&
	    (lock_id < BPU_INS0_BASE_ID + NUM_HWLOCK_BPU_INS0)) {
		lock_id_va_base = base_info[0].va_base + (lock_id - BPU_INS0_BASE_ID) * SINGLE_LOCK_SIZE;
	}
	else if ((lock_id >= CPU_INS0_BASE_ID) &&
		(lock_id < CPU_INS0_BASE_ID + NUM_HWLOCK_CPU_INS0)) {
		lock_id_va_base = base_info[1].va_base + (lock_id - CPU_INS0_BASE_ID) * SINGLE_LOCK_SIZE;
	}
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	else if ((lock_id >= CPU_INS1_BASE_ID) &&
		(lock_id < CPU_INS1_BASE_ID + NUM_HWLOCK_CPU_INS1)) {
		lock_id_va_base = base_info[2].va_base + (lock_id - CPU_INS1_BASE_ID) * SINGLE_LOCK_SIZE;
	}
#endif

	return lock_id_va_base;
}
