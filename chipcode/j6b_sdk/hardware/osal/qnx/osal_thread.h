/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_THREAD_H__
#define __OSAL_QNX_THREAD_H__
#include <sched.h>
#include <pthread.h>

#define OSAL_THREAD_DEFAULT_NAME   "osal_thread"
#define OSAL_THREAD_NAME_MAX_LEN   16

#define OSAL_THREAD_PRI_LOWEST     1
#define IOCTL_THREAD_PRI           50
#define OSAL_THREAD_PRI_MONITOR    100
#define OSAL_THREAD_PRI_IRQ        200
#define OSAL_THREAD_PRI_HIGHEST    253

#define OSAL_THREAD_AFFINITY_NONE  0xff

typedef int32_t osal_threadfn_t(void* data);

#define OSAL_SCHED_NORMAL 0
#define OSAL_SCHED_FIFO   SCHED_FIFO
#define OSAL_SCHED_RR     SCHED_RR


typedef struct {
    uint32_t stack_size;
    uint8_t  sched_policy;
    uint8_t  priority;
    uint8_t  affinity;
    char     name[OSAL_THREAD_NAME_MAX_LEN];
}  osal_thread_attr_t;

typedef struct {
   //coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
   pthread_t handle;
   osal_sem_t start_sem;
   osal_threadfn_t *fn;
   void *data;
   bool stop;
} osal_thread_t;



static inline void _osal_thread_exit_signal_handler(int arg)
{
    printf("Received signal to exit\n");
    pthread_exit(NULL);
}


static inline void* __osal_threadfn_t(void* data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	osal_thread_t *th = (osal_thread_t *)data;

	/* FIXME SIGUSR1 maybe conflicted with other user in this process */
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	signal(SIGUSR1, _osal_thread_exit_signal_handler);

	osal_sema_down_interruptible(&th->start_sem);

	(void)th->fn(th->data);

	return NULL;
}



/**
 * @brief create a thread and set attritubes
 *
 * @param[in]    thread: thread instance, can't be NULL
 * @param[in]      attr: attribute pointer, can be NULL
 * @param[in]  threadfn: thread function, can't be NULL
 * @param[in]      data: thread function parameter, can be NULL
 *
 * @retval =0: success
 * @retval <0: failure
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static inline int32_t osal_thread_init(osal_thread_t *thread,
                osal_thread_attr_t *attr, osal_threadfn_t threadfn, void *data)
{
	int ret;
	int policy;
	pthread_attr_t pattr;
	struct sched_param param;

	memset(&param, 0, sizeof(param));
	ret = pthread_attr_init(&pattr);
	if (ret != 0) {
		osal_pr_err("failed to init pthread attr, ret %d\n", ret);
		return -ret;
	}

	osal_sema_init(&thread->start_sem, 0);
	thread->fn = threadfn;
	thread->data = data;

	if (attr != NULL) {
		if (attr->sched_policy > (uint8_t)SCHED_RR) {
			osal_pr_err("%s: sched policy invalid, only support NORMAL,FIFO,RR\n", __func__);
			return -EINVAL;
		}

		if (attr->priority > ((uint8_t)OSAL_THREAD_PRI_HIGHEST)) {
			osal_pr_err("%s: sched priority out of range, max:%d\n", __func__, (uint8_t)OSAL_THREAD_PRI_HIGHEST);
			return -EINVAL;
		}

		if ((ret = pthread_attr_setinheritsched(
			&pattr, PTHREAD_EXPLICIT_SCHED)) != 0) {
			osal_pr_err("failed to pthread_attr_setinheritsched ret %d\n", ret);
			return -ret;
		}
		switch (attr->sched_policy ) {
			case OSAL_SCHED_FIFO:
				policy = SCHED_FIFO;
				break;
			case OSAL_SCHED_RR:
				policy = SCHED_RR;
				break;
			default:
				policy = 0;
		}
		if (policy != 0)
			ret = pthread_attr_setschedpolicy(&pattr, policy);
		if (ret != 0) {
			osal_pr_err("failed to set pthread attr ret:%d\n", ret);
			return -ret;
		}

		if (attr->priority > 0U) {
			param.sched_priority = (int)attr->priority;
			pthread_attr_setschedparam(&pattr, &param);
		}

		if (attr->stack_size > 0U) {
			pthread_attr_setstacksize(&pattr, attr->stack_size);
		} else {
			/* stack size aligned to linux*/
			pthread_attr_setstacksize(&pattr, 64 * 1024);
		}
	}

	ret = pthread_create(&thread->handle, &pattr, __osal_threadfn_t, thread);
	if (ret != 0) {
		osal_pr_err("failed to create pthread, ret %d\n", ret);
		return -ret;
	}
	if ((attr != NULL) && (0U != strlen(attr->name))) {
		attr->name[OSAL_THREAD_NAME_MAX_LEN - 1] = '\0';
		(void)pthread_setname_np(thread->handle, attr->name);
	}
	ret = pthread_attr_destroy(&pattr);
	if (ret != 0) {
		osal_pr_err("failed to destroy pthread attr, ret %d\n", ret);
		return -ret;
	}

	return 0;

}

/**
 * @brief start to run the thread
 *
 * @param[in]  p: thread instance, can't be NULL
 *
 * @retval =0: success
 * @retval <0: failure
 */
static inline int32_t osal_thread_start(osal_thread_t *th)
{
	if (th == NULL) {
		osal_pr_err("osal_thread_start thread is NULL\n");
		return -EINVAL;
	}

	th->stop = false;
	osal_sema_up(&th->start_sem);
	return 0;
}


/**
 * @brief check if the current thread should stop,
 *        use it as a condition of thread loop.
 *
 * @param[in]  p: thread instance, can't be NULL
 *
 * @retval 1: should stop
 * @retval 0: shouldn't stop
 */
static inline bool osal_thread_should_stop(osal_thread_t *th)
{
	if (th == NULL)
		return true;

	if (!th->stop)
		return false;
	else
		return true;
}

/**
 * @brief set thread should_stop status and wait the thread to exit
 *
 * @param[in]  p: thread instance, can't be NULL
 *
 * @retval : return the return value of thread function
 */
static inline int32_t osal_thread_destory(osal_thread_t *th)
{
	if (th == NULL)
		return -EINVAL;

	th->stop = true;

	pthread_cancel(th->handle);
	pthread_join(th->handle, NULL);

	memset(th, 0, sizeof(*th));

	return 0;
}

static inline uint32_t osal_thread_id(osal_thread_t *p)
{
	return (uint32_t)p->handle;
}

#endif
