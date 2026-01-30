/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include <stdio.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <stdbool.h>
#include <pthread.h>
#include "global_time.h"

static int shm_fd;
static bool init_flag = false;
static char *dev = "/dev/global_time";
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

static struct hb_systime {
    uint32_t globaltime;
    uint32_t phc_index;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
} *g_systime;

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_global_time_init(void)
{
    int ret = 0;
    int fd = -1;
    shm_handle_t handle;

    (void)pthread_mutex_lock(&mutex);
    if (init_flag) {
        (void)pthread_mutex_unlock(&mutex);
        return 0;
    }

    fd = open(dev, O_RDWR);
    if (fd < 0) {
        printf("Failed to open %s device %d\n", dev, fd);
        (void)pthread_mutex_unlock(&mutex);
        return fd;
    }

    ret = ioctl(fd, GLOBALTIME_IOC_MAP_SHARED, &handle);
    if (ret) {
        printf("Failed to get %s shared memory %d\n", dev, ret);
        close(fd);
        (void)pthread_mutex_unlock(&mutex);
        return ret;
    }

    shm_fd = shm_open_handle(handle, O_RDWR);
    if (shm_fd < 0) {
        printf("Failed to open %s shm handler %d\n", dev, shm_fd);
        close(fd);
        (void)pthread_mutex_unlock(&mutex);
        return shm_fd;
    }

    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    g_systime = (struct hb_systime *)mmap(NULL, sizeof(*g_systime), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (g_systime == NULL) {
        printf("Failed to mmap %s shared memory\n", dev);
        close(fd);
        (void)pthread_mutex_unlock(&mutex);
        return -1;
    }

    close(fd);
    init_flag = true;
    (void)pthread_mutex_unlock(&mutex);

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_global_time_deinit(void)
{
    int ret = 0;

    (void)pthread_mutex_lock(&mutex);
    if (!init_flag) {
        (void)pthread_mutex_unlock(&mutex);
        return 0;
    }

    ret = munmap(g_systime, sizeof(*g_systime));
    if (ret < 0) {
        printf("Failed to unmap shm %d\n", ret);
        (void)pthread_mutex_unlock(&mutex);
        return ret;
    }
    g_systime = NULL;

    ret = shm_revoke(shm_fd, -1);
	if (ret < 0) {
        printf("Failed to revoke shm fd %d\n", ret);
        (void)pthread_mutex_unlock(&mutex);
        return ret;
	}

    ret = close(shm_fd);
    if (ret < 0) {
        printf("Failed to close shm fd %d\n", ret);
        (void)pthread_mutex_unlock(&mutex);
        return ret;
    }

    ret = shm_unlink(dev);
    if (ret < 0) {
        printf("Failed to unlink shm %d\n", ret);
        (void)pthread_mutex_unlock(&mutex);
        return ret;
    }

    init_flag = false;
    (void)pthread_mutex_unlock(&mutex);

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_get_phc_index(uint32_t *phc_index)
{
    if (g_systime == NULL) {
        printf("Please to init global time shared memory\n");
        return -1;
    }

    *phc_index = g_systime->phc_index;

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_get_global_time_type(uint32_t *global_time_type)
{
    if (g_systime == NULL) {
        printf("Please to init global time shared memory\n");
        return -1;
    }

    *global_time_type = g_systime->globaltime;

    return 0;
}

