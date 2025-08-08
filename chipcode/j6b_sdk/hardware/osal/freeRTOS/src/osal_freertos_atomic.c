#include "FreeRTOS.h"
#include "task.h"
#include "osal_atomic.h"

void osal_atomic_set(osal_atomic_t *p, int32_t v)
{
    taskENTER_CRITICAL(); // disable interrupt

    // set value
    *p = v;

    taskEXIT_CRITICAL(); // enable interrupt
}

void osal_atomic_inc(osal_atomic_t *p)
{
    taskENTER_CRITICAL(); // disable interrupt

    // set value
    *p += 1;

    taskEXIT_CRITICAL(); // enable interrupt
}

void osal_atomic_dec(osal_atomic_t *p)
{
    taskENTER_CRITICAL(); // disable interrupt

    // set value
    *p -= 1;

    taskEXIT_CRITICAL(); // enable interrupt
}

void osal_atomic_add(int32_t value, osal_atomic_t *p)
{
    taskENTER_CRITICAL(); // disable interrupt

    // set value
    *p += value;

    taskEXIT_CRITICAL(); // enable interrupt

}

int32_t osal_atomic_read(osal_atomic_t *p)
{
    int32_t val = 0;
    taskENTER_CRITICAL(); // disable interrupt

    // get value
    val = *p;

    taskEXIT_CRITICAL(); // enable interrupt
    return val;
}
int32_t osal_atomic_dec_return(osal_atomic_t *p)
{
    int32_t val = 0;
    taskENTER_CRITICAL(); // disable interrupt

    *p -= 1;
    val = *p;

    taskEXIT_CRITICAL(); // enable interrupt
    return val;
}

int32_t osal_atomic_inc_return(osal_atomic_t *p)
{
    int32_t val = 0;
    taskENTER_CRITICAL(); // disable interrupt

    *p += 1;
    val = *p;

    taskEXIT_CRITICAL(); // enable interrupt
    return val;
}


