//coverity[misra_c_2012_directive_4_10_violation:SUPPRESS],  ## violation reason SYSSW_V_4.10_01
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2023 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include <osal.h>



#ifndef __ACORE_MCU_HEART_H__
#define __ACORE_MCU_HEART_H__

#define ACORE_MCU_HEART_INS 13
#define ACORE_MCU_HEART_CHANNEL 0
#define HEART_IPC_SIZE 32
#define HEART_IPC_BUF_NUM 8

#define A_M_HEART_ALLOW_SEND 1
#define A_M_HEART_NOT_ALLOW_SEND 2

#define HEARTBEAT_INVALID    (0U)
#define HEARTBEAT_START      (1U)
#define HEARTBEAT_STOP       (2U)
#define HEARTBEAT_SUSPEND    (3U)
#define HEARTBEAT_RESUME     (4U)
#define HEARTBEAT_RUNTIME    (5U)
#define HEARTBEAT_PANIC      (6U)

#pragma pack(1)
struct heart_info {
    uint32_t seed1;
    uint32_t seed2;
    uint32_t answer;
};

struct heart_msg {
    struct heart_info h_msg;
    uint16_t heart_state;
    uint32_t checksum;
};
#pragma pack()

void heartbeat_handle_cb(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf,
    uint64_t size);

#ifdef __QNX__
int32_t acore_mcu_heart(void);
#endif
#endif
