/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_FIFO_H__
#define __OSAL_QNX_FIFO_H__

#include <osal_spinlock.h>
#include "../common/inc/osal_common_fifo.h"


/**
 * @brief initialize a fifo instance with pre-allocated buffer
 *
 * @param[in]   fifo: fifo instance to initialize
 * @param[in] buffer: buffer used to store fifo data
 * @param[in]   size: buffer size to use, will be down-aligned to 2^n size
 *
 * @retval =0: success
 * @retval <0: failure
 */
static inline int32_t osal_fifo_init(osal_fifo_t *fifo, void *buffer, uint32_t size)
{
	return osal_cmn_fifo_init(fifo, buffer, size);
}

/**
 * @brief initialize a fifo instance with new allocated memory
 *
 * @param[in]   fifo: fifo instance to initialize
 * @param[in]   size: size to allocated, will be up-aligned to 2^n size
 * @param[in]  flags: memory allocation flags
 *
 * @retval =0: success
 * @retval <0: failure
 */
static inline int32_t osal_fifo_alloc(osal_fifo_t *fifo, uint32_t size, uint32_t flags)
{
	return osal_cmn_fifo_alloc(fifo, size, OSAL_KMALLOC_KERNEL);
}

/**
 * @brief free memory of fifo
 *
 * @param[in]  fifo: fifo instance to operate
 */
static inline void osal_fifo_free(osal_fifo_t *fifo)
{
	osal_cmn_fifo_free(fifo);
}

/**
 * @brief add memory to fifo
 *
 * @param[in]   fifo: fifo instance to operate
 * @param[in]    buf: memory pointer to add to fifo
 * @param[in]    len: length of memory to add
 *
 * @retval [0-len] sizeof memory added
 */
static inline uint32_t osal_fifo_in(osal_fifo_t *fifo, void *buf, uint32_t len)
{
	return osal_cmn_fifo_in(fifo, buf, len);
}

/**
 * @brief add memory to fifo
 *
 * @param[in]   fifo: fifo instance to operate
 * @param[in]    buf: memory pointer to add to fifo
 * @param[in]    len: length of memory to add
 * @param[in]  slock: spinlock pointer to use when operating the fifo
 *
 * @retval [0-len] sizeof memory added
 */
static inline uint32_t osal_fifo_in_spinlocked(osal_fifo_t *fifo, void *buf,
				uint32_t len, osal_spinlock_t *slock)
{
	return osal_cmn_fifo_in_spinlocked(fifo, buf, len, slock);
}


/**
 * @NO{S21E13C12U}
 * @ASIL{B}
 * @brief remove memory from fifo
 *
 * @param[in]   fifo: fifo instance to operate
 * @param[in]    buf: memory pointer to remove from fifo
 * @param[in]    len: length of memory to remove
 *
 * @retval [0-len] sizeof memory removed
 */
static inline uint32_t osal_fifo_out_spinlocked(osal_fifo_t *fifo, void *buf,
				uint32_t len, osal_spinlock_t *slock)
{
	return osal_cmn_fifo_out_spinlocked(fifo, buf, len, slock);
}

/**
 * @brief remove memory from fifo
 *
 * @param[in]   fifo: fifo instance to operate
 * @param[in]    buf: memory pointer to remove from fifo
 * @param[in]    len: length of memory to remove
 *
 * @retval [0-len] sizeof memory removed
 */
static inline uint32_t osal_fifo_out(osal_fifo_t *fifo, void *buf, uint32_t len)
{
	return osal_cmn_fifo_out(fifo, buf, len);
}

/**
 * @brief remove memory from fifo
 *
 * @param[in]   fifo: fifo instance to operate
 * @param[in]    buf: memory pointer to remove from fifo
 * @param[in]    len: length of memory to remove
 *
 * @retval [0-len] sizeof memory removed
 */
static inline uint32_t osal_fifo_out_peek(osal_fifo_t *fifo, void *buf, uint32_t len)
{
	return osal_cmn_fifo_out_peek(fifo, buf, len);
}


/**
 * @ASIL{B}
 * @brief skip number of bytes in fifo
 *
 * @param[in]   fifo: fifo instance to operate
 * @param[in]      n: number of bytes skip
 *
 * @retval [0-len] number of bytes skipped
 */
static inline void osal_fifo_skip_n(osal_fifo_t *fifo, uint32_t n)
{
       osal_cmn_fifo_skip_n(fifo, n);
}

/**
 * @brief reset the fifo instance
 *
 * @param[in]   fifo: fifo instance to operate
 */
static inline void osal_fifo_reset(osal_fifo_t *fifo)
{
	osal_cmn_fifo_reset(fifo);
}

/**
 * @brief check if the fifo is initialized
 *
 * @param[in]   fifo: fifo instance to operate
 *
 * @return true of initialized or false if not intializaed
 */
static inline bool osal_fifo_initialized(osal_fifo_t *fifo)
{
	return osal_cmn_fifo_initialized(fifo);
}

/**
 * @brief check if the fifo is full
 *
 * @param[in]   fifo: fifo instance to operate
 *
 * @return true if full or false if not full
 */
static inline bool osal_fifo_is_full(osal_fifo_t *fifo)
{
	return osal_cmn_fifo_is_full(fifo);
}

/**
 * @brief check if the fifo is empty
 *
 * @param[in]   fifo: fifo instance to operate
 *
 * @return true of empty or false if not empty
 */
static inline bool osal_fifo_is_empty(osal_fifo_t *fifo)
{
	return osal_cmn_fifo_is_empty(fifo);
}

/**
 * @brief check if the fifo is empty with spinlock
 *
 * @param[in]   fifo: fifo instance to operate
 * @param[in]  slock: spinlock pointer to use when operating the fifo
 *
 * @return true of empty or false if not empty
 */
static inline bool osal_fifo_is_empty_spinlocked(osal_fifo_t *fifo, osal_spinlock_t *slock)
{
	return osal_cmn_fifo_is_empty_spinlocked(fifo, slock);
}

/**
 * @brief get the full size of the fifo
 *
 * @param[in]   fifo: fifo instance to operate
 *
 * @return full size of the fifo
 */
static inline uint32_t osal_fifo_size(osal_fifo_t *fifo)
{
	return osal_cmn_fifo_size(fifo);
}

static inline uint32_t osal_fifo_avail(osal_fifo_t *fifo)
{
	uint32_t size = osal_cmn_fifo_size(fifo);
	uint32_t len = osal_cmn_fifo_len(fifo);
	return size - len;
}


/**
 * @brief get the data length in the fifo
 *
 * @param[in]   fifo: fifo instance to operate
 *
 * @return data length in the fifo
 */
static inline uint32_t osal_fifo_len(osal_fifo_t *fifo)
{
	return osal_cmn_fifo_len(fifo);
}

/**
 * @brief copy data from user memory to fifo
 *
 * @param[in]    fifo: the fifo to operate
 * @param[in]    from: the user memory pointer
 * @param[in]     len: the length of data to copy
 * @param[out] copied: data length copied
 *
 * @retval =0: success
 * @retval <0: failure
 */
static inline uint32_t osal_fifo_copy_from_user(osal_fifo_t *fifo, const void __user *from, uint32_t len, uint32_t *copied)
{
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	return (uint32_t)osal_cmn_fifo_copy_from_user(fifo, from, len, copied);
}

/**
 * @brief copy data to user memory from fifo
 *
 * @param[in]    fifo: the fifo to operate
 * @param[in]    from: the user memory pointer
 * @param[in]     len: the length of data to copy
 * @param[out] copied: data length copied
 *
 * @retval =0: success
 * @retval <0: failure
 */
static inline int32_t osal_fifo_copy_to_user(osal_fifo_t *fifo, void __user *to, uint32_t len, uint32_t *copied)
{
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	return osal_cmn_fifo_copy_to_user(fifo, to, len, copied);
}

#endif

