/**
 * @file regmap-ipc_qnx.h
 *
 * @NO{S18E15C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef _REGMAP_IPC_QNX_H
#define _REGMAP_IPC_QNX_H

#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>

#include <osal.h>

#include <regmap.h>

#define EXPORT_SYMBOL_GPL(func)

#ifdef REGMAP_DEBUG
#define regmap_dbg(fmt, ...)	osal_pr_debug("regmap: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define regmap_dbg(fmt, ...) do {} while(0)
#endif
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define regmap_err(fmt, ...)	osal_pr_err("regmap: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define regmap_info(fmt, ...)	osal_pr_info("regmap: %s()[%d] info : "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_warn(fmt, ...)  	osal_pr_warn("regmap: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__)

#define for_each_possible_cpu(cpu)	for ((cpu) = 0; (cpu) < 1; (cpu)++)
#define for_each_online_cpu(cpu)	for ((cpu) = 0; (cpu) < 1; (cpu)++)
#define for_each_present_cpu(cpu)	for ((cpu) = 0; (cpu) < 1; (cpu)++)
#define per_cpu_ptr(data, cpu) (data)
#define smp_processor_id() (0)
#define num_possible_cpus() (6)

#define devm_alloc_percpu(dev, type)      \
	((__typeof__(type) __percpu *)__devm_alloc_percpu((dev), sizeof(type)))

void *__devm_alloc_percpu(struct device *dev, size_t size);

#ifdef __cplusplus
#define CPP_ASMLINKAGE		extern "C"
#else
#define CPP_ASMLINKAGE
#endif

#ifndef asmlinkage
#define asmlinkage CPP_ASMLINKAGE
#endif

struct arm_smccc_res {
	unsigned long a0;
	unsigned long a1;
	unsigned long a2;
	unsigned long a3;
};

struct arm_smccc_quirk {
	int	id;
	union {
		unsigned long a6;
	} state;
};

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
asmlinkage void __arm_smccc_smc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
asmlinkage void __arm_smccc_hvc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);

#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)
#define arm_smccc_hvc(...) __arm_smccc_hvc(__VA_ARGS__, NULL)


int regmap_ipc_probe(struct platform_device *pdev);


static inline void migrate_disable(void)
{
}
static inline void migrate_enable(void)
{
}

#endif // _REGMAP_IPC_QNX_H
