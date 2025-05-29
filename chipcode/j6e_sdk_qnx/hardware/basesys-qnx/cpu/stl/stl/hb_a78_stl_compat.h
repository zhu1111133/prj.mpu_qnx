#ifndef DRIVERS_HOBOT_A78_STL_COMPAT_H_
#define DRIVERS_HOBOT_A78_STL_COMPAT_H_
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
#include "osal_fifo.h"
#include <regmap.h>
#include "hb_a78_stl.h"

static void cpus_read_lock(void){};
static void cpus_read_unlock(void){};
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
static unsigned long msecs_to_jiffies(int ms){return ms;};

struct task_struct {
	osal_thread_t th;
	osal_thread_attr_t th_attr;
	//
	uint64_t pid;
	unsigned int __state;
	osal_atomic_t usage;
};

// task/thread
#define TASK_RUNNING			0x00000000
#define TASK_INTERRUPTIBLE		0x00000001
#define TASK_UNINTERRUPTIBLE		0x00000002
#define A78_FUSA_FIFO_SIZE		128
#define TASK_NORMAL			(TASK_INTERRUPTIBLE | TASK_UNINTERRUPTIBLE)

#ifdef HOBOT_A78_SBIST_DEBUG
#define DEBUG(format, ...) osal_pr_err(""format "\n", ##__VA_ARGS__)
#else
#define DEBUG(format, ...)
#endif

static inline void hb_a78_fifo_init(osal_fifo_t* stl_fifo)
{
	static void *kfifo_buffer = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	kfifo_buffer = osal_kmalloc(A78_FUSA_FIFO_SIZE * sizeof(struct diag_cb_info), (int32_t)OSAL_KMALLOC_KERNEL);
	if (kfifo_buffer == NULL) {
		DEBUG("kfifo_buffer allocate fail\n");
		return;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_fifo_init(stl_fifo, kfifo_buffer, A78_FUSA_FIFO_SIZE * sizeof(struct diag_cb_info));
}

static inline struct task_struct *get_task_struct(struct task_struct *t) {
	osal_atomic_inc(&t->usage);
	return t;
}
static inline void put_task_struct(struct task_struct *t) {
	if (0 == osal_atomic_dec_return(&t->usage)) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS] ## violation reason SYSSW_V_21.3_01
		free(t);
	}
}
static inline struct task_struct* kthread_run(int32_t(*threadfn)(void*), void* data, const char *namefmt, ...) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS] ## violation reason SYSSW_V_21.3_01
	struct task_struct *t = calloc(sizeof(struct task_struct), 1);
	get_task_struct(t);
	osal_thread_init(&t->th, &t->th_attr, threadfn, data);
	pthread_setname_np(t->th.handle, namefmt);
	t->__state = TASK_RUNNING;
	osal_thread_start(&t->th);
	return t;
}

static inline bool kthread_should_stop(void) {
	return false;
}

#define init_completion osal_complete_init

#define wait_for_completion_interruptible_timeout osal_complete_wait_interruptible_timeout

#define kfifo_is_full osal_fifo_is_full

#define kfifo_is_empty osal_fifo_is_empty

#define msleep osal_msleep

#define udelay osal_udelay

#define complete osal_complete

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

asmlinkage void __arm_smccc_smc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);
asmlinkage void __arm_smccc_hvc(unsigned long a0, unsigned long a1,
			unsigned long a2, unsigned long a3, unsigned long a4,
			unsigned long a5, unsigned long a6, unsigned long a7,
			struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);

#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)

#define HB_SIP_DIAG_CPU_STL     0x82000022

typedef struct stl_info {
	int cpuid;
	inject_error_t inject_info;
} stl_info_t;

typedef void (*smp_call_func_t)(void *info);

static inline int32_t manage_thread_func(void* data)
{
	struct arm_smccc_res res;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	stl_info_t* stl_info = (stl_info_t*)data;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	(void)ThreadCtl(_NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_2);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	(void)ThreadCtl(_NTO_TCTL_RUNMASK, (void *)BIT(stl_info->cpuid));
	arm_smccc_smc(HB_SIP_DIAG_CPU_STL, stl_info->inject_info.sel, \
			stl_info->inject_info.err, 0, 0, 0, 0, 0, &res);

	return 0;
}


static inline int smp_call_function_single(int cpuid, smp_call_func_t func, void *info, int wait)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
	stl_info_t* stl_info;
	osal_thread_t* thread;
	osal_thread_attr_t* attr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	inject_error_t* inject_info = (inject_error_t*)info;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	stl_info = osal_kzalloc(sizeof(stl_info_t), OSAL_KMALLOC_KERNEL);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	thread   = osal_kzalloc(sizeof(osal_thread_t), OSAL_KMALLOC_KERNEL);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	attr     = osal_kzalloc(sizeof(osal_thread_attr_t), OSAL_KMALLOC_KERNEL);

	stl_info->cpuid = cpuid;
	stl_info->inject_info.err 	= inject_info->err;
	stl_info->inject_info.sel 	= inject_info->sel;

	memset(attr, 0, sizeof(osal_thread_attr_t));
	snprintf(attr->name, sizeof(attr->name), "smp_func");

	ret = osal_thread_init(thread, attr, manage_thread_func, stl_info);
	if (ret != 0) {
		DEBUG("osal_thread_init failed\n");
		//coverity[resource_leak], ## violation reason:
		//coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
		return -1;
	}
	ret = osal_thread_start(thread);
	if (ret != 0) {
		DEBUG("osal_thread_start failed\n");
		return -1;
	}

	return 0;
}

#endif