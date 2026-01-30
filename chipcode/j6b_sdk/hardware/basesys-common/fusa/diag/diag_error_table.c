/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.auto>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include <osal.h>
#include "diag.h"
#if defined __QNX__
#include <hobot_diag.h>
#else
/* linux */
#include <linux/init.h>
#include <linux/printk.h>
#include <linux/platform_device.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/time.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/of.h>
#include <uapi/linux/sched/types.h>
#endif

#include "diag_error_table.h"
#include "fchm_err_define/diag_fchm_error_define.h"
#include "fchm_err_define/common.h"

static struct errcode_info **errcode_table;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint32_t g_os_vm_id;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint32_t g_acore_fchmid_max;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
uint32_t g_acore_errcode_max;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t *g_errcode_max;

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static void diag_err_table_init(struct errcode_info* err_table, struct errcode_struct *fchm_inf, uint16_t max_index, uint16_t fchm_id)
{
    uint16_t start;
    uint16_t index;
    uint16_t end;
    uint16_t id;
    uint16_t code;

    for (id = 0; id < max_index; id++) {
        start = fchm_inf[id].errcode_start;
        end = fchm_inf[id].errcode_end;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (id == max_index - 1U) {
            g_errcode_max[fchm_id] = end;
            osal_pr_debug("[%s, %d]magic1_id:%d max_errcode:%d!\n", __func__, __LINE__, fchm_id, end);
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        for (index = start; index < end + 1; index++) {
            err_table[index].module_id = fchm_inf[id].module_id;
            err_table[index].err_level = fchm_inf[id].err_level;
            err_table[index].ifselfcheck = fchm_inf[id].selfcheck_flag;
            err_table[index].selfcheck_core = fchm_inf[id].selfcheck_core;
            err_table[index].partion_id = fchm_inf[id].partion;
            err_table[index].ncf_cnt = 0;
            err_table[index].fusa_index = (uint8_t)0;
            err_table[index].fusa_mask = (uint8_t)UNMASK_FUSA;
            err_table[index].fusa_mask_cnt = fchm_inf[id].fusa_mask_cnt;
            err_table[index].fusa_enable = fchm_inf[id].enable;
            memset(err_table[index].fusa_time, 0, sizeof(err_table[index].fusa_time));
        }
    }
    for (code = 1U; code < g_errcode_max[fchm_id]; code++) {
        if (err_table[code].module_id == 0U) {
            err_table[code].module_id = (uint16_t)ModuleId_AcoreDiag0;
            err_table[code].err_level = (uint8_t)NCF;
            err_table[code].ifselfcheck = (uint8_t)N;
            err_table[code].selfcheck_core = (uint8_t)Acore;
            err_table[code].partion_id = (uint8_t)VM_0;
            err_table[code].ncf_cnt = 0U;
            err_table[code].fusa_index = 0U;
            err_table[code].fusa_mask = (uint8_t)UNMASK_FUSA;
            err_table[code].fusa_mask_cnt = 4U;
            err_table[code].fusa_enable = (uint8_t)N;
        }
    }
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static void diag_errcode_table_init(void)
{
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    struct errcode_struct *errcode_info;
    uint16_t errcode_index = 0;
    uint16_t fchm_id;

    for (fchm_id = 1; fchm_id < (uint16_t)g_acore_fchmid_max; fchm_id++) {
        //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
        switch (fchm_id) {
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
        case 1: errcode_info = l2_fchm_errcode_info_cmn;       errcode_index = l2_fchm_cmn_index; break;
        case 2: errcode_info = l2_fchm_errcode_info_video;     errcode_index = l2_fchm_video_index; break;
        case 3: errcode_info = l2_fchm_errcode_info_vdsp;      errcode_index = l2_fchm_vdsp_index; break;
        case 4: errcode_info = l2_fchm_errcode_info_media_bot; errcode_index = l2_fchm_media_bot_index; break;
        case 5: errcode_info = l2_fchm_errcode_info_media_top; errcode_index = l2_fchm_media_top_index; break;
        case 6: errcode_info = l2_fchm_errcode_info_peri;      errcode_index = l2_fchm_peri_index; break;
        case 7: errcode_info = l2_fchm_errcode_info_hsi;       errcode_index = l2_fchm_hsi_index; break;
        case 8: errcode_info = l2_fchm_errcode_info_gpu;       errcode_index = l2_fchm_gpu_index; break;
        case 9: errcode_info = l2_fchm_errcode_info_ddr2;      errcode_index = l2_fchm_ddr2_index; break;
        case 10: errcode_info = l2_fchm_errcode_info_ddr1;     errcode_index = l2_fchm_ddr1_index; break;
        case 11: errcode_info = l2_fchm_errcode_info_ddr0;     errcode_index = l2_fchm_ddr0_index; break;
        case 12: errcode_info = l2_fchm_errcode_info_cpe_ad;   errcode_index = l2_fchm_cpe_ad_index; break;
        case 13: errcode_info = l2_fchm_errcode_info_cpe_cabin;errcode_index = l2_fchm_cpe_cabin_index; break;
        case 14: errcode_info = l2_fchm_errcode_info_cpe_lite; errcode_index = l2_fchm_cpe_lite_index; break;
        case 15: errcode_info = l2_fchm_errcode_info_cam;      errcode_index = l2_fchm_cam_index; break;
        case 16: errcode_info = l2_fchm_errcode_info_bpu;      errcode_index = l2_fchm_bpu_index; break;
        case 17: errcode_info = l2_fchm_errcode_info_bpu_hyp;  errcode_index = l2_fchm_bpu_hyp_index; break;
        case 18: errcode_info = l2_fchm_errcode_info_bpu_vm1;  errcode_index = l2_fchm_bpu_vm1_index; break;
        case 19: errcode_info = l2_fchm_errcode_info_bpu_vm0;  errcode_index = l2_fchm_bpu_vm0_index; break;
        case 20: errcode_info = l2_fchm_errcode_info_bpu_pwr;  errcode_index = l2_fchm_bpu_pwr_index; break;
        case 21: errcode_info = l2_fchm_errcode_info_cpu_mp4;  errcode_index = l2_fchm_cpu_mp4_index; break;
        case 22: errcode_info = l2_fchm_errcode_info_cpu_mp2;  errcode_index = l2_fchm_cpu_mp2_index; break;
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
        case 1 : errcode_info = l2_fchm_errcode_info_gicd;        errcode_index = l2_fchm_gicd_index; break;
        case 2 : errcode_info = l2_fchm_errcode_info_l2sram3;     errcode_index = l2_fchm_l2sram3_index; break;
        case 3 : errcode_info = l2_fchm_errcode_info_l2sram3_pwr; errcode_index = l2_fchm_l2sram3_pwr_index; break;
        case 4 : errcode_info = l2_fchm_errcode_info_l2sram2;     errcode_index = l2_fchm_l2sram2_index; break;
        case 5 : errcode_info = l2_fchm_errcode_info_l2sram2_pwr; errcode_index = l2_fchm_l2sram2_pwr_index; break;
        case 6 : errcode_info = l2_fchm_errcode_info_l2sram1;     errcode_index = l2_fchm_l2sram1_index; break;
        case 7 : errcode_info = l2_fchm_errcode_info_l2sram1_pwr; errcode_index = l2_fchm_l2sram1_pwr_index; break;
        case 8 : errcode_info = l2_fchm_errcode_info_l2sram0;     errcode_index = l2_fchm_l2sram0_index; break;
        case 9 : errcode_info = l2_fchm_errcode_info_l2sram0_pwr; errcode_index = l2_fchm_l2sram0_pwr_index; break;
        case 10: errcode_info = l2_fchm_errcode_info_cmn;         errcode_index = l2_fchm_cmn_index; break;
        case 11: errcode_info = l2_fchm_errcode_info_video;       errcode_index = l2_fchm_video_index; break;
        case 12: errcode_info = l2_fchm_errcode_info_vdsp1;       errcode_index = l2_fchm_vdsp1_index; break;
        case 13: errcode_info = l2_fchm_errcode_info_vdsp1_pwr;   errcode_index = l2_fchm_vdsp1_pwr_index; break;
        case 14: errcode_info = l2_fchm_errcode_info_vdsp0;       errcode_index = l2_fchm_vdsp0_index; break;
        case 15: errcode_info = l2_fchm_errcode_info_vdsp0_pwr;   errcode_index = l2_fchm_vdsp0_pwr_index; break;
        case 16: errcode_info = l2_fchm_errcode_info_media_bot;   errcode_index = l2_fchm_media_bot_index; break;
        case 17: errcode_info = l2_fchm_errcode_info_media_top;   errcode_index = l2_fchm_media_top_index; break;
        case 18: errcode_info = l2_fchm_errcode_info_peri;        errcode_index = l2_fchm_peri_index; break;
        case 19: errcode_info = l2_fchm_errcode_info_hsi;         errcode_index = l2_fchm_hsi_index; break;
        case 20: errcode_info = l2_fchm_errcode_info_gpu;         errcode_index = l2_fchm_gpu_index; break;
        case 21: errcode_info = l2_fchm_errcode_info_ddr3_pwr;    errcode_index = l2_fchm_ddr3_pwr_index; break;
        case 22: errcode_info = l2_fchm_errcode_info_ddr3_main;   errcode_index = l2_fchm_ddr3_main_index; break;
        case 23: errcode_info = l2_fchm_errcode_info_ddr3_top0;   errcode_index = l2_fchm_ddr3_top0_index; break;
        case 24: errcode_info = l2_fchm_errcode_info_ddr3_top1;   errcode_index = l2_fchm_ddr3_top1_index; break;
        case 25: errcode_info = l2_fchm_errcode_info_ddr2_pwr;    errcode_index = l2_fchm_ddr2_pwr_index; break;
        case 26: errcode_info = l2_fchm_errcode_info_ddr2_main;   errcode_index = l2_fchm_ddr2_main_index; break;
        case 27: errcode_info = l2_fchm_errcode_info_ddr2_top0;   errcode_index = l2_fchm_ddr2_top0_index; break;
        case 28: errcode_info = l2_fchm_errcode_info_ddr2_top1;   errcode_index = l2_fchm_ddr2_top1_index; break;
        case 29: errcode_info = l2_fchm_errcode_info_ddr1_pwr;    errcode_index = l2_fchm_ddr1_pwr_index; break;
        case 30: errcode_info = l2_fchm_errcode_info_ddr1_main;   errcode_index = l2_fchm_ddr1_main_index; break;
        case 31: errcode_info = l2_fchm_errcode_info_ddr1_top0;   errcode_index = l2_fchm_ddr1_top0_index; break;
        case 32: errcode_info = l2_fchm_errcode_info_ddr1_top1;   errcode_index = l2_fchm_ddr1_top1_index; break;
        case 33: errcode_info = l2_fchm_errcode_info_ddr0_pwr;    errcode_index = l2_fchm_ddr0_pwr_index; break;
        case 34: errcode_info = l2_fchm_errcode_info_ddr0_main;   errcode_index = l2_fchm_ddr0_main_index; break;
        case 35: errcode_info = l2_fchm_errcode_info_ddr0_top0;   errcode_index = l2_fchm_ddr0_top0_index; break;
        case 36: errcode_info = l2_fchm_errcode_info_ddr0_top1;   errcode_index = l2_fchm_ddr0_top1_index; break;
        case 37: errcode_info = l2_fchm_errcode_info_cpe0;        errcode_index = l2_fchm_cpe0_index; break;
        case 38: errcode_info = l2_fchm_errcode_info_cpe1;        errcode_index = l2_fchm_cpe1_index; break;
        case 39: errcode_info = l2_fchm_errcode_info_cpe2;        errcode_index = l2_fchm_cpe2_index; break;
        case 40: errcode_info = l2_fchm_errcode_info_cpe3;        errcode_index = l2_fchm_cpe3_index; break;
        case 41: errcode_info = l2_fchm_errcode_info_cpe_lite;    errcode_index = l2_fchm_cpe_lite_index; break;
        case 42: errcode_info = l2_fchm_errcode_info_cam;         errcode_index = l2_fchm_cam_index; break;
        case 43: errcode_info = l2_fchm_errcode_info_bpu3;        errcode_index = l2_fchm_bpu3_index; break;
        case 44: errcode_info = l2_fchm_errcode_info_bpu3_hpy;    errcode_index = l2_fchm_bpu3_hpy_index; break;
        case 45: errcode_info = l2_fchm_errcode_info_bpu3_vm1;    errcode_index = l2_fchm_bpu3_vm1_index; break;
        case 46: errcode_info = l2_fchm_errcode_info_bpu3_vm0;    errcode_index = l2_fchm_bpu3_vm0_index; break;
        case 47: errcode_info = l2_fchm_errcode_info_bpu3_pwr;    errcode_index = l2_fchm_bpu3_pwr_index; break;
        case 48: errcode_info = l2_fchm_errcode_info_bpu2;        errcode_index = l2_fchm_bpu2_index; break;
        case 49: errcode_info = l2_fchm_errcode_info_bpu2_hpy;    errcode_index = l2_fchm_bpu2_hpy_index; break;
        case 50: errcode_info = l2_fchm_errcode_info_bpu2_vm1;    errcode_index = l2_fchm_bpu2_vm1_index; break;
        case 51: errcode_info = l2_fchm_errcode_info_bpu2_vm0;    errcode_index = l2_fchm_bpu2_vm0_index; break;
        case 52: errcode_info = l2_fchm_errcode_info_bpu2_pwr;    errcode_index = l2_fchm_bpu2_pwr_index; break;
        case 53: errcode_info = l2_fchm_errcode_info_bpu1;        errcode_index = l2_fchm_bpu1_index; break;
        case 54: errcode_info = l2_fchm_errcode_info_bpu1_hpy;    errcode_index = l2_fchm_bpu1_hpy_index; break;
        case 55: errcode_info = l2_fchm_errcode_info_bpu1_vm1;    errcode_index = l2_fchm_bpu1_vm1_index; break;
        case 56: errcode_info = l2_fchm_errcode_info_bpu1_vm0;    errcode_index = l2_fchm_bpu1_vm0_index; break;
        case 57: errcode_info = l2_fchm_errcode_info_bpu1_pwr;    errcode_index = l2_fchm_bpu1_pwr_index; break;
        case 58: errcode_info = l2_fchm_errcode_info_bpu0;        errcode_index = l2_fchm_bpu0_index; break;
        case 59: errcode_info = l2_fchm_errcode_info_bpu0_hpy;    errcode_index = l2_fchm_bpu0_hpy_index; break;
        case 60: errcode_info = l2_fchm_errcode_info_bpu0_vm1;    errcode_index = l2_fchm_bpu0_vm1_index; break;
        case 61: errcode_info = l2_fchm_errcode_info_bpu0_vm0;    errcode_index = l2_fchm_bpu0_vm0_index; break;
        case 62: errcode_info = l2_fchm_errcode_info_bpu0_pwr;    errcode_index = l2_fchm_bpu0_pwr_index; break;
        case 63: errcode_info = l2_fchm_errcode_info_mp4_sys3;    errcode_index = l2_fchm_mp4_sys3_index; break;
        case 64: errcode_info = l2_fchm_errcode_info_mp4_sys3_pwr;errcode_index = l2_fchm_mp4_sys3_pwr_index; break;
        case 65: errcode_info = l2_fchm_errcode_info_mp4_sys2;    errcode_index = l2_fchm_mp4_sys2_index; break;
        case 66: errcode_info = l2_fchm_errcode_info_mp4_sys2_pwr;errcode_index = l2_fchm_mp4_sys2_pwr_index; break;
        case 67: errcode_info = l2_fchm_errcode_info_mp4_sys1;    errcode_index = l2_fchm_mp4_sys1_index; break;
        case 68: errcode_info = l2_fchm_errcode_info_mp4_sys1_pwr;errcode_index = l2_fchm_mp4_sys1_pwr_index; break;
        case 69: errcode_info = l2_fchm_errcode_info_mp4_sys0;    errcode_index = l2_fchm_mp4_sys0_index; break;
        case 70: errcode_info = l2_fchm_errcode_info_mp4_sys0_pwr;errcode_index = l2_fchm_mp4_sys0_pwr_index; break;
        case 71: errcode_info = l2_fchm_errcode_info_mp2_sys;     errcode_index = l2_fchm_mp2_sys_index; break;
        case 72: errcode_info = l2_fchm_errcode_info_mp2_sys_pwr; errcode_index = l2_fchm_mp2_sys_pwr_index; break;
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
        case 1: errcode_info = l2_fchm_errcode_info_noc;       errcode_index = l2_fchm_noc_index; break;
        case 4: errcode_info = l2_fchm_errcode_info_bpu_sys;   errcode_index = l2_fchm_bpu_sys_index; break;
        case 5: errcode_info = l2_fchm_errcode_info_bpu_top;   errcode_index = l2_fchm_bpu_top_index; break;
        case 6: errcode_info = l2_fchm_errcode_info_cpe;       errcode_index = l2_fchm_cpe_index; break;
        case 7: errcode_info = l2_fchm_errcode_info_cam;       errcode_index = l2_fchm_cam_index; break;
        case 9: errcode_info = l2_fchm_errcode_info_peri;      errcode_index = l2_fchm_peri_index; break;
        case 10: errcode_info = l2_fchm_errcode_info_vdsp;     errcode_index = l2_fchm_vdsp_index; break;
        case 11: errcode_info = l2_fchm_errcode_info_cpu_mp4;  errcode_index = l2_fchm_cpu_mp4_index; break;
        default: errcode_index = 0;
#endif
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        diag_err_table_init(errcode_table[fchm_id], errcode_info, errcode_index, fchm_id);
    }
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint16_t diag_get_moduleid_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%dis wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }
    return errcode_table[fchm_id][fchm_err_code].module_id;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_moduleid_by_errcode);

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint8_t diag_get_level_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }
    return errcode_table[fchm_id][fchm_err_code].err_level;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_set_index_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return;
    }
    errcode_table[fchm_id][fchm_err_code].fusa_index = (errcode_table[fchm_id][fchm_err_code].fusa_index +
        (uint8_t)1) % errcode_table[fchm_id][fchm_err_code].fusa_mask_cnt;
    return;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct errcode_info * diag_get_info_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return NULL;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__,  fchm_id, fchm_err_code);
        return NULL;
    }
    return &errcode_table[fchm_id][fchm_err_code];
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static void diag_set_mask_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return;
    }
    errcode_table[fchm_id][fchm_err_code].fusa_mask = MASK_FUSA;
    osal_pr_warn("[%s, %d]Mask magic1_id:%d, magic2_id:%d \n", __func__, __LINE__, fchm_id, fchm_err_code);
    return;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint8_t diag_get_mask_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }
    return errcode_table[fchm_id][fchm_err_code].fusa_mask;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_mask_by_errcode);

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static void diag_set_time_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code, int64_t cur_time)
{
    struct errcode_info *cb_info;
    uint8_t fusa_index;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return;
    }
    cb_info = diag_get_info_by_errcode(fchm_id, fchm_err_code);
    fusa_index = cb_info->fusa_index;
    errcode_table[fchm_id][fchm_err_code].fusa_time[fusa_index] = cur_time;
    return;
}
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint8_t diag_get_stl_phase(uint16_t module_id);
extern uint32_t g_os_vm_id;
void check_fusa_interrupt_storm(uint16_t fchm_id, uint16_t fchm_err_code, int64_t fusa_time)
{
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
    uint16_t module_id = (uint16_t)0;
    struct errcode_info *cb_info;
    struct fchm_info fchm_err;
    uint8_t fusa_mask_cnt;
    uint8_t oldest_index;
    int64_t difftime;
    uint32_t selfcheck_irq_count;

    module_id = diag_get_moduleid_by_errcode(fchm_id, fchm_err_code);
    diag_set_time_by_errcode(fchm_id, fchm_err_code, fusa_time);
    diag_set_index_by_errcode(fchm_id, fchm_err_code);
    cb_info = diag_get_info_by_errcode(fchm_id, fchm_err_code);
    if (NULL == cb_info) {
        return;
    }

    if (diag_get_stl_phase(module_id) == (uint8_t)SELFCHECK_PHASE) {
        selfcheck_irq_count = diag_get_ncf_errcode_count(fchm_id, fchm_err_code);
        if (selfcheck_irq_count > DIAG_SLEFCHECK_IRQ_NUM_THRESHOLD)
            osal_pr_info("[%s, %d]magic1_id:%d, magic2_id:%d selfcheck count %d!\n", __func__, __LINE__, fchm_id, fchm_err_code, selfcheck_irq_count);
    }

    if (diag_get_partion_id_by_errcode(fchm_id, fchm_err_code) == g_os_vm_id)
        fusa_mask_cnt = cb_info->fusa_mask_cnt;
    else
        fusa_mask_cnt = cb_info->fusa_mask_cnt + 3U;
    oldest_index = (cb_info->fusa_index + (uint8_t)1) % fusa_mask_cnt;
    difftime = fusa_time - cb_info->fusa_time[oldest_index];
    if (cb_info->fusa_time[oldest_index] != 0 && difftime <= FUSA_TIME_WINDOWS) {
        diag_set_mask_by_errcode(fchm_id, fchm_err_code);
        fchm_err.fchm_id = fchm_id;
        fchm_err.fchm_err_code = fchm_err_code;
        fchm_err.fchm_fault_sequence = (uint32_t)0;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
        *(uint16_t*)&payload[0] = fchm_id;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
        *(uint16_t*)&payload[2] = fchm_err_code;
        osal_pr_warn("[%s, %d]magic1_id:%d, magic2_id:%d occurre interruption storm\n", __func__, __LINE__, fchm_id, fchm_err_code);
        (void)diag_send_event_hardware_payload((uint16_t)ModuleId_MaskFault0, (uint16_t)EventId_StopErr,
            (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &fchm_err, payload);
        (void)fchm_code_set_vm(fchm_id, fchm_err_code, g_os_vm_id);
        /* Close fchm_err_code en */
        (void)fchm_code_detect_switch(fchm_id, fchm_err_code, (int8_t)FCHM_INT_OFF);
    }
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint8_t diag_get_selfcheck_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d is wrong!\n", __func__, __LINE__, fchm_err_code, fchm_id);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }
    return errcode_table[fchm_id][fchm_err_code].ifselfcheck;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_selfcheck_by_errcode);

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint8_t diag_get_partion_id_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }
    return errcode_table[fchm_id][fchm_err_code].partion_id;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_partion_id_by_errcode);

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t diag_clear_ncf_errcode_count(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max  || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d is wrong\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return -1;
    }

    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return -2;
    }
    errcode_table[fchm_id][fchm_err_code].ncf_cnt = 0;
    return 0;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint32_t diag_get_ncf_errcode_count(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max  || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d is wrong\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }

    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }
    return errcode_table[fchm_id][fchm_err_code].ncf_cnt;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint32_t diag_ncf_errcode_count_record(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint32_t cnt = (uint32_t)0;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%u is wrong!\n", __func__, __LINE__, fchm_id);
        return 0;
    }

    if (fchm_err_code > diag_get_max_errorcod(fchm_id) || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }
    cnt = ++errcode_table[fchm_id][fchm_err_code].ncf_cnt;
    return cnt;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
uint16_t diag_get_max_errorcod(uint16_t fchm_id)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    return g_errcode_max[fchm_id];
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t diag_error_table_probe(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    uint32_t errcode;
    int32_t ret;

    ret = of_property_read_u32(dev->of_node, "acore-fchmid-max", &g_acore_fchmid_max);
    ret = of_property_read_u32(dev->of_node, "acore-errcode-max", &g_acore_errcode_max);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
    errcode_table = (struct errcode_info **)osal_kzalloc(g_acore_fchmid_max * (size_t)sizeof(struct errcode_info *), (int32_t)OSAL_KMALLOC_KERNEL);
    if (errcode_table == NULL) {
        osal_pr_err("[%s, %d]errcode_table kmalloc fail\n", __func__, __LINE__);
        return -ENOMEM;
    }
    for (errcode = 0; errcode < g_acore_fchmid_max; errcode++) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
        errcode_table[errcode] = (struct errcode_info *)osal_kzalloc(g_acore_errcode_max * sizeof(struct errcode_info), (int32_t)OSAL_KMALLOC_KERNEL);
        if (errcode_table[errcode] == NULL) {
            osal_pr_err("[%s, %d]errcode_table[errcode] kmalloc fail\n", __func__, __LINE__);
            return -ENOMEM;
        }
    }
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
    g_errcode_max = (uint16_t *)osal_kzalloc(g_acore_fchmid_max * (size_t)sizeof(uint16_t), (int32_t)OSAL_KMALLOC_KERNEL);
    if (g_errcode_max == NULL) {
        osal_pr_err("[%s, %d]g_errcode_max kmalloc fail\n", __func__, __LINE__);
        return -ENOMEM;
    }
    diag_errcode_table_init();
    return 0;
}

#ifdef __linux__
static int32_t  diag_error_table_remove(struct platform_device *pdev)
{
    pr_info("[%s,%d]diag_error_table driver remove successfully!\n", __func__, __LINE__);
    return 0;
}

static const struct of_device_id of_match[] = {
    { .compatible = "hobot,diag_error_table", },
    { /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, of_match);

static struct platform_driver diag_error_table_driver = {
    .driver = {
        .name        = "diag_error_table",
        .of_match_table    = of_match,
    },
    .probe            = diag_error_table_probe,
    .remove           = diag_error_table_remove,
};

static int __init diag_error_table_init(void)
{
    int32_t ret;
    ret = platform_driver_register(&diag_error_table_driver);
    if (ret !=0) {
        osal_pr_err("diag_error_table_driver platform_driver_register failed: %d\n", ret);
    }
    return ret;
}

static void __exit diag_error_table_exit(void)
{
    platform_driver_unregister(&diag_error_table_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
arch_initcall(diag_error_table_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(diag_error_table_exit);
MODULE_DESCRIPTION("Diagnose driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.auto");
MODULE_LICENSE("GPL");
#endif

