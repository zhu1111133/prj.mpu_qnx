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

#ifndef L1_FCHM_DRIVER_H
#define L1_FCHM_DRIVER_H

#if defined __linux__
#include <linux/kernel.h>
#include <linux/io.h>
#include <linux/string.h>
#include <linux/interrupt.h>
#include <linux/platform_device.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/of_platform.h>
#include <linux/debugfs.h>
#include <linux/mfd/syscon.h>
#include <linux/regmap.h>
#include <linux/types.h>
#endif

typedef enum {
    FCHM_FAIL = -1,
    FCHM_OK = 0,
} fchm_ret_t;

typedef enum {
    IRQ_TYPE = 0,
    LONG_RST_TYPE,
} l1_fchm_type_t;

#define FCHM_ID_OFFSET (0x700u)
#define FCHM_CTRL_EN_OFFSET (0x708u)
#define l1_FCHM_EN_OFFSET (0x400u)
#define l1_FCHM_FAULT_PROC_CONFIG (0x500u)
#define L1_FCHM_EN_FIELD    (0x1u)
#define DEFCONIF_L1FCHM_CTRL      (0x1u)
#define CLEAR_L1FCHM              (0x07FF0000u)
#define L1_NCF_INVERT_VAL (0x07FFu)
#define L1_FCHM_VID_VM_FIELD (0x7)
#define L1_FCHM_VID_TYPE_FIELD  (0x1)
#define L1_FCHM_VID_TYPE_BITS                 3
#define L1_FCHM_ERR_CODE_BITS                 0
#define L1_FCHM_ERR_CODE_FIELD                0x7FFF
#define L1_FCHM_VID_VM_BITS                   0
#define L1_FCHM_CLEAR_ERRCODE (0x7FFF0000u)
#define FUSA_CODE_STORAGE_SIZE 20

struct l1_fchm_ctrl {
    void __iomem *l1_fchm_vm_base;
    void __iomem *l1_fchm_fault_proc_type;
    void __iomem *l1_fchm_id_base;
    void __iomem *l1_fchm_ctrl_en;
    void __iomem *l1_fchm_en_base;
    int32_t l1_status;
};

struct fusa_code_storage {
    uint32_t fchm_id;
    uint32_t fchm_err_code;
    uint32_t msec;
    uint32_t sec;
};

void l1_fchm_dynamics_enable(uint16_t fchm_id);
void l1_fchm_dynamics_disable(uint16_t fchm_id);
#endif
