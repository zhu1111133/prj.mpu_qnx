/**
 * @file bpu_stl.c
 *
 * @NO{S04E02C04U}
 *
 * @ASIL{B}
 *
 * @Requirement ID {SYSSW-SSR-S04E02C04-00007,SYSSW-SSR-S04E02C04-00008,SYSSW-SSR-S04E02C04-00009,SYSSW-SSR-S04E02C04-00019}
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#define pr_fmt(fmt) "bpu-stl: " fmt
// #include <linux/module.h>
// #include <linux/device.h>
// #include <linux/of.h>
// #include <linux/fs.h>
// #include <linux/slab.h>
// #include <linux/platform_device.h>
// #include <linux/delay.h>
// #include <asm/io.h>
// #include <linux/uaccess.h>
// #include <linux/hobot_diag.h>
#include "bpu.h"
#include "bpu_core.h"
#include "bpu_stl.h"
#include "hobot_diag.h"
#include "of_fdt.h"
#include "bpu_osdep.h"
/* only some soc support hw stl */

/* Use for diagnose report payload code */
#define DIAG_ID	208
#define BPU_HEART_LOST	0x55AAU
/**
 * @struct bpu_stl
 * Define the struct to bpu stl
 * @NO{S04E02C04}
 *
 * @var bpu_stl::dev
 * linux device struct pointer
 * @var bpu_stl::hp_fusa_base
 * bpu hypervisor fusa register base address
 * @var bpu_stl::hp_fusa_size
 * bpu hypervisor fusa register address range size
 * @var bpu_stl::role0_fusa_base
 * bpu role0 fusa register base address
 * @var bpu_stl::role1_fusa_size
 * bpu role1 fusa register address range size
 * @var bpu_stl::inited
 * if bpu stl enabled
 * @var bpu_stl::diag_info
 * for register to diagnose
 * @var bpu_stl::index
 * the bpu stl index from dts
 * @var bpu_stl::tasklet
 * tasklet for error recovery
 * @var bpu_stl::selfcheck_comp
 * selfchec_comp for selfcheck error
 * @var bpu_stl::last_fchm_error
 * record last fchm error
 *
 */
struct bpu_stl {
	struct device *dev;
	uint64_t hp_fusa_base;
	uint64_t hp_fusa_size;

	uint64_t role0_fusa_base;
	uint64_t role0_fusa_size;

	uint64_t role1_fusa_base;
	uint64_t role1_fusa_size;
	uint16_t inited;
	struct diag_fusa_register diag_info;
	uint32_t index;
	struct tasklet_struct tasklet;
	osal_complete_t selfcheck_comp;
	struct fchm_info last_fchm_err;
};

/**
 * @struct bpu_fusa_err_range
 * Define the struct of bpu fusa register error range
 * @NO{S04E02C04}
 *
 * @var bpu_fusa_err_range::mask
 * the bpu fusa register mask
 * @var bpu_fusa_err_range::errno_start
 * the start num of the bpu fusa register
 * @var bpu_fusa_err_range::errno_end
 * the end start num of the bpu fusa register
 */
typedef struct bpu_fusa_err_range {
	uint32_t mask;
	uint32_t errno_start;
	uint32_t errno_end;
	uint8_t err_bit[32];
} bpu_fusa_err_range_t;

/**
 * @struct bpu_fusa_reg_info
 * Define the struct of bpu fusa register infomation
 * @NO{S04E02C04}
 *
 * @var bpu_fusa_reg_info::type
 * the bpu fusa register type
 * @var bpu_fusa_reg_info::err_range
 * the bpu fusa register error range
 */
typedef struct bpu_fusa_reg_info {
	bpu_fusa_type_t type;
	bpu_fusa_err_range_t err_range[ROLE_NUM];
} bpu_fusa_reg_info_t;

typedef struct bpu_exception_reg_info {
	bpu_excep_type_t type;
	bpu_fusa_err_range_t err_range[ROLE_NUM];
} bpu_excep_reg_info_t;

static const bpu_fusa_reg_info_t g_fusa_reg_info[FUSA_TYPE_NUM] = {
	{TYPE_AAE0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_AAE0_FUSA_MASK, 3, 6,
					{18, 17, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_AAE0_FUSA_MASK, 3, 6,
					{18, 17, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_ACU, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_ACU_FUSA_MASK, 7, 14,
					{28, 27, 26, 25, 24, 21, 17, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_ACU_FUSA_MASK, 7, 14,
					{28, 27, 26, 25, 24, 21, 17, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_APM_SPU0, {{REG_BPU_SYS_APM_SPU0_FUSA_MASK, 3, 16,
					{24, 23, 20, 19, 18, 17, 16, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_APM_SPU0_FUSA_MASK, 15, 28,
					{24, 23, 20, 19, 18, 17, 16, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_APM_SPU0_FUSA_MASK, 15, 28,
					{24, 23, 20, 19, 18, 17, 16, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_APM_SPU1, {{REG_BPU_SYS_APM_SPU1_FUSA_MASK, 33, 60,
					{24, 25, 26, 27, 20, 21, 22, 23, 16, 17, 18, 19, 12, 13, 14, 15, 8, 9, 10, 11, 4, 5, 6, 7, 0, 1, 2, 3, 0, 0, 0, 0}},
					{REG_BPU_SYS_APM_SPU1_FUSA_MASK, 343u, 370u,
					{24, 25, 26, 27, 20, 21, 22, 23, 16, 17, 18, 19, 12, 13, 14, 15, 8, 9, 10, 11, 4, 5, 6, 7, 0, 1, 2, 3, 0, 0, 0, 0}},
					{REG_BPU_SYS_APM_SPU1_FUSA_MASK, 343u, 370u,
					{24, 25, 26, 27, 20, 21, 22, 23, 16, 17, 18, 19, 12, 13, 14, 15, 8, 9, 10, 11, 4, 5, 6, 7, 0, 1, 2, 3, 0, 0, 0, 0}}}},
	{TYPE_APM_SPU2, {{REG_BPU_SYS_APM_SPU2_FUSA_MASK, 17, 32,
					{8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_APM_SPU2_FUSA_MASK, 327u, 342u,
					{8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_APM_SPU2_FUSA_MASK, 327u, 342u,
					{8, 9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_TOP_MEM, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_APM_TOP_MEM_FUSA_MASK, 29, 42,
					{15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_APM_TOP_MEM_FUSA_MASK, 29, 42,
					{15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_LOAD0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_LOAD0_FUSA_MASK, 43, 49,
					{23, 18, 17, 16, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_LOAD0_FUSA_MASK, 43, 49,
					{23, 18, 17, 16, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_LOAD1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_LOAD1_FUSA_MASK, 50, 56,
					{23, 18, 17, 16, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_LOAD1_FUSA_MASK, 50, 56,
					{23, 18, 17, 16, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_STORE0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_STORE0_FUSA_MASK, 57, 65,
					{19, 18, 17, 16, 11, 10, 9, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_STORE0_FUSA_MASK, 57, 65,
					{19, 18, 17, 16, 11, 10, 9, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_STORE1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_STORE1_FUSA_MASK, 66, 74,
					{19, 18, 17, 16, 11, 10, 9, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_STORE1_FUSA_MASK, 66, 74,
					{19, 18, 17, 16, 11, 10, 9, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_TAE0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TAE0_FUSA_MASK, 75, 94,
					{24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TAE0_FUSA_MASK, 75, 94,
					{24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_TAE1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TAE1_FUSA_MASK, 95, 114,
					{24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TAE1_FUSA_MASK, 95, 114,
					{24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_TOP_NOC0, {{REG_BPU_SYS_TOP_NOC0_FUSA_MASK, 61, 92,
					{31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0}},
					{REG_BPU_SYS_TOP_NOC0_FUSA_MASK, 115, 146,
					{31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0}},
					{REG_BPU_SYS_TOP_NOC0_FUSA_MASK, 115, 146,
					{31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0}}}},
	{TYPE_TOP_NOC1, {{REG_BPU_SYS_TOP_NOC1_HYP_FUSA_MASK, 93, 104,
					{9, 8, 7, 6, 5, 4, 3, 2, 1, 0, 11, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TOP_NOC1_FUSA_MASK, 147, 148,
					{11, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TOP_NOC1_FUSA_MASK, 147, 148,
					{11, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_TRANS0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TRANS0_FUSA_MASK, 149, 160,
					{17, 16, 15, 11, 10, 9, 8, 5, 4, 0, 12, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TRANS0_FUSA_MASK, 149, 160,
					{17, 16, 15, 11, 10, 9, 8, 5, 4, 0, 12, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_VAE0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VAE0_FUSA_MASK, 161, 177,
					{23, 22, 21, 20, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_VAE0_FUSA_MASK, 161, 177,
					{23, 22, 21, 20, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_VPU0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VPU0_FUSA_MASK, 178, 206,
					{28, 27, 26, 25, 24, 23, 22, 19, 20, 21, 16, 17, 18, 13, 14, 15, 10, 11, 12, 7, 8, 9, 4, 5, 6, 1, 2, 3, 0, 0, 0, 0}},
					{REG_BPU_SYS_VPU0_FUSA_MASK, 178, 206,
					{28, 27, 26, 25, 24, 23, 22, 19, 20, 21, 16, 17, 18, 13, 14, 15, 10, 11, 12, 7, 8, 9, 4, 5, 6, 1, 2, 3, 0, 0, 0, 0}}}},
	{TYPE_PIOPT, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_PIOPT_FUSA_MASK, 207, 208,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_PIOPT_FUSA_MASK, 207, 208,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_SYSREG, {{REG_BPU_SYS_SYSREG_FUSA_MASK, 105u, 105u,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_SYSREG_FUSA_MASK, 209, 209,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_SYSREG_FUSA_MASK, 209, 209,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_SYSCTRL, {{REG_BPU_SYS_SYSREG_FUSA_MASK, 106u, 106u,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_SYSCTRL_FUSA_MASK, 210, 210,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_SYSCTRL_FUSA_MASK, 210, 210,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_L1MPHYGRP0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHYGRP0_FUSA_MASK, 211, 242,
					{16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}},
					{REG_BPU_SYS_L1MPHYGRP0_FUSA_MASK, 211, 242,
					{16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}}}},
	{TYPE_L1MPHYGRP1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHYGRP1_FUSA_MASK, 243, 258,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHYGRP1_FUSA_MASK, 243, 258,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_L1MPHYGRP2, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHYGRP2_FUSA_MASK, 259, 274,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHYGRP2_FUSA_MASK, 259, 274,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_L1MPHYGRP3, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHYGRP3_FUSA_MASK, 275, 306,
					{16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}},
					{REG_BPU_SYS_L1MPHYGRP3_FUSA_MASK, 275, 306,
					{16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}}}},
	{TYPE_HPM, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_HPM_FUSA_MASK, 307, 315,
					{25, 24, 23, 22, 21, 20, 17, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_HPM_FUSA_MASK, 307, 315,
					{25, 24, 23, 22, 21, 20, 17, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_OPM, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_OPM_FUSA_MASK, 316, 316,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_OPM_FUSA_MASK, 316, 316,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_DBGIF, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_DBGIF_FUSA_MASK, 371, 375,
					{6, 5, 4, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_DBGIF_FUSA_MASK, 371, 375,
					{6, 5, 4, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_TMU, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TMU_FUSA_MASK, 376, 377,
					{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TMU_FUSA_MASK, 376, 377,
					{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_IPC, {{REG_BPU_SYS_IPC_FUSA_MASK, 107u, 107u,
					{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_IPC_FUSA_MASK, 378, 378,
					{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_IPC_FUSA_MASK, 378, 378,
					{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_SYSREG_EXCEPT_TOP, {{REG_BPU_SYS_SYSREG_EXCEPT_TOP_FUSA_MASK, 108u, 108u,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_SYSREG_EXCEPT_TOP_FUSA_MASK, 379, 379,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_SYSREG_EXCEPT_TOP_FUSA_MASK, 379, 379,
					{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_AAE1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_AAE1_FUSA_MASK, 380, 383,
					{18, 17, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_AAE1_FUSA_MASK, 380, 383,
					{18, 17, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_AAE2, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_AAE2_FUSA_MASK, 384, 387,
					{18, 17, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_AAE2_FUSA_MASK, 384, 387,
					{18, 17, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_TRANS1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TRANS1_FUSA_MASK, 388, 399,
					{17, 16, 15, 11, 10, 9, 8, 5, 4, 0, 12, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TRANS1_FUSA_MASK, 388, 399,
					{17, 16, 15, 11, 10, 9, 8, 5, 4, 0, 12, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_TRANS2, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TRANS2_FUSA_MASK, 400, 411,
					{17, 16, 15, 11, 10, 9, 8, 5, 4, 0, 12, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TRANS2_FUSA_MASK, 400, 411,
					{17, 16, 15, 11, 10, 9, 8, 5, 4, 0, 12, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_VAE1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VAE1_FUSA_MASK, 412, 428,
					{23, 22, 21, 20, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_VAE1_FUSA_MASK, 412, 428,
					{23, 22, 21, 20, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_VAE2, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VAE2_FUSA_MASK, 429, 448,
					{24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_VAE2_FUSA_MASK, 429, 448,
					{24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_VPU1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VPU1_FUSA_MASK, 449, 477,
					{28, 27, 26, 25, 24, 23, 22, 19, 20, 21, 16, 17, 18, 13, 14, 15, 10, 11, 12, 7, 8, 9, 4, 5, 6, 1, 2, 3, 0, 0, 0, 0}},
					{REG_BPU_SYS_VPU1_FUSA_MASK, 449, 477,
					{28, 27, 26, 25, 24, 23, 22, 19, 20, 21, 16, 17, 18, 13, 14, 15, 10, 11, 12, 7, 8, 9, 4, 5, 6, 1, 2, 3, 0, 0, 0, 0}}}},
	{TYPE_VAE2, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VAE2_FUSA_MASK, 478, 494,
					{23, 22, 21, 20, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_VAE2_FUSA_MASK, 478, 494,
					{23, 22, 21, 20, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{TYPE_TOP_NOC1_PART2, {{0, 0, 0, {0u}},
					{REG_BPU_SYS_TOP_NOC1_PART2_FUSA_MASK, 317, 326,
					{9, 8, 7, 6, 5, 4, 3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TOP_NOC1_PART2_FUSA_MASK, 317, 326,
					{9, 8, 7, 6, 5, 4, 3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}}
};

static const bpu_excep_reg_info_t g_exception_reg_info[EXP_TYPE_NUM] = {
	{EXP_TYPE_L1MPHYGRP0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY0_EXCEPT_MASK, 686, 687,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY0_EXCEPT_MASK, 686, 687,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY1_EXCEPT_MASK, 688, 689,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY1_EXCEPT_MASK, 688, 689,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP2, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY2_EXCEPT_MASK, 690, 691,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY2_EXCEPT_MASK, 690, 691,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP3, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY3_EXCEPT_MASK, 692, 693,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY3_EXCEPT_MASK, 692, 693,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP4, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY4_EXCEPT_MASK, 694, 695,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY4_EXCEPT_MASK, 694, 695,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP5, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY5_EXCEPT_MASK, 696, 697,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY5_EXCEPT_MASK, 696, 697,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP6, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY6_EXCEPT_MASK, 698, 699,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY6_EXCEPT_MASK, 698, 699,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP7, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY7_EXCEPT_MASK, 700, 701,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY7_EXCEPT_MASK, 700, 701,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP8, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY8_EXCEPT_MASK, 702, 703,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY8_EXCEPT_MASK, 702, 703,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP9, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY9_EXCEPT_MASK, 704, 705,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY9_EXCEPT_MASK, 704, 705,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP10, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY10_EXCEPT_MASK, 706, 707,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY10_EXCEPT_MASK, 706, 707,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP11, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY11_EXCEPT_MASK, 708, 709,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY11_EXCEPT_MASK, 708, 709,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP12, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY12_EXCEPT_MASK, 710, 711,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY12_EXCEPT_MASK, 710, 711,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP13, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY13_EXCEPT_MASK, 712, 713,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY13_EXCEPT_MASK, 712, 713,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP14, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY14_EXCEPT_MASK, 714, 715,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY14_EXCEPT_MASK, 714, 715,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_L1MPHYGRP15, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_L1MPHY15_EXCEPT_MASK, 716, 717,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_L1MPHY15_EXCEPT_MASK, 716, 717,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},

	{EXP_TYPE_PIOPT, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_PIOPT_EXCEPT_MASK, 515, 516,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_PIOPT_EXCEPT_MASK, 515, 516,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_AAE0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_AAE_EXCEPT_MASK, 517, 518,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_AAE_EXCEPT_MASK, 517, 518,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},

	{EXP_TYPE_ACU, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_ACU_EXCEPT_MASK, 519, 531,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_ACU_EXCEPT_MASK, 519, 531,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_APM, {{REG_BPU_SYS_APM_EXCEPT_MASK, 131, 136,
					{0, 1, 2, 3, 4, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_APM_EXCEPT_MASK, 532, 537,
					{0, 1, 2, 3, 4, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_APM_EXCEPT_MASK, 532, 537,
					{0, 1, 2, 3, 4, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_TAE0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TAE0_EXCEPT_MASK, 538, 563,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TAE0_EXCEPT_MASK, 538, 563,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_TAE1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TAE1_EXCEPT_MASK, 564, 589,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TAE1_EXCEPT_MASK, 564, 589,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_TARNS0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TRANS_EXCEPT_MASK, 590, 597,
					{0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TRANS_EXCEPT_MASK, 590, 597,
					{0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_VAE0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VAE_EXCEPT_MASK, 598, 609,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_VAE_EXCEPT_MASK, 598, 609,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_LOAD0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_LOAD0_EXCEPT_MASK, 623, 633,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_LOAD0_EXCEPT_MASK, 623, 633,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_LOAD1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_LOAD1_EXCEPT_MASK, 646, 656,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_LOAD1_EXCEPT_MASK, 646, 656,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_STORE0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_STORE0_EXCEPT_MASK, 634, 645,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_STORE0_EXCEPT_MASK, 634, 645,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_STORE1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_STORE1_EXCEPT_MASK, 657, 668,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_STORE1_EXCEPT_MASK, 657, 668,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_HPM, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_HPM_EXCEPT_MASK, 669, 671,
					{0, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_HPM_EXCEPT_MASK, 669, 671,
					{0, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_TOPNOC, {
					{REG_BPU_SYS_TOPNOC_EXCEPT_MASK, 137, 150,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TOPNOC_EXCEPT_MASK, 672, 685,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TOPNOC_EXCEPT_MASK, 672, 685,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_VPU0, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VPU_EXCEPT_MASK, 610, 622,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_VPU_EXCEPT_MASK, 610, 622,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_TMU, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TMU_EXCEPT_MASK, 718, 738,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TMU_EXCEPT_MASK, 718, 738,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_PVT, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_PVT_EXCEPT_MASK, 739, 748,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_PVT_EXCEPT_MASK, 739, 748,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_AAE1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_AAE1_EXCEPT_MASK, 749, 750,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_AAE1_EXCEPT_MASK, 749, 750,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_AAE2, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_AAE2_EXCEPT_MASK, 751, 752,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_AAE2_EXCEPT_MASK, 751, 752,
					{0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_TARNS1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TRANS1_EXCEPT_MASK, 753, 760,
					{0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TRANS1_EXCEPT_MASK, 753, 760,
					{0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_TARNS2, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TRANS2_EXCEPT_MASK, 761, 768,
					{0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TRANS2_EXCEPT_MASK, 761, 768,
					{0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_VAE1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VAE1_EXCEPT_MASK, 769, 780,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_VAE1_EXCEPT_MASK, 769, 780,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_TAE2, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_TAE2_EXCEPT_MASK, 781, 806,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_TAE2_EXCEPT_MASK, 781, 806,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_VPU1, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VPU1_EXCEPT_MASK, 807, 819,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_VPU1_EXCEPT_MASK, 807, 819,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}},
	{EXP_TYPE_VAE2, {{0u, 0u, 0u, {0u}},
					{REG_BPU_SYS_VAE2_EXCEPT_MASK, 820, 831,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
					{REG_BPU_SYS_VAE2_EXCEPT_MASK, 820, 831,
					{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}}
};

static void bpu_stl_last_fchm_err_check(struct bpu_stl *stl);

/**
 * @brief lock bpu stl registers to prevent unexpect write
 *
 * @param[in] stl: bpu stl struct
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void bpu_stl_config_lock(struct bpu_stl *stl)
{
	if (stl->hp_fusa_base != 0U) {
		bpu_stl_writel(0, stl->hp_fusa_base, 0x1000u + REG_BPU_SYS_REG_FUSA_PASSWORD);
	}

	if (stl->role0_fusa_base != 0U) {
		bpu_stl_writel(0, stl->role0_fusa_base, 0x1000u + REG_BPU_SYS_REG_FUSA_PASSWORD);
	}

	if (stl->role1_fusa_base != 0U) {
		bpu_stl_writel(0, stl->role1_fusa_base, 0x1000u + REG_BPU_SYS_REG_FUSA_PASSWORD);
	}
}

/**
 * @brief unlock bpu stl registers for writing
 *
 * @param[in] stl: bpu stl struct
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_stl_config_unlock(struct bpu_stl *stl)
{
	if (stl->hp_fusa_base != 0U) {
		bpu_stl_writel(BPU_FUSA_PASSWORD, stl->hp_fusa_base, 0x1000u + REG_BPU_SYS_REG_FUSA_PASSWORD);
	}

	if (stl->role0_fusa_base != 0U) {
		bpu_stl_writel(BPU_FUSA_PASSWORD, stl->role0_fusa_base, 0x1000u + REG_BPU_SYS_REG_FUSA_PASSWORD);
	}

	if (stl->role1_fusa_base != 0U) {
		bpu_stl_writel(BPU_FUSA_PASSWORD, stl->role1_fusa_base, 0x1000u + REG_BPU_SYS_REG_FUSA_PASSWORD);
	}
}

/**
 * @brief lock bpu exception registers to prevent unexpect write
 *
 * @param[in] stl: bpu stl struct
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void bpu_excep_config_lock(struct bpu_stl *stl)
{
	if (stl->hp_fusa_base != 0U) {
		bpu_stl_writel(0, stl->hp_fusa_base, REG_BPU_SYS_REG_FUSA_PASSWORD);
	}

	if (stl->role0_fusa_base != 0U) {
		bpu_stl_writel(0, stl->role0_fusa_base, REG_BPU_SYS_REG_FUSA_PASSWORD);
	}

	if (stl->role1_fusa_base != 0U) {
		bpu_stl_writel(0, stl->role1_fusa_base, REG_BPU_SYS_REG_FUSA_PASSWORD);
	}
}

/**
 * @brief unlock bpu exception registers for writing
 *
 * @param[in] stl: bpu stl struct
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void bpu_excep_config_unlock(struct bpu_stl *stl)
{
	if (stl->hp_fusa_base != 0U) {
		bpu_stl_writel(BPU_FUSA_PASSWORD, stl->hp_fusa_base, REG_BPU_SYS_REG_FUSA_PASSWORD);
	}

	if (stl->role0_fusa_base != 0U) {
		bpu_stl_writel(BPU_FUSA_PASSWORD, stl->role0_fusa_base, REG_BPU_SYS_REG_FUSA_PASSWORD);
	}

	if (stl->role1_fusa_base != 0U) {
		bpu_stl_writel(BPU_FUSA_PASSWORD, stl->role1_fusa_base, REG_BPU_SYS_REG_FUSA_PASSWORD);
	}
}

/**
 * @brief mask bpu stl fusa event
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_stl_mask(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_fusa_type_t type)
{
	uint32_t set_offset, check_offset;
	uint64_t base;
	uint32_t tmp_val;

	set_offset = BPU_FUSA_REG_SETMASK(role, type);
	check_offset = BPU_FUSA_REG_MASK(role, type);
	if ((set_offset == REG_BPU_SYS_INVALID_OFFSET)
		|| (check_offset == REG_BPU_SYS_INVALID_OFFSET)) {
		return 0;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base + 0x1000u;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base + 0x1000u;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base + 0x1000u;
		break;
	default:
		return -EINVAL;
	}

	if (base == 0U) {
		return 0;
	}

	bpu_stl_config_unlock(stl);
	bpu_stl_writel(g_fusa_reg_info[type].err_range[role].mask, base, set_offset);
	tmp_val = bpu_stl_readl(base, check_offset);
	bpu_stl_config_lock(stl);
	if ((tmp_val & g_fusa_reg_info[type].err_range[role].mask)
			!= g_fusa_reg_info[type].err_range[role].mask) {
		return -EFAULT;
	}

	return 0;
}

/**
 * @brief unmask bpu stl fusa event
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_stl_unmask(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_fusa_type_t type)
{
	uint32_t set_offset, check_offset;
	uint64_t base;
	uint32_t tmp_val;

	set_offset = BPU_FUSA_REG_UNMASK(role, type);
	check_offset = BPU_FUSA_REG_MASK(role, type);
	if ((set_offset == REG_BPU_SYS_INVALID_OFFSET)
		|| (check_offset == REG_BPU_SYS_INVALID_OFFSET)) {
		return 0;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base + 0x1000u;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base + 0x1000u;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base + 0x1000u;
		break;
	default:
		return -EINVAL;
	}

	if (base == 0U) {
		return 0;
	}

	bpu_stl_config_unlock(stl);
	bpu_stl_writel(g_fusa_reg_info[type].err_range[role].mask, base, set_offset);
	tmp_val = bpu_stl_readl(base, check_offset);
	bpu_stl_config_lock(stl);
	if ((tmp_val & g_fusa_reg_info[type].err_range[role].mask) != 0U) {
		return -EFAULT;
	}

	return 0;
}

/**
 * @brief bpu stl check unmask 
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_check_stl_unmask(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_fusa_type_t type, uint32_t *mask_val)
{
	uint32_t check_offset;
	uint64_t base;
	uint32_t tmp_val;

	check_offset = BPU_FUSA_REG_MASK(role, type);
	if ((check_offset == REG_BPU_SYS_INVALID_OFFSET)) {
		return 0;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base + 0x1000u;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base + 0x1000u;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base + 0x1000u;
		break;
	default:
		return -EINVAL;
	}

	if (base == 0U) {
		return 0;
	}

	bpu_stl_config_unlock(stl);
	tmp_val = bpu_stl_readl(base, check_offset);
	bpu_stl_config_lock(stl);
	if ((tmp_val & g_fusa_reg_info[type].err_range[role].mask) != 0U) {
		*mask_val = tmp_val;
		return -EFAULT;
	}

	return 0;
}

/**
 * @brief Get bpu stl fusa error status
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t bpu_stl_status(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_fusa_type_t type)
{
	uint32_t check_offset;
	uint64_t base;
	uint32_t tmp_val;

	check_offset = BPU_FUSA_REG_STATUS(role, type);
	if (check_offset == REG_BPU_SYS_INVALID_OFFSET) {
		return 0;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base + 0x1000u;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base + 0x1000u;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base + 0x1000u;
		break;
	default:
		return 0;
	}

	if (base == 0U) {
		return 0;
	}

	bpu_stl_config_unlock(stl);
	tmp_val = bpu_stl_readl(base, check_offset);
	bpu_stl_config_lock(stl);

	return tmp_val;
}

/**
 * @brief Clear bpu stl fusa error
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t bpu_stl_clear(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_fusa_type_t type)
{
	uint32_t check_offset;
	uint64_t base;
	uint32_t tmp_val;

	check_offset = BPU_FUSA_REG_STATUS(role, type);
	if (check_offset == REG_BPU_SYS_INVALID_OFFSET) {
		return 0;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base + 0x1000u;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base + 0x1000u;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base + 0x1000u;
		break;
	default:
		return 0;
	}

	if (base == 0U) {
		return 0;
	}

	bpu_stl_config_unlock(stl);
	tmp_val = bpu_stl_readl(base, check_offset);
	bpu_stl_writel(tmp_val, base, check_offset);
	bpu_stl_config_lock(stl);

	return 1;
}

/**
 * @brief mask bpu stl exception event
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_excep_mask(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_excep_type_t type)
{
	uint32_t set_offset, check_offset;
	uint64_t base;
	uint32_t tmp_val;

	set_offset = BPU_EXCEP_REG_SETMASK(role, type);
	check_offset = BPU_EXCEP_REG_MASK(role, type);
	if ((set_offset == REG_BPU_SYS_INVALID_OFFSET)
		|| (check_offset == REG_BPU_SYS_INVALID_OFFSET)) {
		return 0;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base;
		break;
	default:
		return -EINVAL;
	}

	if (base == 0U) {
		return 0;
	}

	bpu_excep_config_unlock(stl);
	bpu_stl_writel(g_exception_reg_info[type].err_range[role].mask, base, set_offset);
	tmp_val = bpu_stl_readl(base, check_offset);
	bpu_excep_config_lock(stl);
	if ((tmp_val & g_exception_reg_info[type].err_range[role].mask)
			!= g_exception_reg_info[type].err_range[role].mask) {
		return -EFAULT;
	}

	return 0;
}

/**
 * @brief bpu stl check unmask exception event
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_check_excep_unmask(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_excep_type_t type, uint32_t *mask_val)
{
	uint32_t check_offset;
	uint64_t base;
	uint32_t tmp_val;

	check_offset = BPU_EXCEP_REG_MASK(role, type);
	if ((check_offset == REG_BPU_SYS_INVALID_OFFSET)) {
		return 0;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base;
		break;
	default:
		return -EINVAL;
	}

	if (base == 0U) {
		return 0;
	}

	bpu_excep_config_unlock(stl);
	tmp_val = bpu_stl_readl(base, check_offset);
	bpu_excep_config_lock(stl);
	if ((tmp_val & g_exception_reg_info[type].err_range[role].mask) != 0U) {
		*mask_val = tmp_val;
		return -EFAULT;
	}

	return 0;
}

/**
 * @brief bpu stl exception event
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_excep_unmask(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_excep_type_t type)
{
	uint32_t set_offset, check_offset;
	uint64_t base;
	uint32_t tmp_val;

	set_offset = BPU_EXCEP_REG_UNMASK(role, type);
	check_offset = BPU_EXCEP_REG_MASK(role, type);
	if ((set_offset == REG_BPU_SYS_INVALID_OFFSET)
		|| (check_offset == REG_BPU_SYS_INVALID_OFFSET)) {
		return 0;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base;
		break;
	default:
		return -EINVAL;
	}

	if (base == 0U) {
		return 0;
	}

	bpu_excep_config_unlock(stl);
	bpu_stl_writel(g_exception_reg_info[type].err_range[role].mask, base, set_offset);
	tmp_val = bpu_stl_readl(base, check_offset);
	bpu_excep_config_lock(stl);
	if ((tmp_val & g_exception_reg_info[type].err_range[role].mask) != 0U) {
		return -EFAULT;
	}

	return 0;
}

/**
 * @brief Get bpu stl exception error status
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t bpu_excep_status(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_excep_type_t type)
{
	uint32_t check_offset;
	uint64_t base;
	uint32_t tmp_val;

	check_offset = BPU_EXCEP_REG_STATUS(role, type);
	if (check_offset == REG_BPU_SYS_INVALID_OFFSET) {
		return 0;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base;
		break;
	default:
		return 0;
	}

	if (base == 0U) {
		return 0;
	}

	bpu_excep_config_unlock(stl);
	tmp_val = bpu_stl_readl(base, check_offset);
	bpu_excep_config_lock(stl);

	return tmp_val;
}

/**
 * @brief Clear bpu stl exception error
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t bpu_excep_clear(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_excep_type_t type)
{
	uint32_t check_offset;
	uint64_t base;
	uint32_t tmp_val;

	check_offset = BPU_EXCEP_REG_STATUS(role, type);
	if (check_offset == REG_BPU_SYS_INVALID_OFFSET) {
		return 0;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base;
		break;
	default:
		return 0;
	}

	if (base == 0U) {
		return 0;
	}

	bpu_excep_config_unlock(stl);
	tmp_val = bpu_stl_readl(base, check_offset);
	bpu_stl_writel(tmp_val, base, check_offset);
	bpu_excep_config_lock(stl);

	return 1;
}

/**
 * @brief Inject bpu stl fusa error
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 * @param[in] bit_index: bpu fusa inject offest bit
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_stl_inject(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_fusa_type_t type, uint8_t bit_index)
{
	uint32_t set_offset;
	uint64_t base;

	set_offset = BPU_FUSA_REG_INJECT(role, type);
	if (set_offset == REG_BPU_SYS_INVALID_OFFSET) {
		return -EINVAL;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base + 0x1000u;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base + 0x1000u;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base + 0x1000u;
		break;
	default:
		return -EINVAL;
	}

	if ((base == 0U) || (bit_index > 31U)) {
		return -EINVAL;
	}

	bpu_stl_config_unlock(stl);
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
	bpu_stl_writel((0x1U << bit_index), base, set_offset);
	bpu_stl_config_lock(stl);

	return 0;
}

/**
 * @brief Inject bpu stl exception error
 *
 * @param[in] stl: bpu stl struct
 * @param[in] role: bpu event role
 * @param[in] type: bpu fusa type
 * @param[in] bit_index: bpu fusa inject offest bit
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_excep_inject(struct bpu_stl *stl, bpu_fusa_role_t role, bpu_excep_type_t type, uint8_t bit_index)
{
	uint32_t set_offset;
	uint64_t base;

	set_offset = BPU_EXCEP_REG_INJECT(role, type);
	if (set_offset == REG_BPU_SYS_INVALID_OFFSET) {
		return -EINVAL;
	}

	switch (role) {
	case ROLE_0:
		base = stl->role0_fusa_base;
		break;
	case ROLE_1:
		base = stl->role1_fusa_base;
		break;
	case ROLE_HP:
		base = stl->hp_fusa_base;
		break;
	default:
		return -EINVAL;
	}

	if ((base == 0U) || (bit_index > 31U)) {
		return -EINVAL;
	}

	bpu_excep_config_unlock(stl);
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
	bpu_stl_writel((0x1U << bit_index), base, set_offset);
	bpu_excep_config_lock(stl);

	return 0;
}

/**
 * @brief BPU stl start work after bpu powerup
 *
 * @param[in] stl: bpu stl struct
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_stl_enable(struct bpu_stl *stl)
{
	int32_t ret, i, j;

	if (stl == NULL) {
		bpu_pr_err("NO Real BPU stl to be enable!!\n");
		return -ENODEV;
	}

	for (i = 0; i < (int32_t)ROLE_NUM; i++) {
		for (j = 0; j < (int32_t)FUSA_TYPE_NUM; j++) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			(void)bpu_stl_clear(stl, i, j);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			ret = bpu_stl_unmask(stl, i, j);
			if (ret < 0) {
				bpu_pr_err("BPU stl unmask fusa(%d, %d) failed ret %d\n", i, j, ret);
			}
		}
		for (j = 0; j < (int32_t)EXP_TYPE_NUM; j++) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			(void)bpu_excep_clear(stl, i, j);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			ret = bpu_excep_unmask(stl, i, j);
			if (ret < 0) {
				bpu_pr_err("BPU stl unmask excep(%d, %d) failed\n", i, j);
			}
		}
	}

	stl->inited = 1;
    ret = diag_fusa_func_register(&stl->diag_info);
	if (ret < 0) {
		bpu_pr_err("Register BPU stl to diagnose failed!!\n");
		return ret;
	}

	bpu_stl_last_fchm_err_check(stl);

	return ret;
}
/**
 * @brief BPU stl check unmask
 *
 * @param[in] stl: bpu stl struct
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_stl_check_unmask(struct bpu_stl *stl, uint32_t *mask_val)
{
	int32_t ret, i, j;

	if (stl == NULL) {
		bpu_pr_err("NO Real BPU stl to be enable!!\n");
		return -ENODEV;
	}

	for (i = 0; i < (int32_t)ROLE_NUM; i++) {
		for (j = 0; j < (int32_t)FUSA_TYPE_NUM; j++) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			ret = bpu_check_stl_unmask(stl, i, j, mask_val);
			if (ret < 0) {
				bpu_pr_err("BPU stl check unmask fusa(%d, %d) failed ret %d\n", i, j, ret);
				return ret;
			}
		}
		for (j = 0; j < (int32_t)EXP_TYPE_NUM; j++) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			ret = bpu_check_excep_unmask(stl, i, j, mask_val);
			if (ret < 0) {
				bpu_pr_err("BPU stl check unmask excep(%d, %d) failed\n", i, j);
				return ret;
			}
		}
	}

	return 0;
}


/**
 * @brief BPU stl stop work before bpu poweroff
 *
 * @param[in] stl: bpu stl struct
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_stl_disable(struct bpu_stl *stl)
{
	int32_t ret, i, j;

	if (stl == NULL) {
		bpu_pr_err("NO Real BPU stl to be stop!!\n");
		return -ENODEV;
	}

    (void)diag_fusa_func_unregister(stl->diag_info.module_id);

	for (i = 0; i < (int32_t)ROLE_NUM; i++) {
		for (j = 0; j < (int32_t)FUSA_TYPE_NUM; j++) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			ret = bpu_stl_mask(stl, i, j);
			if (ret < 0) {
				osal_pr_info("BPU stl mask fusa(%d, %d) failed\n", i, j);
			}
		}
		for (j = 0; j < (int32_t)EXP_TYPE_NUM; j++) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			ret = bpu_excep_mask(stl, i, j);
			if (ret < 0) {
				osal_pr_info("BPU stl mask excep(%d, %d) failed\n", i, j);
			}
		}
	}

	stl->inited = 0;

	return ret;
}

/**
 * @brief BPU stl init callback for normal driver
 *
 * @param[in] dev: linux device struct
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_stl_init_use(struct device *dev)
{
	struct bpu_stl *stl;
	int32_t ret;

	if (dev == NULL) {
		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	stl = (struct bpu_stl *)dev_get_drvdata(dev);
	if (stl == NULL) {
		return -ENODEV;
	}

	ret = bpu_stl_enable(stl);
	if (ret != 0) {
		dev_err(dev, "BPU %d init stl failed\n", stl->index);
		return ret;
	}

	return 0;
}

/**
 * @brief BPU stl report error callback for normal driver
 *
 * @param[in] dev: linux device struct
 * @param[in] info: report info
 * @param[in] data: report data
 * @param[in] bpu_error: report error level
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_stl_report(struct device *dev, uint32_t info,
		uint64_t data, uint32_t bpu_error)
{
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
	struct bpu_stl *stl;
	int32_t ret = 0;

	if (dev == NULL) {
		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	stl = (struct bpu_stl *)dev_get_drvdata(dev);
	if (stl == NULL) {
		return -ENODEV;
	}

	*(uint64_t *)payload = data;
	if (info == BPU_HEART_LOST) {
		if (stl->last_fchm_err.fchm_err_code == 0u) {
			stl->last_fchm_err.fchm_err_code = 0xffffu;
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			ret = diag_send_event_software_payload(ModuleId_Bpu0 + stl->index, EventId_LostHeartErr, (uint8_t)NCF_LEVEL, EventStaFail, payload);
		}
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		ret = diag_send_event_software_payload(ModuleId_Bpu0 + stl->index, EventId_DataErr, (uint8_t)NCF_LEVEL, EventStaFail, payload);
	}


	if (ret < 0) {
		osal_pr_info("Send software error[0x%llx] to diag failed\n", data);
	}

	return ret;
}

/**
 * @brief BPU stl deinit callback for normal driver
 *
 * @param[in] dev: linux device struct
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_stl_deinit_use(struct device *dev)
{
	struct bpu_stl *stl;
	int32_t ret;

	if (dev == NULL) {
		return;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	stl = (struct bpu_stl *)dev_get_drvdata(dev);
	if (stl == NULL) {
		return;
	}

	ret = bpu_stl_disable(stl);
	if (ret != 0) {
		dev_err(dev, "BPU core%d deinit stl failed\n", stl->index);
	}
}

/**
 * @brief BPU stl check last fchm error for fix
 *
 * @param[in] stl: bpu stl structure
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_stl_last_fchm_err_check(struct bpu_stl *stl)
{
	if (stl == NULL) {
		return;
	}

	if (stl->last_fchm_err.fchm_err_code != 0U) {
		if ((stl->last_fchm_err.fchm_err_code == 536U) || (stl->last_fchm_err.fchm_err_code == 537U)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			(void)diag_send_event_hardware(ModuleId_Bpu0 + stl->index, EventId_WdtRstErr, (uint8_t)NCF_LEVEL, EventStaSuccess, &stl->last_fchm_err);
		} else if (stl->last_fchm_err.fchm_err_code == 0xffffu) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			(void)diag_send_event_software(ModuleId_Bpu0 + stl->index, EventId_LostHeartErr, (uint8_t)NCF_LEVEL, EventStaSuccess);
		} else {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			(void)diag_send_event_hardware(ModuleId_Bpu0 + stl->index, EventId_Ecc1BitErr, (uint8_t)NCF_LEVEL, EventStaSuccess, &stl->last_fchm_err);
		}
	}

	stl->last_fchm_err.fchm_id = 0;
	stl->last_fchm_err.fchm_err_code = 0;
}

/**
 * @brief BPU stl delay tasklet
 *
 * @param[in] data: linux tasklet data
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_stl_delay_tasklet(unsigned long data)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	struct bpu_stl *stl = (struct bpu_stl *)data;
	int32_t ret;

	ret = bpu_sched_recover_core_index((int32_t)stl->index);
	if (ret != 0) {
		bpu_stl_last_fchm_err_check(stl);
	}

}

/**
 * @brief BPU stl fusa error callback which register to diag
 *
 * @param[in] data: diag private data
 * @param[in] cb_info: diag callback information
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t bpu_stl_fusa_handler_cb(void *data, struct diag_cb_info* cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_stl *stl = (struct bpu_stl *)data;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
	struct fchm_info fchm_err;
	bpu_fusa_role_t tmp_role;
	uint32_t val, is_exception = 0u;
	int32_t i, ret;
	const bpu_fusa_err_range_t *err_range;

	if (stl == NULL) {
		bpu_pr_err("BPU Stl err handler invalid device\n");
		return -EINVAL;
	}

	if (stl->inited == 0U) {
		return 0;
	}

	fchm_err.fchm_id = cb_info->fchm_err.fchm_id;
	fchm_err.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	fchm_err.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	switch (fchm_err.fchm_id) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case FchmId_Bpu_Hpy:
		tmp_role = ROLE_HP;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case FchmId_Bpu_Vm0:
		tmp_role = ROLE_0;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case FchmId_Bpu_Vm1:
		tmp_role = ROLE_1;
		break;
	default:
		bpu_pr_err("BPU Stl err handler err fchm id(%d)\n", fchm_err.fchm_id);
		return -EINVAL;
	}

	for (i = 0; i < (int32_t)FUSA_TYPE_NUM; i++) {
		err_range = &(g_fusa_reg_info[i].err_range[tmp_role]);
		if ((fchm_err.fchm_err_code >= err_range->errno_start)
			&& (fchm_err.fchm_err_code <= err_range->errno_end)
			&& (err_range->errno_end != 0U)) {
				break;
		}
	}

	if (i == (int32_t)FUSA_TYPE_NUM) {
		is_exception = 1u;
		for (i = 0; i < (int32_t)EXP_TYPE_NUM; i++) {
			err_range = &(g_exception_reg_info[i].err_range[tmp_role]);
			if ((fchm_err.fchm_err_code >= err_range->errno_start)
				&& (fchm_err.fchm_err_code <= err_range->errno_end)
				&& (err_range->errno_end != 0U)) {
					break;
			}
		}

		if (i == (int32_t)EXP_TYPE_NUM) {
			/* not fusa error, may exception*/
			return 0;
		}
	}

	if (is_exception == 0u) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		val = bpu_stl_status(stl, tmp_role, i);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		val = bpu_excep_status(stl, tmp_role, i);
	}
	if (val != 0U) {
		*(uint32_t *)payload = val;
		if ((fchm_err.fchm_err_code == 536U) || (fchm_err.fchm_err_code == 537U)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			ret = diag_send_event_hardware_payload(ModuleId_Bpu0 + stl->index, EventId_WdtRstErr, (uint8_t)NCF_LEVEL, EventStaFail, &fchm_err, payload);
		} else {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			ret = diag_send_event_hardware_payload(ModuleId_Bpu0 + stl->index, EventId_Ecc1BitErr, (uint8_t)NCF_LEVEL, EventStaFail, &fchm_err, payload);
		}

		if (is_exception == 0u) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			(void)bpu_stl_clear(stl, tmp_role, i);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			val = bpu_stl_status(stl, tmp_role, i);
		} else {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			(void)bpu_excep_clear(stl, tmp_role, i);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			val = bpu_excep_status(stl, tmp_role, i);
		}
		if (val != 0U) {
			return CLEAR_FUSA_FAIL;
		} else {
			if (stl->last_fchm_err.fchm_err_code == 0U) {
				stl->last_fchm_err = fchm_err;
				tasklet_schedule(&stl->tasklet);
			} else if ((fchm_err.fchm_err_code == 536U) || (fchm_err.fchm_err_code == 537U)) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
				(void)diag_send_event_hardware(ModuleId_Bpu0 + stl->index, EventId_WdtRstErr, (uint8_t)NCF_LEVEL, EventStaSuccess, &fchm_err);
			} else {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
				(void)diag_send_event_hardware(ModuleId_Bpu0 + stl->index, EventId_Ecc1BitErr, (uint8_t)NCF_LEVEL, EventStaSuccess, &fchm_err);
			}
		}
		if (ret != 0) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			bpu_pr_err("[%s, %d]BPU stl send hw event fail! module_id = %d\n", __func__, __LINE__, ModuleId_Bpu0 + stl->index);
			return SEND_EVENT_FAIL;
		}
	}

	return 0;
}

/**
 * @brief BPU stl fusa inject callback which register to diag
 *
 * @param[in] data: diag private data
 * @param[in] cb_info: diag callback information
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t bpu_stl_inject_cb(void *data, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_stl *stl = (struct bpu_stl *)data;
	struct fchm_info fchm_err;
	bpu_fusa_role_t tmp_role;
	uint8_t err_bit_index = 0;
	uint32_t is_exception = 0u;
	int32_t ret, i;
	const bpu_fusa_err_range_t *err_range;

	if (stl == NULL) {
		return 0;
	}

	if (stl->inited == 0U) {
		bpu_pr_err("Only enabled BPU device support inject\n");
		return -ENODEV;
	}

	fchm_err.fchm_id = cb_info->fchm_err.fchm_id;
	fchm_err.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS] ## violation reason SYSSW_V_2.2_01
	fchm_err.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	switch (fchm_err.fchm_id) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case FchmId_Bpu_Hpy:
		tmp_role = ROLE_HP;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case FchmId_Bpu_Vm0:
		tmp_role = ROLE_0;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case FchmId_Bpu_Vm1:
		tmp_role = ROLE_1;
		break;
	default:
		bpu_pr_err("Not valid BPU Stl inject fchm id(%d)\n", fchm_err.fchm_id);
		return -EINVAL;
	}

	for (i = 0; i < (int32_t)FUSA_TYPE_NUM; i++) {
		err_range = &(g_fusa_reg_info[i].err_range[tmp_role]);
		if ((fchm_err.fchm_err_code >= err_range->errno_start)
			&& (fchm_err.fchm_err_code <= err_range->errno_end)
			&& (err_range->errno_end != 0U)) {
			err_bit_index = err_range->err_bit[fchm_err.fchm_err_code - err_range->errno_start];
				break;
		}
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	if (i == FUSA_TYPE_NUM) {
		is_exception = 1u;
		for (i = 0; i < (int32_t)EXP_TYPE_NUM; i++) {
			err_range = &(g_exception_reg_info[i].err_range[tmp_role]);
			if ((fchm_err.fchm_err_code >= err_range->errno_start)
				&& (fchm_err.fchm_err_code <= err_range->errno_end)
				&& (err_range->errno_end != 0U)) {
				err_bit_index = err_range->err_bit[fchm_err.fchm_err_code - err_range->errno_start];
					break;
			}
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		if (i == EXP_TYPE_NUM) {
			bpu_pr_err("Not valid BPU Stl inject error code(%d)\n", fchm_err.fchm_err_code);
			return -ENODEV;
		}
	}

	if (is_exception == 0u) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		ret = bpu_stl_inject(stl, tmp_role, i, err_bit_index);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		ret = bpu_excep_inject(stl, tmp_role, i, err_bit_index);
	}
	if (ret != 0) {
		bpu_pr_err("BPU stl try fusa inject failed (%d, %d)\n", fchm_err.fchm_id, fchm_err.fchm_err_code);
		return -ENODEV;
	}

	return 0;
}

static uint32_t selfcheck_errors[ROLE_NUM][FUSA_TYPE_NUM] = {0};

/**
 * @brief BPU stl fusa selfcheck callback which register to diag
 *
 * @param[in] data: diag private data
 * @param[in] cb_info: diag callback information
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_stl_selfcheck_cb(void *data, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_stl *stl = (struct bpu_stl *)data;
	bpu_fusa_role_t tmp_role;
	uint8_t err_bit_index = 0;
	int32_t i;
	const bpu_fusa_err_range_t *err_range;
	static uint16_t bpu_fchmid[3] = {(uint16_t)FchmId_Bpu_Hpy, (uint16_t)FchmId_Bpu_Vm0, (uint16_t)FchmId_Bpu_Vm1};

	if (stl == NULL) {
		return 0;
	}

	if (stl->inited == 0U) {
		bpu_pr_err("Only enabled BPU device support selfcheck\n");
		return -ENODEV;
	}

	osal_complete_reinit(&stl->selfcheck_comp);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	for (tmp_role = 0; tmp_role < ROLE_NUM; tmp_role++) {
		for (i = 0; i < (int32_t)FUSA_TYPE_NUM - 1; i++) {
			err_range = &(g_fusa_reg_info[i].err_range[tmp_role]);
			err_bit_index = err_range->err_bit[0];
			if (err_range->errno_start == 0U)
				continue;

			selfcheck_errors[tmp_role][i] = err_range->errno_start;

			if ((bpu_fchmid[tmp_role] == stl->last_fchm_err.fchm_id)
				&& (err_range->errno_start == (uint32_t)(stl->last_fchm_err.fchm_err_code))) {
				continue;
			}

			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			(void)bpu_stl_inject(stl, tmp_role, i, err_bit_index);

			do {
				if (osal_complete_wait_interruptible_timeout(&stl->selfcheck_comp, HZ) == 0) {
					bpu_pr_err("Selfcheck get inject(%d %d) timeout\n", bpu_fchmid[tmp_role], err_range->errno_start);
					return -EFAULT;
				}
			} while(selfcheck_errors[tmp_role][i] != 0U);
		}
	}

	return 0;
}

/**
 * @brief BPU stl fusa clear callback which register to diag
 *
 * @param[in] data: diag private data
 * @param[in] cb_info: diag callback information
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_stl_clear_cb(void *data, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_stl *stl = (struct bpu_stl *)data;
	struct fchm_info fchm_err;
	bpu_fusa_role_t tmp_role;
	uint32_t is_exception = 0u;
	int32_t i;
	const bpu_fusa_err_range_t *err_range;
	if (stl == NULL) {
		bpu_pr_err("BPU Stl clear handler invalid device\n");
		return -EINVAL;
	}

	if (stl->inited == 0U) {
		return 0;
	}

	fchm_err.fchm_id = cb_info->fchm_err.fchm_id;
	fchm_err.fchm_err_code = cb_info->fchm_err.fchm_err_code;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS] ## violation reason SYSSW_V_2.2_01
	fchm_err.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	switch (fchm_err.fchm_id) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case FchmId_Bpu_Hpy:
		tmp_role = ROLE_HP;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case FchmId_Bpu_Vm0:
		tmp_role = ROLE_0;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case FchmId_Bpu_Vm1:
		tmp_role = ROLE_1;
		break;
	default:
		bpu_pr_err("BPU Stl clear handler err fchm id(%d)\n", fchm_err.fchm_id);
		return -EINVAL;
	}

	for (i = 0; i < (int32_t)FUSA_TYPE_NUM; i++) {
		err_range = &(g_fusa_reg_info[i].err_range[tmp_role]);
		if ((fchm_err.fchm_err_code >= err_range->errno_start)
			&& (fchm_err.fchm_err_code <= err_range->errno_end)
			&& (err_range->errno_end != 0U)) {
				break;
		}
	}

	if (i == (int32_t)FUSA_TYPE_NUM) {
		is_exception = 1u;
		for (i = 0; i < (int32_t)EXP_TYPE_NUM; i++) {
			err_range = &(g_exception_reg_info[i].err_range[tmp_role]);
			if ((fchm_err.fchm_err_code >= err_range->errno_start)
				&& (fchm_err.fchm_err_code <= err_range->errno_end)
				&& (err_range->errno_end != 0U)) {
					break;
			}
		}

		if (i == (int32_t)EXP_TYPE_NUM) {
			/* not fusa error, may exception*/
			return 0;
		}
	}

	if (is_exception == 0u) {
		selfcheck_errors[tmp_role][i] = 0u;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		(void)bpu_stl_clear(stl, tmp_role, i);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		(void)bpu_excep_clear(stl, tmp_role, i);
	}

	osal_complete(&stl->selfcheck_comp);

	return 0;
}


/** @Requirement ID {SYSSW-S61E04C01-0061} */
/**
 * @brief BPU stl fusa period callback which register to diag
 *
 * @param[in] data: diag private data
 * @param[in] cb_info: diag callback information
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_stl_periodic_check_cb(void *data, struct diag_cb_info* cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_stl *stl = (struct bpu_stl *)data;
	int32_t ret;
	uint32_t mask_val;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
	if (stl == NULL) {
		return 0;
	}

	if (stl->inited == 0U) {
		return 0;
	}

	ret = bpu_stl_check_unmask(stl, &mask_val);
	if (ret < 0) {
		*(uint32_t*)&payload[0] = mask_val;
		(void)diag_send_event_software_payload(cb_info->module_id, (uint16_t)EventId_MaskRegErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, payload);
		return ret;
	}

	if (stl->hp_fusa_base != 0U) {
		if (bpu_stl_readl(stl->hp_fusa_base, REG_BPU_SYS_REG_FUSA_PASSWORD) != 0U) {
			return -EFAULT;
		}
	}

	if (stl->role0_fusa_base != 0U) {
		if (bpu_stl_readl(stl->role0_fusa_base, REG_BPU_SYS_REG_FUSA_PASSWORD) != 0U) {
			return -EFAULT;
		}
	}

	if (stl->role1_fusa_base != 0U) {
		if (bpu_stl_readl(stl->role1_fusa_base, REG_BPU_SYS_REG_FUSA_PASSWORD) != 0U) {
			return -EFAULT;
		}
	}

	return 0;
}

/**
 * @brief BPU stl driver probe
 *
 * @param[in] pdev: linux platform device
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_stl_probe(struct platform_device *pdev)
{
	struct bpu_stl *stl;
	struct resource *tmp_mem = NULL;
	int32_t ret;
	struct device *dev = &pdev->dev;
	struct diag_fusa_register *diag_info;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	stl = (struct bpu_stl *)osal_kzalloc(sizeof(struct bpu_stl), OSAL_KMALLOC_KERNEL);
	if (stl == NULL) {
		bpu_pr_err("bpu stl memory create failed!\n");
		return -ENOMEM;
	}
	stl->dev = dev;
	stl->inited = 0;

	tmp_mem = bpu_get_resource_byname(pdev, "hp");
	if (tmp_mem != NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		stl->hp_fusa_base = (uint64_t)devm_ioremap_resource(dev, tmp_mem);
		if (IS_ERR((void *)stl->hp_fusa_base)) {
			osal_kfree(stl);
			bpu_pr_err("BPU hyper fusa base iomap failed!!\n");
			return -ENOMEM;
		} else {
			stl->hp_fusa_size = resource_size(tmp_mem);
		}
	}

	tmp_mem = bpu_get_resource_byname(pdev, "role0");
	if (tmp_mem != NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		stl->role0_fusa_base = (uint64_t)devm_ioremap_resource(dev, tmp_mem);
		if (IS_ERR((void *)stl->role0_fusa_base)) {
			osal_kfree(stl);
			bpu_pr_err("BPU role0 fusa base iomap failed!!\n");
			return -ENOMEM;
		} else {
			stl->role0_fusa_size = resource_size(tmp_mem);
		}
	}

	tmp_mem = bpu_get_resource_byname(pdev, "role1");
	if (tmp_mem != NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		stl->role1_fusa_base = (uint64_t)devm_ioremap_resource(dev, tmp_mem);
		if (IS_ERR((void *)stl->role1_fusa_base)) {
			osal_kfree(stl);
			bpu_pr_err("BPU role1 fusa base iomap failed!!\n");
			return -ENOMEM;
		} else {
			stl->role1_fusa_size = resource_size(tmp_mem);
		}
	}
	ret = bpu_property_read_u32(pdev->dev.of_node, "id", &stl->index);
	if (ret < 0) {
		osal_kfree(stl);
		bpu_pr_err("BPU stl get id failed!!\n");
		return ret;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	(void)diag_set_stl_location(ModuleId_Bpu0 + stl->index, KERNEL_SPACE_STL);

	diag_info = &stl->diag_info;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	diag_info->module_id = ModuleId_Bpu0 + stl->index;
	diag_info->fusa_handler_cb = bpu_stl_fusa_handler_cb;
	diag_info->inject_cb = bpu_stl_inject_cb;
	diag_info->selfcheck_cb = bpu_stl_selfcheck_cb;
	diag_info->clear_cb = bpu_stl_clear_cb;
	diag_info->periodic_check_cb = bpu_stl_periodic_check_cb;
	diag_info->data = (void*)stl;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	tasklet_init(&stl->tasklet, bpu_stl_delay_tasklet, (unsigned long)stl);
	osal_complete_init(&stl->selfcheck_comp);

	dev_set_drvdata(dev, stl);

	return 0;
}
#ifndef __QNX__
/**
 * @brief BPU stl driver remove
 *
 * @param[in] pdev: linux platform device
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_stl_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;

	struct bpu_stl *stl= dev_get_drvdata(dev);

	tasklet_kill(&stl->tasklet);

	if (stl->hp_fusa_base != 0U) {
		osal_iounmap((void *)stl->hp_fusa_base);
	}
	if (stl->role0_fusa_base!= 0U) {
		osal_iounmap((void *)stl->role0_fusa_base);
	}
	if (stl->role1_fusa_base!= 0U) {
		osal_iounmap((void *)stl->role1_fusa_base);
	}
	osal_kfree(stl);

	return 0;
}

static const struct of_device_id of_bpu_stl_match[] = {
	{ .compatible = "hobot,hobot-bpu-stl" },
	{ /* sentinel */ }
};

static struct platform_driver bpu_stl_driver = {
	.driver = {
		.name		= "bpu-stl",
		.of_match_table	= of_bpu_stl_match,
	},
	.probe			= bpu_stl_probe,
	.remove			= bpu_stl_remove,
};
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct bpu_extra_ops bpu_stl_ops = {
	// .driver = &bpu_stl_driver,
	.init = bpu_stl_init_use,
	.post_init = NULL,
	.report = bpu_stl_report,
	.deinit = bpu_stl_deinit_use,
};

/**
 * @brief BPU stl driver init
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
struct platform_device *bpu_stl_init(void)
{
	int32_t ret;

	ret = bpu_extra_ops_register(&bpu_stl_ops, bpu_stl_probe);
	if (ret != 0) {
		bpu_pr_err("BPU stl driver register to bpu failed! ret = %d\n", ret);
	}

	return bpu_stl_ops.device;
}

// /**
//  * @brief BPU stl driver exit
//  *
//  * @data_read None
//  * @data_updated None
//  * @compatibility None
//  *
//  * @callgraph
//  * @callergraph
//  * @design
//  */
// static void __exit bpu_stl_exit(void)
// {
// 	bpu_extra_ops_unregister(&bpu_stl_ops);
// }

// module_init(bpu_stl_init);
// module_exit(bpu_stl_exit);

MODULE_DESCRIPTION("Driver for Horizon BPU stl");
MODULE_AUTHOR("Zhang Guoying <guoying.zhang@horizon.ai>");
MODULE_LICENSE("Proprietary");
