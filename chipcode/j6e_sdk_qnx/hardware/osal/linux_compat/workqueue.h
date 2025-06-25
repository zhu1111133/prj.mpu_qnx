#ifndef __LINUX_COMPAT_WORKQUEUE_H__
#define __LINUX_COMPAT_WORKQUEUE_H__

#include "osal.h"

struct task_struct;

#define create_singlethread_workqueue(name) \
	alloc_workqueue(name, 0, 1)
#define create_workqueue(name) \
	alloc_workqueue(name, 0, 1)
struct workqueue_struct {
	osal_list_head_t work_list;
	osal_thread_t thd;
	osal_sem_t sem;
	osal_spinlock_t lock;
};
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct work_struct {
	 //coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	 osal_list_head_t list;
	 void (*func)(struct work_struct *work);
	 void *data;
	 bool in_list;
};


static inline bool freezing(struct task_struct *p)
{
	return false;
}

static inline bool set_freezable(void) {
	return false;
}

#define INIT_WORK(work, fn)			\
	do {								\
		(work)->func = (fn);				\
		(work)->list.next = &(work)->list;	\
		(work)->list.prev = &(work)->list;	\
		(work)->in_list = false; \
	} while (0)

static inline int32_t workqueue_thread(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct workqueue_struct *wq = (struct workqueue_struct *)data;
	struct work_struct *work, *work_next;
	int ret;
	uint64_t flags;

	while (!osal_thread_should_stop(&wq->thd)) {
		ret = osal_sema_down_interruptible(&wq->sem);
		if (ret != 0) {
			osal_pr_err("workqueue thread is interrupted by signal\n");
			break;
		}
		osal_spin_lock_irqsave(&wq->lock, &flags);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		osal_list_for_each_entry_safe(work, work_next, &wq->work_list, list) {
			work->func(work);
			osal_list_del(&work->list);
			work->in_list = false;
		}
		osal_spin_unlock_irqrestore(&wq->lock, &flags);
	}

	return 0;
}

static inline struct workqueue_struct *alloc_workqueue(const char *fmt,
			unsigned int flags, int max_active)

{
	osal_thread_attr_t attr;
	struct workqueue_struct *wq;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	wq = osal_malloc(sizeof(*wq));
	(void)osal_sema_init(&wq->sem, 0);
	osal_list_head_init(&wq->work_list);
	osal_spin_init(&wq->lock);
	memset(&attr, 0, sizeof(attr));
	snprintf(attr.name, sizeof(attr.name) - 1UL,	fmt);
	attr.priority = 15;
	attr.sched_policy = OSAL_SCHED_FIFO;

	if (osal_thread_init(&wq->thd, &attr, workqueue_thread, wq) != 0) {
		osal_pr_err("Failed to create workqueue thread!!\n");
		return NULL;
	}
	(void)osal_thread_start(&wq->thd);
	return wq;
}

static inline void destroy_workqueue(struct workqueue_struct *wq)
{
	(void)osal_thread_destory(&wq->thd);
	osal_free(wq);
}

static inline bool queue_work(struct workqueue_struct *wq,
			      struct work_struct *work)
{
	uint64_t flags;
	osal_spin_lock_irqsave(&wq->lock, &flags);
	if (work->in_list == true) {
		osal_spin_unlock_irqrestore(&wq->lock, &flags);
		return true;
	}
	osal_list_add_tail(&work->list, &wq->work_list);
	work->in_list = true;
	osal_sema_up(&wq->sem);
	osal_spin_unlock_irqrestore(&wq->lock, &flags);
	return true;
}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
extern struct workqueue_struct *system_wq;

static inline bool alloc_system_wq()
{
	system_wq = alloc_workqueue("system_wq", 0, 1);
	return system_wq != NULL;
}

static inline bool schedule_work(struct work_struct *work)
{
	return queue_work(system_wq, work);
}

static inline bool cancel_work_sync(struct work_struct *work)
{
	/*need implement*/
	osal_pr_warn("cancel_work_sync is not implemented\n");
	return true;
}


#endif

