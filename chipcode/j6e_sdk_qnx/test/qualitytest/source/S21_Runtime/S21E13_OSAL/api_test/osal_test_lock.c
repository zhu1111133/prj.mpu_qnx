#include "osal.h"
#include "osal_test.h"

osal_mutex_t mtx;
osal_spinlock_t test_slock;
osal_raw_spinlock_t test_rlock;

osal_sem_t test_sem;

void test_osal_mutex(void)
{
	int32_t ret;
	osal_mutex_init(&mtx);

	osal_mutex_lock(&mtx);
	osal_mutex_unlock(&mtx);

	ret = osal_mutex_trylock(&mtx);
	CHECK_RESULT(1, ret == 1, ret);
	osal_mutex_unlock(&mtx);

}

void test_osal_spinlock(void)
{
	int32_t ret;
	uint64_t flags;
	osal_spin_init(&test_slock);

	osal_spin_lock(&test_slock);
	osal_spin_unlock(&test_slock);

	osal_spin_lock_irqsave(&test_slock, &flags);
	osal_spin_unlock_irqrestore(&test_slock, &flags);

	ret = osal_spin_trylock(&test_slock);
	CHECK_RESULT(1, ret == 1, ret);
	ret = osal_spin_trylock(&test_slock);
	CHECK_RESULT(2, ret == 0, ret);

	osal_spin_unlock(&test_slock);
}

void test_osal_raw_spinlock(void)
{
	uint64_t flags;
	osal_raw_spin_init(&test_rlock);

	osal_raw_spin_lock(&test_rlock);
	osal_raw_spin_unlock(&test_rlock);

	osal_raw_spin_lock_irqsave(&test_rlock, &flags);
	osal_raw_spin_unlock_irqrestore(&test_rlock, &flags);
}


//TODO: test multiple thread
void test_osal_semaphore(void)
{
	osal_sema_init(&test_sem, 1);
	osal_sema_down_timeout(&test_sem, 1000);
	osal_sema_up(&test_sem);
}

void test_osal_lock(void)
{
	test_osal_mutex();
	test_osal_spinlock();
	test_osal_raw_spinlock();
	test_osal_semaphore();
}
