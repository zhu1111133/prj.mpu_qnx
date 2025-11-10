/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hb_idu_stl_drv.c
 *
 * @NO{S12E01C03}
 * @ASIL{B}
 * @Requirement ID { SYSSW-SSR-S12E01C03-00008, SYSSW-SSR-S12E01C03-00013, SYSSW-SSR-S12E01C03-00030 }
 */
#ifdef __linux__
#include <linux/completion.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/device.h>

#include <linux/hobot_diag.h>
#include <linux/hobot_diag_id.h>
#else
#include "hobot_diag.h"
#endif
#include "hb_idu_hardware.h"
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#include "hb_idu_reg_j6b.h"
#else
#include "hb_idu_reg_j6x.h"
#endif
#include "hb_ide_wrapper_drv.h"
#include "hb_idu_stl.h"
#include "hb_idu_hw.h"

#ifdef  IDU_PRINT_INFO
#undef IDU_PRINT_INFO
#endif
#define IDU_PRINT_INFO "IDU STL"

#define DRIVER_NAME "hobot-idu-stl"
#define IDU_STL_VERSTION "1.0.0"
#define IDU_FUSA_PASSWD 0x95f2d303
#define REG_WRITE_CHECK_TIME 3U
#define IDU_INT_WAIT_MS 100U
#ifdef CONFIG_IDU_STL_WRITECHECK
static int32_t g_reg_writecheck = 1;		//TODO: use debugfs control this flag
#else
static int32_t g_reg_writecheck = 0;
#endif

#define SET_FIELD_VALUE(regvalue, offset, length, value) ((uint32_t)((value) << (offset)) & (MASK((offset), (length)))) | \
							 ((regvalue) & (~MASK((offset), (length))))
#define IDU_STL_SET_FIELD(field, value, regvalue) (SET_FIELD_VALUE((regvalue), idu_fields[(field)].field_offset, \
							       idu_fields[(field)].field_length, (value)))

static struct idu_stl_priv_s g_idu_stl[IDU_DEV_NUM] = {0, };

static int32_t idu_fault_parse_cb(void *data, struct idu_error_desp_s *desp,
				struct fchm_info *fchm_err);
static int32_t idu_fault_clear_cb(void *data,
		 struct idu_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t idu_fault_inject_cb(void *data,
		 struct idu_error_desp_s *desp,
		 uint32_t err_source_id);
static int32_t ide_wrapper_ide_fault_parse_cb(void *data,
		 struct idu_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t ide_wrapper_ide_inject_cb(void *data,
		 struct idu_error_desp_s *desp,
		 uint32_t err_source_id);
static int32_t ide_wrapper_ide_fault_clear_cb(void *data,
		 struct idu_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t idu_hw_clear_fusa(int32_t port);
static int32_t idu_hw_enable_fusa(int32_t port);
static int32_t idu_hw_disable_fusa(int32_t port);

static const struct idu_error_source_s repeat_frame_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "frame_repeat_err",
			IDU_R_MISSIONINTMASK9,
			IDU_R_MISSIONINTSTATUSSET9,
			IDU_R_MISSIONINTSTATUS9,
			0x1, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s mission_int_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "reg_parity_err",
			IDU_R_MISSIONINTMASK0,
			IDU_R_MISSIONINTSTATUSSET0,
			IDU_R_MISSIONINTSTATUS0,
			0x1, EventId_IntMisinfoErr, 1),
};

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
static const struct idu_error_source_s yuv_conversion_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "yuv_conversion_dcls_err",
			IDU_R_MISSIONINTMASK3,
			IDU_R_MISSIONINTSTATUSSET3,
			IDU_R_MISSIONINTSTATUS3,
			0x4, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s yuv_dither_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "yuv_dither_dcls_err",
			IDU_R_MISSIONINTMASK3,
			IDU_R_MISSIONINTSTATUSSET3,
			IDU_R_MISSIONINTSTATUS3,
			0x8, EventId_IntMisinfoErr, 1),
};
#endif

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct idu_error_source_s conflict_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "conflict_error",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x2, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s test_pattern_compare_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "wr_pattern_compare_err",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x1, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(1, "rd6_pattern_compare_err",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x4, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(2, "rd5_pattern_compare_err",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x8, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(3, "rd4_pattern_compare_err",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x10, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(4, "rd3_pattern_compare_err",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x20, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(5, "rd2_pattern_compare_err",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x40, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(6, "rd1_pattern_compare_err",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x80, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s upscale_mission_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "upscale_mission_ecc",
			IDU_R_MISSIONINTMASK7,
			IDU_R_MISSIONINTSTATUSSET7,
			IDU_R_MISSIONINTSTATUS7,
			0x1, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(1, "upscale6_mission_crc",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x400, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(2, "upscale5_mission_crc",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x800, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(3, "upscale4_mission_crc",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x1000, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(4, "upscale3_mission_crc",
			IDU_R_MISSIONINTMASK8,
			IDU_R_MISSIONINTSTATUSSET8,
			IDU_R_MISSIONINTSTATUS8,
			0x2000, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s upscale_latent_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "upscale_latent_ecc",
			IDU_R_MISSIONINTMASK7,
			IDU_R_MISSIONINTSTATUSSET7,
			IDU_R_MISSIONINTSTATUS7,
			0x2, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s clut_mission_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "clut_mission_ecc",
			IDU_R_MISSIONINTMASK6,
			IDU_R_MISSIONINTSTATUSSET6,
			IDU_R_MISSIONINTSTATUS6,
			0x1, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s clut_latent_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "clut_latent_ecc",
			IDU_R_MISSIONINTMASK6,
			IDU_R_MISSIONINTSTATUSSET6,
			IDU_R_MISSIONINTSTATUS6,
			0x2, EventId_IntMisinfoErr, 1),
};
#endif
static const struct idu_error_source_s lbuf_compare_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "rd1_lbuf_compare_crc",
			IDU_R_MISSIONINTMASK5,
			IDU_R_MISSIONINTSTATUSSET5,
			IDU_R_MISSIONINTSTATUS5,
			0x20, EventId_IntMisinfoErr, 1),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(1, "rd2_lbuf_compare_crc",
			IDU_R_MISSIONINTMASK5,
			IDU_R_MISSIONINTSTATUSSET5,
			IDU_R_MISSIONINTSTATUS5,
			0x10, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(2, "rd3_lbuf_compare_crc",
			IDU_R_MISSIONINTMASK5,
			IDU_R_MISSIONINTSTATUSSET5,
			IDU_R_MISSIONINTSTATUS5,
			0x8, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(3, "rd4_lbuf_compare_crc",
			IDU_R_MISSIONINTMASK5,
			IDU_R_MISSIONINTSTATUSSET5,
			IDU_R_MISSIONINTSTATUS5,
			0x4, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(4, "rd5_lbuf_compare_crc",
			IDU_R_MISSIONINTMASK5,
			IDU_R_MISSIONINTSTATUSSET5,
			IDU_R_MISSIONINTSTATUS5,
			0x2, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(5, "rd6_lbuf_compare_crc",
			IDU_R_MISSIONINTMASK5,
			IDU_R_MISSIONINTSTATUSSET5,
			IDU_R_MISSIONINTSTATUS5,
			0x1, EventId_IntMisinfoErr, 1),
#endif
};

static const struct idu_error_source_s fifo_ctrl_dcls_source[] = {
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "wr_fifo_ctrl_dcls_rd",
			IDU_R_MISSIONINTMASK4,
			IDU_R_MISSIONINTSTATUSSET4,
			IDU_R_MISSIONINTSTATUS4,
			0x10, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(1, "wr_fifo_ctrl_dcls_wr",
			IDU_R_MISSIONINTMASK4,
			IDU_R_MISSIONINTSTATUSSET4,
			IDU_R_MISSIONINTSTATUS4,
			0x8, EventId_IntMisinfoErr, 1),
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(2, "rd_fifo_ctrl_dcls_wr",
			IDU_R_MISSIONINTMASK3,
			IDU_R_MISSIONINTSTATUSSET3,
			IDU_R_MISSIONINTSTATUS3,
			0x2, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(3, "rd_fifo_ctrl_dcls_rd",
			IDU_R_MISSIONINTMASK3,
			IDU_R_MISSIONINTSTATUSSET3,
			IDU_R_MISSIONINTSTATUS3,
			0x1, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s datapack_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "rd1_err_fusadcls_dma_dcls",
			IDU_R_MISSIONINTMASK2,
			IDU_R_MISSIONINTSTATUSSET2,
			IDU_R_MISSIONINTSTATUS2,
			0x40, EventId_IntMisinfoErr, 1),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(1, "rd2_err_fusadcls_dma_dcls",
			IDU_R_MISSIONINTMASK2,
			IDU_R_MISSIONINTSTATUSSET2,
			IDU_R_MISSIONINTSTATUS2,
			0x20, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(2, "rd3_err_fusadcls_dma_dcls",
			IDU_R_MISSIONINTMASK2,
			IDU_R_MISSIONINTSTATUSSET2,
			IDU_R_MISSIONINTSTATUS2,
			0x10, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(3, "rd4_err_fusadcls_dma_dcls",
			IDU_R_MISSIONINTMASK2,
			IDU_R_MISSIONINTSTATUSSET2,
			IDU_R_MISSIONINTSTATUS2,
			0x8, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(4, "rd5_err_fusadcls_dma_dcls",
			IDU_R_MISSIONINTMASK2,
			IDU_R_MISSIONINTSTATUSSET2,
			IDU_R_MISSIONINTSTATUS2,
			0x4, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(5, "rd6_err_fusadcls_dma_dcls",
			IDU_R_MISSIONINTMASK2,
			IDU_R_MISSIONINTSTATUSSET2,
			IDU_R_MISSIONINTSTATUS2,
			0x2, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(6, "wr_err_fusadcls_dma_dcls",
			IDU_R_MISSIONINTMASK2,
			IDU_R_MISSIONINTSTATUSSET2,
			IDU_R_MISSIONINTSTATUS2,
			0x1, EventId_IntMisinfoErr, 1),
#endif
};

static const struct idu_error_source_s time_source[] = {
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "upscale_size_err",
			IDU_R_MISSIONINTMASK9,
			IDU_R_MISSIONINTSTATUSSET9,
			IDU_R_MISSIONINTSTATUS9,
			0x2, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(1, "int_ap_upscale_data_stuck",
			IDU_R_MISSIONINTMASK9,
			IDU_R_MISSIONINTSTATUSSET9,
			IDU_R_MISSIONINTSTATUS9,
			0x4, EventId_IntMisinfoErr, 1),
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(2, "frame_time_err",
			IDU_R_MISSIONINTMASK9,
			IDU_R_MISSIONINTSTATUSSET9,
			IDU_R_MISSIONINTSTATUS9,
			0x8, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(3, "line_time_err",
			IDU_R_MISSIONINTMASK9,
			IDU_R_MISSIONINTSTATUSSET9,
			IDU_R_MISSIONINTSTATUS9,
			0x10, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(4, "int_ap_dpi_data_stuck",
			IDU_R_MISSIONINTMASK9,
			IDU_R_MISSIONINTSTATUSSET9,
			IDU_R_MISSIONINTSTATUS9,
			0x20, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s dma_compare_source[] = {
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "rd_sram_compare_err",
			IDU_R_MISSIONINTMASK1,
			IDU_R_MISSIONINTSTATUSSET1,
			IDU_R_MISSIONINTSTATUS1,
			0x2, EventId_IntMisinfoErr, 1),
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(1, "wrdma_compare_err",
			IDU_R_MISSIONINTMASK1,
			IDU_R_MISSIONINTSTATUSSET1,
			IDU_R_MISSIONINTSTATUS1,
			0x1, EventId_IntMisinfoErr, 0),
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(1, "wrdma_compare_err",
			IDU_R_MISSIONINTMASK1,
			IDU_R_MISSIONINTSTATUSSET1,
			IDU_R_MISSIONINTSTATUS1,
			0x1, EventId_IntMisinfoErr, 1),
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(2, "rd_dma2_compare_err",
			IDU_R_MISSIONINTMASK1,
			IDU_R_MISSIONINTSTATUSSET1,
			IDU_R_MISSIONINTSTATUS1,
			0x4, EventId_IntMisinfoErr, 1),
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(3, "rd_dma1_compare_err",
			IDU_R_MISSIONINTMASK1,
			IDU_R_MISSIONINTSTATUSSET1,
			IDU_R_MISSIONINTSTATUS1,
			0x8, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(4, "rd_dma0_compare_err",
			IDU_R_MISSIONINTMASK1,
			IDU_R_MISSIONINTSTATUSSET1,
			IDU_R_MISSIONINTSTATUS1,
			0x10, EventId_IntMisinfoErr, 1),
};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct idu_error_source_s mux_ctrl_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "rd4_mux_ctrl_dcls",
			IDU_R_MISSIONINTMASK4,
			IDU_R_MISSIONINTSTATUSSET4,
			IDU_R_MISSIONINTSTATUS4,
			0x1, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(1, "rd3_mux_ctrl_dcls",
			IDU_R_MISSIONINTMASK4,
			IDU_R_MISSIONINTSTATUSSET4,
			IDU_R_MISSIONINTSTATUS4,
			0x2, EventId_IntMisinfoErr, 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(2, "wr_mux_ctrl_dcls",
			IDU_R_MISSIONINTMASK4,
			IDU_R_MISSIONINTSTATUSSET4,
			IDU_R_MISSIONINTSTATUS4,
			0x4, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s tx0_dpi2ipi_ipi_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "dpi2ipi_ipi_parity",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			0x100, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s tx0_dpi2ipi_dpi_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "dpi2ipi_dpi_parity",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			0x80, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s tx0_rgb2yuv_dpi_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "rgb2yuv_dpi_parity",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			0x40, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s tx0_rgb2yuv_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "rgb2yuv_dcls",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			0x8, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s tx0_dpi2ipi_dpi_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "dpi2ipi_dpi_dcls",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			0x2, EventId_IntMisinfoErr, 1),
};
#endif
static const struct idu_error_source_s ide_reg_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "ide_reg_parity",
			IDE_R_MISSIONINTMASK0,
			IDE_R_MISSIONINTSTATUSSET0,
			IDE_R_MISSIONINTSTATUS0,
			0x1, EventId_IntMisinfoErr, 1),
};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct idu_error_source_s tx1_dpi2ipi_ipi_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "dpi2ipi_ipi_parity",
			IDE_R_MISSIONINTMASK2,
			IDE_R_MISSIONINTSTATUSSET2,
			IDE_R_MISSIONINTSTATUS2,
			0x100, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s tx1_dpi2ipi_dpi_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "dpi2ipi_dpi_parity",
			IDE_R_MISSIONINTMASK2,
			IDE_R_MISSIONINTSTATUSSET2,
			IDE_R_MISSIONINTSTATUS2,
			0x80, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s tx1_rgb2yuv_dpi_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "rgb2yuv_dpi_parity",
			IDE_R_MISSIONINTMASK2,
			IDE_R_MISSIONINTSTATUSSET2,
			IDE_R_MISSIONINTSTATUS2,
			0x40, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s tx1_rgb2yuv_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "rgb2yuv_dcls",
			IDE_R_MISSIONINTMASK2,
			IDE_R_MISSIONINTSTATUSSET2,
			IDE_R_MISSIONINTSTATUS2,
			0x8, EventId_IntMisinfoErr, 1),
};

static const struct idu_error_source_s tx1_dpi2ipi_dpi_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_SOURCE(0, "dpi2ipi_dpi_dcls",
			IDE_R_MISSIONINTMASK2,
			IDE_R_MISSIONINTSTATUSSET2,
			IDE_R_MISSIONINTSTATUS2,
			0x2, EventId_IntMisinfoErr, 1),
};
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct idu_error_desp_s idu0_error_table[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        IDU_ERR_DESP(REPEAT_FRAME, "idu0_repeat_frame_error",
		FCHM_NUM_IDU0_REPEATE_FRAME_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(repeat_frame_source), repeat_frame_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        IDU_ERR_DESP(YUV_CONVERSION_ERR, "idu0_yuv_conversion_error",
		FCHM_NUM_IDU0_FUSADCLS_YUV_CONVERSION_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(yuv_conversion_dcls_source), yuv_conversion_dcls_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(MISSION_INT, "idu0_mission_int_error",
		FCHM_NUM_IDU0_MISSION_INT,
		NCF_LEVEL,
		ARRAY_SIZE(mission_int_source), mission_int_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(CONFILICT_ERR, "idu0_conflict_error",
		FCHM_NUM_IDU0_CONFILICT_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(conflict_source), conflict_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(TEST_PATTERN_COMPARE_RESULT, "idu0_test_pattern_compare_error",
		FCHM_NUM_IDU0_TEST_PATTERN_COMPARE_RESULT,
		NCF_LEVEL,
		ARRAY_SIZE(test_pattern_compare_source), test_pattern_compare_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(UPSCALE_MISSION_ERR, "idu0_upscale_mission_error",
		FCHM_NUM_IDU0_UPSCALE_MISSION_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(upscale_mission_source), upscale_mission_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(UPSCALE_LATENT_ERR, "idu0_upscale_latent_error",
		FCHM_NUM_IDU0_UPSCALE_LATENT_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(upscale_latent_source), upscale_latent_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(CLUT_MISSION_ERR, "idu0_clut_mission_error",
		FCHM_NUM_IDU0_CLUT_MISSION_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(clut_mission_source), clut_mission_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(CLUT_LATENT_ERR, "idu0_clut_latent_error",
		FCHM_NUM_IDU0_CLUT_LATENT_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(clut_latent_source), clut_latent_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        IDU_ERR_DESP(YUV_DITHER_ERR, "idu0_yuv_dither_error",
		FCHM_NUM_IDU0_FUSADCLS_DITHER_YUV_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(yuv_dither_dcls_source), yuv_dither_dcls_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(LBUF_COMPARE_RESULT, "idu0_lbuf_compare_error",
		FCHM_NUM_IDU0_LBUF_COMPARE_RESULT,
		NCF_LEVEL,
		ARRAY_SIZE(lbuf_compare_source), lbuf_compare_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(FUSADCLS_FIFO_CTRL_ERR, "idu0_dcls_fifoctrl_error",
		FCHM_NUM_IDU0_FUSADCLS_FIFO_CTRL_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(fifo_ctrl_dcls_source), fifo_ctrl_dcls_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(FUSADCLS_DATAPACK_ERR, "idu0_dcls_datapack_error",
		FCHM_NUM_IDU0_FUSADCLS_DATAPACK_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(datapack_dcls_source), datapack_dcls_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(TIME_ERR, "idu0_time_error",
		FCHM_NUM_IDU0_TIME_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(time_source), time_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(DMA_COMPARE_RESULT, "idu0_dma_compare_error",
		FCHM_NUM_IDU0_DMA_COMPARE_RESULT,
		NCF_LEVEL,
		ARRAY_SIZE(dma_compare_source), dma_compare_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(DCLS_MUX_CTRL_ERR, "idu0_dcls_muxctrl_error",
		FCHM_NUM_IDU0_DCLS_MUX_CTRL_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(mux_ctrl_dcls_source), mux_ctrl_dcls_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(DPI2IPI_IPI_PARITY_ERR, "dpi2ipi0_ipi_parity_error",
		FCHM_NUM_MIPI_TX0_DPI2IPI_IPIPARITY_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx0_dpi2ipi_ipi_parity_source), tx0_dpi2ipi_ipi_parity_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(DPI2IPI_DPI_PARITY_ERR, "dpi2ipi0_dpi_parity_error",
		FCHM_NUM_MIPI_TX0_DPI2IPI_DPIPARITY_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx0_dpi2ipi_dpi_parity_source), tx0_dpi2ipi_dpi_parity_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(RGB2YUV_DPI_PARITY_ERR, "rgb2yuv0_dpi_parity_error",
		FCHM_NUM_MIPI_TX0_RGB2YUV_DPIPARITY_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx0_rgb2yuv_dpi_parity_source), tx0_rgb2yuv_dpi_parity_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(RGB2YUV_DCLS_ERR, "rgb2yuv0_dcls_parity_error",
		FCHM_NUM_MIPI_TX0_RGB2YUV_LOCKSTEP_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx0_rgb2yuv_dcls_source), tx0_rgb2yuv_dcls_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(DPI2IPI_DPI_DCLS_ERR, "dpi2ipi0_dpi_dcls_error",
		FCHM_NUM_MIPI_TX0_DPI_LOCKSTEP_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx0_dpi2ipi_dpi_dcls_source), tx0_dpi2ipi_dpi_dcls_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(IDE_REG_PARITY_ERR, "ide_reg_parity_error",
		FCHM_NUM_REG_MISSIN_INT,
		NCF_LEVEL,
		ARRAY_SIZE(ide_reg_parity_source), ide_reg_parity_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),
};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct idu_error_desp_s idu1_error_table[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        IDU_ERR_DESP(REPEAT_FRAME, "idu1_repeat_frame_error",
		FCHM_NUM_IDU1_REPEATE_FRAME_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(repeat_frame_source), repeat_frame_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(MISSION_INT, "idu1_mission_int_error",
		FCHM_NUM_IDU1_MISSION_INT,
		NCF_LEVEL,
		ARRAY_SIZE(mission_int_source), mission_int_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(CONFILICT_ERR, "idu1_conflict_error",
		FCHM_NUM_IDU1_CONFILICT_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(conflict_source), conflict_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(TEST_PATTERN_COMPARE_RESULT, "idu1_test_pattern_compare_error",
		FCHM_NUM_IDU1_TEST_PATTERN_COMPARE_RESULT,
		NCF_LEVEL,
		ARRAY_SIZE(test_pattern_compare_source), test_pattern_compare_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(UPSCALE_MISSION_ERR, "idu1_upscale_mission_error",
		FCHM_NUM_IDU1_UPSCALE_MISSION_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(upscale_mission_source), upscale_mission_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(UPSCALE_LATENT_ERR, "idu1_upscale_latent_error",
		FCHM_NUM_IDU1_UPSCALE_LATENT_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(upscale_latent_source), upscale_latent_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(CLUT_MISSION_ERR, "idu1_clut_mission_error",
		FCHM_NUM_IDU1_CLUT_MISSION_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(clut_mission_source), clut_mission_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(CLUT_LATENT_ERR, "idu1_clut_latent_error",
		FCHM_NUM_IDU1_CLUT_LATENT_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(clut_latent_source), clut_latent_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(LBUF_COMPARE_RESULT, "idu1_lbuf_compare_error",
		FCHM_NUM_IDU1_LBUF_COMPARE_RESULT,
		NCF_LEVEL,
		ARRAY_SIZE(lbuf_compare_source), lbuf_compare_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(FUSADCLS_FIFO_CTRL_ERR, "idu1_dcls_fifoctrl_error",
		FCHM_NUM_IDU1_FUSADCLS_FIFO_CTRL_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(fifo_ctrl_dcls_source), fifo_ctrl_dcls_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(FUSADCLS_DATAPACK_ERR, "idu1_dcls_datapack_error",
		FCHM_NUM_IDU1_FUSADCLS_DATAPACK_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(datapack_dcls_source), datapack_dcls_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(TIME_ERR, "idu1_time_error",
		FCHM_NUM_IDU1_TIME_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(time_source), time_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(DMA_COMPARE_RESULT, "idu1_dma_compare_error",
		FCHM_NUM_IDU1_DMA_COMPARE_RESULT,
		NCF_LEVEL,
		ARRAY_SIZE(dma_compare_source), dma_compare_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(DCLS_MUX_CTRL_ERR, "idu1_dcls_muxctrl_error",
		FCHM_NUM_IDU1_DCLS_MUX_CTRL_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(mux_ctrl_dcls_source), mux_ctrl_dcls_source,
		idu_fault_parse_cb, idu_fault_inject_cb,
		NULL, idu_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(DPI2IPI_IPI_PARITY_ERR, "dpi2ipi1_ipi_parity_error",
		FCHM_NUM_MIPI_TX1_DPI2IPI_IPIPARITY_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx1_dpi2ipi_ipi_parity_source), tx1_dpi2ipi_ipi_parity_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(DPI2IPI_DPI_PARITY_ERR, "dpi2ipi1_dpi_parity_error",
		FCHM_NUM_MIPI_TX1_DPI2IPI_DPIPARITY_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx1_dpi2ipi_dpi_parity_source), tx1_dpi2ipi_dpi_parity_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(RGB2YUV_DPI_PARITY_ERR, "rgb2yuv1_dpi_parity_error",
		FCHM_NUM_MIPI_TX1_RGB2YUV_DPIPARITY_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx1_rgb2yuv_dpi_parity_source), tx1_rgb2yuv_dpi_parity_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(RGB2YUV_DCLS_ERR, "rgb2yuv1_dcls_parity_error",
		FCHM_NUM_MIPI_TX1_RGB2YUV_LOCKSTEP_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx1_rgb2yuv_dcls_source), tx1_rgb2yuv_dcls_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_ERR_DESP(DPI2IPI_DPI_DCLS_ERR, "dpi2ipi1_dpi_dcls_error",
		FCHM_NUM_MIPI_TX1_DPI_LOCKSTEP_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx1_dpi2ipi_dpi_dcls_source), tx1_dpi2ipi_dpi_dcls_source,
		ide_wrapper_ide_fault_parse_cb, ide_wrapper_ide_inject_cb,
		NULL, ide_wrapper_ide_fault_clear_cb, NULL),

};
#endif
static uint32_t idu_stl_read_ide_reg(enum ide_reg_name r)
{
	uint32_t val = 0;
	const struct ide_reg_info_t *info = &ide_regs[r];
	volatile uint32_t *ptr_reg;
	void __iomem *reg_base = ide_get_ioreg_addr();

	if (reg_base == NULL) {
		IDU_ERR("[IDU STL]IDE base addr is NULL\n");
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		ptr_reg = (volatile uint32_t *)(reg_base + info->offset);
		val = readl(ptr_reg);
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		IDU_DBG("[IDU STL]read [%pK] [0x%x] = [0x%x]\n", reg_base, info->offset, val);
	}

	return val;
}

static void idu_stl_write_ide_reg(struct idu_stl_priv_s *stl, enum ide_reg_name r, uint32_t v)
{
	const struct ide_reg_info_t *info = &ide_regs[r];
	volatile uint32_t *ptr_reg;
	uint32_t readback_val = 0;
	struct fchm_info fchm_err = { 0 };
	uint32_t i = 0;
	uint64_t flags;
	void __iomem *reg_base = NULL;
	osal_raw_spinlock_t *ide_hw_lock = ide_get_hw_lock();

	osal_raw_spin_lock_irqsave(ide_hw_lock, &flags);
	reg_base = ide_get_ioreg_addr();
	if (reg_base == NULL) {
		IDU_ERR("[IDU STL]IDE base addr is NULL\n");
		osal_raw_spin_unlock_irqrestore(ide_hw_lock, &flags);
		return;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	ptr_reg = (volatile uint32_t *)(reg_base + info->offset);

	if (0 == g_reg_writecheck) {
		writel(v, ptr_reg);
		osal_raw_spin_unlock_irqrestore(ide_hw_lock, &flags);
	} else {
		for (i = 0; i < (uint32_t)REG_WRITE_CHECK_TIME; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			ptr_reg = (volatile uint32_t *)(reg_base + info->offset);
			writel(v, ptr_reg);
			readback_val = readl(ptr_reg);

			if (readback_val == v) {
				/* update reg value record */
				break;
			}
		}
		osal_raw_spin_unlock_irqrestore(ide_hw_lock, &flags);

		if (REG_WRITE_CHECK_TIME == i) {
			IDU_ERR("write-readback ckecking failed:[%pK] wish[0x%x] but[0x%x].\n",
			ptr_reg, v, readback_val);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			diag_send_event_hardware(stl->module_id, EventId_RBackErr, NCF_LEVEL, EventStaFail, &fchm_err);
		}
	}
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	IDU_DBG("[IDU STL]wirte ide [0x%x] vaule[%x]\n", info->offset, v);
}

static uint32_t  idu_stl_read_idu_reg(void* base, enum idu_reg_name reg)
{
	uint32_t regval = 0;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	regval = readl(base + idu_regs[reg].offset);
	IDU_DBG("[IDU STL]read [0x%x] vaule[%x]\n", idu_regs[reg].offset, regval);
	return regval;
}

static void  idu_stl_write_idu_reg(struct idu_stl_priv_s *stl, enum idu_reg_name reg, uint32_t data)
{
	struct fchm_info fchm_err = { 0 };
	uint32_t i = 0;
	uint32_t readback_val = 0;

	if (0 == g_reg_writecheck) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		writel(data, stl->iomem + idu_regs[reg].offset);
	} else {
		for (i = 0; i < (uint32_t)REG_WRITE_CHECK_TIME; i++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			writel(data, stl->iomem + idu_regs[reg].offset);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			readback_val = readl(stl->iomem + idu_regs[reg].offset);
			if (readback_val == data) {
				/* update reg value record */
				break;
			}
		}

		if (REG_WRITE_CHECK_TIME == i) {
			IDU_ERR("write-readback ckecking failed:[0x%x] wish[0x%x] but[0x%x].\n",
			idu_regs[reg].offset, data, readback_val);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			diag_send_event_hardware(stl->module_id, EventId_RBackErr, NCF_LEVEL, EventStaFail, &fchm_err);
		}
	}
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	IDU_DBG("[IDU STL]wirte [0x%x] vaule[%x]\n", idu_regs[reg].offset, data);
}

static void idu_stl_write_ide_fusa_mask(struct idu_stl_priv_s *stl, enum ide_reg_name r, uint32_t enable, uint32_t mask)
{
	const struct ide_reg_info_t *info = &ide_regs[r];
	volatile uint32_t *ptr_reg;
	uint32_t val = 0;
	void __iomem *reg_base = NULL;
	uint64_t flags;
	osal_raw_spinlock_t *ide_hw_lock = ide_get_hw_lock();

	reg_base = ide_get_ioreg_addr();
	if (reg_base == NULL) {
		IDU_ERR("[IDU STL]IDE base addr is NULL\n");
		return;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	ptr_reg = (volatile uint32_t *)(reg_base + info->offset);

	osal_raw_spin_lock_irqsave(ide_hw_lock, &flags);
	val = readl(ptr_reg);
	if (enable == 1U) {
		val &= (~mask);
	} else {
		val |= mask;
	}
	writel(val, ptr_reg);
	osal_raw_spin_unlock_irqrestore(ide_hw_lock, &flags);

	IDU_DBG("[IDU STL]wirte ide fusa mask [0x%x] mask[%x] val[%x]\n", info->offset, mask, val);
}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
__attribute__((unused)) static int32_t idu_stl_config_fusa(struct idu_stl_priv_s *stl)
{
	uint32_t value = 0;

	idu_stl_write_idu_reg(stl, IDU_R_FUSA_CTRL8, stl->fusa.pattern_frame);

	idu_stl_write_idu_reg(stl, IDU_R_DPI_MNR_THR, stl->fusa.dpi_data_mnr_thr);
	idu_stl_write_idu_reg(stl, IDU_R_DUPSCALE_MNR_THR, stl->fusa.upscale_data_mnr_thr);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	value = IDU_STL_SET_FIELD(IDU_R_MNR_CONTROL_F_FRAME_REPEATE_TIME, stl->fusa.frame_repeate_time, 0U);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	value = IDU_STL_SET_FIELD(IDU_R_MNR_CONTROL_F_TG_MNR_EN, (uint32_t)stl->fusa.tg_mnr_en, value);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	value = IDU_STL_SET_FIELD(IDU_R_MNR_CONTROL_F_UPSCALE_MNR_EN, (uint32_t)stl->fusa.upscale_mnr_en, value);
	idu_stl_write_idu_reg(stl, IDU_R_MNR_CONTROL, value);

	return 0;
}
#endif
static struct idu_error_desp_s *idu_get_error_desp(struct idu_stl_priv_s *stl, uint16_t code)
{
	struct idu_error_desp_s *desp = NULL;
	uint32_t i;

	if (IS_ERR_OR_NULL(stl)) {
		IDU_ERR("stl pointer is invalid\n");

		return NULL;
	}

	if (IS_ERR_OR_NULL(stl->err_info)) {
		IDU_ERR("stl err info is invalid\n");

		return NULL;
	}

	for (i = 0; i < stl->err_cnt; i++) {
		if (stl->err_info[i].code == code) {
			desp = &stl->err_info[i];
			break;
		}
	}

	return desp;
}

static int32_t idu_fault_parse_cb(void *data, struct idu_error_desp_s *desp,
				struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct idu_stl_priv_s *stl = (struct idu_stl_priv_s *)data;
	uint32_t i, is_fault = 0;
	uint32_t fault_status;
	const struct idu_error_source_s *src = NULL;
	int32_t ret = 0;

	for (i = 0; i < desp->src_cnt; i++){
		src = (const struct idu_error_source_s *)&desp->src_ptr[i];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		fault_status = idu_stl_read_idu_reg(stl->iomem, src->reg_status);
		if (((fault_status & src->mask) != 0U) && (src->enable != 0U)) {
			is_fault = 1;
			IDU_INFO("[%d]Find [%s] source[%s], fault status[0x%x]\n",
					 stl->port, desp->name, src->name, fault_status);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = diag_send_event_hardware(stl->module_id, src->event_id, desp->err_type, EventStaFail, fchm_err);
			if (ret) {
				IDU_ERR("[%d]Send %s error failed[%d]\n", stl->port, desp->name, ret);
			}
			//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
			if (osal_test_bit((uint32_t)IDU_INJECT_FAULT, &stl->fusa_status))
				osal_sema_up(&stl->fusa_sem);
		}
	}

	if (0U == is_fault) {
		IDU_ERR("[%d]No match error source, fchm_id=%d, err_code=%d\n",stl->port,
				fchm_err->fchm_id, fchm_err->fchm_err_code);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_IPStatusMismatchErr, NCF_LEVEL, EventStaFail, fchm_err);
		if (ret) {
			IDU_ERR("[%d]Send EventId_IPStatusMismatchErr failed[%d]\n", stl->port, ret);
		}
	}

	return 0;
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t idu_fault_clear_cb(void *data,
		 struct idu_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct idu_stl_priv_s *stl = (struct idu_stl_priv_s *)data;
	uint32_t i = 0;
	uint32_t fault_status;
	const struct idu_error_source_s *src = NULL;
	int32_t is_fault = 0, ret = 0;

	for (i = 0; i < desp->src_cnt; i++) {
		src = (const struct idu_error_source_s *)&desp->src_ptr[i];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		fault_status = idu_stl_read_idu_reg(stl->iomem, src->reg_status);
		if (0U == (fault_status & src->mask)) {
			continue;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		idu_stl_write_idu_reg(stl, src->reg_status, fault_status & src->mask);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		fault_status = idu_stl_read_idu_reg(stl->iomem, src->reg_status);
		if (((fault_status & src->mask) == 0U) && (src->enable != 0U)) {
			if (desp->is_selfcheck == 1U) {
				desp->is_selfcheck = 0;
				return 0;
			}
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = diag_send_event_hardware(stl->module_id, src->event_id, desp->err_type, EventStaSuccess, fchm_err);
			if (0 == ret) {
				//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
				//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
				IDU_DBG("[%d]Send %s clear success[%d]\n", stl->port, desp->name, ret);
			}
		} else {
			IDU_ERR("[%d]Clear %s fault status failed[%d]\n", stl->port, src->name, ret);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = diag_send_event_hardware(stl->module_id, EventId_ClearErr, NCF_LEVEL, EventStaFail, fchm_err);
			if (ret) {
				IDU_ERR("[%d]Send EventId_ClearErr failed[%d]\n", stl->port, ret);
			}
			is_fault = 1;
		}
	}

	if (is_fault)
		return -EFAULT;

	return 0;
}

static int32_t idu_fault_inject_cb(void *data,
		 struct idu_error_desp_s *desp,
		 uint32_t err_source_id)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct idu_stl_priv_s *stl = (struct idu_stl_priv_s *)data;
	const struct idu_error_source_s *src = NULL;

	if (err_source_id >= desp->src_cnt) {
		IDU_ERR("%s error only has %d source,but inject index %d\n",
		 		desp->name,
				desp->src_cnt,
				err_source_id);
		return -EINVAL;
	}

	src = &desp->src_ptr[err_source_id];

	if (src->enable == 0U) {
		IDU_WARN("%s error soucce[%s] is disable, don't inject\n", desp->name, src->name);
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	idu_stl_write_idu_reg(stl, src->reg_set, src->mask);

	return 0;
}

static int32_t ide_wrapper_ide_fault_parse_cb(void *data,
		 struct idu_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct idu_stl_priv_s *stl = (struct idu_stl_priv_s *)data;
	int32_t ret = 0;
	uint32_t fault_status;
	const struct idu_error_source_s *src = NULL;

	src = (const struct idu_error_source_s *)&desp->src_ptr[0];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	fault_status = idu_stl_read_ide_reg(src->reg_status);
	if (fault_status & src->mask) {
		IDU_INFO("[%d]Find [%s] source[%s], fault status[0x%x]\n",
					 stl->port, desp->name, src->name, fault_status);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, src->event_id, desp->err_type, EventStaFail, fchm_err);
		if (ret) {
			IDU_ERR("[%d]Send %s error failed[%d]\n", stl->port, desp->name, ret);
		}
		//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
		if (osal_test_bit((uint32_t)IDU_INJECT_FAULT, &stl->fusa_status))
			osal_sema_up(&stl->fusa_sem);
	} else {
		IDU_ERR("[%d]No match error source:[fchm_id=%d][err_code=%d][offset=0x%x][status=0x%x]\n",
				stl->port, fchm_err->fchm_id, fchm_err->fchm_err_code,
				src->reg_status, fault_status);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_IPStatusMismatchErr, NCF_LEVEL, EventStaFail, fchm_err);
		if (ret) {
			IDU_ERR("[%d]Send EventId_IPStatusMismatchErr failed[%d]\n", stl->port, ret);
		}
	}


	return 0;
}

static int32_t ide_wrapper_ide_inject_cb(void *data,
		 struct idu_error_desp_s *desp,
		 uint32_t err_source_id)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct idu_stl_priv_s *stl = (struct idu_stl_priv_s *)data;
	const struct idu_error_source_s *src = NULL;

	if (err_source_id >= desp->src_cnt) {
		IDU_ERR("[%d]%s error only has %d source,but inject index %d\n",
		 		stl->port,
				desp->name,
				desp->src_cnt,
				err_source_id);
		return -EINVAL;
	}

	src = &desp->src_ptr[err_source_id];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	idu_stl_write_ide_reg(stl, src->reg_set, src->mask);

	return 0;
}

static int32_t ide_wrapper_ide_fault_clear_cb(void *data,
		 struct idu_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct idu_stl_priv_s *stl = (struct idu_stl_priv_s *)data;
	int32_t ret = 0;
	uint32_t fault_status;
	const struct idu_error_source_s *src = NULL;

	src = (const struct idu_error_source_s *)&desp->src_ptr[0];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	idu_stl_write_ide_reg(stl, src->reg_status, src->mask);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	fault_status = idu_stl_read_ide_reg(src->reg_status);
	if (0U == (fault_status & src->mask)) {
		if (desp->is_selfcheck == 1U) {
			desp->is_selfcheck = 0;
			return 0;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, src->event_id, desp->err_type, EventStaSuccess, fchm_err);
		if (ret) {
			IDU_ERR("[%d]Send %s clear success[%d]\n", stl->port, desp->name, ret);
		}
	} else {
		IDU_ERR("[%d]Clear fault status failed[%d]\n",stl->port, ret);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_ClearErr, NCF_LEVEL, EventStaFail, fchm_err);
		if (ret) {
			IDU_ERR("[%d]Send EventId_ClearErr failed[%d]\n", stl->port, ret);
		}

		return -EFAULT;
	}

	return ret;
}

static int32_t hobot_idu_stl_callback(void *dev, struct diag_cb_info* cb_info)
{
	struct fchm_info fchm_err;
	struct idu_error_desp_s *desp;
	struct idu_stl_priv_s *stl;
	int32_t ret;

	if (dev == NULL || cb_info == NULL) {
		IDU_ERR("%s: parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct idu_stl_priv_s *)dev;
	memcpy(&fchm_err, &cb_info->fchm_err, sizeof(struct fchm_info));

	if (stl->module_id != cb_info->module_id) {
		IDU_ERR("[%d]diag info module_id[%d] not match, except[%d]\n",
		 		stl->port, cb_info->module_id, stl->module_id);
		return -EINVAL;
	}

	desp = idu_get_error_desp(stl, fchm_err.fchm_err_code);
	if (desp != NULL) {
		IDU_INFO("[%d]Find fusa error[%s], fchm_id=%d, err_code=%d\n", stl->port,
				desp->name, fchm_err.fchm_id, fchm_err.fchm_err_code);

		if(desp->fault_parse_cb != NULL)
			desp->fault_parse_cb(stl, desp, &fchm_err);

		if (desp->fault_clear_cb != NULL)
			desp->fault_clear_cb(stl, desp, &fchm_err);
	} else {
		IDU_ERR("[%d]No match error code, fchm_id=%d, err_code=%d\n",stl->port,
				fchm_err.fchm_id, fchm_err.fchm_err_code);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_CheckErr, NCF_LEVEL, EventStaFail, &fchm_err);
		if (ret) {
			IDU_ERR("[%d]Send EventId_CheckErr failed[%d]\n", stl->port, ret);
		}
	}

	return 0;
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_idu_stl_fault_injection(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	struct idu_stl_priv_s *stl;
	struct idu_error_desp_s *desp;

	if(dev == NULL || cb_info == NULL) {
		IDU_ERR("%s: parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct idu_stl_priv_s *)dev;
	desp = idu_get_error_desp(stl, cb_info->fchm_err.fchm_err_code);
	if (desp != NULL) {
		if(desp->fault_inject_cb != NULL) {
			osal_set_bit(IDU_INJECT_FAULT, &stl->fusa_status);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)idu_hw_clear_fusa(stl->port);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)idu_hw_enable_fusa(stl->port);
			ret = desp->fault_inject_cb(stl, desp, cb_info->err_source_id);
			if(ret) {
				IDU_ERR("[%d][%s]fault inject failed\n", stl->port, desp->name);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				ret = diag_send_event_hardware(stl->module_id, EventId_InjectErr, NCF_LEVEL, EventStaFail, &cb_info->fchm_err);
				if (ret) {
					IDU_ERR("[%d]Send EventId_InjectErr failed[%d]\n", stl->port, ret);
				}
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				(void)idu_hw_disable_fusa(stl->port);
				osal_clear_bit(IDU_INJECT_FAULT, &stl->fusa_status);
				return -EFAULT;
			}

			(void)osal_sema_down_timeout(&stl->fusa_sem, IDU_INT_WAIT_MS);

			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)idu_hw_disable_fusa(stl->port);
			osal_clear_bit(IDU_INJECT_FAULT, &stl->fusa_status);
		}
	} else {
		IDU_ERR("[%d]Unexpect error inject, fchm_id=%d, err_code=%d\n",stl->port,
				cb_info->fchm_err.fchm_id, cb_info->fchm_err.fchm_err_code);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_InjectErr, NCF_LEVEL, EventStaFail,
						&cb_info->fchm_err);
		if (ret) {
			IDU_ERR("[%d]Send EventId_InjectErr failed[%d]\n", stl->port, ret);
		}
		return -EINVAL;
	}
	IDU_INFO("Success inject idu%d err %d source %d\n", stl->port,
					 cb_info->fchm_err.fchm_err_code,
					 cb_info->err_source_id);

	return ret;
}

static int32_t hobot_idu_stl_selfcheck(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	struct idu_error_desp_s *err = NULL;
	struct idu_stl_priv_s *stl = NULL;
	uint32_t i;

	if(dev == NULL || cb_info == NULL) {
		IDU_ERR("%s: parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct idu_stl_priv_s *)dev;
	osal_set_bit(IDU_SELFCHECK, &stl->fusa_status);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)idu_hw_clear_fusa(stl->port);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)idu_hw_enable_fusa(stl->port);

	for (i = 0; i < stl->err_cnt; i++) {
		err = &stl->err_info[i];
		if (err->fault_inject_cb == NULL)
			continue;
		err->is_selfcheck = 1;
		ret = err->fault_inject_cb(stl, err, 0);
		if (ret != 0) {
			IDU_ERR("selfchek inject fault fail\n");
			return -EFAULT;
		}
		ret = osal_sema_down_timeout(&stl->fusa_sem, IDU_INT_WAIT_MS);
		if (ret < 0) {
			IDU_ERR("[P%d] %s selfcheck timeout\n", stl->port, err->name);
		}
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)idu_hw_disable_fusa(stl->port);
	osal_clear_bit(IDU_SELFCHECK, &stl->fusa_status);

	return ret;
}

static int32_t hobot_idu_stl_fault_clear(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret;
	struct idu_error_desp_s *desp;
	struct idu_stl_priv_s *stl;

	if(dev == NULL || cb_info == NULL) {
		IDU_ERR("%s: parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct idu_stl_priv_s *)dev;
	desp = idu_get_error_desp(stl, cb_info->fchm_err.fchm_err_code);
	if (desp != NULL) {
		if(desp->fault_clear_cb != NULL) {
			ret = desp->fault_clear_cb(stl, desp, &cb_info->fchm_err);
			if(ret) {
				IDU_ERR("[%d][%s]clear fault failed\n", stl->port, desp->name);
			}
		}
	} else {
		IDU_ERR("[%d]Unexpect error inject, fchm_id=%d, err_code=%d\n",stl->port,
				cb_info->fchm_err.fchm_id, cb_info->fchm_err.fchm_err_code);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_ClearErr, NCF_LEVEL, EventStaFail, &cb_info->fchm_err);
		if (ret) {
			IDU_ERR("[%d]Send EventId_ClearErr failed[%d]\n", stl->port, ret);
		}
	}

	if (osal_test_bit((uint32_t)IDU_SELFCHECK, &stl->fusa_status))
		osal_sema_up(&stl->fusa_sem);

	return 0;
}
#ifdef __QNX__
static int32_t hobot_idu_stl_mask_check(struct idu_stl_priv_s *stl)
{
	uint32_t i, j, val;
	struct idu_error_desp_s *err = NULL;
	const struct idu_error_source_s *src = NULL;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	osal_spin_lock(&stl->fusa_lock);
	if (osal_atomic_read(&stl->fusa_enable) != 0) {
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (i = 0U; i < IDE_REG_PARITY_ERR; i++) {
#else
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (i = 0U; i < DPI2IPI_IPI_PARITY_ERR; i++) {
#endif
			err = &stl->err_info[i];
			for (j = 0; j < err->src_cnt; j++) {
				src = &err->src_ptr[j];
				if (src->enable == 0U) {
					continue;
				}
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				val = idu_stl_read_idu_reg(stl->iomem, src->reg_mask);
				if (val & src->mask) {
					*(uint32_t*)&payload[0] = i;
					(void)diag_send_event_software_payload(stl->module_id,
						 (uint16_t)EventId_MaskRegErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, payload);
				}
			}

		}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
		for (i = (uint32_t)IDE_REG_PARITY_ERR; i < stl->err_cnt; i++) {
#else
		for (i = (uint32_t)DPI2IPI_IPI_PARITY_ERR; i < stl->err_cnt; i++) {
#endif
			err = &stl->err_info[i];
			for (j = 0; j < err->src_cnt; j++) {
				src = &err->src_ptr[j];
				if (src->enable == 0U) {
					continue;
				}
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				val = idu_stl_read_ide_reg(src->reg_mask);
				if (val & src->mask) {
					*(uint32_t*)&payload[0] = i;
					(void)diag_send_event_software_payload(stl->module_id,
						 (uint16_t)EventId_MaskRegErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, payload);
				}
			}
		}
	}

	osal_spin_unlock(&stl->fusa_lock);

	return 0;
}
#endif
static int32_t hobot_idu_stl_periodic_check(void *dev, struct diag_cb_info* cb_info)
{
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	uint32_t check_value = 0;
	struct idu_stl_priv_s *stl;

	if(dev == NULL) {
		IDU_ERR("%s: dev parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct idu_stl_priv_s *)dev;

	hb_ide_wrapper_reset_lock();
#ifdef __QNX__
	hobot_idu_stl_mask_check(stl);
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	check_value = idu_stl_read_idu_reg(stl->iomem, IDU_R_DE_REVISION);
	hb_ide_wrapper_reset_unlock();
	if (check_value != stl->de_revision) {
		IDU_ERR("[%d]IDU STL periodic check DE_REVISION failed except[%d] actual[%d]\n",stl->port,
				stl->de_revision, check_value);

		return -EFAULT;
	}


	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	IDU_DBG("[IDU%d] STL periodic check DE_REVISION[%d] success\n", stl->port, check_value);

	return 0;
}

static int32_t idu_hw_enable_fusa(int32_t port)
{
	uint32_t i, j, val;
	struct idu_error_desp_s *err = NULL;
	const struct idu_error_source_s *src = NULL;
	struct idu_stl_priv_s* stl = NULL;

	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_idu_stl[port];
#ifdef __QNX__
	osal_spin_lock(&stl->fusa_lock);
#endif
	if (osal_atomic_inc_return(&stl->fusa_enable) != 1) {
		IDU_DBG("idu%d fusa_enable ignore cnt=%d \n", port, osal_atomic_read(&stl->fusa_enable));
#ifdef __QNX__
		osal_spin_unlock(&stl->fusa_lock);
#endif
		return 0;
	}


	idu_stl_write_idu_reg(stl, IDU_R_PASSWORD, IDU_FUSA_PASSWD);
	idu_stl_write_ide_reg(stl, IDE_R_PASSWORD, IDE_PASSWORD);
	idu_stl_write_idu_reg(stl, IDU_R_FUSA_CTRL, 0x1);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i < IDE_REG_PARITY_ERR; i++) {
#else
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i < DPI2IPI_IPI_PARITY_ERR; i++) {
#endif
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			if (src->enable == 0U) {
				continue;
			}
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			val = idu_stl_read_idu_reg(stl->iomem, src->reg_mask);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			idu_stl_write_idu_reg(stl, src->reg_mask, val & (~src->mask));
		}

	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	for (i = (uint32_t)IDE_REG_PARITY_ERR; i < stl->err_cnt; i++) {
#else
	for (i = (uint32_t)DPI2IPI_IPI_PARITY_ERR; i < stl->err_cnt; i++) {
#endif
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			if (src->enable == 0U) {
				continue;
			}
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			idu_stl_write_ide_fusa_mask(stl, src->reg_mask, 1U, src->mask);
		}
	}
#ifdef __QNX__
	osal_spin_unlock(&stl->fusa_lock);
#endif
	return 0;
}

static int32_t idu_hw_disable_fusa(int32_t port)
{
	uint32_t i, j;
	struct idu_error_desp_s *err = NULL;
	const struct idu_error_source_s *src = NULL;

	struct idu_stl_priv_s* stl = NULL;

	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_idu_stl[port];
#ifdef __QNX__
	osal_spin_lock(&stl->fusa_lock);
#endif
	if (osal_atomic_dec_return(&stl->fusa_enable) != 0) {
		IDU_DBG("idu%d fusa_disable ignore cnt=%d \n", port, osal_atomic_read(&stl->fusa_enable));
#ifdef __QNX__
		osal_spin_unlock(&stl->fusa_lock);
#endif
		return 0;
	}


	idu_stl_write_idu_reg(stl, IDU_R_PASSWORD, IDU_FUSA_PASSWD);
	idu_stl_write_ide_reg(stl, IDE_R_PASSWORD, IDE_PASSWORD);
	idu_stl_write_idu_reg(stl, IDU_R_FUSA_CTRL, 0x0);
	idu_stl_write_idu_reg(stl, IDU_R_MISSIONINTMASK0, 0xffffffff);
	idu_stl_write_idu_reg(stl, IDU_R_MISSIONINTMASK1, 0xffffffff);
	idu_stl_write_idu_reg(stl, IDU_R_MISSIONINTMASK2, 0xffffffff);
	idu_stl_write_idu_reg(stl, IDU_R_MISSIONINTMASK3, 0xffffffff);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	idu_stl_write_idu_reg(stl, IDU_R_MISSIONINTMASK4, 0xffffffff);
#endif
	idu_stl_write_idu_reg(stl, IDU_R_MISSIONINTMASK5, 0xffffffff);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	idu_stl_write_idu_reg(stl, IDU_R_MISSIONINTMASK6, 0xffffffff);
	idu_stl_write_idu_reg(stl, IDU_R_MISSIONINTMASK7, 0xffffffff);
	idu_stl_write_idu_reg(stl, IDU_R_MISSIONINTMASK8, 0xffffffff);
#endif
	idu_stl_write_idu_reg(stl, IDU_R_MISSIONINTMASK9, 0xffffffff);

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	for (i = (uint32_t)IDE_REG_PARITY_ERR; i < stl->err_cnt; i++) {
#else
	for (i = (uint32_t)DPI2IPI_IPI_PARITY_ERR; i < stl->err_cnt; i++) {
#endif
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			idu_stl_write_ide_fusa_mask(stl, src->reg_mask, 0U, src->mask);
		}
	}
#ifdef __QNX__
	osal_spin_unlock(&stl->fusa_lock);
#endif
	idu_stl_write_idu_reg(stl, IDU_R_PASSWORD, 0);

	return 0;
}

static int32_t idu_hw_clear_fusa(int32_t port)
{
	struct idu_stl_priv_s* stl = NULL;
	uint32_t i, j;
	struct idu_error_desp_s *err = NULL;
	const struct idu_error_source_s *src = NULL;

	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_idu_stl[port];

	idu_stl_write_idu_reg(stl, IDU_R_PASSWORD, IDU_FUSA_PASSWD);
	idu_stl_write_ide_reg(stl, IDE_R_PASSWORD, IDE_PASSWORD);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i < IDE_REG_PARITY_ERR; i++) {
#else
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i < DPI2IPI_IPI_PARITY_ERR; i++) {
#endif
		err = &stl->err_info[i];
		for (j = 0U; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			idu_stl_write_idu_reg(stl, src->reg_status, src->mask);
		}
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	for (i = (uint32_t)IDE_REG_PARITY_ERR; i < stl->err_cnt; i++) {
#else
	for (i = (uint32_t)DPI2IPI_IPI_PARITY_ERR; i < stl->err_cnt; i++) {
#endif
		err = &stl->err_info[i];
		for (j = 0U; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			idu_stl_write_ide_reg(stl, src->reg_status, src->mask);
		}
	}

	return 0;
}

#ifdef __linux__
static void hobot_idu_indata_monitor_timer(struct timer_list *timer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	struct idu_stl_priv_s* stl = container_of(timer, struct idu_stl_priv_s, datamonitor);
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	if (stl->monitor_enable == 0U) {
		return;
	}
	if (osal_atomic_read(&stl->total_err_num) < 3) {
		osal_atomic_inc(&stl->total_err_num);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		payload[0] = stl->port;
		payload[1] = 1;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		diag_send_event_software_payload(stl->flow_module_id, EventId_DataErr, NCF_LEVEL, EventStaFail, payload);
	}
	stl->input_data_timeout = 1;
	if (stl->flow_stop == 0U)
		mod_timer(timer, jiffies + msecs_to_jiffies(stl->monitor_timeout));
}

static void hobot_idu_output_monitor_timer(struct timer_list *timer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	struct idu_stl_priv_s* stl = container_of(timer, struct idu_stl_priv_s, outmonitor);
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	if (stl->monitor_enable == 0U) {
		return;
	}
	if (osal_atomic_read(&stl->total_err_num) < 3) {
		osal_atomic_inc(&stl->total_err_num);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		payload[0] = stl->port;
		payload[2] = 1;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		diag_send_event_software_payload(stl->flow_module_id, EventId_DataErr, NCF_LEVEL, EventStaFail, payload);
	}
	stl->idu_output_err = 1;
	if (stl->flow_stop == 0U)
		mod_timer(timer, jiffies + msecs_to_jiffies(stl->monitor_timeout));
}

static int32_t hobot_idu_input_data_report(int32_t port, uint32_t plane_idx, uint64_t frame_state)
{
	struct idu_stl_priv_s* stl = NULL;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_idu_stl[port];
	if (stl->monitor_enable == 0U) {
		return 0;
	}

	osal_set_bit(plane_idx, &stl->input_state);
	if ((stl->input_state & frame_state) == frame_state) {
		if (stl->input_data_timeout > 0U) {
			stl->input_data_timeout = 0U;
			if (stl->idu_output_err == 0U) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				payload[0] = stl->port;
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				diag_send_event_software_payload(stl->flow_module_id, EventId_DataErr, NCF_LEVEL, EventStaSuccess, payload);
				osal_atomic_set(&stl->total_err_num, 0);
			}
		}
		mod_timer(&stl->datamonitor, jiffies + msecs_to_jiffies(stl->monitor_timeout));
		stl->input_state = 0;
	}

	return 0;
}

static int32_t hobot_idu_output_data_report(int32_t port)
{
	struct idu_stl_priv_s* stl = NULL;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_idu_stl[port];
	if (stl->monitor_enable == 0U) {
		return 0;
	}
	if (stl->idu_output_err > 0U) {
		stl->idu_output_err = 0U;
		if (stl->input_data_timeout == 0U) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			payload[0] = stl->port;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			diag_send_event_software_payload(stl->flow_module_id, EventId_DataErr, NCF_LEVEL, EventStaSuccess, payload);
			osal_atomic_set(&stl->total_err_num, 0);
		}
	}
	mod_timer(&stl->outmonitor, jiffies + msecs_to_jiffies(stl->monitor_timeout));

	return 0;
}

static int32_t hobot_idu_monitor_start(int32_t port, uint32_t enable, uint32_t timeout_ms)
{
	struct idu_stl_priv_s* stl = NULL;

	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_idu_stl[port];
	stl->monitor_timeout = timeout_ms;
	stl->monitor_enable = enable;
	stl->flow_stop = 0;
	if (enable) {
		stl->input_data_timeout = 1;
		stl->idu_output_err = 1;
	} else {
		stl->input_data_timeout = 0;
		stl->idu_output_err = 0;
	}

	return 0;
}

static int32_t hobot_idu_monitor_stop(int32_t port)
{
	struct idu_stl_priv_s* stl = NULL;
	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}
	stl = &g_idu_stl[port];
	stl->flow_stop = 1;

	return 0;
}

#endif

#ifdef __QNX__

static void hobot_idu_indata_monitor_timer(void* data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	struct idu_stl_priv_s* stl = (struct idu_stl_priv_s*) data;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	if (stl->monitor_enable == 0U) {
		return;
	}
	if (osal_atomic_read(&stl->total_err_num) < 3) {
		osal_atomic_inc(&stl->total_err_num);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		payload[0] = stl->port;
		payload[1] = 1;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		diag_send_event_software_payload(stl->flow_module_id, EventId_DataErr, NCF_LEVEL, EventStaFail, payload);
	}
	stl->input_data_timeout = 1;
	if (stl->flow_stop == 0U)
		osal_timer_restart(&stl->datamonitor, stl->monitor_timeout);
}

static void hobot_idu_output_monitor_timer(void* data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	struct idu_stl_priv_s* stl = (struct idu_stl_priv_s*) data;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	if (stl->monitor_enable == 0U) {
		return;
	}
	if (osal_atomic_read(&stl->total_err_num) < 3) {
		osal_atomic_inc(&stl->total_err_num);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		payload[0] = stl->port;
		payload[2] = 1;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		diag_send_event_software_payload(stl->flow_module_id, EventId_DataErr, NCF_LEVEL, EventStaFail, payload);
	}
	stl->idu_output_err = 1;
	if (stl->flow_stop == 0U)
		osal_timer_restart(&stl->outmonitor, stl->monitor_timeout);
}

static int32_t hobot_idu_input_data_report(int32_t port, uint32_t plane_idx, uint64_t frame_state)
{
	struct idu_stl_priv_s* stl = NULL;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_idu_stl[port];
	if (stl->monitor_enable == 0U) {
		return 0;
	}

	osal_set_bit(plane_idx, &stl->input_state);
	if ((stl->input_state & frame_state) == frame_state) {
		if (stl->input_data_timeout > 0U) {
			stl->input_data_timeout = 0U;
			if (stl->idu_output_err == 0U) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				payload[0] = stl->port;
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				diag_send_event_software_payload(stl->flow_module_id, EventId_DataErr, NCF_LEVEL, EventStaSuccess, payload);
				osal_atomic_set(&stl->total_err_num, 0);
			}
		}
		osal_timer_restart(&stl->datamonitor, stl->monitor_timeout);
		stl->input_state = 0;
	}

	return 0;
}

static int32_t hobot_idu_output_data_report(int32_t port)
{
	struct idu_stl_priv_s* stl = NULL;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_idu_stl[port];
	if (stl->monitor_enable == 0U) {
		return 0;
	}
	if (stl->idu_output_err > 0U) {
		stl->idu_output_err = 0U;
		if (stl->input_data_timeout == 0U) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			payload[0] = stl->port;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			diag_send_event_software_payload(stl->flow_module_id, EventId_DataErr, NCF_LEVEL, EventStaSuccess, payload);
			osal_atomic_set(&stl->total_err_num, 0);
		}
	}
	osal_timer_restart(&stl->outmonitor, stl->monitor_timeout);

	return 0;
}

static int32_t hobot_idu_monitor_start(int32_t port, uint32_t enable, uint32_t timeout_ms)
{
	struct idu_stl_priv_s* stl = NULL;

	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_idu_stl[port];
	stl->monitor_timeout = timeout_ms * 1000;
	stl->monitor_enable = enable;
	stl->flow_stop = 0;
	if (enable) {
		stl->input_data_timeout = 1;
		stl->idu_output_err = 1;
	} else {
		stl->input_data_timeout = 0;
		stl->idu_output_err = 0;
	}

	return 0;
}

static int32_t hobot_idu_monitor_stop(int32_t port)
{
	struct idu_stl_priv_s* stl = NULL;
	if (port < 0 || port >= (int32_t)IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}
	stl = &g_idu_stl[port];
	stl->flow_stop = 1;

	return 0;
}

#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct dc_hw_fusa_ops fusa_ops = {
	.fusa_clear = &idu_hw_clear_fusa,
	.fusa_start = &idu_hw_enable_fusa,
	.fusa_stop = &idu_hw_disable_fusa,
	.monitor_start = &hobot_idu_monitor_start,
	.monitor_stop = &hobot_idu_monitor_stop,
	.input_status_report = &hobot_idu_input_data_report,
	.output_status_report = &hobot_idu_output_data_report
};


static int32_t hobot_idu_stl_init(struct idu_stl_priv_s* stl, uint32_t port, void *iomem)
{
	struct diag_fusa_register *register_info = NULL;
	int32_t ret = 0;

	if (stl == NULL || iomem == NULL) {
		IDU_ERR("idu stl initialize error\n");
		return -EINVAL;
	}

	stl->iomem = iomem;
	stl->port = port;
	if (port == 0U) {
		stl->err_info = idu0_error_table;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		stl->err_cnt = sizeof(idu0_error_table)/sizeof(struct idu_error_desp_s);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		stl->module_id = ModuleId_Idu0;
		stl->flow_module_id = ModuleId_Display0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	} else if (port == 1U) {
		stl->err_info = idu1_error_table;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		stl->err_cnt = sizeof(idu1_error_table)/sizeof(struct idu_error_desp_s);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		stl->module_id = ModuleId_Idu1;
		stl->flow_module_id = ModuleId_Display1;
#endif
	} else {
		IDU_ERR("idu stl port error\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	register_info= (struct diag_fusa_register *)osal_kzalloc(sizeof(struct diag_fusa_register), OSAL_KMALLOC_KERNEL);
	if (IS_ERR(register_info) || register_info == NULL) {
		IDU_ERR("[%d]failed to alloc register info\n", port);
		return -EFAULT;
	}

	stl->de_revision = idu_stl_read_idu_reg(stl->iomem, IDU_R_DE_REVISION);
	osal_sema_init(&stl->fusa_sem, 0);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_atomic_set(&stl->fusa_enable, 0);
	osal_spin_init(&stl->fusa_lock);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	diag_set_stl_location(stl->module_id, KERNEL_SPACE_STL);

	register_info->module_id = stl->module_id;
	register_info->fusa_handler_cb = hobot_idu_stl_callback;
	register_info->inject_cb = hobot_idu_stl_fault_injection;
	register_info->selfcheck_cb = hobot_idu_stl_selfcheck;
	register_info->clear_cb = hobot_idu_stl_fault_clear;
	register_info->periodic_check_cb = hobot_idu_stl_periodic_check;
	register_info->data = (void *)stl;

	ret = diag_fusa_func_register(register_info);
	if (ret) {
		IDU_ERR("[%d]register stl fuc failed[%d]", port, ret);
		osal_kfree(register_info);
		return ret;
	}
	stl->register_info = register_info;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = dc_hw_fusa_register(stl->port, &fusa_ops);
	if (ret) {
		IDU_ERR("[P%d] Failed to register idu fusa ops (ret = %d)\n",
			 stl->port, ret);
		diag_fusa_func_unregister(stl->module_id);
	}
	osal_atomic_set(&stl->total_err_num, 0);
#ifdef __linux__
	timer_setup(&stl->datamonitor, hobot_idu_indata_monitor_timer, 0);
	timer_setup(&stl->outmonitor, hobot_idu_output_monitor_timer, 0);
#endif

#ifdef __QNX__
	osal_timer_init(&stl->datamonitor, (void *)hobot_idu_indata_monitor_timer, stl);
	osal_timer_init(&stl->outmonitor, (void *)hobot_idu_output_monitor_timer, stl);
#endif

	return ret;
}

static int32_t hobot_idu_stl_deinit(struct idu_stl_priv_s *stl)
{
	int32_t ret = 0;

	if (stl == NULL) {
		IDU_ERR("idu stl priv data is NULL\n");
		return -EINVAL;
	}
#ifdef __linux__
	del_timer(&stl->datamonitor);
	del_timer(&stl->outmonitor);
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)dc_hw_fusa_unregister(stl->port);
	ret = diag_fusa_func_unregister(stl->module_id);
	if (ret) {
		IDU_ERR("[%d]idu stl unregister failed[%d]\n", stl->port, ret);
	}

	if (stl->register_info != NULL) {
		osal_kfree(stl->register_info);
	}
	stl->register_info = NULL;

	return ret;
}
 //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int hobot_idu_stl_drv_init(void)
{
	struct dc_hw *hw = NULL;
	struct idu_stl_priv_s *stl = NULL;
	int32_t ret = 0;
	uint32_t i, j;

	for (i = 0; i < IDU_DEV_NUM; i++) {
		stl = &g_idu_stl[i];
		hw = dc_hw_get_hw_data(i);
		if (IS_ERR_OR_NULL(hw)) {
			IDU_ERR("[P%d]Failed to get idu dev priv data.\n", i);
			return -ENOMEM;
		}

		ret = hobot_idu_stl_init(stl, i, hw->reg_base);
		if (ret) {
			IDU_ERR("[P%d]Failed to init idu stl", i);
			for (j = 0; j < i; j++) {
				stl = &g_idu_stl[j];
				hobot_idu_stl_deinit(stl);
			}

			return ret;
		}
	}

	return 0;
}
#ifdef __linux__
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
module_init(hobot_idu_stl_drv_init);
#endif
 //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void __exit hobot_idu_stl_drv_exit(void)
{
	uint32_t i;
	int32_t ret = 0;
	struct idu_stl_priv_s *stl = NULL;

	for (i = 0; i < IDU_DEV_NUM; i ++) {
		stl = &g_idu_stl[i];
		ret = hobot_idu_stl_deinit(stl);
		if (ret) {
			IDU_ERR("[P%d]Failed to deinit idu stl", i);
		}
	}
}
#ifdef __linux__
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
module_exit(hobot_idu_stl_drv_exit);

MODULE_VERSION(IDU_STL_VERSTION);
MODULE_DESCRIPTION("Hobot IDU STL Driver");
MODULE_LICENSE("GPL v2");
#endif
