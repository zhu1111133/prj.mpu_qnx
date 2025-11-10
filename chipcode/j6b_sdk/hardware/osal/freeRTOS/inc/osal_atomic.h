/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_ATOMIC_H__
#define __OSAL_ATOMIC_H__

#include "osal_common_atomic.h"

void osal_atomic_set(osal_atomic_t *p, int32_t v);
void osal_atomic_inc(osal_atomic_t *p);
void osal_atomic_dec(osal_atomic_t *p);
void osal_atomic_add(int32_t value, osal_atomic_t *p);
int32_t osal_atomic_read(osal_atomic_t *p);
int32_t osal_atomic_dec_return(osal_atomic_t *p);
int32_t osal_atomic_inc_return(osal_atomic_t *p);

#endif //__OSAL_ATOMIC_H__
