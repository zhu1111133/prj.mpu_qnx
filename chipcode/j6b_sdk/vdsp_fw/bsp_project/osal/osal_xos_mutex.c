#include "osal_mutex.h"

void osal_mutex_init(osal_mutex_t *lock)
{
	xos_mutex_create(lock, 0, 0);
}

void osal_mutex_lock(osal_mutex_t *lock)
{
	xos_mutex_lock(lock);
}

void osal_mutex_unlock(osal_mutex_t *lock)
{
	xos_mutex_unlock(lock);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void osal_mutex_deinit(osal_mutex_t *lock)
{
	xos_mutex_delete(lock);
}
