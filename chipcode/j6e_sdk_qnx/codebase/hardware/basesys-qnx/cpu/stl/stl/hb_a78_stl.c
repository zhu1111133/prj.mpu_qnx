
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/***************************************************************************
 *	> File Name: hb_a78_stl.c
 *	> Author: ping.li
 *	> Mail: ping.li@horizon.ai
 *	> Created Time: 2023-05-22
 *	> Func: Hobot a78ae and dsuae stl driver, which is for fusa function.
 **************************************************************************/

/**
 * @file hb_a78_stl.c
 *
 * @NO{S17E02C01}
 * @ASIL{B}
 * @Requirement ID {SYSSW-SSR-S17E02C01-00016}
 */
#ifdef __QNX__
#include "hb_a78_stl_compat.h"
#include "osal_log_ctx.h"
#else
#include <linux/init.h>
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/cpumask.h>
#include <linux/percpu.h>
#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/of_platform.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/mfd/syscon-ipc.h>
#include <linux/regmap.h>
#include <linux/irq.h>
#include <linux/interrupt.h>
#include <linux/kthread.h>
#include <linux/kfifo.h>
#include <linux/interrupt.h>
#ifdef CONDIF_HOBOT_A78_STL_DEBUG
#define DEBUG(format, ...)							\
	pr_emerg("%s, %s, %d. " format "\n", __FILE__, __func__, __LINE__,	\
		##__VA_ARGS__)
#else
#define DEBUG(format, ...)
#endif
#endif
#include "hb_a78_stl.h"

#define A78_FUSA_FIFO_SIZE	128
#define ERRSELR_EL1		S3_0_C5_C3_1
#define ERXCTLR_EL1 		S3_0_C5_C4_1
#define ERXSTATUS_EL1		S3_0_C5_C4_2
#define ERXPFGF_EL1		S3_0_C15_C2_0
#define ERXPFGCTL_EL1		S3_0_C15_C2_1
#define ERXPFGCDN_EL1		S3_0_C15_C2_2

#ifdef PROC_DSU_MODE
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static DEFINE_PER_CPU(unsigned int, dsu_mode);
#endif
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#ifdef __QNX__
static osal_fifo_t fusa_fifo;
#else
static DEFINE_KFIFO(fusa_fifo, struct diag_cb_info, A78_FUSA_FIFO_SIZE);
#endif

#ifdef SYSCNT_FUSA
static uint64_t old_tick[DSU_NUM];
static uint64_t new_tick[DSU_NUM];
static uint32_t g_irq_num[DSU_NUM];
static void __iomem* g_base_addr;
#endif
static struct regmap* g_mp4_regmap;
static struct regmap* g_mp2_regmap;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct task_struct* g_fusa_task;
static uint32_t g_fusa_phase = (uint32_t)SELFCHECK_PHASE;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3_03
static uint32_t mp2_errcode_table[MP2_ERRCODE_SIZE] = {
	/* interface protection signals */
	IFP,		IFP,		IFP,		IFP,		IFP,
	IFP,		IFP,		IFP,		IFP,		IFP,
	IFP,		IFP,		IFP,		IFP,		IFP,
	IFP,		IFP,		IFP,		IFP,		IFP,
	/* dsu lockstep signals */
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	/* core lockstep signals */
	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,
	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,
	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,
	CORE_DCLS,
	/* core of signals */
	CORE_OF,	CORE_OF,
	/* core ce signals */
	CORE_CE,	CORE_CE,	CORE_CE,	CORE_CE,
	/* core de signals */
	CORE_DE,	CORE_DE,
	/* core ue signals */
	CORE_UE,	CORE_UE,
	/* we dont need solve error irq */
	UNSOLVED,	UNSOLVED,	UNSOLVED,
	/* dsu and core faultirq */
	DSU_IRQ,	UNSOLVED,	UNSOLVED
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint32_t mp4_errcode_table[MP4_ERRCODE_SIZE] = {
	/* interface protection signals */
	IFP,		IFP,		IFP,		IFP,		IFP,
	IFP,		IFP,		IFP,		IFP,		IFP,
	IFP,		IFP,		IFP,		IFP,		IFP,
	IFP,		IFP,		IFP,		IFP,		IFP,
	/* dsu lockstep signals */
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	DSU_DCLS,	DSU_DCLS,	DSU_DCLS,
	/* core lockstep signals */
	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,
	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,
	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,
	CORE_DCLS,
	/* core of signals */
	CORE_OF,	CORE_OF,
	/* core ce signals */
	CORE_CE,	CORE_CE,	CORE_CE,	CORE_CE,
	/* core de signals */
	CORE_DE,	CORE_DE,
	/* core ue signals */
	CORE_UE,	CORE_UE,
	/* core lockstep signals */
	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,
	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,
	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,	CORE_DCLS,
	CORE_DCLS,
	/* core of signals */
	CORE_OF,	CORE_OF,
	/* core ce signals */
	CORE_CE,	CORE_CE,	CORE_CE,	CORE_CE,
	/* core de signals */
	CORE_DE,	CORE_DE,
	/* core ue signals */
	CORE_UE,	CORE_UE,
	/* we dont need solve error irq */
	UNSOLVED,	UNSOLVED,	UNSOLVED,	UNSOLVED,	UNSOLVED,
	/* dsu and core faultirq */
	DSU_IRQ,	UNSOLVED,	UNSOLVED,	UNSOLVED,	UNSOLVED
};

#ifdef __QNX__
static osal_complete_t a78_complete[MP4_ERRCODE_SIZE + MP2_ERRCODE_SIZE];
#else
static struct completion a78_complete[MP4_ERRCODE_SIZE + MP2_ERRCODE_SIZE];
#endif

/************************************************* Util Part *********************************************************/
/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief this is import in when there is more than one mp4 or mp2
 * @param[in] fchm_id: fchm_id
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t get_fchmtype(uint16_t fchm_id)
{
	//coverity[misra_c_2012_rule_10_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	uint32_t type = UNKNOWN_FCHM;

	switch (fchm_id) {
		case (uint16_t)FchmId_Cpu_Mp2:
			type = MP2_L2_FCHM;
			break;
		case (uint16_t)FchmId_Cpu_Mp4:
			type = MP4_L2_FCHM;
			break;
		default:
			//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
			break;
	}

	return type;
}

static uint32_t get_bit_by_info(uint32_t core, uint32_t error_type)
{
	/* try to get p or r */
	uint32_t bit = 0U;
	core = core % 4U % 2U;
	core = 1U - core;

	switch (error_type) {
		case CORE_OF:
			bit = (uint32_t)BIT(0U + core);
			break;
		case CORE_CE:
			bit = (uint32_t)BIT(2U + 2U * core) | (uint32_t)BIT(3U + 2U * core);
			break;
		case CORE_DE:
			bit = (uint32_t)BIT(6U + core);
			break;
		case CORE_UE:
			bit = (uint32_t)BIT(8U + core);
			break;
		default:
			DEBUG("Error error type");
			break;
	}

	return bit;
}

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief Get error type by fchm_id and err_code
 * @param[in] fchm_id: L2 fchm id
 * @param[in] err_code: error code
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t get_error_type(uint16_t fchm_id, uint16_t err_code)
{
	uint32_t error_type = UNKNOWN_TYPE;
	uint32_t fchm_type = get_fchmtype(fchm_id);

	/* This is designed for all sigi */
	if (fchm_type == MP2_L2_FCHM)
		error_type = mp2_errcode_table[err_code - ERRCODE_BASE];
	if (fchm_type == MP4_L2_FCHM)
		error_type = mp4_errcode_table[err_code - ERRCODE_BASE];

	return error_type;
}

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief Get error type by fchm_id and err_code
 * @param[in] err_code: error code
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t get_fisrt_core(uint32_t dsu)
{
	return 4 * (int32_t)dsu;
}

#ifndef __QNX__
static void clean_all_ras_error(void*)
{
	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
	__asm__ __volatile__ (
		// select record0
		"mov     x0, #0\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"

		// clean error
		"mov     x1, #0xFFFFFFFF\n"
		"msr     S3_0_C5_C4_2, x1\n"
		"isb\n"

		// select record0
		"mov     x0, #1\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"

		// clean error
		"mov     x1, #0xFFFFFFFF\n"
		"msr     S3_0_C5_C4_2, x1\n"
		"isb\n"
	);

	DEBUG("Clean all ras error success");
}
#endif

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief a78 stl hardware init function
 * @param[in] None
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void a78_stl_init_common(void)
{
	uint32_t i;

	/* Open enable and Close mask */
	regmap_write(g_mp4_regmap, FUSA_PAWD_BASE, FUSA_PAWD_VALUE);
	for (i = 0; i < MP4_REG_CNT; i++) {
		regmap_write(g_mp4_regmap, MP24_EN_START + i * MP24_EN_GAP, 0xFFFFFFFFU);
		if ((i == MP4_REG_CNT - 1U) || (i == MP4_REG_CNT - 2U)) {
			regmap_write(g_mp4_regmap, MP24_MASK_START + i * MP24_MASK_GAP, 0x200U);
		} else {
			regmap_write(g_mp4_regmap, MP24_MASK_START + i * MP24_MASK_GAP, 0U);
		}
	}

	regmap_write(g_mp2_regmap, FUSA_PAWD_BASE, FUSA_PAWD_VALUE);
	for (i = 0; i < MP2_REG_CNT; i++) {
		if (i < MP2_REG_CNT- 2U)
		{
			regmap_write(g_mp2_regmap, MP24_EN_START + i * MP24_EN_GAP, 0xFFFFFFFF);
		}
		if ((i == MP2_REG_CNT - 1U) || (i == MP2_REG_CNT - 2U)) {
			regmap_write(g_mp2_regmap, MP24_MASK_START + i * MP24_MASK_GAP, 0x200U);
		} else {
			regmap_write(g_mp2_regmap, MP24_MASK_START + i * MP24_MASK_GAP, 0U);
		}
	}
}

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief a78 stl hardware init function
 * @param[in] None
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
#ifndef __QNX__
static void a78_stl_init(void* info)
{
	uint32_t stat0, stat1, stat2, stat3;
	/* config core and cluster error detection */
	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
	__asm__ __volatile__ (
		// select record0
		"mov     x0, #0\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"

		// FaultIRQ for CEOF, enable error detection and correction
		"mov	 x0, #0x0001\n"
		"msr     S3_0_C5_C4_1, x0\n"
		"isb\n"

		// select record1
		"mov     x0, #1\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"

		// FaultIRQ for CEOF, DE and UE, enable error detection and correction
		"mov	 x0, #0x0109\n"
		"msr     S3_0_C5_C4_1, x0\n"
		"isb\n"
	);

	// read status
	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
	__asm__ __volatile__ (
		// select record0
		"mov     x0, #0\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"

		// FaultIRQ for CEOF, enable error detection and correction
		"mrs     %0, S3_0_C5_C4_1\n"
		"isb\n"

		"mrs     %2, S3_0_C15_C2_0\n"
		"isb\n"

		// select record1
		"mov     x0, #1\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"

		// FaultIRQ for CEOF, DE and UE, enable error detection and correction
		"mrs     %1, S3_0_C5_C4_1\n"
		"isb\n"

		"mrs     %3, S3_0_C15_C2_0\n"

		: "=r" (stat0), "=r" (stat1), "=r" (stat2), "=r" (stat3)
		:
		: "cc"
	);
	DEBUG("A78AE ERXCTLR_EL1:%u  DSUAE ERXCTLR_EL1:%u", stat0, stat1);
	DEBUG("A78AE ERXPFGF_EL1:%u  DSUAE ERXPFGF_EL1:%u", stat2, stat3);

	return;
}
#endif
/******************************************* Inject Error Function ***************************************************/
/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief inject core ce error
 * @param[in] err_code: error code
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void a78_inject_error(void* args)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	inject_error_t* info = (inject_error_t*)args;
	uint32_t stat0, stat1;
	uint32_t sel = info->sel;
	uint32_t err = info->err;

	DEBUG("Inject RAS error, sel:0x%x err:0x%x", sel, err);

	// read old status
	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
	__asm__ __volatile__ (
		"mov     x0, #0\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"
		"mrs	%0, S3_0_C5_C4_2\n"
		"isb\n"
		"mov     x0, #1\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"
		"mrs	%1, S3_0_C5_C4_2\n"
		"isb\n"
		: "=r"(stat0), "=r"(stat1)
		:
		:
	);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	udelay(1);
	DEBUG("Before A78AE ERXSTATUS_EL1:0x%x  DSUAE ERXSTATUS_EL1:0x%x", stat0, stat1);

	/* inject error by sel and err */
	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
	__asm__ __volatile__ (
		// select record0
		"mov     x0, %0\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"

                // enable injection
                "mov     x1, %1\n"
                "msr     S3_0_C15_C2_1, x1\n"
                "isb\n"

		// set countdown
		"mov     x1, #0x20\n"
		"msr     S3_0_C15_C2_2, x1\n"
		"isb\n"

		// judge to continue or not
		"cmp	 %1, #0xc0\n"
		"bne	 test\n"
		"mrs	 x1, S3_0_C15_C2_1\n"
		"orr	 x1, x1, #0x40000000\n"
		"msr     S3_0_C15_C2_1, x1\n"
		"isb\n"

		// start countdown
	"test:	 mrs	 x0, S3_0_C15_C2_1\n"
		"orr	 x0, x0, #0x80000000\n"
		"msr     S3_0_C15_C2_1, x0\n"
		"isb\n"

		:
		: "r"(sel), "r"(err)
		:
	);

	// read new status
	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
	__asm__ __volatile__ (
		"mov     x0, #0\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"
		"mrs	%0, S3_0_C5_C4_2\n"
		"isb\n"
		"mov     x0, #1\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"
		"mrs	%1, S3_0_C5_C4_2\n"
		"isb\n"
		: "=r"(stat0), "=r"(stat1)
		:
		:
	);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	udelay(1);
	DEBUG("After A78AE ERXSTATUS_EL1:0x%x  DSUAE ERXSTATUS_EL1:0x%x", stat0, stat1);
}

static int32_t a78_inject_dsu_ifp(uint32_t dsu, uint16_t fchm_id, uint16_t err_code)
{
	uint32_t type = get_fchmtype(fchm_id);

	if (type == MP4_L2_FCHM) {
		if (err_code >= MP4_IFP_START_R && err_code < MP4_IFP_START_P) {
			regmap_write_bits(g_mp4_regmap, MP4_DSU_IFP_FORCE_R,
					   (uint32_t)BIT(err_code - MP4_IFP_START_R), (uint32_t)BIT(err_code - MP4_IFP_START_R));
			DEBUG("MP4 IFP R inject");
		}
		if (err_code >= MP4_IFP_START_P && err_code < MP4_DSU_DCLS_START_R) {
			regmap_write_bits(g_mp4_regmap, MP4_DSU_IFP_FORCE_P,
					   (uint32_t)BIT(err_code - MP4_IFP_START_P), (uint32_t)BIT(err_code - MP4_IFP_START_P));
			DEBUG("MP4 IFP P inject");
		}
	} else {
		if (err_code >= MP2_IFP_START_R && err_code < MP2_IFP_START_P) {
			regmap_write_bits(g_mp2_regmap, MP2_DSU_IFP_FORCE_R,
					   (uint32_t)BIT(err_code - MP2_IFP_START_R), (uint32_t)BIT(err_code - MP2_IFP_START_R));
			DEBUG("MP2 IFP R inject");
		}
		if (err_code >= MP2_IFP_START_P && err_code < MP2_DSU_DCLS_START_R) {
			regmap_write_bits(g_mp2_regmap, MP2_DSU_IFP_FORCE_P,
					   (uint32_t)BIT(err_code - MP2_IFP_START_P), (uint32_t)BIT(err_code - MP2_IFP_START_P));
			DEBUG("MP2 IFP P inject");
		}
	}

	return 0;
}

static int32_t a78_inject_dsu_lockstep(uint32_t dsu, uint16_t fchm_id, uint16_t err_code)
{
	uint32_t type = get_fchmtype(fchm_id);

	// todo: in J6P we need know special fchm id from dsu id
	if (type == MP4_L2_FCHM) {
		if (err_code >= MP4_DSU_DCLS_START_R && err_code < MP4_DSU_DCLS_START_P) {
			regmap_write_bits(g_mp4_regmap, MP4_DSU_DCLS_FORCE_R,
					   (uint32_t)BIT(err_code - MP4_DSU_DCLS_START_R), (uint32_t)BIT(err_code - MP4_DSU_DCLS_START_R));
			DEBUG("MP4 dsu locsktep R inject");
		}
		if (err_code >= MP4_DSU_DCLS_START_P && err_code < MP4_CORE_DCLS_START_R1) {
			regmap_write_bits(g_mp4_regmap, MP4_DSU_DCLS_FORCE_P,
					   (uint32_t)BIT(err_code - MP4_DSU_DCLS_START_P), (uint32_t)BIT(err_code - MP4_DSU_DCLS_START_P));
			DEBUG("MP4 dsu locsktep P inject");
		}
	} else {
		if (err_code >= MP2_DSU_DCLS_START_R && err_code < MP2_DSU_DCLS_START_P) {
			regmap_write_bits(g_mp2_regmap, MP2_DSU_DCLS_FORCE_R,
					   (uint32_t)BIT(err_code - MP2_DSU_DCLS_START_R), (uint32_t)BIT(err_code - MP2_DSU_DCLS_START_R));
			DEBUG("MP2 dsu locsktep R inject");
		}
		if (err_code >= MP2_DSU_DCLS_START_P && err_code < MP2_CORE_DCLS_START_R0) {
			regmap_write_bits(g_mp2_regmap, MP2_DSU_DCLS_FORCE_P,
					   (uint32_t)BIT(err_code - MP2_DSU_DCLS_START_P), (uint32_t)BIT(err_code - MP2_DSU_DCLS_START_P));
			DEBUG("MP2 dsu locsktep P inject");
		}
	}

	return 0;
}

static int32_t a78_inject_core_lockstep(uint16_t fchm_id, uint16_t err_code)
{
	uint32_t type = get_fchmtype(fchm_id);

	if (type == MP4_L2_FCHM) {
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (err_code >= MP4_CORE_DCLS_START_R0 && err_code < MP4_CORE_DCLS_START_P0) {
			regmap_write_bits(g_mp4_regmap, MP4_CORE_DCLS_FORCE_R0,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_R0), (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_R0));
			DEBUG("MP4 core R0 lockstep error inject");
		} else if (err_code >= MP4_CORE_DCLS_START_P0) {
			regmap_write_bits(g_mp4_regmap, MP4_CORE_DCLS_FORCE_P0,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_P0), (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_P0));
			DEBUG("MP4 core P0 lockstep error inject");
		} else if (err_code >= MP4_CORE_DCLS_START_R1 && err_code < MP4_CORE_DCLS_START_P1) {
			regmap_write_bits(g_mp4_regmap, MP4_CORE_DCLS_FORCE_R1,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_R1), (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_R1));
			DEBUG("MP4 core R1 lockstep error inject");
		} else if (err_code >= MP4_CORE_DCLS_START_P1 && err_code < MP4_CORE_DCLS_START_R0){
			regmap_write_bits(g_mp4_regmap, MP4_CORE_DCLS_FORCE_P1,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_P1), (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_P1));
			DEBUG("MP4 core P1 lockstep error inject");
		}
	} else {
		if (err_code >= MP2_CORE_DCLS_START_R0 && err_code < MP2_CORE_DCLS_START_P0) {
			regmap_write_bits(g_mp2_regmap, MP2_CORE_DCLS_FORCE_R0,
					   (uint32_t)BIT(err_code - MP2_CORE_DCLS_START_R0), (uint32_t)BIT(err_code - MP2_CORE_DCLS_START_R0));
			DEBUG("MP2 core R0 lockstep error inject");
		}
		if (err_code >= MP2_CORE_DCLS_START_P0) {
			regmap_write_bits(g_mp2_regmap, MP2_CORE_DCLS_FORCE_P0,
					   (uint32_t)BIT(err_code - MP2_CORE_DCLS_START_P0), (uint32_t)BIT(err_code - MP2_CORE_DCLS_START_P0));
			DEBUG("MP2 core P0 lockstep error inject");
		}
	}

	return 0;
}

static int32_t a78_inject_sysreg(uint16_t fchm_id, uint32_t error_type, uint32_t core)
{
	uint32_t bit;
	uint32_t offest;
	switch (error_type) {
		case CORE_CE:
			bit = (core % 2U == 0U) ? 5U : 3U;
			break;

		case CORE_DE:
			bit = (core % 2U == 0U) ? 7U : 6U;
			break;

		case CORE_UE:
			bit = (core % 2U == 0U) ? 9U : 8U;
			break;

		case CORE_OF:
			bit = (core % 2U == 0U) ? 1U : 0U;
			break;

		default:
			return -1;
	}

	if (core == 2U || core == 3U) {
		offest = MP_FORCE_PR1;
	} else {
		offest = MP_FORCE_PR0;
	}

	if (fchm_id == (uint16_t)FchmId_Cpu_Mp4) {
		regmap_write_bits(g_mp4_regmap, offest, (uint32_t)BIT(bit), (uint32_t)BIT(bit));
	}

	if (fchm_id == (uint16_t)FchmId_Cpu_Mp2) {
		regmap_write_bits(g_mp2_regmap, offest, (uint32_t)BIT(bit), (uint32_t)BIT(bit));
	}

	return 0;
}

static int32_t a78_core_inject_cb(struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	uint32_t core;
	uint32_t error_type;
	uint16_t fchm_id       = cb_info->fchm_err.fchm_id;
	uint16_t module_id     = cb_info->module_id;
	uint16_t fchm_err_code = cb_info->fchm_err.fchm_err_code;
	inject_error_t error_info;
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	core = (uint32_t)(module_id - A78_MODULE_ID_START);

	/* get the error_type */
	error_type = get_error_type(fchm_id, fchm_err_code);
	if (error_type == UNKNOWN_TYPE) {
		return -1;
	}
	switch (error_type) {
		case CORE_DCLS:
			DEBUG("Error type core_dcls");
			ret = a78_inject_core_lockstep(fchm_id, fchm_err_code);
			break;

		case CORE_CE:
			error_info.sel = A78AE_ERROR;
			error_info.err = INJECT_CE_ERROR;
			DEBUG("ce core:%d sel:%d err:%d", core, error_info.sel, error_info.err);
			ret = smp_call_function_single((int32_t)core, a78_inject_error, &error_info, 1);
			break;

		case CORE_DE:
			error_info.sel = A78AE_ERROR;
			error_info.err = INJECT_DE_ERROR;
			DEBUG("de core:%d sel:%d err:%d", core, error_info.sel, error_info.err);
			ret = smp_call_function_single((int32_t)core, a78_inject_error, &error_info, 1);
			break;

		case CORE_UE:
			error_info.sel = A78AE_ERROR;
			error_info.err = INJECT_UE_ERROR;
			DEBUG("ue core:%d sel:%d err:%d", core, error_info.sel, error_info.err);
			ret = smp_call_function_single((int32_t)core, a78_inject_error, &error_info, 1);
			break;

		case CORE_OF:
			error_info.sel = A78AE_ERROR;
			error_info.err = INJECT_OF_ERROR;
			DEBUG("of core:%d sel:%d err:%d", core, error_info.sel, error_info.err);
			ret = smp_call_function_single((int32_t)core, a78_inject_error, &error_info, 1);
			break;

		default:
			ret = -1;
			DEBUG("Error type!\n");
			break;
	}

	return ret;
}

static int32_t a78_core_inject_oor_cb(struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	uint32_t core;
	uint32_t error_type;
	uint16_t fchm_id       = cb_info->fchm_err.fchm_id;
	uint16_t module_id     = cb_info->module_id;
	uint16_t fchm_err_code = cb_info->fchm_err.fchm_err_code;

	core = (uint32_t)module_id - A78_MODULE_ID_START;

	/* get the error_type */
	error_type = get_error_type(fchm_id, fchm_err_code);
	if (error_type == UNKNOWN_TYPE) {
		return -1;
	}
	switch (error_type) {
		case CORE_DCLS:
			DEBUG("Error type core_dcls");
			ret = a78_inject_core_lockstep(fchm_id, fchm_err_code);
			break;

		case CORE_CE:
			ret = a78_inject_sysreg(fchm_id, CORE_CE, core);
			break;

		case CORE_DE:
			ret = a78_inject_sysreg(fchm_id, CORE_DE, core);
			break;

		case CORE_UE:
			ret = a78_inject_sysreg(fchm_id, CORE_UE, core);
			break;

		case CORE_OF:
			ret = a78_inject_sysreg(fchm_id, CORE_OF, core);
			break;

		default:
			ret = -1;
			DEBUG("Error type!\n");
			break;
	}

	return ret;
}

static int32_t a78_dsu_inject_cb(struct diag_cb_info* cb_info)
{
	int32_t ret;
	uint32_t error_type;
	inject_error_t error_info;
	uint16_t fchm_id       = cb_info->fchm_err.fchm_id;
	uint16_t module_id     = cb_info->module_id;
	uint16_t fchm_err_code = cb_info->fchm_err.fchm_err_code;
	uint16_t err_source_id = cb_info->err_source_id;
	uint32_t dsu           = (uint32_t)module_id - DSU_MODULE_ID_START;

	switch (err_source_id) {
		case 0:
			error_info.err = INJECT_UE_ERROR;
			break;
		case 1:
			error_info.err = INJECT_OF_ERROR;
			break;
		case 2:
			error_info.err = INJECT_DE_ERROR;
			break;
		default:
			//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
			break;
	}

	error_type = get_error_type(fchm_id, fchm_err_code);
	if (error_type == UNKNOWN_TYPE) {
		return -1;
	}
	switch (error_type) {
		case IFP:
			DEBUG("Error type dsu ifp");
			ret = a78_inject_dsu_ifp(dsu, fchm_id, fchm_err_code);
			break;

		case DSU_DCLS:
			DEBUG("Error type dsu dcls");
			ret = a78_inject_dsu_lockstep(dsu, fchm_id, fchm_err_code);
			break;

		case DSU_IRQ:
			DEBUG("Error type dsu irq, dsu:%d", dsu);
			error_info.sel = DSUAE_ERROR;
			smp_call_function_single(get_fisrt_core(dsu), a78_inject_error, &error_info, 1);
			ret = 0;
			break;

		default:
			ret = -1;
			DEBUG("Error type!\n");
			break;
	}

	return ret;
}

/**************************************** Clear Error Part **************************************************/
/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief inject core ce or de error
 * @param[in] err_code: error code
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void a78_clear_error(void* args)
{
	uint32_t stat0, stat1;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	inject_error_t* info = (inject_error_t*)args;

	// read old status
	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
	__asm__ __volatile__ (
		"mov     x0, #0\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"
		"mrs	%0, S3_0_C5_C4_2\n"
		"isb\n"
		"mov     x0, #1\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"
		"mrs	%1, S3_0_C5_C4_2\n"
		"isb\n"
		: "=r"(stat0), "=r"(stat1)
	);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	udelay(1);
	DEBUG("Before A78AE ERXSTATUS_EL1:0x%x  DSUAE ERXSTATUS_EL1:0x%x", stat0, stat1);
	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
        __asm__ __volatile__ (
                // select record0 or record1
		"mov    x0, %0\n"
		"msr    S3_0_C5_C3_1, x0\n"
		"isb\n"

		"cmp    %0, #1\n"
		"bne    de\n"
		"ldr	x0, =0x08000000\n"
		"msr    S3_0_C5_C4_2, x0\n"
		"isb\n"

	"de:	 ldr	x0, =0x00800000\n"
		"cmp    x0, %1\n"
		"bne    ce\n"
		"msr    S3_0_C5_C4_2, x0\n"
		"isb\n"
		"b     final\n"

	"ce:	 ldr	x0, =0x02000000\n"
		"cmp    x0, %1\n"
		"bne    ue\n"
		"msr    S3_0_C5_C4_2, x0\n"
		"isb\n"
		"b     final\n"

	"ue:	 ldr	x0, =0x20000000\n"
		"cmp    x0, %1\n"
		"bne    final\n"
		"msr    S3_0_C5_C4_2, x0\n"
		"isb\n"

	"final:"

		:
		: "r"(info->sel), "r"(info->err)
		: "cc"
        );

	// read new status
	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
	__asm__ __volatile__ (
		"mov     x0, #0\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"
		"mrs	%0, S3_0_C5_C4_2\n"
		"isb\n"
		"mov     x0, #1\n"
		"msr     S3_0_C5_C3_1, x0\n"
		"isb\n"
		"mrs	%1, S3_0_C5_C4_2\n"
		"isb\n"
		: "=r"(stat0), "=r"(stat1)
	);

	DEBUG("After A78AE ERXSTATUS_EL1:0x%x  DSUAE ERXSTATUS_EL1:0x%x", stat0, stat1);


	info->clear_flag = (((stat1 & STATUS_DE_ERROR) != 0U) ? -1 : 0);
};

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief inject core ce-of error
 * @param[in] err_code: error code
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
#ifndef __QNX__
static void a78_clear_ceof(void* args)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	inject_error_t* info = (inject_error_t*)args;
	DEBUG("Clear Error:%d", info->sel);

	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
	__asm__ __volatile__ (
		// select record0 or record1
		"mov	x3, #0\n"
		"mov    x0, %0\n"
		"msr	S3_0_C5_C3_1, x0\n"
		"isb\n"

		"mrs	 x1, S3_0_C15_C2_1\n"
		"ldr	 x2, =0xBFFFFFFF\n"
		"and	 x1, x1, x2\n"
		"msr     S3_0_C15_C2_1, x1\n"

		// clear of
	"cycle:	 add	x3, x3, #1\n"
		"mov 	x1, #0x08000000\n"
		"msr	S3_0_C5_C4_2, x1\n"
		"isb\n"

		// let us have a delay
		"ldr    x4, =0xffffff\n"
		"ldr    x5, =0x0\n"
	"delay:  sub    x4, x4, #1\n"
		"cmp    x4, x5\n"
		"bne    delay\n"

		// clear ce
		"mov 	x1, #0x02000000\n"
		"msr	S3_0_C5_C4_2, x1\n"
		"isb\n"

		// read error
		"mrs    x1, S3_0_C5_C4_2\n"
		"lsr	x1, x1, #30\n"
		"and	x1, x1, #1\n"
		"cmp	x3, #5\n"
		"beq	fin\n"
		"cmp	x1, #1\n"
		"beq	cycle\n"
		"isb\n"

	"fin:	isb\n"
		:
		: "r"(info->sel)
		: "cc"
	);

};
#endif

static int32_t a78_clear_dsu_ifp(uint32_t dsu, uint16_t fchm_id, uint16_t err_code)
{
	uint32_t type = get_fchmtype(fchm_id);

	if (type == MP4_L2_FCHM) {
		if (err_code >= MP4_IFP_START_R && err_code < MP4_IFP_START_P) {
			regmap_write_bits(g_mp4_regmap, MP4_DSU_IFP_FORCE_R,
					   (uint32_t)BIT(err_code - MP4_IFP_START_R), 0U);
			regmap_write(g_mp4_regmap, MP4_IFP_STATUS_R,
					   (uint32_t)BIT(err_code - MP4_IFP_START_R));
			DEBUG("MP4 IFP R clear, err_code:%d", err_code);
		}
		if (err_code >= MP4_IFP_START_P && err_code < MP4_DSU_DCLS_START_R) {
			regmap_write_bits(g_mp4_regmap, MP4_DSU_IFP_FORCE_P,
					   (uint32_t)BIT(err_code - MP4_IFP_START_P), 0U);
			regmap_write(g_mp4_regmap, MP4_IFP_STATUS_P,
					   (uint32_t)BIT(err_code - MP4_IFP_START_P));
			DEBUG("MP4 IFP P clear, err_code:%d", err_code);
		}
	} else {
		if (err_code >= MP2_IFP_START_R && err_code < MP2_IFP_START_P) {
			regmap_write_bits(g_mp2_regmap, MP2_DSU_IFP_FORCE_R,
					   (uint32_t)BIT(err_code - MP2_IFP_START_R), 0U);
			regmap_write(g_mp2_regmap, MP2_IFP_STATUS_R,
					   (uint32_t)BIT(err_code - MP2_IFP_START_R));
			DEBUG("MP2 IFP R clear, err_code:%d", err_code);
		}
		if (err_code >= MP2_IFP_START_P && err_code < MP2_DSU_DCLS_START_R) {
			regmap_write_bits(g_mp2_regmap, MP2_DSU_IFP_FORCE_P,
					   (uint32_t)BIT(err_code - MP2_IFP_START_P), 0U);
			regmap_write(g_mp2_regmap, MP2_IFP_STATUS_P,
					   (uint32_t)BIT(err_code - MP2_IFP_START_P));
			DEBUG("MP2 IFP P clear, err_code:%d", err_code);
		}
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t a78_clear_core_lockstep(uint16_t fchm_id, uint16_t err_code)
{
	uint32_t type = get_fchmtype(fchm_id);

	if (type == MP4_L2_FCHM) {
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (err_code >= MP4_CORE_DCLS_START_R0 && err_code < MP4_CORE_DCLS_START_P0) {
			regmap_write_bits(g_mp4_regmap, MP4_CORE_DCLS_FORCE_R0,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_R0), 0U);
			regmap_write(g_mp4_regmap, MP4_CORE_DCLS_STATUS_PR0,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_R0));
			DEBUG("MP4 core R0 lockstep error clear");
		} else if (err_code >= MP4_CORE_DCLS_START_P0) {
			regmap_write_bits(g_mp4_regmap, MP4_CORE_DCLS_FORCE_P0,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_P0), 0U);
			regmap_write(g_mp4_regmap, MP4_CORE_DCLS_STATUS_PR0,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_P0 + 8U));
			DEBUG("MP4 core P0 lockstep error clear");
		} else if (err_code >= MP4_CORE_DCLS_START_R1 && err_code < MP4_CORE_DCLS_START_P1) {
			regmap_write_bits(g_mp4_regmap, MP4_CORE_DCLS_FORCE_R1,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_R1), 0U);
			regmap_write(g_mp4_regmap, MP4_CORE_DCLS_STATUS_PR1,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_R1));
			DEBUG("MP4 core R1 lockstep error clear");
		} else if (err_code >= MP4_CORE_DCLS_START_P1 && err_code < MP4_CORE_DCLS_START_R0) {
			regmap_write_bits(g_mp4_regmap, MP4_CORE_DCLS_FORCE_P1,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_P1), 0U);
			regmap_write(g_mp4_regmap, MP4_CORE_DCLS_STATUS_PR1,
					   (uint32_t)BIT(err_code - MP4_CORE_DCLS_START_P1 + 8U));
			DEBUG("MP4 core P1 lockstep error clear");
		}
	} else {
		if (err_code >= MP2_CORE_DCLS_START_R0 && err_code < MP2_CORE_DCLS_START_P0) {
			regmap_write_bits(g_mp2_regmap, MP2_CORE_DCLS_FORCE_R0,
					   (uint32_t)BIT(err_code - MP2_CORE_DCLS_START_R0), 0U);
			regmap_write(g_mp4_regmap, MP2_CORE_DCLS_STATUS_PR0,
					   (uint32_t)BIT(err_code - MP2_CORE_DCLS_START_R0));
			DEBUG("MP2 core R0 lockstep error clear");
		}
		if (err_code >= MP2_CORE_DCLS_START_P0) {
			regmap_write_bits(g_mp2_regmap, MP2_CORE_DCLS_FORCE_P0,
					   (uint32_t)BIT(err_code - MP2_CORE_DCLS_START_P0), 0U);
			regmap_write(g_mp4_regmap, MP2_CORE_DCLS_STATUS_PR0,
					   (uint32_t)BIT(err_code - MP2_CORE_DCLS_START_P0 + 8U));
			DEBUG("MP2 core P0 lockstep error clear");
		}
	}

	return 0;
}

static int32_t a78_clear_dsu_lockstep(uint32_t dsu, uint16_t fchm_id, uint16_t err_code)
{
	uint32_t type = get_fchmtype(fchm_id);

	if (type == MP4_L2_FCHM) {
		if (err_code >= MP4_DSU_DCLS_START_R && err_code < MP4_DSU_DCLS_START_P) {
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			regmap_write_bits(g_mp4_regmap, MP4_DSU_DCLS_FORCE_R,
					   (uint32_t)BIT(err_code - MP4_DSU_DCLS_START_R), 0U);
			regmap_write(g_mp4_regmap, MP4_DSU_DCLS_STATUS_R,
					   (uint32_t)BIT(err_code - MP4_DSU_DCLS_START_R));
			DEBUG("MP4 dsu locsktep R clear");
		}
		if (err_code >= MP4_DSU_DCLS_START_P && err_code < MP4_CORE_DCLS_START_R1) {
			regmap_write_bits(g_mp4_regmap, MP4_DSU_DCLS_FORCE_P,
					   (uint32_t)BIT(err_code - MP4_DSU_DCLS_START_P), 0U);
			regmap_write(g_mp4_regmap, MP4_DSU_DCLS_STATUS_P,
					   (uint32_t)BIT(err_code - MP4_DSU_DCLS_START_P));
			DEBUG("MP4 dsu locsktep P clear");
		}
	} else {
		if (err_code >= MP2_DSU_DCLS_START_R && err_code < MP2_DSU_DCLS_START_P) {
			regmap_write_bits(g_mp2_regmap, MP2_DSU_DCLS_FORCE_R,
					   (uint32_t)BIT(err_code - MP2_DSU_DCLS_START_R), 0U);
			regmap_write(g_mp2_regmap, MP2_DSU_DCLS_STATUS_R,
					   (uint32_t)BIT(err_code - MP2_DSU_DCLS_START_R));
			DEBUG("MP2 dsu locsktep R clear");
		}
		if (err_code >= MP2_DSU_DCLS_START_P && err_code < MP2_CORE_DCLS_START_R0) {
			regmap_write_bits(g_mp2_regmap, MP2_DSU_DCLS_FORCE_P,
					   (uint32_t)BIT(err_code - MP2_DSU_DCLS_START_P), 0U);
			regmap_write(g_mp2_regmap, MP2_DSU_DCLS_STATUS_P,
					   (uint32_t)BIT(err_code - MP2_DSU_DCLS_START_P));
			DEBUG("MP2 dsu locsktep P clear");
		}
	}

	return 0;
}

static int32_t a78_clear_ras_status(uint32_t core, uint16_t fchm_id, uint16_t err_code)
{
	int32_t ret = 0;
	uint32_t val, offest, bit;
	uint32_t fchm_type	= get_fchmtype(fchm_id);
	uint32_t error_type	= get_error_type(fchm_id, err_code);

	if (error_type == UNKNOWN_TYPE) {
		return -1;
	}

	bit = get_bit_by_info(core, error_type);
	core = core % 4U;
	// todo: in J6P we need know special fchm id from dsu id
	if (fchm_type == MP4_L2_FCHM) {
		offest = ((core < 2U) ? MP4_RAS_STATUS_PR0 : MP4_RAS_STATUS_PR1);
		regmap_read(g_mp4_regmap, offest, &val);
		DEBUG("MP4 Clear ras bit:0x%x  Before:0x%x", bit, val);
		regmap_write(g_mp4_regmap, offest, bit);
		regmap_read(g_mp4_regmap, offest, &val);
		DEBUG("MP4 Clear ras bit:0x%x  After:0x:%x", bit, val);
		if ((val & bit) != 0U) {
			ret = -1;
		}
	} else {
		offest = MP2_RAS_STATUS_PR0;
		regmap_read(g_mp2_regmap, offest, &val);
		DEBUG("MP2 Clear ras bit:0x%x  Before:0x%x", bit, val);
		regmap_write(g_mp2_regmap, offest, bit);
		regmap_read(g_mp2_regmap, offest, &val);
		DEBUG("MP2 Clear ras bit:0x%x  After:0x%x", bit, val);
		if ((val & bit) != 0U) {
			ret = -1;
		}
	}

	return ret;
}

static int32_t a78_core_clear_cb(struct diag_cb_info* cb_info)
{
	int32_t ret;
	uint32_t error_type;
	inject_error_t error_info;
	uint16_t fchm_id       = cb_info->fchm_err.fchm_id;
	uint16_t module_id     = cb_info->module_id;
	uint16_t fchm_err_code = cb_info->fchm_err.fchm_err_code;
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	uint32_t core          = (uint32_t)(module_id - A78_MODULE_ID_START);
	error_type             = get_error_type(fchm_id, fchm_err_code);
	if (error_type == UNKNOWN_TYPE) {
		return -1;
	}
	switch (error_type) {
		case CORE_DCLS:
			DEBUG("Error type core dcls");
			ret = a78_clear_core_lockstep(fchm_id, fchm_err_code);
			break;

		case CORE_CE:
			DEBUG("Error type core ce");
#ifndef __QNX__
			smp_call_function_single((int32_t)core, clean_all_ras_error, NULL, 1);
			error_info.sel = A78AE_ERROR;
			smp_call_function_single((int32_t)core, a78_clear_ceof, &error_info, 1);
			error_info.sel = A78AE_ERROR;
			error_info.err = STATUS_CE_ERROR;
#else
			error_info.sel = CLEAN_CE;
			error_info.err = STATUS_CE_ERROR;
#endif
			if (g_fusa_phase != (uint32_t)SELFCHECK_PHASE) {
				smp_call_function_single((int32_t)core, a78_clear_error, &error_info, 1);
			}
			ret = a78_clear_ras_status(core, fchm_id, fchm_err_code);
			break;

		case CORE_DE:
			DEBUG("Error type core de");
#ifndef __QNX__
			error_info.sel = A78AE_ERROR;
			error_info.err = STATUS_DE_ERROR;
			smp_call_function_single((int32_t)core, a78_clear_error, &error_info, 1);
#endif
			ret = a78_clear_ras_status(core, fchm_id, fchm_err_code);
			break;

		case CORE_UE:
			DEBUG("Error type core ue");
#ifndef __QNX__
			error_info.sel = A78AE_ERROR;
			error_info.err = STATUS_UE_ERROR;
			smp_call_function_single((int32_t)core, a78_clear_error, &error_info, 1);
#endif
			ret = a78_clear_ras_status(core, fchm_id, fchm_err_code);
			break;

		case CORE_OF:
			DEBUG("Error type core of");
#ifndef __QNX__
			smp_call_function_single((int32_t)core, clean_all_ras_error, NULL, 1);
			error_info.sel = A78AE_ERROR;
			smp_call_function_single((int32_t)core, a78_clear_ceof, &error_info, 1);
			error_info.sel = A78AE_ERROR;
			error_info.err = STATUS_CE_ERROR;
			smp_call_function_single((int32_t)core, a78_clear_error, &error_info, 1);
#endif
			ret = a78_clear_ras_status(core, fchm_id, fchm_err_code);
			break;

		default:
			ret = -1;
			DEBUG("Error type!\n");
			break;
	}

	return ret;
}

static int32_t a78_dsu_clear_cb(struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	uint32_t error_type;
#ifndef __QNX__
	inject_error_t error_info;
#endif
	uint16_t fchm_id       = cb_info->fchm_err.fchm_id;
	uint16_t module_id     = cb_info->module_id;
	uint16_t fchm_err_code = cb_info->fchm_err.fchm_err_code;
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	uint32_t dsu           = (uint32_t)(module_id - DSU_MODULE_ID_START);

	error_type = get_error_type(fchm_id, fchm_err_code);
	if (error_type == UNKNOWN_TYPE) {
		return -1;
	}
	switch (error_type) {
		case IFP:
			DEBUG("Error type ifp!\n");
			ret = a78_clear_dsu_ifp(dsu, fchm_id, fchm_err_code);
			break;

		case DSU_DCLS:
			DEBUG("Error type dcls!\n");
			ret = a78_clear_dsu_lockstep(dsu, fchm_id, fchm_err_code);
			break;

		case DSU_IRQ:
#ifndef __QNX__
			DEBUG("Error type dsu irq!\n");
			error_info.sel = DSUAE_ERROR;
			error_info.err = STATUS_UE_ERROR;
			error_info.clear_flag = -1;
			smp_call_function_single(get_fisrt_core(dsu), a78_clear_error, &error_info, 1);
			ret = error_info.clear_flag;
#endif
			break;

		default:
			ret = -1;
			DEBUG("Error error_type!\n");
			break;
	}

	return ret;
}

/*********************************************************************************************************************/

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief a78 inject error by module id
 * Cluster IFP:  sys reg
 * Cluster DCLS: sys reg
 * Core DCLS:    sys reg
 * Core RAS: error system register
 * FAULTIRQ: error system register
 * ERRIRQ:   error system register
 * @param[in] dev: device pointer
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t a78_inject_oor_cb(void *dev, struct diag_cb_info* cb_info)
{
	uint16_t fchm_id       = cb_info->fchm_err.fchm_id;
	uint16_t module_id     = cb_info->module_id;

	if ((fchm_id != (uint16_t)FchmId_Cpu_Mp2) && (fchm_id != (uint16_t)FchmId_Cpu_Mp4)) {
		DEBUG("Wrong fchm id!\n");
		return -1;
	}

	/* Judge this error belongs to a78ae or dsuae */
	if ((module_id >= A78_MODULE_ID_START) && (module_id <= A78_MODULE_ID_END)) {
		DEBUG("Enter core inject");
		a78_core_inject_oor_cb(cb_info);

	} else if ((module_id >= DSU_MODULE_ID_START) && (module_id <= DSU_MODULE_ID_END)) {
		DEBUG("Enter dsu inject");
		a78_dsu_inject_cb(cb_info);
	} else {
		DEBUG("Wrong module id! module_id:%d\n", module_id);
		return -EINVAL;
	}

	return 0;
}


/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief a78 inject error by module id
 * Cluster IFP:  sys reg
 * Cluster DCLS: sys reg
 * Core DCLS:    sys reg
 * Core RAS: error system register
 * FAULTIRQ: error system register
 * ERRIRQ:   error system register
 * @param[in] dev: device pointer
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t a78_inject_cb(void *dev, struct diag_cb_info* cb_info)
{
	uint16_t fchm_id       = cb_info->fchm_err.fchm_id;
	uint16_t module_id     = cb_info->module_id;

	if ((fchm_id != (uint16_t)FchmId_Cpu_Mp2) && (fchm_id != (uint16_t)FchmId_Cpu_Mp4)) {
		DEBUG("Wrong fchm id!\n");
		return -1;
	}

	/* Judge this error belongs to a78ae or dsuae */
	if ((module_id >= A78_MODULE_ID_START) && (module_id <= A78_MODULE_ID_END)) {
		DEBUG("Enter core inject");
		a78_core_inject_cb(cb_info);

	} else if ((module_id >= DSU_MODULE_ID_START) && (module_id <= DSU_MODULE_ID_END)) {
		DEBUG("Enter dsu inject");
		a78_dsu_inject_cb(cb_info);
	} else {
		DEBUG("Wrong module id! module_id:%d\n", module_id);
		return -EINVAL;
	}

	return 0;
}

static int16_t get_index_by_err(uint16_t fchm_id, uint16_t err_code)
{
	int16_t index = -1;

	switch (fchm_id) {
		case (uint16_t)FchmId_Cpu_Mp4:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			index = err_code - ERRCODE_BASE;
			break;

		case (uint16_t)FchmId_Cpu_Mp2:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			index = err_code + MP4_ERRCODE_SIZE - ERRCODE_BASE;
			break;

		default:
			//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
			break;
	}

	return index;
}

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief a78 clear error by module id
 * Cluster IFP:  sys reg
 * Cluster DCLS: sys reg
 * Core DCLS:    sys reg
 * Core RAS: error system register
 * FAULTIRQ: error system register
 * ERRIRQ:   error system register
 * @param[in] dev: device pointer
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t a78_clear_threadfn(void* data)
{
	int16_t index;
	int32_t ret = 0;
	struct diag_cb_info cb_info = {0};
	uint16_t fchm_id, module_id, fchm_err_code;

	while (!kthread_should_stop()) {
		if (g_fusa_phase == (uint32_t)NO_SELFCHECK_PHASE) {
			msleep(100);
		}
		/* check fifo */
		if (kfifo_is_empty(&fusa_fifo))
			continue;
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#ifdef __QNX__
		ret = osal_fifo_out(&fusa_fifo, &cb_info, sizeof(struct diag_cb_info));
#else
		ret = kfifo_get(&fusa_fifo, &cb_info);
#endif
		if (ret <= 0)
			continue;

		/* when hanlder error, dont support hotplug, so get cpu locks */
		if (g_fusa_phase == (uint32_t)NO_SELFCHECK_PHASE) {
			//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
			cpus_read_lock();
		}

		/* get cb_info from kfifo */
		fchm_id       = cb_info.fchm_err.fchm_id;
		module_id     = cb_info.module_id;
		fchm_err_code = cb_info.fchm_err.fchm_err_code;

		DEBUG("Try to clean[%d-%d-%d]\n", module_id, fchm_id, fchm_err_code);

		if ((fchm_id != (uint16_t)FchmId_Cpu_Mp2) && (fchm_id != (uint16_t)FchmId_Cpu_Mp4)) {
			DEBUG("Wrong fchm id!\n");
		}

		if ((module_id >= A78_MODULE_ID_START) && (module_id <= A78_MODULE_ID_END)) {
			ret = a78_core_clear_cb(&cb_info);
			DEBUG("Clear core error");
		} else if ((module_id >= DSU_MODULE_ID_START) && (module_id <= DSU_MODULE_ID_END)) {
			ret = a78_dsu_clear_cb(&cb_info);
			DEBUG("Clear dsu error");
		} else {
			DEBUG("Wrong module id!\n");
		}

		/* open detect when selfcheck; report event when runtime */
		if (ret == 0) {
			if (g_fusa_phase == (uint32_t)SELFCHECK_PHASE) {
				DEBUG("SELFCHECK_PHASE fchm_err_code:%d", fchm_err_code);
				fchm_code_detect_switch(fchm_id, fchm_err_code, (int8_t)FCHM_INT_ON);
				index = get_index_by_err((uint16_t)fchm_id, fchm_err_code);
				if (index != -1)
					complete(&a78_complete[index]);
			} else {
				//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
				cpus_read_unlock();
				DEBUG("RUNNING_PHASE fchm_err_code:%d", fchm_err_code);
				(void)diag_send_event_hardware(module_id, (uint16_t)EventId_A78AeErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaSuccess, &cb_info.fchm_err);
			}
		} else {
			//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
			cpus_read_unlock();
			DEBUG("Clear error failed");
		}

	}

	return 0;
}

static int32_t a78_clear_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct diag_cb_info info = {0};
	info.fchm_err.fchm_id			= cb_info->fchm_err.fchm_id;
	info.module_id				= cb_info->module_id;
	info.fchm_err.fchm_err_code		= cb_info->fchm_err.fchm_err_code;
	info.fchm_err.fchm_fault_sequence	= cb_info->fchm_err.fchm_fault_sequence;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!kfifo_is_full(&fusa_fifo)) {
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#ifdef __QNX__
		osal_fifo_in(&fusa_fifo, &info, sizeof(struct diag_cb_info));
#else
		kfifo_put(&fusa_fifo, info);
#endif
	} else {
		return -1;
	}

	return 1;
}

#ifdef __QNX__
/** @Requirement ID {SYSSW-S61E04C01-0061} */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t a78_periodic_check_cb(void *dev, struct diag_cb_info* cb_info) {
/* Open enable and Close mask */
	uint32_t mp24_mask;
	uint32_t mp2_mask;
	uint32_t i;
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
	for (i = 0; i < MP4_REG_CNT; i++) {
		if ((i == MP4_REG_CNT - 1U) || (i == MP4_REG_CNT - 2U)) {
			regmap_read(g_mp4_regmap, MP24_MASK_START + i * MP24_MASK_GAP, &mp24_mask);
			if (mp24_mask != 0x200U) {
				osal_pr_err("CPU mp24_mask STL MASK Wrong! mp24_mask = %d, i = %d\n", mp24_mask, i);
				*(uint32_t*)&payload[0] = mp24_mask;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto a78_periodic_check_failed;
			}
		} else {
			regmap_read(g_mp4_regmap, MP24_MASK_START + i * MP24_MASK_GAP, &mp24_mask);
			if (mp24_mask != 0U) {
				osal_pr_err("CPU mp24_mask STL MASK Wrong! mp24_mask = %d, i = %d\n", mp24_mask, i);
				*(uint32_t*)&payload[0] = mp24_mask;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto a78_periodic_check_failed;
			}
		}
	}

	regmap_write(g_mp2_regmap, FUSA_PAWD_BASE, FUSA_PAWD_VALUE);
	for (i = 0; i < MP2_REG_CNT; i++) {
		if ((i == MP2_REG_CNT - 1U) || (i == MP2_REG_CNT - 2U)) {
			regmap_read(g_mp2_regmap, MP24_MASK_START + i * MP24_MASK_GAP, &mp2_mask);
			if (mp2_mask != 0x200U) {
				osal_pr_err("CPU mp2_mask STL MASK Wrong! mp2_mask = %d, i = %d\n", mp2_mask, i);
				*(uint32_t*)&payload[0] = mp2_mask;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto a78_periodic_check_failed;
			}
		} else {
			regmap_read(g_mp2_regmap, MP24_MASK_START + i * MP24_MASK_GAP, &mp2_mask);
			if (mp2_mask != 0U) {
				osal_pr_err("CPU mp2_mask STL MASK Wrong! mp2_mask = %d, i = %d\n", mp2_mask, i);
				*(uint32_t*)&payload[0] = mp2_mask;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto a78_periodic_check_failed;
			}
		}
	}

	return 0;

a78_periodic_check_failed:
	(void)diag_send_event_software_payload(cb_info->module_id, (uint16_t)EventId_MaskRegErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, payload);
	return DIAG_PERIODIC_CHECK_MASK_INVALID;
}
#endif


/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief a78 inject error by module id
 * Cluster IFP:  sys reg
 * Cluster DCLS: sys reg
 * Core DCLS:    sys reg
 * Core RAS: error system register
 * FAULTIRQ: error system register
 * ERRIRQ:   error system register
 * @param[in] dev: device pointer
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t a78_selfcheck_cb(void *dev, struct diag_cb_info* cb_info)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint16_t index;
	int16_t pre_index;
	uint16_t cur_id;
#ifndef __QNX__
	uint32_t core;
	inject_error_t error_info;
#endif
	int16_t array_index;
	uint16_t module_id = cb_info->module_id;

	/* mp2 inject error */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pre_index = MP2_DSU_END;
	for (index = ERRCODE_BASE + MP2_ERRCODE_SIZE; index > ERRCODE_BASE; index--) {
		/* Step1: done need self check */
		if (diag_get_selfcheck_by_errcode((uint16_t)FchmId_Cpu_Mp2, index) == 2U) {
			DEBUG("Dont need selfcheck: [%d-%d]", FchmId_Cpu_Mp2, index);
			continue;
		}

		cur_id = diag_get_moduleid_by_errcode((uint16_t)FchmId_Cpu_Mp2, index);

		/* Step2: please dont inject so many error */
		if (cur_id != module_id) {
			DEBUG("Dont Inject this situation: [%d-%d]", module_id, cur_id);
			continue;
		}

		/* For dsu(ifp and lockstep error), please inject one by one */
		if ((module_id == (uint16_t)ModuleId_Dsuae1) && (index >= MP2_DSU_START) && (index < MP2_DSU_END))
		{
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			wait_for_completion_interruptible_timeout(&a78_complete[pre_index], msecs_to_jiffies(200));
		}

		pre_index = get_index_by_err((uint16_t)FchmId_Cpu_Mp2, index);
		cb_info->err_source_id		= 0;
		cb_info->fchm_err.fchm_id	= (uint16_t)FchmId_Cpu_Mp2;
		cb_info->fchm_err.fchm_err_code	= index;
		DEBUG("Try to inject: [%d-%d-%d]", cur_id, FchmId_Cpu_Mp2, index);
		a78_inject_oor_cb(dev, cb_info);
	}

	/* mp4 inject error: from top to bottom is for ce must before of */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pre_index = MP4_DSU_END;
	for (index = ERRCODE_BASE + MP4_ERRCODE_SIZE; index > ERRCODE_BASE; index--) {
		/* Step1: done need self check */
		if (diag_get_selfcheck_by_errcode((uint16_t)FchmId_Cpu_Mp4, index) == 2U) {
			DEBUG("Dont need selfcheck: [%d-%d]", FchmId_Cpu_Mp4, index);
			continue;
		}

		/* Step2: now we just support core0 and cluster0 */
		cur_id = diag_get_moduleid_by_errcode((uint16_t)FchmId_Cpu_Mp4, index);

		/* Step3: please dont inject so many error */
		if (cur_id != module_id) {
			DEBUG("Dont Inject this situation: [%d-%d]", module_id, cur_id);
			continue;
		}

		/* For dsu(ifp and lockstep error), please inject one by one */
		if ((module_id == (uint16_t)ModuleId_Dsuae0) && (index >= MP4_DSU_START) && (index < MP4_DSU_END))
		{
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			wait_for_completion_interruptible_timeout(&a78_complete[pre_index], msecs_to_jiffies(200));
		}

		pre_index = get_index_by_err((uint16_t)FchmId_Cpu_Mp4, index);
		cb_info->err_source_id		= 0;
		cb_info->fchm_err.fchm_id	= (uint16_t)FchmId_Cpu_Mp4;
		cb_info->fchm_err.fchm_err_code	= index;
		DEBUG("Try to inject: [%d-%d-%d]", cur_id, FchmId_Cpu_Mp4, index);
		a78_inject_oor_cb(dev, cb_info);
	}

	/* wait for error */
	for (index = ERRCODE_BASE + MP2_ERRCODE_SIZE; index > ERRCODE_BASE; index--) {
		/* Step1: done need self check */
		if (diag_get_selfcheck_by_errcode((uint16_t)FchmId_Cpu_Mp2, index) == 2U)
			continue;

		/* Step2: get current module_id */
		cur_id = diag_get_moduleid_by_errcode((uint16_t)FchmId_Cpu_Mp2, index);
		if (cur_id != module_id)
			continue;

		/* For dsu error, just wait for the final error */
		if (module_id == (uint16_t)ModuleId_Dsuae1) {
			array_index = get_index_by_err((uint16_t)FchmId_Cpu_Mp2, MP2_DSU_FINAL_ERR);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			wait_for_completion_interruptible_timeout(&a78_complete[array_index], msecs_to_jiffies(200));
			break;
		}

		array_index = get_index_by_err((uint16_t)FchmId_Cpu_Mp2, index);
		if (array_index != -1)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			wait_for_completion_interruptible_timeout(&a78_complete[array_index], msecs_to_jiffies(200));
	}

	/* wait for error */
	for (index = ERRCODE_BASE + MP4_ERRCODE_SIZE; index > ERRCODE_BASE; index--) {
		/* Step1: done need self check */
		if (diag_get_selfcheck_by_errcode((uint16_t)FchmId_Cpu_Mp4, index) == 2U)
			continue;

		/* Step2: get current module_id */
		cur_id = diag_get_moduleid_by_errcode((uint16_t)FchmId_Cpu_Mp4, index);
		if (cur_id != module_id)
			continue;

		/* For dsu error, just wait for the final error */
		if (module_id == (uint16_t)ModuleId_Dsuae0) {
			array_index = get_index_by_err((uint16_t)FchmId_Cpu_Mp4, MP2_DSU_FINAL_ERR);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			wait_for_completion_interruptible_timeout(&a78_complete[array_index], msecs_to_jiffies(200));
			break;
		}

		array_index = get_index_by_err((uint16_t)FchmId_Cpu_Mp4, index);
		if (array_index != -1)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			wait_for_completion_interruptible_timeout(&a78_complete[array_index], msecs_to_jiffies(200));

	}

#ifndef __QNX__
	if (module_id == DSU_MODULE_ID_END)
	{
		for (core = 0U; core < 6U; core++)
		{
			DEBUG("Cleaning Core:%d", core);
			smp_call_function_single((int32_t)core, clean_all_ras_error, NULL, 1);
			error_info.sel = A78AE_ERROR;
			smp_call_function_single((int32_t)core, a78_clear_ceof, &error_info, 1);
			error_info.sel = A78AE_ERROR;
			error_info.err = STATUS_CE_ERROR;
			smp_call_function_single((int32_t)core, a78_clear_error, &error_info, 1);
			smp_call_function_single((int32_t)core, clean_all_ras_error, NULL, 1);
		}
		regmap_write(g_mp4_regmap, MP4_RAS_STATUS_PR0, 0xFFFFU);
		regmap_write(g_mp4_regmap, MP4_RAS_STATUS_PR1, 0xFFFFU);
		regmap_write(g_mp2_regmap, MP2_RAS_STATUS_PR0, 0xFFFFU);
		fchm_code_detect_switch((uint16_t)FchmId_Cpu_Mp4, 118U, (int8_t)FCHM_INT_ON);
		fchm_code_detect_switch((uint16_t)FchmId_Cpu_Mp4, 116U, (int8_t)FCHM_INT_ON);
		fchm_code_detect_switch((uint16_t)FchmId_Cpu_Mp4, 92U, (int8_t)FCHM_INT_ON);
		fchm_code_detect_switch((uint16_t)FchmId_Cpu_Mp4, 90U, (int8_t)FCHM_INT_ON);
		fchm_code_detect_switch((uint16_t)FchmId_Cpu_Mp2, 88U, (int8_t)FCHM_INT_ON);
		fchm_code_detect_switch((uint16_t)FchmId_Cpu_Mp2, 86U, (int8_t)FCHM_INT_ON);
	}
#endif

	return 0;
}

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief a78 fusa error handler, double check, debug information store and then clear the error.
 * @param[in] dev: device pointer
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t a78_fusa_handler_cb(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret;
	uint32_t error_type;
	uint16_t fchm_id	= cb_info->fchm_err.fchm_id;
	uint16_t module_id	= cb_info->module_id;
	uint16_t fchm_err_code	= cb_info->fchm_err.fchm_err_code;

	/* check fchm id */
	if ((fchm_id != (uint16_t)FchmId_Cpu_Mp2) && (fchm_id != (uint16_t)FchmId_Cpu_Mp4)) {
		DEBUG("Wrong fchm id!\n");
		(void)diag_send_event_hardware(module_id, (uint16_t)EventId_A78AeErr, (uint8_t)NCF_LEVEL,(uint8_t)EventStaFail, &cb_info->fchm_err);
		return -1;
	}

	/* check module id */
	if ((module_id > A78_MODULE_ID_END) || (module_id < DSU_MODULE_ID_START)) {
		DEBUG("Wrong module id!\n");
		(void)diag_send_event_hardware(module_id, (uint16_t)EventId_A78AeErr, (uint8_t)NCF_LEVEL,
					(uint8_t)EventStaFail, &cb_info->fchm_err);
		return -2;
	}

	/* get the error_type, we can only solve core ce error */
	error_type = get_error_type(fchm_id, fchm_err_code);
	if (error_type != CORE_CE) {
		DEBUG("Wrong error type!\n");
		(void)diag_send_event_hardware(module_id, (uint16_t)EventId_A78AeErr, (uint8_t)NCF_LEVEL,(uint8_t)EventStaFail, &cb_info->fchm_err);
		return -3;
	}

	/* report failed firstly */
	(void)diag_send_event_hardware(module_id, (uint16_t)EventId_A78AeErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &cb_info->fchm_err);

	/* if clear success or clear in irq bottom-half, report ok */
	ret = a78_clear_cb(dev, cb_info);
	if (ret == -1)
		return ret;

	DEBUG("Enter Fusa Handler, fchm_id:%d fchm_err_code:%d", fchm_id, fchm_err_code);
	return 0;
}

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief periodic check call back function
 * @param[in] dev: device pointer
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */

#ifdef PROC_DSU_MODE
/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief proc node show function
 * @param[in] m: seq file pointer
 * @param[in] v: info
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int a78_proc_show(struct seq_file *m, void *v)
{
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	int cpu;
	uint32_t mode;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for_each_online_cpu(cpu) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		mode = per_cpu(dsu_mode, cpu);
		switch (mode) {
			case SPLIT_MODE:
				seq_printf(m, "Core[%d] split mode\n", cpu);
				break;

			case HYBRID_MODE:
				seq_printf(m, "Core[%d] hybrid mode\n", cpu);
				break;

			case LOCK_MODE:
				seq_printf(m, "Core[%d] lockstep mode\n", cpu);
				break;

			default:
				seq_printf(m, "Core[%d] error mode\n", cpu);
				break;
		}
	}

	return 0;
}

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief proc node open function
 * @param[in] inode: inode pointer
 * @param[in] file: file pointer
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int a78_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, a78_proc_show, NULL);
}

static const struct proc_ops a78_fops = {
	.proc_open		= a78_proc_open,
	.proc_read		= seq_read,
	.proc_lseek		= seq_lseek,
	.proc_release		= single_release,
};
#endif

#ifdef SYSCNT_FUSA
/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief read and monitor arch timer
 * @param[in] data: data info
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static irqreturn_t check_arch_timer(int32_t irq, void *data)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	uint32_t dsu_index = (uint32_t)smp_processor_id() / 4U;

	DEBUG("Core%d Cluster%d irq%d start monitor arch timer", smp_processor_id(), dsu_index, irq);

	//coverity[misra_c_2012_directive_4_3_violation:SUPPRESS]
	__asm__ __volatile__ (
		"mrs     %0, cntpct_el0\n"
		"isb\n"
		: "=r" (new_tick[dsu_index])
	);

	if (new_tick[dsu_index] <= old_tick[dsu_index]) {
		DEBUG("new_tick:%llu  old_tick:%llu", new_tick[dsu_index], old_tick[dsu_index]);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(void)diag_send_event_software((uint16_t)ModuleId_A78ae0 + (uint16_t)smp_processor_id(), (uint16_t)EventId_A78AeErr, (uint8_t)CF_LEVEL, (uint8_t)EventStaFail);
	}

	old_tick[dsu_index] = new_tick[dsu_index];

	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (dsu_index == 0U)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		(void)readl(g_base_addr + 0X0CU);
	else if (dsu_index == 1U)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		(void)readl(g_base_addr + 0X20U);

	return IRQ_HANDLED;
}


/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief init irq
 * @param[in] None
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_a78_irq_init(struct platform_device *pdev)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t irq, index;

	for (index = 0; index < DSU_NUM; index++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		irq = platform_get_irq(pdev, index);
		irq_set_affinity(irq, cpumask_of(index * 4U));
		ret = devm_request_irq(&pdev->dev, irq,
			check_arch_timer, IRQF_NO_THREAD, pdev->name, NULL);
		if (ret != 0) {
			dev_err(&pdev->dev, "unable to request IRQ %d\n", irq);
			continue;
		}
		g_irq_num[index] = irq;
	}
}
#endif

static int32_t hb_a78_kthread_init(void)
{
	/* we will get information from kfifo */
	g_fusa_task = kthread_run(a78_clear_threadfn, NULL, "a78_clear_threadfn");
	if (IS_ERR(g_fusa_task)) {
		DEBUG("create kthread failed");
		return -1;
	}

	return 0;
}

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief a78 init function, set a timer for running a78 SBIST EL3 part periodically
 * @param[in] dev: device pointer
 * @param[in] cb_info: diag information
 * @param[out] None
 * @retval 0: success; others: failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_a78_stl_probe(struct platform_device *pdev)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t index;
	uint32_t count = 0U;
	struct device_node *np;
#ifndef  __QNX__
	struct cpumask cpu_mask;
#endif
	struct diag_fusa_register* register_info;

#ifdef SYSCNT_FUSA
	g_base_addr = ioremap(0x22360000, 0xFF);
	hb_a78_irq_init(pdev);
#endif
	ret = hb_a78_kthread_init();
	if (ret != 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;


	for_each_available_child_of_node(pdev->dev.of_node, np) {
		if (count == 0U)
			g_mp4_regmap = syscon_tee_node_to_regmap(np);
		else
			g_mp2_regmap = syscon_tee_node_to_regmap(np);
		count++;
	}

	/* Call init for every core, notice: smp_call_function_many can not execute in local core */
	a78_stl_init_common();
	// a78_stl_init(NULL);
	DEBUG("Init local core success");

	// todo: jump into where core init
#ifndef  __QNX__
	/* make sure where is no preempt when get smp id */
	cpumask_copy(&cpu_mask, cpu_online_mask);
	preempt_disable();
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	smp_call_function_many(&cpu_mask, a78_stl_init, NULL, 1);
	preempt_enable();
#endif
	DEBUG("Init remote core success");

	// setup completion
	for (index = 0U; index < (MP4_ERRCODE_SIZE + MP2_ERRCODE_SIZE); index++)
		init_completion(&a78_complete[index]);

	DEBUG("setup completion success");

#ifdef __QNX__
	hb_a78_fifo_init(&fusa_fifo);
	DEBUG("hb_a78_fifo_init success");
#endif

	/* create proc node for cemode */
	// proc_create("dsumode", 0, NULL, &a78_fops);

	/* Register diag function */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
#ifndef  __QNX__
	register_info = (struct diag_fusa_register *)devm_kzalloc(&pdev->dev,
			 (size_t)sizeof(struct diag_fusa_register), GFP_KERNEL);
#else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	register_info = osal_kzalloc(sizeof(struct diag_fusa_register), OSAL_KMALLOC_KERNEL);
	DEBUG("register_info success");
#endif
	register_info->module_id		= DSU_MODULE_ID_START;
	register_info->fusa_handler_cb		= a78_fusa_handler_cb;
	register_info->inject_cb		= a78_inject_cb;
	register_info->selfcheck_cb		= a78_selfcheck_cb;
	register_info->clear_cb			= a78_clear_cb;
#ifdef __QNX__
	register_info->periodic_check_cb	= a78_periodic_check_cb;
#else
 	register_info->periodic_check_cb	= NULL;
#endif
	diag_set_stl_location(register_info->module_id, (int8_t)KERNEL_SPACE_STL);
	DEBUG("diag_set_stl_location success");
	ret = diag_fusa_func_register(register_info);
	if (ret != 0) {
		DEBUG("Register Failed!\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err_resource;
	}

	DEBUG("diag_fusa_func_register success");

	register_info->module_id = (uint16_t)ModuleId_A78ae0 - 1U;
	for (index = A78_MODULE_ID_START; index < (uint16_t)A78_MODULE_ID_END + 1U; index++) {
		register_info->module_id++;
		diag_set_stl_location(register_info->module_id, (int8_t)KERNEL_SPACE_STL);
		ret = diag_fusa_func_register(register_info);
		if (ret != 0) {
			DEBUG("Register Failed!\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_resource;
		}
	}

	register_info->module_id = (uint16_t)ModuleId_Dsuae0;
	for (index = DSU_MODULE_ID_START; index < DSU_MODULE_ID_END; index++) {
		register_info->module_id++;
		diag_set_stl_location(register_info->module_id, (int8_t)KERNEL_SPACE_STL);
		ret = diag_fusa_func_register(register_info);
		if (ret != 0) {
			DEBUG("Register Failed!\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_resource;
		}
	}

	msleep(10);
	g_fusa_phase = (uint32_t)NO_SELFCHECK_PHASE;

	DEBUG("A78 STL probe success\n");
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
	goto exit;

err_resource:
	devm_kfree(&pdev->dev, register_info);
	register_info = NULL;
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
exit:
	return ret;
}

#ifndef __QNX__

/**
 * @NO{S17E02C01I}
 * @ASIL{B}
 * @brief a78 deinit function
 * @param[in] None
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_a78_stl_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint16_t index;

	kthread_stop(g_fusa_task);

	for (index = A78_MODULE_ID_START; index <= A78_MODULE_ID_END; index++) {
		diag_fusa_func_unregister(index);
	}

	for (index = DSU_MODULE_ID_START; index <= DSU_MODULE_ID_END; index++) {
		diag_fusa_func_unregister(index);
	}

	return 0;
}


static int32_t hb_a78_stl_suspend(struct device *dev)
{
#ifdef SYSCNT_FUSA
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t index;
	for (index = 0; index < DSU_NUM; index++) {
		disable_irq(g_irq_num[index]);
	}
#endif
	return 0;
}

static int32_t hb_a78_stl_resume(struct device *dev)
{
#ifdef SYSCNT_FUSA
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t index;
#endif
#ifndef  __QNX__
	struct cpumask cpu_mask;
#endif
	/* Call init for every core, notice: smp_call_function_many can not execute in local core */
	a78_stl_init_common();
	a78_stl_init(NULL);
	DEBUG("Init local core success");

#ifndef  __QNX__
	/* make sure where is no preempt when get smp id */
	cpumask_copy(&cpu_mask, cpu_online_mask);
	preempt_disable();
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	smp_call_function_many(&cpu_mask, a78_stl_init, NULL, 1);
	preempt_enable();
#endif

#ifdef SYSCNT_FUSA
	/* set affinity again */
	for (index = 0; index < DSU_NUM; index++) {
		old_tick[index] = 0;
		irq_set_affinity(g_irq_num[index], cpumask_of(index * 4U));
		enable_irq(g_irq_num[index]);
	}
#endif
	DEBUG("Init remote core success");
	return 0;
}

static SIMPLE_DEV_PM_OPS(hb_a78_pm_ops, hb_a78_stl_suspend, hb_a78_stl_resume);

static const struct of_device_id a78_stl_of_stl_match[] = {
	{
		.compatible = "hobot,hb_a78_stl",
	},
	{/* sentinel */}
};

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, a78_stl_of_stl_match);

static struct platform_driver hb_a78_stl_driver = {
	.driver = {
		.name		= "hb_a78_stl",
		.of_match_table	= a78_stl_of_stl_match,
#ifdef CONFIG_PM_SLEEP
		.pm = &hb_a78_pm_ops,
#endif
	},
	.probe			= hb_a78_stl_probe,
	.remove			= hb_a78_stl_remove,
};

static int32_t __init hb_a78_stl_init(void)
{
	int32_t ret;
	ret = platform_driver_register(&hb_a78_stl_driver);
	if (ret != 0) {
		DEBUG("stl_driver platform_driver_register failed");
	}

	return ret;
}

static void __exit hb_a78_stl_exit(void)
{
	platform_driver_unregister(&hb_a78_stl_driver);
}
#endif

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
int main(int argc, char **argv)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("a78_stl", NULL, hb_a78_stl_probe);
	//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (pdev) {
		DEBUG("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		DEBUG("Can not find a78_stl device\n");
	}

	while (1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
module_init(hb_a78_stl_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
module_exit(hb_a78_stl_exit);

MODULE_DESCRIPTION("Hobot a78 stl driver");
MODULE_LICENSE("GPL");
