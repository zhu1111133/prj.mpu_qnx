#ifndef DDR_VERSION_UTILS_QNX_H
#define DDR_VERSION_UTILS_QNX_H

#if defined __QNX__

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
#include "osal.h"
#include "qnx_cdev.h"
#include "sysfs.h"
#include "osal_fifo.h"


/* arm_smccc_smc */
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

asmlinkage void __arm_smccc_smc(unsigned long a0, unsigned long a1,
            unsigned long a2, unsigned long a3, unsigned long a4,
            unsigned long a5, unsigned long a6, unsigned long a7,
            struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);
asmlinkage void __arm_smccc_hvc(unsigned long a0, unsigned long a1,
            unsigned long a2, unsigned long a3, unsigned long a4,
            unsigned long a5, unsigned long a6, unsigned long a7,
            struct arm_smccc_res *res, struct arm_smccc_quirk *quirk);

/* log */

#define LOG_LEVEL_NONE			(0)
#define LOG_LEVEL_ERROR			(10)
#define LOG_LEVEL_NOTICE		(20)
#define LOG_LEVEL_WARNING		(30)
#define LOG_LEVEL_INFO			(40)
#define LOG_LEVEL_VERBOSE		(50)

#define LOG_LEVEL LOG_LEVEL_INFO
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define no_log(fmt, ...)				\
	do {						\
		if (false) {				\
			osal_pr_err(fmt, ##__VA_ARGS__);	\
		}					\
	} while (false)

#if LOG_LEVEL >= LOG_LEVEL_ERROR
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_err(fmt, ...) osal_pr_err("[E:%s:%d] " fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define pr_err(fmt, ...) no_log(fmt, ##__VA_ARGS__)
#endif

#if LOG_LEVEL >= LOG_LEVEL_NOTICE
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
# define pr_notice(fmt, ...) osal_pr_err("[N:%s:%d] " fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
# define pr_notice(fmt, ...) no_log(fmt, ##__VA_ARGS__)
#endif

#if LOG_LEVEL >= LOG_LEVEL_WARNING
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_warn(fmt, ...) osal_pr_warn("[W:%s:%d] " fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define pr_warn(fmt, ...) no_log(fmt, ##__VA_ARGS__)
#endif

#if LOG_LEVEL >= LOG_LEVEL_INFO
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define pr_info(fmt, ...) osal_pr_info("[I:%s:%d] " fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define pr_info(fmt, ...) no_log(fmt, ##__VA_ARGS__)
#endif

#if LOG_LEVEL >= LOG_LEVEL_VERBOSE
# define pr_verbose(fmt, ...) osal_pr_err("[V:%s:%d] " fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
# define pr_verbose(fmt, ...) no_log(fmt, ##__VA_ARGS__)
#endif

/* mem alloc/free */
#if !defined GFP_KERNEL
#define GFP_KERNEL OSAL_KMALLOC_KERNEL
#endif

#if !defined kzalloc
#define kzalloc osal_kzalloc_pmc
#endif

/**
 * @brief ddr version allocate physical continuous memory
 *
 * @param[in] size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *                   other OS can ignore this param
 * @return virutal address pointer.
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline void* ddr_version_kmalloc_pmc(size_t size, uint32_t unused)
{
	struct osal_qnx_alloc_head *head;
	uint32_t flags = (uint32_t)MAP_PRIVATE | (uint32_t)MAP_NOINHERIT | (uint32_t)MAP_PHYS | (uint32_t)MAP_ANON;
	uint32_t prot = (uint32_t)PROT_READ | (uint32_t)PROT_WRITE | (uint32_t)PROT_NOCACHE;
	void* vaddr;

	if (size <= 0UL)
		return NULL;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	vaddr = mmap(NULL, size + sizeof(*head) , (int)prot, (int)flags, NOFD, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if(vaddr == MAP_FAILED) {
		osal_pr_err("mmap_device_memory failed");
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	head = (struct osal_qnx_alloc_head *)vaddr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	head->vaddr = (uint64_t)vaddr;
	head->len = size + sizeof(*head);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	return vaddr + sizeof(*head);
}

/**
 * @brief ddr version allocate physical continuous memory and initialized with all 0
 *
 * @param[in]  size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *
 * @return virutal address pointer.
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline void* ddr_version_kzalloc_pmc(size_t size, uint32_t unused)
{
	void *p = ddr_version_kmalloc_pmc(size, 0);

	if (p != NULL)
		memset(p, 0, size);

	return p;
}

#if !defined kfree
#define kfree osal_kfree_pmc
#endif

/**
 * osal_atomic_dec_and_test - decrement and test
 * @v: pointer of type osal_atomic_t
 *
 * Atomically decrements @v by 1 and
 * returns true if the result is 0, or false for all other
 * cases.
 */
static inline bool osal_atomic_dec_and_test(osal_atomic_t *v)
{
	return osal_atomic_dec_return(v) == 0;
}

struct task_struct {
	osal_thread_t th;
	osal_thread_attr_t th_attr;
	//
	uint64_t pid;
	unsigned int __state;
	osal_atomic_t usage;
};

// task/thread
#define TASK_RUNNING			0x00000000U
#define TASK_INTERRUPTIBLE		0x00000001U
#define TASK_UNINTERRUPTIBLE	0x00000002U
#define A78_FUSA_FIFO_SIZE		128
#define TASK_NORMAL			(TASK_INTERRUPTIBLE | TASK_UNINTERRUPTIBLE)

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

static inline bool kthread_should_stop(void) {
	return false;
}

static inline struct task_struct* kthread_run(int32_t(*threadfn)(void*), void* data, const char *namefmt, ...) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS] ## violation reason SYSSW_V_21.3_01
	struct task_struct *t = calloc(sizeof(struct task_struct), 1);
	if (t == NULL) {
		return NULL;
	}

	get_task_struct(t);
	osal_thread_init(&t->th, &t->th_attr, threadfn, data);
	pthread_setname_np(t->th.handle, namefmt);
	t->__state = TASK_RUNNING;
	osal_thread_start(&t->th);
	return t;
}

static inline int kthread_stop(struct task_struct *t) {
	pthread_join(t->th.handle, NULL);  // not use osal_thread_destory
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	t->__state |= ~TASK_RUNNING;
	put_task_struct(t);
	return 0;
}

static int ddr_version_priv_enable(void)
{
	int ret;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_2);
	if(ret != EOK) {
		printf("res not ok, errno %d\n", errno);
		return ret;
	}
	return ret;
}

static inline unsigned long virt_to_phys(uint64_t address)
{
	uint64_t paddr = 0;
	int ret = 0;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	ret = mem_offset64((void*)address, NOFD, 1, (off64_t *) &paddr, NULL);
	if (ret) {
		osal_pr_err("virt_to_phys error:%d\n", ret);
		return 0;
	}

	return paddr;
}


#endif

#endif /* DDR_VERSION_UTILS_QNX_H */
