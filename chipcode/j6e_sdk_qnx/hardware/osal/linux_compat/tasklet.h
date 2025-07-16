#ifndef __LINUX_COMPAT_TASKLET_H__
#define __LINUX_COMPAT_TASKLET_H__

#include "osal.h"

struct tasklet_struct {
	 osal_thread_t thd;
	 osal_sem_t sem;
	 void (*func)(uint64_t);
	 void *data;
};

static inline int32_t tasklet_thread(void *data)
{
   //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
   struct tasklet_struct *tasklet = (struct tasklet_struct *)data;
   int ret;

   while (!osal_thread_should_stop(&tasklet->thd)) {
       ret = osal_sema_down_interruptible(&tasklet->sem);
       if (ret != 0) {
           osal_pr_err("tasklet thread is interrupted by signal\n");
           break;
       }
       //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
       tasklet->func((uint64_t)tasklet->data);
   }

   return 0;
}

static inline void tasklet_init(struct tasklet_struct *t,
	void (*func)(uint64_t), uint64_t data)
{
	osal_thread_attr_t attr;
	if ((t == NULL) || (func == NULL))
		return;

	(void)osal_sema_init(&t->sem, 0);
	memset(&attr, 0, sizeof(attr));
	snprintf(attr.name, sizeof(attr.name) - 1UL,	"tasklet");
	attr.priority = OSAL_THREAD_PRI_IRQ - 2;
	attr.sched_policy = OSAL_SCHED_FIFO;
	t->func = func;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	t->data = (void *)data;
	if (osal_thread_init(&t->thd, &attr, tasklet_thread, t) != 0) {
		osal_pr_err("Failed to create tasklet thread!!\n");
		return;
	}
	(void)osal_thread_start(&t->thd);
}

static inline void tasklet_kill(struct tasklet_struct *t)
{
	(void)osal_thread_destory(&t->thd);
	memset(t, 0, sizeof(*t));

}

static inline void tasklet_schedule(struct tasklet_struct *t)
{
	osal_sema_up(&t->sem);
}

#endif

