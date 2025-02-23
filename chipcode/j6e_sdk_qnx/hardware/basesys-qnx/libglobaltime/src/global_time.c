/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include <stdio.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <sys/mman.h>
#include "global_time.h"

struct hb_systime {
    uint32_t globaltime;
    uint32_t phc_index;
} *g_systime;

int32_t hobot_global_time_init(void)
{
    int ret = 0;
    int fd, shm_fd;
    char *dev = "/dev/global_time";
    shm_handle_t handle;

    fd = open(dev, O_RDWR);
    if (fd < 0) {
        printf("Failed to open %s device\n", dev);
        return -1;
    }

    ret = ioctl(fd, GLOBALTIME_IOC_MAP_SHARED, &handle);
    if (ret) {
        printf("Failed to get %s shared memory\n", dev);
        return ret;
    }

    shm_fd = shm_open_handle(handle, O_RDWR);
    if (shm_fd < 0) {
        printf("Failed to open %s shm handler\n", dev);
        return -1;
    }

    g_systime = mmap(0, sizeof(*g_systime), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (g_systime == NULL) {
        printf("Failed to mmap %s shared memory\n", dev);
        return -1;
    }

    return 0;
}

int32_t hobot_get_phc_index(uint32_t *phc_index)
{
    if (g_systime == NULL) {
        printf("Please to init global time shared memory\n");
        return -1;
    }

    *phc_index = g_systime->phc_index;

    return 0;
}

int32_t hobot_get_global_time_type(uint32_t *global_time_type)
{
    if (g_systime == NULL) {
        printf("Please to init global time shared memory\n");
        return -1;
    }

    *global_time_type = g_systime->globaltime;

    return 0;
}

