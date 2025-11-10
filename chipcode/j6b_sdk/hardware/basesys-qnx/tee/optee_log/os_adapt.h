/* optee_log/os_adapt.h
 *
 * Copyright (C) 2022 horizon.
 * Author: root
 *
 */
#ifndef SRC_HARDWARE_OPTEE_OPTEE_LOG_OS_ADAPT_H_
#define SRC_HARDWARE_OPTEE_OPTEE_LOG_OS_ADAPT_H_

#define QNX

#ifndef __user
#define __user
#endif

#define SECTOMS (1000)
#define SECTOUS (1000000)
#define SECTONS	(1000000000)
#define MSTONS	(1000000)

#ifdef QNX
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>
#include <string.h>
#include <pthread.h>
#include <sys/iofunc.h>
#include <printk.h>

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef __signed__ char __s8;
typedef unsigned char __u8;
typedef __signed__ short __s16;
typedef unsigned short __u16;
typedef __signed__ int __s32;
typedef unsigned int __u32;


#define min_t(type, x, y) ({	\
	type __min1 = (x);			\
	type __min2 = (y);			\
	__min1 < __min2 ? __min1: __min2; })


static inline void *os_mem_calloc(uint64_t size)
{
	return calloc(1, size);
}
static inline void os_mem_free(void *data)
{
	free(data);
}


typedef pthread_mutex_t os_mutexlock_t;
#define os_mutex_init(lock)	pthread_mutex_init(lock, NULL)
#define os_mutex_lock(lock) pthread_mutex_lock(lock)
#define os_mutex_unlock(lock) pthread_mutex_unlock(lock)


static inline int32_t copy_from_user(void *dst, const void *src, uint32_t size) {
	(void)memcpy(dst, src, size);
	return 0;
}
static inline int32_t copy_to_user(void *dst, const void *src, uint32_t size) {
	(void)memcpy(dst, src, size);
	return 0;
}


static inline void os_delay(uint64_t us)
{
	usleep(us);/*PRQA S ALL*/
}


typedef struct {
	iofunc_notify_t notify[3];
} os_poll_wait_t;

static inline void os_poll_wait_init(os_poll_wait_t *poll_wait)
{
	IOFUNC_NOTIFY_INIT(poll_wait->notify);
}

static inline void os_poll_wait_wake(os_poll_wait_t *poll_wait)
{
	iofunc_notify_trigger(poll_wait->notify, 1, IOFUNC_NOTIFY_INPUT);
}

#endif	/* #ifdef QNX */

#endif // SRC_HARDWARE_OPTEE_OPTEE_LOG_OS_ADAPT_H_
