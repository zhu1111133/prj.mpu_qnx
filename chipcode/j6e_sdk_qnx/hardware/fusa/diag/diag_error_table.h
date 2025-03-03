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

#ifndef _DIAG_ERROR_TABLE_H_
#define _DIAG_ERROR_TABLE_H_
#if defined __linux__
#include <linux/hobot_diag_id.h>
#include <linux/types.h>
#endif

#define MaxErrCode 700
#define MAX_L2_FCHM_ID 23
#define MaxErrCodeCmnSys 27
#define MaxErrCodeCamCpeAdSys 147
#define MaxErrCodeCamCpel 119
#define Err_Jiffies_Max 10

#define MAX_FUSA_CNT_SIZE 10
#define FUSA_TIME_WINDOWS 90 //ms
#define MASK_FUSA 1
#define UNMASK_FUSA 2

struct errcode_info {
    uint16_t module_id;
    uint16_t event_id;
    uint8_t err_level;
    uint8_t ifselfcheck;
    uint8_t selfcheck_core;
    uint8_t partion_id;
    uint32_t ncf_cnt;
    uint8_t fusa_index;
    int64_t fusa_time[MAX_FUSA_CNT_SIZE];
    uint8_t fusa_mask;
    uint8_t fusa_mask_cnt;
    uint8_t fusa_enable;
};
void diag_errcode_table_init(void);
uint16_t diag_get_max_errorcod(uint16_t fchm_id);
uint8_t diag_get_level_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
uint8_t diag_get_selfcheck_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code);
uint32_t diag_ncf_errcode_count_record(uint16_t fchm_id, uint16_t fchm_err_code);
uint32_t diag_get_ncf_errcode_count(uint16_t fchm_id, uint16_t fchm_err_code);
int32_t diag_clear_ncf_errcode_count(uint16_t fchm_id, uint16_t fchm_err_code);
uint8_t diag_get_partion_id_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code);
uint16_t diag_get_eventid_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code);
void check_fusa_interrupt_storm(uint16_t fchm_id, uint16_t fchm_err_code, int64_t fusa_time);
uint8_t diag_get_mask_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code);
struct errcode_info * diag_get_info_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code);
#endif //diag_error_table.h
