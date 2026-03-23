#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <sys/types.h>
#include "sys/system_mutex.h"

int32_t system_mutex_init(sys_mutex *lock)
{
	pthread_mutex_t *mlock = malloc(sizeof(pthread_mutex_t));

	if (mlock) {
		int rc = pthread_mutex_init(mlock, NULL);
		if (rc) {
			free(mlock);
			return rc;
		}
		*lock = (sys_mutex *)mlock;
	}

	return mlock ? 0 : -1;
}

int32_t system_mutex_lock(sys_mutex lock)
{
	if (lock == NULL) {
		return -1;
	}

	return pthread_mutex_lock((pthread_mutex_t *)lock);
}

int32_t system_mutex_unlock(sys_mutex lock)
{
	if (lock == NULL) {
		return -1;
	}

	return pthread_mutex_unlock((pthread_mutex_t *)lock);
}

void system_mutex_destroy(sys_mutex lock)
{
	if (lock) {
		pthread_mutex_destroy((pthread_mutex_t *)lock);
		free((void *)lock);
	}
}

