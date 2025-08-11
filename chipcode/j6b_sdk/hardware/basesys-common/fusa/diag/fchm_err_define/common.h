/*
 * Horizon Robotics
 *
 *  Copyright (C) 2023 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.auto>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef _COMMON_H_
#define _COMMON_H_
#ifdef __linux__
#include <linux/hobot_diag.h>
#else
#include <hobot_diag.h>
#endif

extern uint32_t g_acore_fchmid_max;
extern uint32_t g_acore_errcode_max;

struct errcode_struct {
    uint16_t errcode_start;
    uint16_t errcode_end;
    uint16_t module_id;
    uint8_t err_level;
    uint8_t selfcheck_flag;
    uint8_t selfcheck_core;
    uint8_t partion;
    uint8_t enable;
    uint8_t fusa_mask_cnt;
};

#define NCF 1
#define CF  2
#define Acore 1
#define Rcore 2
#define Enable  1
#define Disable 2
#endif
