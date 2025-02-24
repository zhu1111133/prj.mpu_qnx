#include "osal.h"
#include "osal_test.h"

osal_thread_t thread1;
osal_thread_t thread2;

static int32_t thread1_func(void *data)
{
	osal_thread_t *thread = (osal_thread_t *)data;
	int32_t i = 0;
	int32_t tid = 0;

	while (!osal_thread_should_stop(thread)) {
#ifdef __LINUX__
		tid = task_pid_nr(current);
#endif
#ifdef __QNX__
		tid = getpid();
#endif
		osal_pr_info("thread %d loop %d\n", tid, i++);
		osal_msleep(10);
	}

	osal_pr_info("thread %d exited\n", tid);

	return 0;
}

void test_osal_thread(void)
{
	osal_thread_attr_t attr;
	int ret;
	ret = osal_thread_id(&thread1);
	CHECK_RESULT(1, ret == 0, ret);
	ret = osal_thread_init(&thread1, NULL, thread1_func, &thread1);
	CHECK_RESULT(2, ret == 0, ret);

	ret = osal_thread_start(NULL);
	CHECK_RESULT(3, ret == -EINVAL, ret);
	ret = osal_thread_start(&thread1);
	CHECK_RESULT(4, ret == 0, ret);

	ret = osal_thread_id(&thread1);
	CHECK_RESULT(5, ret > 0, ret);

	memset(&attr, 0, sizeof(attr));
	attr.sched_policy = OSAL_SCHED_FIFO;
	attr.priority = 12;
	strncpy(attr.name, "osal_test_thread", sizeof(attr.name));
	ret = osal_thread_init(&thread2, &attr, thread1_func, &thread2);
	CHECK_RESULT(6, ret == 0, ret);
	ret = osal_thread_start(&thread2);
	CHECK_RESULT(7, ret == 0, ret);

	osal_msleep(100);

	ret = osal_thread_destory(NULL);
	CHECK_RESULT(8, ret == -EINVAL, ret);

	ret = osal_thread_destory(&thread1);
	CHECK_RESULT(9, ret == 0, ret);

	ret = osal_thread_destory(&thread2);
	CHECK_RESULT(10, ret == 0, ret);

	ret = osal_thread_id(&thread1);
	CHECK_RESULT(11, ret == 0, ret);
	ret = osal_thread_id(&thread1);
	CHECK_RESULT(12, ret == 0, ret);
}
