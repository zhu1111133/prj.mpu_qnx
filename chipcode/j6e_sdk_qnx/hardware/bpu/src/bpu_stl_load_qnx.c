/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include "osal.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <sys/resource.h>

#include <dlfcn.h>
#include <getopt.h>

#include "bpu_osdep.h"

#define BPU_STL_NAME "libbpu_stl.so.1"

typedef struct platform_device * (*init_t)(void);

struct device *bpu_stl_so_init(void)
{

    void* handle;
    init_t probe;

    struct platform_device *dev;

	osal_pr_info("dlopen and dlsym start, so_file = %s\n", BPU_STL_NAME);
    handle = dlopen(BPU_STL_NAME, RTLD_NOW );
    if(handle == NULL)
        printf("find %s failed\n", BPU_STL_NAME);
    probe = (init_t)dlsym( handle, "bpu_stl_init" );
	if(probe == NULL) {
		printf("probe NULL\n");
		return NULL;
	}
    dev = (*probe)();
    return &dev->dev;

}

