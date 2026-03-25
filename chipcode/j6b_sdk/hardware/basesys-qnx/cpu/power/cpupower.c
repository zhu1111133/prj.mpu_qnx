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
#include <sys/syspage.h>
#include "osal.h"
#include "qnx_cdev.h"
#include "osal_log_ctx.h"
#include "sysfs.h"
#include "hb_powman.h"
#include "psci.h"

#define HB_POWER_OFF            0U
#define MAX_CPUS		4U

typedef struct poweroff_info {
	uint32_t cpuid;
	uint32_t type;
	uint64_t mpidr;
} poweroff_info_t;

static uint64_t get_mpidr() {
    unsigned long mpidr;
    __asm__ volatile("MRS %0, MPIDR_EL1" : "=r" (mpidr));
    return mpidr;
}

static inline int32_t hb_poweroff_thread_func(void* data)
{
	uint32_t state;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	poweroff_info_t* poweroff_info = (poweroff_info_t*)data;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	(void)ThreadCtl(_NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_2);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	(void)ThreadCtl(_NTO_TCTL_RUNMASK, (void *)BIT(poweroff_info->cpuid));

	switch (poweroff_info->type) {
	case HB_POWER_OFF:
		poweroff_info->mpidr = get_mpidr();
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		state = PSCI_POWER_STATE_TYPE_POWER_DOWN << PSCI_0_2_POWER_STATE_TYPE_SHIFT;
		psci_0_2_cpu_off(state);
		break;

	default:
		//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
		break;
	}

	return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hb_poweroff_cpu(poweroff_info_t* poweroff_info)
{
	int32_t ret = 0;
	osal_thread_t* thread;
	osal_thread_attr_t attr = {0};

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	thread = osal_kzalloc(sizeof(osal_thread_t), OSAL_KMALLOC_KERNEL);
	if (thread == NULL) {
		printf("osal_kzalloc thread failed\n");
		return -1;
	}

	//coverity[cert_err33_c_violation:SUPPRESS]
	ret = snprintf(attr.name, sizeof(attr.name), "cpuoff_func%u", poweroff_info->cpuid);
	if (ret <= 0) {
		osal_free(thread);
		printf("snprintf failed\n");
		return -1;
	}
	//coverity[cert_exp34_c_violation:SUPPRESS]
	ret = osal_thread_init(thread, &attr, hb_poweroff_thread_func, poweroff_info);
	if (ret != 0) {
		osal_free(thread);
		printf("osal_thread_init failed\n");
		return -1;
	}

	ret = osal_thread_start(thread);
	if (ret != 0) {
		osal_free(thread);
		printf("osal_thread_start failed\n");
		return -1;
	}

	return 0;
}

static int32_t hb_poweroff_all_cpus(void* priv_data)
{
	int32_t ret;
	uint32_t cpu;
	uint32_t cur_cpu  = 0;
	uint32_t timeout;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	poweroff_info_t* poweroff_info = (poweroff_info_t*)priv_data;

	// Step1: Must do jobs on core0
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	(void)ThreadCtl(_NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_2);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	(void)ThreadCtl(_NTO_TCTL_RUNMASK, (void *)BIT(cur_cpu));

	// Step2: Core0 let other cpus poweroff
	for (cpu = 0U; cpu < MAX_CPUS; cpu++) {
		if (cpu == cur_cpu)
			continue;

		poweroff_info[cpu].mpidr = 0U;
		poweroff_info[cpu].cpuid = cpu;
		poweroff_info[cpu].type  = HB_POWER_OFF;
		ret = hb_poweroff_cpu(&poweroff_info[cpu]);
		if (ret != 0)
			printf("Cpu[%d] poweroff failed\n", cpu);
	}

	// Step3: Core0 check other cpus poweroff
	for (cpu = 0U; cpu < MAX_CPUS; cpu++) {
		if (cpu == cur_cpu)
			continue;

		timeout = 0U;
		ret = PSCI_0_2_AFFINITY_LEVEL_ON;
		while ((ret != PSCI_0_2_AFFINITY_LEVEL_OFF) && (timeout < 1000U)) {
			timeout++;
			osal_msleep(1);
			if (poweroff_info[cpu].mpidr == 0U && timeout > 100U) {
				printf("Cpu[%d] poweroff mpidr get failed\n", cpu);
				continue;
			}

			ret = psci_affinity_info(poweroff_info[cpu].mpidr, 0);
			if (timeout > 100U) {
				printf("Cpu[%d] poweroff check ret=%d\n", cpu, ret);
			}
		}

		if (timeout == 1000U) {
			printf("Cpu[%d] poweroff check failed\n", cpu);
			return -1;
		}

	}

	return 0;
}

static int32_t cpupower_suspend(struct device *dev)
{
	int32_t ret;

	ret = hb_poweroff_all_cpus(dev->priv_data);
	if (ret != 0) {
		printf("hobot suspend for %s %d failed\n", dev->name, getpid());
		return -1;
	}

	return 0;
}

static int32_t cpupower_resume(struct device *dev)
{
	osal_pr_info("hobot resume for %s %d\n", dev->name, getpid());
	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS] ## violation reason SYSSW_V_8.9_01
struct hb_powman_pm_ops pm_ops = {
	.suspend = cpupower_suspend,
	.resume = cpupower_resume,
};

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t main(int argc, char **argv)
{
	struct device *dev;
	char name[NAME_MAX_LEN];
	struct hb_powman *powman;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	dev = (struct device *)osal_malloc(sizeof(struct device));
	if (dev == NULL)
		return -ENOMEM;

	(void)snprintf(name, NAME_MAX_LEN, "cpupower");

	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	poweroff_info_t* poweroff_info = osal_kzalloc(sizeof(poweroff_info_t) * MAX_CPUS, OSAL_KMALLOC_KERNEL);

	dev->priv_data = poweroff_info;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_01
	powman = hb_powman_register(dev, name, HB_PM_PRIORITY_LOWEST, &pm_ops);

	while (1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS] ## violation reason SYSSW_V_2.1_01
	hb_powman_unregister(powman);

	return 0;
}
