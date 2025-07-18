#ifndef __SYSTEM_MUTEX_H__
#define __SYSTEM_MUTEX_H__

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef void *sys_mutex;

int32_t system_mutex_init(sys_mutex *lock);
int32_t system_mutex_lock(sys_mutex lock);
int32_t system_mutex_unlock(sys_mutex lock);
void system_mutex_destroy(sys_mutex lock);


#endif //__SYSTEM_MUTEX_H__
