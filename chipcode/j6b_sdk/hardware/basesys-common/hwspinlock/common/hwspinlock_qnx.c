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
#include "hb_powman.h"

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define HWLOCK_INS_NUM (2)
#else
#define HWLOCK_INS_NUM (3)
#endif

static struct spinlock_base_info {
	void *pa_base; /**< reg base pa */
	void *va_base; /**< reg base va */
	struct hb_powman *powman; /**< reg base va */
	struct device hwlock_dev; /**< no need init */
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

static int32_t hb_hwlock_suspend(struct device *dev)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	hwlock_dbg("hwspinlock suspended\n");

	return 0;
}

static int32_t hb_hwlock_resume(struct device *dev)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	hwlock_dbg("hwspinlock resumed\n");

	return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hb_powman_pm_ops hwlock_pm_ops = {
	.suspend = hb_hwlock_suspend,
	.resume = hb_hwlock_resume,
};

__attribute__ ((constructor))
static void hw_hwlock_base_init()
{
	int i = 0;;
	char name[NAME_MAX_LEN];

	for (i = 0; i < sizeof(base_info)/sizeof(base_info[0]); i++) {
		diag_report_probe_sta(fusa_module_id[i], MODULE_STATE_BEGIN);
		base_info[i].va_base = osal_iomap((uint64_t)base_info[i].pa_base, 0x10000);
		(void)snprintf(name, NAME_MAX_LEN, "spinlock%d_%d", i, getpid());
		base_info[i].powman = hb_powman_register(&base_info[i].hwlock_dev, name,
			(int32_t)HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST + 90, &hwlock_pm_ops);
		if (IS_ERR_OR_NULL(base_info[i].powman)) {
			osal_iounmap(base_info[i].va_base);
			break;
		}
		diag_report_probe_sta(fusa_module_id[i], MODULE_STATE_END);
	}

	if (i < sizeof(base_info)/sizeof(base_info[0])) {
		for (int j = 0; j < i; j++) {
			hb_powman_unregister(base_info[i].powman);
			osal_iounmap(base_info[i].va_base);
		}
	}
}

__attribute__ ((destructor))
static void hw_hwlock_base_uninit()
{
	for (int i = 0; i < sizeof(base_info)/sizeof(base_info[0]); i++) {
		if (IS_ERR_OR_NULL(base_info[i].powman)) {
			continue;
		}
		diag_report_remove_sta(fusa_module_id[i], MODULE_STATE_BEGIN);
		hb_powman_unregister(base_info[i].powman);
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
