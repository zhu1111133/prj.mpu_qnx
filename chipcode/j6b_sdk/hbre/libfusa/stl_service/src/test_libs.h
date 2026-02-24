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
#ifndef __TEST_LIBS_H_
#define __TEST_LIBS_H_
#include <mqueue.h>
#include <stdint.h>
#include "../../diaglib/include/diag_lib.h"

/* ============== interface definition ============== */

/**********user stl func**************/
#define STL_ON_SELFCHECK    1
#define STL_OFF_SELFCHECK   2
#define STL_END_CLEAR_CB    13
#define IOCS_GET_PERMIT_INFO                            _IOWR(FUSA_DEV_MAGIC, 0x40, int)
#define IOCS_GET_STL_RUN                                _IOWR(FUSA_DEV_MAGIC, 0x58, int)

#ifdef __QNX__
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define USER_STL_MAX 11
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
#define USER_STL_MAX 15
#endif
#endif

#ifdef __linux__
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define USER_STL_MAX 11
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
#define USER_STL_MAX 16
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
#define USER_STL_MAX 25
#endif
#endif

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define STL_SLEFCHECK_SLEEP_TIME    20000
#else
#define STL_SLEFCHECK_SLEEP_TIME    5000
#endif

/* It will sleep for a period of time in each iteration
 * and make a maximum of 6 attempts. */
#define STL_GET_STL_TIMES       6


struct stl_permit_info {
	uint16_t module_id;
	uint16_t permit;
};

struct user_stl_run {
    uint16_t module_id;
    int32_t (*stl_init_u)(struct user_stl_func*);
    int32_t (*stl_handler_u)(struct user_stl_func*);
    int32_t (*stl_deinit_u)(struct user_stl_func*);
    int32_t (*stl_inject_u)(struct user_stl_func*);
    int32_t (*stl_selfcheck_u)(struct user_stl_func*);
    int32_t (*stl_clear_fusa_sta_u)(struct user_stl_func*);
    int32_t (*stl_periodic_check_sta_u)(struct user_stl_func*);
    uint16_t run_permit;
    void *private_data;
#if defined(__QNX__)
    void *access_addr;
    int32_t access_size;
#endif
};
#define PERIODIC_FAULT_MAXINUM      5

#if defined(__QNX__)

struct get_stl_restart_status {
    uint16_t module_id;
    uint32_t status;
};
#endif

#define STL_INIT_OK 1
#define Permit_Ok    1
#define Permit_No_Ok 0

void user_stl_init(int32_t run_stage);
void user_stl_deinit(void);
int32_t user_stl_handle(struct user_stl_func *stl_info);
int32_t user_stl_clear(struct user_stl_func *stl_info);
int32_t user_stl_inject(struct user_stl_func *stl_info);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void user_stl_selfcheck(void);
void user_stl_periodic_check(void);
uint8_t stl_location_module_id(uint16_t module_id);
int32_t stl_get_stl_status(uint16_t module_id);
void stl_set_stl_status(uint16_t module_id, int32_t stl_status);
#endif
