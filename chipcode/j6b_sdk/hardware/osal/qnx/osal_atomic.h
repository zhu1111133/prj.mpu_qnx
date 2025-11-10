/*
 * Copyright 2022, Horizon Robotics
 */

#ifndef __OSAL_QNX_ATOMIC_H__
#define __OSAL_QNX_ATOMIC_H__

#include "../common/inc/osal_common_atomic.h"
#include <stdatomic.h>


/**
 * @brief set a value to an atomic variable
 *
 * @param[in]  var_ptr: atomic variable address
 * @param[in]  i: value to set to atomic variable
 */
static inline void osal_atomic_set (osal_atomic_t *var_ptr, int32_t i)
{
	osal_cmn_atomic_set(var_ptr, i);
}

/**
 * @brief increase 1 to an atomic variable
 *
 * @param[in]  var_ptr: atomic variable pointer to increase
 */
static inline void osal_atomic_inc (osal_atomic_t *var_ptr)
{
	osal_cmn_atomic_add(var_ptr, 1);
}

/**
 * @brief decrease 1 to an atomic variable
 *
 * @param[in]  var_ptr: atomic variable pointer to decrease
 */
static inline void osal_atomic_dec (osal_atomic_t *var_ptr)
{
	osal_cmn_atomic_sub(var_ptr, 1);
}

/**
 * @brief add a value an atomic variable
 *
 * @param[in]  var_ptr: atomic variable pointer to decrease
 */
static inline void osal_atomic_add (int32_t val, osal_atomic_t *var_ptr)
{
	osal_cmn_atomic_add(var_ptr, val);
}

/**
 * @brief read integer value of an atomic variable
 *
 * @param[in]  var_ptr: atomic variable pointer to read
 *
 * @return integer value read from an atomic pointer
 */
static inline int32_t osal_atomic_read (osal_atomic_t *var_ptr)
{
	return osal_cmn_atomic_read(var_ptr);
}

/**
 * @brief decrease 1 to an atomic variable and return the new value
 *
 * @param[in]  var_ptr: atomic variable pointer to decrease
 *
 * @return integer value after decreased 1
 */
static inline int32_t osal_atomic_dec_return (osal_atomic_t *var_ptr)
{
	return osal_cmn_atomic_dec_return(var_ptr);
}

/**
 * @brief increase 1 to an atomic variable and return the new value
 *
 * @param[in]  var_ptr: atomic variable pointer to increase
 *
 * @return integer value after increased 1
 */
static inline int32_t osal_atomic_inc_return (osal_atomic_t *var_ptr)
{
	return osal_cmn_atomic_inc_return(var_ptr);
}

/**
 * @brief compare and set new value if equal
 *
 * @param[in]  var_ptr: atomic variable pointer to increase
 * @param[in]  oldp: old value pionter
 * @param[in]   new: new value trying to set
 *
 * @param[out] oldp: output the value of v.
 *
 * @return true is *v and *oldp are equal, false if *v and *oldp are not equal.
 */
static inline bool osal_atomic_try_cmpxchg(osal_atomic_t *var_ptr, int32_t *old, int32_t new_val)
{
    int32_t expected = *old;
    bool result = atomic_compare_exchange_strong(var_ptr, &expected, new_val);
    if (!result) {
        *old = expected;
    }
    return result;
}

#endif
