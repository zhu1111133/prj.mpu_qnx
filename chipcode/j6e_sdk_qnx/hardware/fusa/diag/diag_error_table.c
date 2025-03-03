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
#if defined __QNX__
#include <osal.h>
#include <hobot_diag.h>
#include "diag_error_table.h"
#include "diag_fchm_error_define.h"

#else
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/time.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include "diag_error_table.h"
#include "diag_fchm_error_define.h"
#endif

static struct errcode_info cmn_errcode_table_1[CMN_MAX_ERR + 1] = { 0 };
static struct errcode_info video_errcode_table_2[VIDEO_MAX_ERR + 1] = { 0 };
static struct errcode_info vdsp_errcode_table_3[VDSP_MAX_ERR + 1] = { 0 };
static struct errcode_info media_bottom_errcode_table_4[MEDIA_BOTTOM_MAX_ERR + 1] = { 0 };
static struct errcode_info media_top_errcode_table_5[MEDIA_TOP_MAX_ERR + 1] = { 0 };
static struct errcode_info peri_errcode_table_6[PERI_MAX_ERR + 1] = { 0 };
static struct errcode_info hsi_errcode_table_7[HSI_MAX_ERR + 1] = { 0 };
static struct errcode_info gpu_errcode_table_8[GPU_MAX_ERR + 1] = { 0 };
static struct errcode_info ddr2_errcode_table_9[DDR2_MAX_ERR + 1] = { 0 };
static struct errcode_info ddr1_errcode_table_10[DDR1_MAX_ERR + 1] = { 0 };
static struct errcode_info ddr0_errcode_table_11[DDR0_MAX_ERR + 1] = { 0 };
static struct errcode_info cpe_ad_errcode_table_12[CPE_AD_MAX_ERR + 1] = { 0 };
static struct errcode_info cpe_cabin_errcode_table_13[CPE_CABIN_MAX_ERR + 1] = { 0 };
static struct errcode_info cpe_lite_errcode_table_14[CPE_LITE_MAX_ERR + 1] = { 0 };
static struct errcode_info cam_errcode_table_15[CAM_MAX_ERR + 1] = { 0 };
static struct errcode_info bpu_errcode_table_16[BPU_MAX_ERR + 1] = { 0 };
static struct errcode_info bpu_hyp_errcode_table_17[BPU_HYP_MAX_ERR + 1] = { 0 };
static struct errcode_info bpu_vm1_errcode_table_18[BPU_VM1_MAX_ERR + 1] = { 0 };
static struct errcode_info bpu_vm0_errcode_table_19[BPU_VM0_MAX_ERR + 1] = { 0 };
static struct errcode_info bpu_pwr_errcode_table_20[BPU_PWR_MAX_ERR + 1] = { 0 };
static struct errcode_info cpu_mp4_errcode_table_21[CPU_MP4_MAX_ERR + 1] = { 0 };
static struct errcode_info cpu_mp2_errcode_table_22[CPU_MP2_MAX_ERR + 1] = { 0 };
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct cmn_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct video_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct vdsp_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct media_bottom_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct media_top_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct peri_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct hsi_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct gpu_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct ddr2_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct ddr1_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct ddr0_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct cpe_ad_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct cpe_cabin_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct cpe_lite_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct cam_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct bpu_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct bpu_hyp_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct bpu_vm1_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct bpu_vm0_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct bpu_pwr_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct cpu_mp4_l2_fchm_info[];
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct errcode_struct cpu_mp2_l2_fchm_info[];

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void diag_err_table_init(struct errcode_info* err_table,
    struct errcode_struct *fchm_inf, uint32_t max_index)
{
    uint32_t start;
    uint32_t index;
    uint32_t end;
    uint16_t id;

    for (id = 0; id < max_index; id++) {
        start = fchm_inf[id].errcode_start;
        end = fchm_inf[id].errcode_end;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        for (index = start; index < end + 1; index++) {
            err_table[index].module_id = fchm_inf[id].module_id;
            err_table[index].err_level = fchm_inf[id].err_level;
            err_table[index].ifselfcheck = fchm_inf[id].selfcheck_flag;
            err_table[index].selfcheck_core = fchm_inf[id].selfcheck_core;
            err_table[index].partion_id = fchm_inf[id].partion;
            err_table[index].event_id = fchm_inf[id].event_id;
            err_table[index].fusa_index = (uint8_t)0;
            err_table[index].fusa_mask = (uint8_t)UNMASK_FUSA;
            err_table[index].fusa_mask_cnt = fchm_inf[id].fusa_mask_cnt;
            err_table[index].fusa_enable = fchm_inf[id].enable;
        }
    }
}

void diag_errcode_table_init(void)
{
    /* cmn error table init */
    diag_err_table_init(cmn_errcode_table_1, cmn_l2_fchm_info, CMN_ERR_INDEX);
    /* video error table init */
    diag_err_table_init(video_errcode_table_2, video_l2_fchm_info, VIDEO_ERR_INDEX);
    /* vdsp error table init */
    diag_err_table_init(vdsp_errcode_table_3, vdsp_l2_fchm_info, VDSP_ERR_INDEX);
    /* media_bottom error table init */
    diag_err_table_init(media_bottom_errcode_table_4, media_bottom_l2_fchm_info, MEDIA_BOTTOM_ERR_INDEX);
    /* media_top error table init */
    diag_err_table_init(media_top_errcode_table_5, media_top_l2_fchm_info, MEDIA_TOP_ERR_INDEX);
    /* peri error table init */
    diag_err_table_init(peri_errcode_table_6, peri_l2_fchm_info, PERI_ERR_INDEX);
    /* hsi error table init */
    diag_err_table_init(hsi_errcode_table_7, hsi_l2_fchm_info, HSI_ERR_INDEX);
    /* gpu error table init */
    diag_err_table_init(gpu_errcode_table_8, gpu_l2_fchm_info, GPU_ERR_INDEX);
    /* ddr2 error table init */
    diag_err_table_init(ddr2_errcode_table_9, ddr2_l2_fchm_info, DDR2_ERR_INDEX);
    /* ddr1 error table init */
    diag_err_table_init(ddr1_errcode_table_10, ddr1_l2_fchm_info, DDR1_ERR_INDEX);
    /* ddr0 error table init */
    diag_err_table_init(ddr0_errcode_table_11, ddr0_l2_fchm_info, DDR0_ERR_INDEX);
    /* cam cpe ad error table init */
    diag_err_table_init(cpe_ad_errcode_table_12, cpe_ad_l2_fchm_info, CPE_AD_ERR_INDEX);
    /* cam cpe_cabin error table init */
    diag_err_table_init(cpe_cabin_errcode_table_13, cpe_cabin_l2_fchm_info, CPE_CABIN_ERR_INDEX);
    /* cam cpe_lite error table init */
    diag_err_table_init(cpe_lite_errcode_table_14, cpe_lite_l2_fchm_info, CPE_LITE_ERR_INDEX);
    /* cam error table init */
    diag_err_table_init(cam_errcode_table_15, cam_l2_fchm_info, CAM_ERR_INDEX);
    /* bpu error table init */
    diag_err_table_init(bpu_errcode_table_16, bpu_l2_fchm_info, BPU_ERR_INDEX);
    /* bpu hyp error table init */
    diag_err_table_init(bpu_hyp_errcode_table_17, bpu_hyp_l2_fchm_info, BPU_HYP_ERR_INDEX);
    /* bpu vm1 error table init */
    diag_err_table_init(bpu_vm1_errcode_table_18, bpu_vm1_l2_fchm_info, BPU_VM1_ERR_INDEX);
    /* bpu vm0 error table init */
    diag_err_table_init(bpu_vm0_errcode_table_19, bpu_vm0_l2_fchm_info, BPU_VM0_ERR_INDEX);
    /* bpu pwr error table init */
    diag_err_table_init(bpu_pwr_errcode_table_20, bpu_pwr_l2_fchm_info, BPU_PWR_ERR_INDEX);
    /* cpu mp4 error table init */
    diag_err_table_init(cpu_mp4_errcode_table_21, cpu_mp4_l2_fchm_info, CPU_MP4_ERR_INDEX);
    /* cpu mp2 error table init */
    diag_err_table_init(cpu_mp2_errcode_table_22, cpu_mp2_l2_fchm_info, CPU_MP2_ERR_INDEX);
    osal_pr_info("[%s, %d]diag_errcode_table_init succ!\n", __func__, __LINE__);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_errcode_table_init);
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint16_t diag_get_eventid_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint16_t event_id = (uint16_t)0;

    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__,
            fchm_id, fchm_err_code);
        return 0;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        event_id = cmn_errcode_table_1[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Video:
        event_id = video_errcode_table_2[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Vdsp:
        event_id = vdsp_errcode_table_3[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        event_id = media_bottom_errcode_table_4[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Media_Top:
        event_id = media_top_errcode_table_5[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Peri:
        event_id = peri_errcode_table_6[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Hsi:
        event_id = hsi_errcode_table_7[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Gpu:
        event_id = gpu_errcode_table_8[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Ddr2:
        event_id = ddr2_errcode_table_9[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Ddr1:
        event_id = ddr1_errcode_table_10[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Ddr0:
        event_id = ddr0_errcode_table_11[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Cpe0:
        event_id = cpe_ad_errcode_table_12[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Cpe1:
        event_id = cpe_cabin_errcode_table_13[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        event_id = cpe_lite_errcode_table_14[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Cam:
        event_id = cam_errcode_table_15[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Bpu:
        event_id = bpu_errcode_table_16[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        event_id = bpu_hyp_errcode_table_17[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        event_id = bpu_vm1_errcode_table_18[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        event_id = bpu_vm0_errcode_table_19[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        event_id = bpu_pwr_errcode_table_20[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        event_id = cpu_mp4_errcode_table_21[fchm_err_code].event_id;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        event_id = cpu_mp2_errcode_table_22[fchm_err_code].event_id;
        break;
    }
    return event_id;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_eventid_by_errcode);
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint16_t diag_get_moduleid_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint16_t module_id = (uint16_t)0;

    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%dis wrong!\n", __func__, __LINE__,
            fchm_id, fchm_err_code);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong!\n", __func__, __LINE__,
            fchm_id, fchm_err_code);
        return 0;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        module_id = cmn_errcode_table_1[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Video:
        module_id = video_errcode_table_2[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Vdsp:
        module_id = vdsp_errcode_table_3[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        module_id = media_bottom_errcode_table_4[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Media_Top:
        module_id = media_top_errcode_table_5[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Peri:
        module_id = peri_errcode_table_6[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Hsi:
        module_id = hsi_errcode_table_7[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Gpu:
        module_id = gpu_errcode_table_8[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Ddr2:
        module_id = ddr2_errcode_table_9[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Ddr1:
        module_id = ddr1_errcode_table_10[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Ddr0:
        module_id = ddr0_errcode_table_11[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Cpe0:
        module_id = cpe_ad_errcode_table_12[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Cpe1:
        module_id = cpe_cabin_errcode_table_13[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        module_id = cpe_lite_errcode_table_14[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Cam:
        module_id = cam_errcode_table_15[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Bpu:
        module_id = bpu_errcode_table_16[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        module_id = bpu_hyp_errcode_table_17[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        module_id = bpu_vm1_errcode_table_18[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        module_id = bpu_vm0_errcode_table_19[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        module_id = bpu_pwr_errcode_table_20[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        module_id = cpu_mp4_errcode_table_21[fchm_err_code].module_id;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        module_id = cpu_mp2_errcode_table_22[fchm_err_code].module_id;
        break;
    }
    return module_id;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_moduleid_by_errcode);
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint8_t diag_get_level_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint8_t err_level = (uint8_t)NCF_LEVEL;

    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong!\n", __func__, __LINE__,
            fchm_id, fchm_err_code);
        return 0;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        err_level = cmn_errcode_table_1[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Video:
        err_level = video_errcode_table_2[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Vdsp:
        err_level = vdsp_errcode_table_3[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        err_level = media_bottom_errcode_table_4[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Media_Top:
        err_level = media_top_errcode_table_5[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Peri:
        err_level = peri_errcode_table_6[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Hsi:
        err_level = hsi_errcode_table_7[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Gpu:
        err_level = gpu_errcode_table_8[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Ddr2:
        err_level = ddr2_errcode_table_9[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Ddr1:
        err_level = ddr1_errcode_table_10[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Ddr0:
        err_level = ddr0_errcode_table_11[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Cpe0:
        err_level = cpe_ad_errcode_table_12[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Cpe1:
        err_level = cpe_cabin_errcode_table_13[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        err_level = cpe_lite_errcode_table_14[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Cam:
        err_level = cam_errcode_table_15[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Bpu:
        err_level = bpu_errcode_table_16[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        err_level = bpu_hyp_errcode_table_17[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        err_level = bpu_vm1_errcode_table_18[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        err_level = bpu_vm0_errcode_table_19[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        err_level = bpu_pwr_errcode_table_20[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        err_level = cpu_mp4_errcode_table_21[fchm_err_code].err_level;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        err_level = cpu_mp2_errcode_table_22[fchm_err_code].err_level;
        break;
    }
    return err_level;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_set_index_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        cmn_errcode_table_1[fchm_err_code].fusa_index =
            (cmn_errcode_table_1[fchm_err_code].fusa_index + (uint8_t)1) % cmn_errcode_table_1[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Video:
        video_errcode_table_2[fchm_err_code].fusa_index =
            (video_errcode_table_2[fchm_err_code].fusa_index + (uint8_t)1) % video_errcode_table_2[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Vdsp:
        vdsp_errcode_table_3[fchm_err_code].fusa_index =
            (vdsp_errcode_table_3[fchm_err_code].fusa_index + (uint8_t)1) % vdsp_errcode_table_3[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        media_bottom_errcode_table_4[fchm_err_code].fusa_index =
            (media_bottom_errcode_table_4[fchm_err_code].fusa_index + (uint8_t)1) % media_bottom_errcode_table_4[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Media_Top:
        media_top_errcode_table_5[fchm_err_code].fusa_index =
            (media_top_errcode_table_5[fchm_err_code].fusa_index + (uint8_t)1) % media_top_errcode_table_5[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Peri:
        peri_errcode_table_6[fchm_err_code].fusa_index =
            (peri_errcode_table_6[fchm_err_code].fusa_index + (uint8_t)1) % peri_errcode_table_6[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Hsi:
        hsi_errcode_table_7[fchm_err_code].fusa_index =
            (hsi_errcode_table_7[fchm_err_code].fusa_index + (uint8_t)1) % hsi_errcode_table_7[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Gpu:
        gpu_errcode_table_8[fchm_err_code].fusa_index =
            (gpu_errcode_table_8[fchm_err_code].fusa_index + (uint8_t)1) % gpu_errcode_table_8[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Ddr2:
        ddr2_errcode_table_9[fchm_err_code].fusa_index =
            (ddr2_errcode_table_9[fchm_err_code].fusa_index + (uint8_t)1) % ddr2_errcode_table_9[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Ddr1:
        ddr1_errcode_table_10[fchm_err_code].fusa_index =
            (ddr1_errcode_table_10[fchm_err_code].fusa_index + (uint8_t)1) % ddr1_errcode_table_10[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Ddr0:
        ddr0_errcode_table_11[fchm_err_code].fusa_index =
            (ddr0_errcode_table_11[fchm_err_code].fusa_index + (uint8_t)1) % ddr0_errcode_table_11[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Cpe0:
        cpe_ad_errcode_table_12[fchm_err_code].fusa_index =
            (cpe_ad_errcode_table_12[fchm_err_code].fusa_index + (uint8_t)1) % cpe_ad_errcode_table_12[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Cpe1:
        cpe_cabin_errcode_table_13[fchm_err_code].fusa_index =
            (cpe_cabin_errcode_table_13[fchm_err_code].fusa_index + (uint8_t)1) % cpe_cabin_errcode_table_13[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        cpe_lite_errcode_table_14[fchm_err_code].fusa_index =
            (cpe_lite_errcode_table_14[fchm_err_code].fusa_index + (uint8_t)1) % cpe_lite_errcode_table_14[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Cam:
        cam_errcode_table_15[fchm_err_code].fusa_index =
            (cam_errcode_table_15[fchm_err_code].fusa_index + (uint8_t)1) % cam_errcode_table_15[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Bpu:
        bpu_errcode_table_16[fchm_err_code].fusa_index =
            (bpu_errcode_table_16[fchm_err_code].fusa_index + (uint8_t)1) % bpu_errcode_table_16[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        bpu_hyp_errcode_table_17[fchm_err_code].fusa_index =
            (bpu_hyp_errcode_table_17[fchm_err_code].fusa_index + (uint8_t)1) % bpu_hyp_errcode_table_17[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        bpu_vm1_errcode_table_18[fchm_err_code].fusa_index =
            (bpu_vm1_errcode_table_18[fchm_err_code].fusa_index + (uint8_t)1) %bpu_vm1_errcode_table_18[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        bpu_vm0_errcode_table_19[fchm_err_code].fusa_index =
            (bpu_vm0_errcode_table_19[fchm_err_code].fusa_index + (uint8_t)1) % bpu_vm0_errcode_table_19[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        bpu_pwr_errcode_table_20[fchm_err_code].fusa_index =
            (bpu_pwr_errcode_table_20[fchm_err_code].fusa_index + (uint8_t)1) % bpu_pwr_errcode_table_20[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        cpu_mp4_errcode_table_21[fchm_err_code].fusa_index =
            (cpu_mp4_errcode_table_21[fchm_err_code].fusa_index + (uint8_t)1) % cpu_mp4_errcode_table_21[fchm_err_code].fusa_mask_cnt;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        cpu_mp2_errcode_table_22[fchm_err_code].fusa_index =
            (cpu_mp2_errcode_table_22[fchm_err_code].fusa_index + (uint8_t)1) % cpu_mp2_errcode_table_22[fchm_err_code].fusa_mask_cnt;
        break;
    }
    return;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct errcode_info * diag_get_info_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return NULL;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__,  fchm_id, fchm_err_code);
        return NULL;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        return &cmn_errcode_table_1[fchm_err_code];
    case (uint16_t)FchmId_Video:
        return &video_errcode_table_2[fchm_err_code];
    case (uint16_t)FchmId_Vdsp:
        return &vdsp_errcode_table_3[fchm_err_code];
    case (uint16_t)FchmId_Media_Bottom:
        return &media_bottom_errcode_table_4[fchm_err_code];
    case (uint16_t)FchmId_Media_Top:
        return &media_top_errcode_table_5[fchm_err_code];
    case (uint16_t)FchmId_Peri:
        return &peri_errcode_table_6[fchm_err_code];
    case (uint16_t)FchmId_Hsi:
        return &hsi_errcode_table_7[fchm_err_code];
    case (uint16_t)FchmId_Gpu:
        return &gpu_errcode_table_8[fchm_err_code];
    case (uint16_t)FchmId_Ddr2:
        return &ddr2_errcode_table_9[fchm_err_code];
    case (uint16_t)FchmId_Ddr1:
        return &ddr1_errcode_table_10[fchm_err_code];
    case (uint16_t)FchmId_Ddr0:
        return &ddr0_errcode_table_11[fchm_err_code];
    case (uint16_t)FchmId_Cpe0:
        return &cpe_ad_errcode_table_12[fchm_err_code];
    case (uint16_t)FchmId_Cpe1:
        return &cpe_cabin_errcode_table_13[fchm_err_code];
    case (uint16_t)FchmId_Cpe_Lite:
        return &cpe_lite_errcode_table_14[fchm_err_code];
    case (uint16_t)FchmId_Cam:
        return &cam_errcode_table_15[fchm_err_code];
    case (uint16_t)FchmId_Bpu:
        return &bpu_errcode_table_16[fchm_err_code];
    case (uint16_t)FchmId_Bpu_Hpy:
        return &bpu_hyp_errcode_table_17[fchm_err_code];
    case (uint16_t)FchmId_Bpu_Vm1:
        return &bpu_vm1_errcode_table_18[fchm_err_code];
    case (uint16_t)FchmId_Bpu_Vm0:
        return &bpu_vm0_errcode_table_19[fchm_err_code];
    case (uint16_t)FchmId_Bpu_Pwr:
        return &bpu_pwr_errcode_table_20[fchm_err_code];
    case (uint16_t)FchmId_Cpu_Mp4:
        return &cpu_mp4_errcode_table_21[fchm_err_code];
    case (uint16_t)FchmId_Cpu_Mp2:
        return &cpu_mp2_errcode_table_22[fchm_err_code];
    }
    return NULL;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static void diag_set_mask_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        cmn_errcode_table_1[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Video:
        video_errcode_table_2[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Vdsp:
        vdsp_errcode_table_3[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        media_bottom_errcode_table_4[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Media_Top:
        media_top_errcode_table_5[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Peri:
        peri_errcode_table_6[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Hsi:
        hsi_errcode_table_7[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Gpu:
        gpu_errcode_table_8[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Ddr2:
        ddr2_errcode_table_9[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Ddr1:
        ddr1_errcode_table_10[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Ddr0:
        ddr0_errcode_table_11[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Cpe0:
        cpe_ad_errcode_table_12[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Cpe1:
        cpe_cabin_errcode_table_13[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        cpe_lite_errcode_table_14[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Cam:
        cam_errcode_table_15[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Bpu:
        bpu_errcode_table_16[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        bpu_hyp_errcode_table_17[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        bpu_vm1_errcode_table_18[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        bpu_vm0_errcode_table_19[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        bpu_pwr_errcode_table_20[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        cpu_mp4_errcode_table_21[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        cpu_mp2_errcode_table_22[fchm_err_code].fusa_mask = MASK_FUSA;
        break;
    }
    osal_pr_warn("[%s, %d]Mask magic1_id:%d, magic2_id:%d \n", __func__, __LINE__, fchm_id, fchm_err_code);
    return;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint8_t diag_get_mask_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint8_t fusa_mask = (uint8_t)0;

    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        fusa_mask = cmn_errcode_table_1[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Video:
        fusa_mask = video_errcode_table_2[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Vdsp:
        fusa_mask = vdsp_errcode_table_3[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        fusa_mask = media_bottom_errcode_table_4[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Media_Top:
        fusa_mask = media_top_errcode_table_5[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Peri:
        fusa_mask = peri_errcode_table_6[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Hsi:
        fusa_mask = hsi_errcode_table_7[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Gpu:
        fusa_mask = gpu_errcode_table_8[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Ddr2:
        fusa_mask = ddr2_errcode_table_9[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Ddr1:
        fusa_mask = ddr1_errcode_table_10[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Ddr0:
        fusa_mask = ddr0_errcode_table_11[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Cpe0:
        fusa_mask = cpe_ad_errcode_table_12[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Cpe1:
        fusa_mask = cpe_cabin_errcode_table_13[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        fusa_mask = cpe_lite_errcode_table_14[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Cam:
        fusa_mask = cam_errcode_table_15[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Bpu:
        fusa_mask = bpu_errcode_table_16[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        fusa_mask = bpu_hyp_errcode_table_17[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        fusa_mask = bpu_vm1_errcode_table_18[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        fusa_mask = bpu_vm0_errcode_table_19[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        fusa_mask = bpu_pwr_errcode_table_20[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        fusa_mask = cpu_mp4_errcode_table_21[fchm_err_code].fusa_mask;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        fusa_mask = cpu_mp2_errcode_table_22[fchm_err_code].fusa_mask;
        break;
    }
    return fusa_mask;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_mask_by_errcode);

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static void diag_set_time_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code, int64_t cur_time)
{
    struct errcode_info *cb_info;
    uint8_t fusa_index;

    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]fchm_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]fchm_id:%d, fchm_err_code:%d is wrong!\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return;
    }
    cb_info = diag_get_info_by_errcode(fchm_id, fchm_err_code);
    fusa_index = cb_info->fusa_index;
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        cmn_errcode_table_1[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Video:
        video_errcode_table_2[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Vdsp:
        vdsp_errcode_table_3[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        media_bottom_errcode_table_4[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Media_Top:
        media_top_errcode_table_5[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Peri:
        peri_errcode_table_6[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Hsi:
        hsi_errcode_table_7[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Gpu:
        gpu_errcode_table_8[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Ddr2:
        ddr2_errcode_table_9[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Ddr1:
        ddr1_errcode_table_10[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Ddr0:
        ddr0_errcode_table_11[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Cpe0:
        cpe_ad_errcode_table_12[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Cpe1:
        cpe_cabin_errcode_table_13[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        cpe_lite_errcode_table_14[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Cam:
        cam_errcode_table_15[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Bpu:
        bpu_errcode_table_16[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        bpu_hyp_errcode_table_17[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        bpu_vm1_errcode_table_18[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        bpu_vm0_errcode_table_19[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        bpu_pwr_errcode_table_20[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        cpu_mp4_errcode_table_21[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        cpu_mp2_errcode_table_22[fchm_err_code].fusa_time[fusa_index] = cur_time;
        break;
    }
    return;
}
extern uint8_t diag_get_stl_phase(uint16_t module_id);
void check_fusa_interrupt_storm(uint16_t fchm_id, uint16_t fchm_err_code, int64_t fusa_time)
{
    struct errcode_info *cb_info;
    struct fchm_info fchm_err;
    uint16_t module_id = (uint16_t)0;
    uint8_t oldest_index;
    int64_t difftime;
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

    module_id = diag_get_moduleid_by_errcode(fchm_id, fchm_err_code);
    if (diag_get_stl_phase(module_id) == (uint8_t)SELFCHECK_PHASE) {
        return;
    }
    diag_set_time_by_errcode(fchm_id, fchm_err_code, fusa_time);
    diag_set_index_by_errcode(fchm_id, fchm_err_code);
    cb_info = diag_get_info_by_errcode(fchm_id, fchm_err_code);
    if (NULL == cb_info) {
        return;
    }
    oldest_index = (cb_info->fusa_index + (uint8_t)1) % (cb_info->fusa_mask_cnt);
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
        (void)diag_send_event_hardware_payload((uint16_t)ModuleId_MaskFault0, (uint16_t)EventId_StopErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &fchm_err, payload);
    }
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint8_t diag_get_selfcheck_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint8_t if_selfcheck = (uint8_t)0;

    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d is wrong!\n", __func__, __LINE__,
            fchm_err_code, fchm_id);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong!\n", __func__, __LINE__,
            fchm_id, fchm_err_code);
        return 0;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        if_selfcheck = cmn_errcode_table_1[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Video:
        if_selfcheck = video_errcode_table_2[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Vdsp:
        if_selfcheck = vdsp_errcode_table_3[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        if_selfcheck = media_bottom_errcode_table_4[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Media_Top:
        if_selfcheck = media_top_errcode_table_5[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Peri:
        if_selfcheck = peri_errcode_table_6[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Hsi:
        if_selfcheck = hsi_errcode_table_7[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Gpu:
        if_selfcheck = gpu_errcode_table_8[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Ddr2:
        if_selfcheck = ddr2_errcode_table_9[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Ddr1:
        if_selfcheck = ddr1_errcode_table_10[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Ddr0:
        if_selfcheck = ddr0_errcode_table_11[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Cpe0:
        if_selfcheck = cpe_ad_errcode_table_12[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Cpe1:
        if_selfcheck = cpe_cabin_errcode_table_13[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        if_selfcheck = cpe_lite_errcode_table_14[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Cam:
        if_selfcheck = cam_errcode_table_15[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Bpu:
        if_selfcheck = bpu_errcode_table_16[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        if_selfcheck = bpu_hyp_errcode_table_17[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        if_selfcheck = bpu_vm1_errcode_table_18[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        if_selfcheck = bpu_vm0_errcode_table_19[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        if_selfcheck = bpu_pwr_errcode_table_20[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        if_selfcheck = cpu_mp4_errcode_table_21[fchm_err_code].ifselfcheck;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        if_selfcheck = cpu_mp2_errcode_table_22[fchm_err_code].ifselfcheck;
        break;
    }
    return if_selfcheck;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_selfcheck_by_errcode);
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint8_t diag_get_partion_id_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint8_t partion = (uint8_t)0;

    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong!\n", __func__, __LINE__,
            fchm_id, fchm_err_code);
        return 0;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        partion = cmn_errcode_table_1[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Video:
        partion = video_errcode_table_2[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Vdsp:
        partion = vdsp_errcode_table_3[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        partion = media_bottom_errcode_table_4[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Media_Top:
        partion = media_top_errcode_table_5[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Peri:
        partion = peri_errcode_table_6[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Hsi:
        partion = hsi_errcode_table_7[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Gpu:
        partion = gpu_errcode_table_8[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Ddr2:
        partion = ddr2_errcode_table_9[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Ddr1:
        partion = ddr1_errcode_table_10[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Ddr0:
        partion = ddr0_errcode_table_11[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Cpe0:
        partion = cpe_ad_errcode_table_12[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Cpe1:
        partion = cpe_cabin_errcode_table_13[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        partion = cpe_lite_errcode_table_14[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Cam:
        partion = cam_errcode_table_15[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Bpu:
        partion = bpu_errcode_table_16[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        partion = bpu_hyp_errcode_table_17[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        partion = bpu_vm1_errcode_table_18[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        partion = bpu_vm0_errcode_table_19[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        partion = bpu_pwr_errcode_table_20[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        partion = cpu_mp4_errcode_table_21[fchm_err_code].partion_id;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        partion = cpu_mp2_errcode_table_22[fchm_err_code].partion_id;
        break;
    }
    return partion;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_partion_id_by_errcode);

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t diag_clear_ncf_errcode_count(uint16_t fchm_id, uint16_t fchm_err_code)
{
    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2  || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d is wrong\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return -1;
    }

    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return -2;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        cmn_errcode_table_1[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Video:
        video_errcode_table_2[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Vdsp:
        vdsp_errcode_table_3[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        media_bottom_errcode_table_4[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Media_Top:
        media_top_errcode_table_5[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Peri:
        peri_errcode_table_6[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Hsi:
        hsi_errcode_table_7[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Gpu:
        gpu_errcode_table_8[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Ddr2:
        ddr2_errcode_table_9[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Ddr1:
        ddr1_errcode_table_10[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Ddr0:
        ddr0_errcode_table_11[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Cpe0:
        cpe_ad_errcode_table_12[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Cpe1:
        cpe_cabin_errcode_table_13[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        cpe_lite_errcode_table_14[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Cam:
        cam_errcode_table_15[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Bpu:
        bpu_errcode_table_16[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        bpu_hyp_errcode_table_17[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        bpu_vm1_errcode_table_18[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        bpu_vm0_errcode_table_19[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        bpu_pwr_errcode_table_20[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        cpu_mp4_errcode_table_21[fchm_err_code].ncf_cnt = 0;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        cpu_mp2_errcode_table_22[fchm_err_code].ncf_cnt = 0;
        break;
    }
    return 0;
}


//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint32_t diag_get_ncf_errcode_count(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint32_t cnt = (uint32_t)0;

    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2  || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d is wrong\n",
            __func__, __LINE__, fchm_id, fchm_err_code);
        return 0;
    }

    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong\n", __func__, __LINE__,
            fchm_id, fchm_err_code);
        return 0;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        cnt = cmn_errcode_table_1[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Video:
        cnt = video_errcode_table_2[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Vdsp:
        cnt = vdsp_errcode_table_3[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        cnt = media_bottom_errcode_table_4[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Media_Top:
        cnt = media_top_errcode_table_5[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Peri:
        cnt = peri_errcode_table_6[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Hsi:
        cnt = hsi_errcode_table_7[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Gpu:
        cnt = gpu_errcode_table_8[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Ddr2:
        cnt = ddr2_errcode_table_9[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Ddr1:
        cnt = ddr1_errcode_table_10[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Ddr0:
        cnt = ddr0_errcode_table_11[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cpe0:
        cnt = cpe_ad_errcode_table_12[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cpe1:
        cnt = cpe_cabin_errcode_table_13[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        cnt = cpe_lite_errcode_table_14[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cam:
        cnt = cam_errcode_table_15[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Bpu:
        cnt = bpu_errcode_table_16[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        cnt = bpu_hyp_errcode_table_17[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        cnt = bpu_vm1_errcode_table_18[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        cnt = bpu_vm0_errcode_table_19[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        cnt = bpu_pwr_errcode_table_20[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        cnt = cpu_mp4_errcode_table_21[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        cnt = cpu_mp2_errcode_table_22[fchm_err_code].ncf_cnt;
        break;
    }
    return cnt;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint32_t diag_ncf_errcode_count_record(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint32_t cnt = (uint32_t)0;

    if (fchm_id > (uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0 || fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%u is wrong!\n", __func__, __LINE__, fchm_id);
        return 0;
    }

    if (fchm_err_code > diag_get_max_errorcod(fchm_id)) {
        osal_pr_err("[%s, %d]magic1_id:%d, magic2_id:%d is wrong!\n", __func__, __LINE__,
            fchm_id, fchm_err_code);
        return 0;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        cnt = ++cmn_errcode_table_1[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Video:
        cnt = ++video_errcode_table_2[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Vdsp:
        cnt = ++vdsp_errcode_table_3[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        cnt = ++media_bottom_errcode_table_4[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Media_Top:
        cnt = ++media_top_errcode_table_5[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Peri:
        cnt = ++peri_errcode_table_6[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Hsi:
        cnt = ++hsi_errcode_table_7[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Gpu:
        cnt = ++gpu_errcode_table_8[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Ddr2:
        cnt = ++ddr2_errcode_table_9[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Ddr1:
        cnt = ++ddr1_errcode_table_10[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Ddr0:
        cnt = ++ddr0_errcode_table_11[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cpe0:
        cnt = ++cpe_ad_errcode_table_12[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cpe1:
        cnt = ++cpe_cabin_errcode_table_13[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        cnt = ++cpe_lite_errcode_table_14[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cam:
        cnt = ++cam_errcode_table_15[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Bpu:
        cnt = ++bpu_errcode_table_16[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        cnt = ++bpu_hyp_errcode_table_17[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        cnt = ++bpu_vm1_errcode_table_18[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        cnt = ++bpu_vm0_errcode_table_19[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        cnt = ++bpu_pwr_errcode_table_20[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        cnt = ++cpu_mp4_errcode_table_21[fchm_err_code].ncf_cnt;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        cnt = ++cpu_mp2_errcode_table_22[fchm_err_code].ncf_cnt;
        break;
    }
    return cnt;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
uint16_t diag_get_max_errorcod(uint16_t fchm_id)
{
    uint16_t max_code = (uint16_t)0;

    if (fchm_id > (uint16_t)(uint16_t)FchmId_Cpu_Mp2 || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (fchm_id) {
    case (uint16_t)FchmId_Cmn:
        max_code = CMN_MAX_ERR;
        break;
    case (uint16_t)FchmId_Video:
        max_code = VIDEO_MAX_ERR;
        break;
    case (uint16_t)FchmId_Vdsp:
        max_code = VDSP_MAX_ERR;
        break;
    case (uint16_t)FchmId_Media_Bottom:
        max_code = MEDIA_BOTTOM_MAX_ERR;
        break;
    case (uint16_t)FchmId_Media_Top:
        max_code = MEDIA_TOP_MAX_ERR;
        break;
    case (uint16_t)FchmId_Peri:
        max_code = PERI_MAX_ERR;
        break;
    case (uint16_t)FchmId_Hsi:
        max_code = HSI_MAX_ERR;
        break;
    case (uint16_t)FchmId_Gpu:
        max_code = GPU_MAX_ERR;
        break;
    case (uint16_t)FchmId_Ddr2:
        max_code = DDR2_MAX_ERR;
        break;
    case (uint16_t)FchmId_Ddr1:
        max_code = DDR1_MAX_ERR;
        break;
    case (uint16_t)FchmId_Ddr0:
        max_code = DDR0_MAX_ERR;
        break;
    case (uint16_t)FchmId_Cpe0:
        max_code = CPE_AD_MAX_ERR;
        break;
    case (uint16_t)FchmId_Cpe1:
        max_code = CPE_CABIN_MAX_ERR;
        break;
    case (uint16_t)FchmId_Cpe_Lite:
        max_code = CPE_LITE_MAX_ERR;
        break;
    case (uint16_t)FchmId_Cam:
        max_code = CAM_MAX_ERR;
        break;
    case (uint16_t)FchmId_Bpu:
        max_code = BPU_MAX_ERR;
        break;
    case (uint16_t)FchmId_Bpu_Hpy:
        max_code = BPU_HYP_MAX_ERR;
        break;
    case (uint16_t)FchmId_Bpu_Vm1:
        max_code = BPU_VM1_MAX_ERR;
        break;
    case (uint16_t)FchmId_Bpu_Vm0:
        max_code = BPU_VM0_MAX_ERR;
        break;
    case (uint16_t)FchmId_Bpu_Pwr:
        max_code = BPU_PWR_MAX_ERR;
        break;
    case (uint16_t)FchmId_Cpu_Mp4:
        max_code = CPU_MP4_MAX_ERR;
        break;
    case (uint16_t)FchmId_Cpu_Mp2:
        max_code = CPU_MP2_MAX_ERR;
        break;
    }
    return max_code;
}

