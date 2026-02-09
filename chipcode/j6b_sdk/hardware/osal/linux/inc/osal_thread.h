/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_THREAD_H__
#define __OSAL_THREAD_H__

#include <linux/kthread.h>
#include <linux/sched.h>
#include <linux/version.h>
#include <uapi/linux/sched/types.h>

#define OSAL_THREAD_DEFAULT_NAME "osal_thread"
#define OSAL_THREAD_NAME_MAX_LEN 16

#define OSAL_THREAD_PRI_LOWEST 1
#define OSAL_THREAD_PRI_IRQ 50
#define OSAL_THREAD_PRI_HIGHEST 99

#define OSAL_THREAD_AFFINITY_NONE 0xff

typedef int32_t osal_threadfn_t(void *data);

#define OSAL_SCHED_NORMAL SCHED_NORMAL
#define OSAL_SCHED_FIFO SCHED_FIFO
#define OSAL_SCHED_RR SCHED_RR

/**
 * @struct osal_thread_attr_s
 * @brief Define the osal thread attritbue structure.
 * @NO{S21E13C13U}
 */
typedef struct osal_thread_attr_s {
	uint32_t stack_size;  /**< stack size is ignored in Linux */
	uint8_t sched_policy;
	uint8_t priority;
	uint8_t affinity;
	char name[OSAL_THREAD_NAME_MAX_LEN];
} osal_thread_attr_t;

/**
 * @struct osal_thread_s
 * @brief Define the osal thread handle struct.
 * @NO{S21E13C13U}
 */
typedef struct osal_thread_s {
	struct task_struct *ptask;
} osal_thread_t;

/**
 * @NO{S21E13C13U}
 * @ASIL{B}
 * @brief create a thread and set attritubes
 *
 * @param[in]    thread: thread instance, can't be NULL
 * @param[in]      attr: attribute pointer, can be NULL
 * @param[in]  threadfn: thread function, can't be NULL
 * @param[in]      data: thread function parameter, can be NULL
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline int32_t osal_thread_init(osal_thread_t *thread,
				       osal_thread_attr_t *attr,
				       osal_threadfn_t threadfn, void *data)
{
	struct sched_attr lnx_attr;
	char *thread_name;

	memset(&lnx_attr, 0, sizeof(lnx_attr));

	if (NULL == attr) {
		lnx_attr.sched_policy = (uint32_t)SCHED_NORMAL;
		lnx_attr.sched_nice = 0;
		thread_name = OSAL_THREAD_DEFAULT_NAME;
	} else {
		if (attr->sched_policy > (uint8_t)SCHED_RR) {
			pr_err("%s: sched policy invalid, only support NORMAL,FIFO,RR\n", __func__);
			return -EINVAL;
		}

		if (attr->priority > ((uint8_t)MAX_RT_PRIO-(uint8_t)1)) {
			pr_err("%s: sched priority out of range, max:%d\n", __func__, MAX_RT_PRIO-1);
			return -EINVAL;
		}

		lnx_attr.sched_policy = attr->sched_policy;
		lnx_attr.sched_priority = attr->priority;

		thread_name = attr->name;
	}

	thread->ptask = kthread_create(threadfn, data, thread_name);

	if (IS_ERR_OR_NULL(thread->ptask)) {
		pr_err("osal_thread create failed, ret %ld\n", PTR_ERR(thread->ptask));
		thread->ptask = NULL;
		return -EINVAL;
	}

	return sched_setattr_nocheck(thread->ptask, &lnx_attr);
}

/**
 * @NO{S21E13C13U}
 * @ASIL{B
 * @brief start to run the thread
 *
 * @param[in]  p: thread instance, can't be NULL
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline int32_t osal_thread_start(osal_thread_t *p)
{
	if (p == NULL || p->ptask == NULL) {
		pr_err("osal_thread_start invalid param\n");
		return -EINVAL;
	}

	(void)wake_up_process(p->ptask);

	return 0;
}

/**
 * @NO{S21E13C13U}
 * @ASIL{B}
 * @brief check if the current thread should stop,
 *        use it as a condition of thread loop.
 *
 * @param[in]  p: thread instance, can't be NULL
 *
 * @retval 1: should stop
 * @retval 0: shouldn't stop
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline bool osal_thread_should_stop(osal_thread_t *p)
{
	return kthread_should_stop();
}

/**
 * @NO{S21E13C13U}
 * @ASIL{B}
 * @brief set thread should_stop status and wait the thread to exit
 *
 * @param[in]  p: thread instance, can't be NULL
 *
 * @retval : return the return value of thread function
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline int32_t osal_thread_destory(osal_thread_t *p)
{
	int32_t ret;

	if (p == NULL || p->ptask == NULL) {
		pr_err("osal_thread destory invalid param\n");
		return -EINVAL;
	}

	ret = kthread_stop(p->ptask);
	memset(p, 0, sizeof(*p));

	return ret;
}

/**
 * @NO{S21E13C13U}
 * @ASIL{B}
 * @brief return pid of thread
 *
 * @param[in]  p: thread instance, can't be NULL
 *
 * @retval :  = 0: thread is not created
 *            > 0: pid of thread
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t osal_thread_id(osal_thread_t *p)
{
	pid_t ret;
	if (p == NULL || p->ptask == NULL)
		return 0;

	ret = task_pid_nr(p->ptask);

	if (ret < 0)
		ret = 0;

	return (uint32_t)ret;
}


#endif
