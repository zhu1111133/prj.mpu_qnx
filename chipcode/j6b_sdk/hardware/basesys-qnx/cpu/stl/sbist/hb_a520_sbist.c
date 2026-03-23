
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/***************************************************************************
 *	> File Name: hb_a520_sbist.c
 *	> Author: ping.li
 *	> Mail: ping.li@horizon.ai
 *	> Created Time: 2023-05-22
 *	> Func: Hobot a520ae sbist driver, which is for a520ae sbist el3 part.
 **************************************************************************/

/**
 * @file hb_a520_sbist.c
 *
 * @NO{S17E02C02}
 * @ASIL{D}
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/poll.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <ioctl.h>
#include <devctl.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include <of_fdt.h>
#include <hobot_diag.h>
#include <hobot_diag_id.h>
#include "osal.h"
#include "qnx_cdev.h"
#include "sysfs.h"
#include "hb_a520_sbist.h"
#include "osal_log_ctx.h"

#define CPU_AFINITY_MASK	0xFFF
#define CPU_AFINITY_OFFSET	0x8
#define BUF_LEN			128

/* debug marco */
#ifdef HOBOT_a520_SBIST_DEBUG
#define DEBUG(format, ...)							\
	osal_pr_info("%s, %d. " format "\n", __func__, __LINE__,	\
		##__VA_ARGS__)
#else
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define DEBUG(format, ...) osal_pr_info(""format "\n", ##__VA_ARGS__)
#endif


#ifdef __cplusplus
#define CPP_ASMLINKAGE		extern "C"
#else
#define CPP_ASMLINKAGE
#endif

#ifndef asmlinkage
#define asmlinkage CPP_ASMLINKAGE
#endif

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
struct arm_smccc_res {
	unsigned long a0;
	unsigned long a1;
	unsigned long a2;
	unsigned long a3;
};

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
struct arm_smccc_quirk {
	int	id;
	union {
		unsigned long a6;
	} state;
};

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
asmlinkage void __arm_smccc_smc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
asmlinkage void __arm_smccc_hvc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);

#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)

#define smp_processor_id() 0

static cpusbist_info_t *s_cpusbist;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static int is_first[CORE_MAX_NUM] = {1, 1, 1, 1};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static int core_index[CORE_MAX_NUM] = {0, 1, 2, 3};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static int is_enabled[CORE_MAX_NUM] = {0, 0, 0, 0};
static osal_spinlock_t sbist_lock;

static int hb_a520_sbist_oor(uint32_t cpu)
{
	uint32_t a1, a2;
	struct arm_smccc_res res;

	a1 = (uint32_t)s_cpusbist->case_start;
	a2 = (uint32_t)s_cpusbist->case_end;

	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
	arm_smccc_smc(HB_SIP_DIAG_CPU_SBIST, OOR_EVENT, cpu % 4U, a1, a2, 0, 0, 0, &res);
	if(res.a0 != 0U) {
		(void)diag_send_event_software((uint16_t)ModuleId_Subsysreg20, A520_SBIST_EVENT_ID, (uint8_t)CF_LEVEL, (uint8_t)EventStaFail);
		return -1;
	}

	//DEBUG("EL1 Cpu%d enters oor mode", cpu);
	return 0;
}

static int hb_a520_sbist_onl(uint32_t cpu)
{
	uint32_t a1, a2;
	struct arm_smccc_res res;

	/* When it's onlmode, Let's transform start and end in a new loop */
	if (cpu == 0U) {
		if (s_cpusbist->case_start == 0) {
			s_cpusbist->case_start = MAX_CASE_NUM / 2 + 1;
			s_cpusbist->case_end   = MAX_CASE_NUM;
		} else {
			s_cpusbist->case_start = 0;
			s_cpusbist->case_end   = MAX_CASE_NUM / 2;
		}
	}

	a1 = (uint32_t)s_cpusbist->case_start;
	a2 = (uint32_t)s_cpusbist->case_end;

	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
	arm_smccc_smc(HB_SIP_DIAG_CPU_SBIST, ONL_EVENT, cpu % 4U, a1, a2, 0, 0, 0, &res);
	if(res.a0 != 0U) {
		(void)diag_send_event_software((uint16_t)cpu + (uint16_t)A520_BASE_MODULE_ID, A520_SBIST_EVENT_ID, (uint8_t)CF_LEVEL, (uint8_t)EventStaFail);
		return -1;
	}

	//DEBUG("EL1 Cpu %d enters onl mode", cpu);
	return 0;
}


static int32_t cpusbist_thread_fun(void* data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	uint32_t cpu = *((uint32_t*)data);
	unsigned long flags;
	while(!osal_thread_should_stop(&s_cpusbist->sbist_thread[cpu])) {
		osal_complete_wait_interruptible_timeout(&s_cpusbist->sbist_complete[cpu], 100);
		if (is_enabled[cpu] == 1) {
			is_enabled[cpu] = 0;
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
			(void)ThreadCtl(_NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_2);
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
			(void)ThreadCtl(_NTO_TCTL_RUNMASK, (void *)BIT(cpu));

			osal_spin_lock_irqsave(&sbist_lock, &flags);
			/* online or out of running */
			if (is_first[cpu] == 0)
				hb_a520_sbist_onl(cpu);
			else {
				hb_a520_sbist_oor(cpu);
				is_first[cpu] = 0;
			}
			osal_spin_unlock_irqrestore(&sbist_lock, &flags);

			/* enable next core */
			if (cpu < (CORE_MAX_NUM - 1U)) {
				is_enabled[cpu + 1U] = 1;
				osal_complete(&s_cpusbist->sbist_complete[cpu + 1U]);
				osal_thread_start(&s_cpusbist->sbist_thread[cpu + 1U]);
			}
		}
	}
	return 0;
}

static int manage_thread_func(void *data)
{
	while(!osal_thread_should_stop(&s_cpusbist->manager_thread)) {
		//DEBUG("Start main thread");
		osal_msleep((uint32_t)s_cpusbist->interval);
		if (s_cpusbist->is_disabled == 0) {
			is_enabled[0] = 1;
			osal_complete(&s_cpusbist->sbist_complete[0]);
			osal_thread_start(&s_cpusbist->sbist_thread[0]);
		}
	}

	return 0;
}

static ssize_t disabled_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%d\n", s_cpusbist->is_disabled);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return 0;
	}

	return (ssize_t)strlen(buf);
}

static ssize_t disabled_store(struct device *dev, struct device_attribute *attr,
				const char *buf, size_t count)
{
	int32_t ret;
	int32_t val = 0;

	ret = sscanf(buf, "%d", &val);
	if (ret < 0) {
		DEBUG("Sscanf failed!\n");
		return (ssize_t)-1;
	}

	s_cpusbist->is_disabled = val;
	return (ssize_t)strlen(buf);
}

static ssize_t interval_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	if (buf == NULL)
		return 0;
	int32_t ret = snprintf(buf, BUF_LEN, "%d\n", s_cpusbist->interval);
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return 0;
	}

	return (ssize_t)strlen(buf);
}

static ssize_t interval_store(struct device *dev, struct device_attribute *attr,
				const char *buf, size_t count)
{
	int32_t ret;
	int32_t val = 0;

	ret = sscanf(buf, "%d", &val);

	if ((ret < 0) || (val > CPU_POLLING_MAX) || (val < CPU_POLLING_MIN)) {
		DEBUG("Sscanf failed or input wrong!\n");
		return (ssize_t)-1;
	}

	s_cpusbist->interval = val;
	return (ssize_t)strlen(buf);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(disabled, 0660, disabled_show, disabled_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(interval, 0660, interval_show, interval_store);

static struct attribute *sbist_attributes[] = {
	&dev_attr_disabled.attr,
	&dev_attr_interval.attr,
	NULL,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static const struct attribute_group sbist_group = {
	.attrs = sbist_attributes,
};
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int __init hb_a520_sbist_probe(struct platform_device *pdev)
{
	int32_t ret = 0;
	uint32_t index;
	osal_thread_attr_t attr_main;
	osal_thread_attr_t attr_sbist;
	struct device *dev = &pdev->dev;

	DEBUG("Enter hb_a520_sbist_probe");

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	s_cpusbist = (cpusbist_info_t *)osal_kmalloc(sizeof(cpusbist_info_t), (int32_t)OSAL_KMALLOC_KERNEL);
	if (s_cpusbist == NULL) {
		DEBUG("Malloc failed\n");
		return -0;
	}

	osal_spin_init(&sbist_lock);

	/* init s_cpusbist */
	s_cpusbist->is_disabled = 0;
	s_cpusbist->case_start  = MIN_CASE_NUM;
	s_cpusbist->case_end    = MAX_CASE_NUM;
	s_cpusbist->interval    = CPU_POLLING_INTERVAL;

	/* create manager thread, bind it on main cpu and wake up it */
	memset(&attr_main, 0, sizeof(attr_main));
	ret = snprintf(attr_main.name, sizeof(attr_main.name), "main_sbist");
	if (ret <= 0) {
		osal_pr_err("snprintf failed\n");
		return 0;
	}

	ret = osal_thread_init(&s_cpusbist->manager_thread, &attr_main, manage_thread_func, NULL);

	/* create per cpu task */
	for (index = 0; index < CORE_MAX_NUM; index++) {
		memset(&attr_sbist, 0, sizeof(attr_sbist));
		ret = snprintf(attr_sbist.name, sizeof(attr_sbist.name), "cpusbist%u", index);
		if (ret <= 0) {
			osal_pr_err("snprintf failed\n");
			return -1;
		}

		ret = osal_complete_init(&s_cpusbist->sbist_complete[index]);
		ret = osal_thread_init(&s_cpusbist->sbist_thread[index], &attr_sbist, cpusbist_thread_fun, &core_index[index]);
	}

	ret = osal_thread_start(&s_cpusbist->manager_thread);

	(void)sysfs_create_group(&dev->kobj, &sbist_group);

	return ret;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
int main(int argc, char **argv)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device_sysfs("a520_sbist", NULL, hb_a520_sbist_probe, "/sys/class/cpusbist");
	//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (pdev) {
		DEBUG("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		DEBUG("Can not find a520_sbist device\n");
	}

	while (1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}
