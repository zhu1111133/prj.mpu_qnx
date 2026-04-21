/**
 * @file osdep_qnx.h
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __OSDEP_QNX_H__
#define __OSDEP_QNX_H__

#include "osal.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <sysfs_api.h>
#include <osal.h>
#include <ion_client.h>
#include <hb_mem_mgr.h>
#include <ion.h>
#include <pm_runtime.h>
#define kstrtou64 kstrtoull

#define BPU_PAGE_SIZE  65536u
#define POLLIN		0x0001
#define POLLRDNORM	0x0040

#define NSEC_PER_MSEC	1000000L

#define CONFIG_BPU_PRIO_NUM 8

#endif /* __OSDEP_QNX_H__ */
