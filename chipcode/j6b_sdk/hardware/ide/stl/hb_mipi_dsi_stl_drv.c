/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file hb_mipi_dsi_stl_drv.c
 *
 * @NO{S12E01C05}
 * @ASIL{B}
 * @Requirement ID { SYSSW-SSR-S12E01C05-00025, SYSSW-SSR-S12E01C05-00031, SYSSW-SSR-S12E01C05-00033}
 */
#ifdef __linux__
#include <linux/platform_device.h>
#include <linux/completion.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/device.h>
#include <linux/of_device.h>
#include "linux/err.h"

#include <linux/hobot_diag.h>
#include <linux/hobot_diag_id.h>
#endif

#include "hb_mipi_dsi_stl.h"
#include "hb_mipi_dsi_host_ops.h"
#include "hb_mipi_dsi_host.h"

#include "mipi_dsi_host_reg.h"
#include "hb_ide_wrapper_hardware.h"

#ifdef MIPI_PRINT_INFO
#undef MIPI_PRINT_INFO
#endif
#define MIPI_PRINT_INFO "MIPI DSI STL"

#define DRIVER_NAME "hobot-mipi-dsi-stl"
#define REG_WRITE_CHECK_TIME 3U
#ifdef CONFIG_IDU_STL_WRITECHECK
static int32_t g_reg_writecheck = 1;		//TODO: use debugfs control this flag
#else
static int32_t g_reg_writecheck = 0;
#endif
#define IDE_MIPI_DSI_DIAG_INT_MASK			(0x800000)
#define MIPI_DSI_INT_WAIT_MS				(100)
#define IDE_MIPI_DSI_FUSA_CTRL_MASK			(0x800000U)
static struct mipi_dsi_stl_priv_s g_mipi_dsi_stl[MAX_MIPI_TX] = {0, };

static int32_t diag_int_fault_parse_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t diag_int_fault_selfcheck_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t diag_int_fault_inject_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct diag_cb_info* info);
static int32_t diag_int_fault_clear_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t tx_wrapper_dsi_fault_parse_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t tx_wrapper_dsi_selfcheck_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t tx_wrapper_dsi_inject_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct diag_cb_info* info);
static int32_t tx_wrapper_dsi_fault_clear_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t hobot_mipi_dsi_enable_fusa(int32_t port);
static int32_t hobot_mipi_dsi_disable_fusa(int32_t port);
static int32_t hobot_mipi_dsi_clear_fusa(int32_t port);

static struct mipi_dsi_error_item_s int_status0_items[] = {
	MIPI_DSI_ERR_I(0x1, EventId_IntMisinfoErr, "SoT_err"),
	MIPI_DSI_ERR_I(0x2, EventId_IntMisinfoErr, "SoT_sync_err"),
	MIPI_DSI_ERR_I(0x4, EventId_IntMisinfoErr, "EoT_sync_err"),
	MIPI_DSI_ERR_I(0x8, EventId_IntMisinfoErr, "escape_mode_entry_cmd_err"),
	MIPI_DSI_ERR_I(0x10, EventId_IntMisinfoErr, "lp_transmit_sync_err"),
	MIPI_DSI_ERR_I(0x20, EventId_IntMisinfoErr, "peri_timeout_err"),
	MIPI_DSI_ERR_I(0x40, EventId_IntMisinfoErr, "false_ctrl_err"),
	MIPI_DSI_ERR_I(0x100, EventId_IntMisinfoErr, "ecc_error"),
	MIPI_DSI_ERR_I(0x200, EventId_IntMisinfoErr, "eccmul_error"),
	MIPI_DSI_ERR_I(0x400, EventId_IntMisinfoErr, "long_pkt_checksum_err"),
	MIPI_DSI_ERR_I(0x800, EventId_IntMisinfoErr, "datatype_err"),
	MIPI_DSI_ERR_I(0x1000, EventId_IntMisinfoErr, "vcid_err"),
	MIPI_DSI_ERR_I(0x2000, EventId_IntMisinfoErr, "transmit_length_err"),
	MIPI_DSI_ERR_I(0x8000, EventId_IntMisinfoErr, "dsi_protocol_err"),
	MIPI_DSI_ERR_I(0x10000, EventId_IntMisinfoErr, "lane0_ErrEsc"),
	MIPI_DSI_ERR_I(0x20000, EventId_IntMisinfoErr, "lane0_ErrSyncEsc"),
	MIPI_DSI_ERR_I(0x40000, EventId_IntMisinfoErr, "lane0_ErrControl"),
	MIPI_DSI_ERR_I(0x80000, EventId_IntMisinfoErr, "lane0_ErrContrentionLP0"),
	MIPI_DSI_ERR_I(0x100000, EventId_IntMisinfoErr, "lane0_ErrContrentionLP1"),
};

static struct mipi_dsi_error_item_s int_status1_items[] = {
	MIPI_DSI_ERR_I(0x1, EventId_IntMisinfoErr, "hs_tx_timeout_err"),
	MIPI_DSI_ERR_I(0x2, EventId_IntMisinfoErr, "lp_rx_timeout_err"),
	MIPI_DSI_ERR_I(0x4, EventId_IntMisinfoErr, "received_pkt_ecc_err"),
	MIPI_DSI_ERR_I(0x8, EventId_IntMisinfoErr, "received_pkt_eccmul_err"),
	MIPI_DSI_ERR_I(0x10, EventId_IntMisinfoErr, "received_pkt_pld_crc_err"),
	MIPI_DSI_ERR_I(0x20, EventId_IntMisinfoErr, "pkt_size_err"),
	MIPI_DSI_ERR_I(0x40, EventId_IntMisinfoErr, "eot_pkt_trans_err"),
	MIPI_DSI_ERR_I(0x80, EventId_IntMisinfoErr, "dpi_pld_wr_err"),
	MIPI_DSI_ERR_I(0x100, EventId_IntMisinfoErr, "cmd_wr_err"),
	MIPI_DSI_ERR_I(0x200, EventId_IntMisinfoErr, "pld_wr_err"),
	MIPI_DSI_ERR_I(0x400, EventId_IntMisinfoErr, "pld_send_err"),
	MIPI_DSI_ERR_I(0x800, EventId_IntMisinfoErr, "pld_rd_err"),
	MIPI_DSI_ERR_I(0x1000, EventId_IntMisinfoErr, "pld_recv_err"),
	MIPI_DSI_ERR_I(0x80000, EventId_IntMisinfoErr, "dpi_buff_pld_under"),
};

static struct mipi_dsi_error_item_s int_status2_items[] = {
	MIPI_DSI_ERR_I(0x1, EventId_IntMisinfoErr, "apb_in_parity_err"),
	MIPI_DSI_ERR_I(0x2, EventId_IntMisinfoErr, "edpi_in_parity_err"),
	MIPI_DSI_ERR_I(0x4, EventId_IntMisinfoErr, "regbank_reg_parity_err"),
	MIPI_DSI_ERR_I(0x100, EventId_IntMisinfoErr, "to_hstx_err"),
	MIPI_DSI_ERR_I(0x200, EventId_IntMisinfoErr, "to_lprx_err"),
	MIPI_DSI_ERR_I(0x400, EventId_IntMisinfoErr, "to_hstxrdy_err"),
	MIPI_DSI_ERR_I(0x800, EventId_IntMisinfoErr, "to_lptxrdy_err"),
	MIPI_DSI_ERR_I(0x1000, EventId_IntMisinfoErr, "to_lptxtrig_err"),
	MIPI_DSI_ERR_I(0x2000, EventId_IntMisinfoErr, "to_lptxulps_err"),
	MIPI_DSI_ERR_I(0x4000, EventId_IntMisinfoErr, "to_bta_err"),
	MIPI_DSI_ERR_I(0x10000, EventId_IntMisinfoErr, "dpipixelmem_ecc_err"),
	MIPI_DSI_ERR_I(0x20000, EventId_IntMisinfoErr, "genericpldmem_ecc_err"),
	MIPI_DSI_ERR_I(0x40000, EventId_IntMisinfoErr, "genericreadmem_ecc_err"),
	MIPI_DSI_ERR_I(0x80000, EventId_IntMisinfoErr, "dpipixelmem_ecc_multpl_err"),
	MIPI_DSI_ERR_I(0x100000, EventId_IntMisinfoErr, "genericpldmem_ecc_multpl_err"),
	MIPI_DSI_ERR_I(0x200000, EventId_IntMisinfoErr, "genericreadmem_ecc_multpl_err"),
	MIPI_DSI_ERR_I(0x1000000, EventId_IntMisinfoErr, "bcm_pclk_ap_err"),
	MIPI_DSI_ERR_I(0x2000000, EventId_IntMisinfoErr, "bcm_lanebyteclk_ap_err"),
	MIPI_DSI_ERR_I(0x4000000, EventId_IntMisinfoErr, "bcm_dpiclk_ap_err"),
};

static struct mipi_dsi_error_item_s dpi_waddr_parity_items[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_I(BIT(21), EventId_IntMisinfoErr, "dpi_waddr_parity_err"),
};

static struct mipi_dsi_error_item_s dpi_raddr_parity_items[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_I(BIT(20), EventId_IntMisinfoErr, "dpi_raddr_parity_err"),
};

static struct mipi_dsi_error_item_s genread_waddr_parity_items[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_I(BIT(19), EventId_IntMisinfoErr, "genread_waddr_parity_err"),
};

static struct mipi_dsi_error_item_s genread_raddr_parity_items[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_I(BIT(18), EventId_IntMisinfoErr, "genread_raddr_parity_err"),
};

static struct mipi_dsi_error_item_s genpld_waddr_parity_items[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_I(BIT(17), EventId_IntMisinfoErr, "genpld_waddr_parity_err"),
};

static struct mipi_dsi_error_item_s genpld_raddr_parity_items[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_I(BIT(16), EventId_IntMisinfoErr, "genpld_raddr_parity_err"),
};

static struct mipi_dsi_error_item_s apb_out_parity_items[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_I(BIT(10), EventId_IntMisinfoErr, "apb_out_parity_err"),
};

static struct mipi_dsi_error_item_s edpi_out_parity_items[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_I(BIT(9), EventId_IntMisinfoErr, "edpi_out_parity_err"),
};

static struct mipi_dsi_error_source_s diag_interrupt_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "int_status0",	\
		 MIPI_DSI_HOST_R_INT_MSK0_AP,	\
		 MIPI_DSI_HOST_R_INT_FORCE0_AP, \
		 MIPI_DSI_HOST_R_INT_ST0_AP,	\
		 &int_status0_items, ARRAY_SIZE(int_status0_items), 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "int_status1",	\
		 MIPI_DSI_HOST_R_INT_MSK1_AP,	\
		 MIPI_DSI_HOST_R_INT_FORCE1_AP, \
		 MIPI_DSI_HOST_R_INT_ST1_AP,	\
		 &int_status1_items, ARRAY_SIZE(int_status1_items), 1),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "int_status2",	\
		 MIPI_DSI_HOST_R_INT_MSK2_AP,	\
		 MIPI_DSI_HOST_R_INT_FORCE2_AP, \
		 MIPI_DSI_HOST_R_INT_ST2_AP,	\
		 &int_status2_items, ARRAY_SIZE(int_status2_items), 1),
};

static struct mipi_dsi_error_source_s dsi0_dpi_waddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi0_dpi_waddr_parity",	\
		 IDE_R_MISSIONINTMASK1, \
		 IDE_R_MISSIONINTSTATUSSET1, \
		 IDE_R_MISSIONINTSTATUS1, \
		 &dpi_waddr_parity_items, ARRAY_SIZE(dpi_waddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi0_dpi_raddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi0_dpi_raddr_parity",	\
		 IDE_R_MISSIONINTMASK1, \
		 IDE_R_MISSIONINTSTATUSSET1, \
		 IDE_R_MISSIONINTSTATUS1, \
		 &dpi_raddr_parity_items, ARRAY_SIZE(dpi_raddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi0_genread_waddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi0_genread_waddr_parity",	\
		 IDE_R_MISSIONINTMASK1, \
		 IDE_R_MISSIONINTSTATUSSET1, \
		 IDE_R_MISSIONINTSTATUS1, \
		 &genread_waddr_parity_items, ARRAY_SIZE(genread_waddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi0_genread_raddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi0_genread_raddr_parity",	\
		 IDE_R_MISSIONINTMASK1, \
		 IDE_R_MISSIONINTSTATUSSET1, \
		 IDE_R_MISSIONINTSTATUS1, \
		 &genread_raddr_parity_items, ARRAY_SIZE(genread_raddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi0_genpld_waddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi0_genpld_waddr_parity",	\
		 IDE_R_MISSIONINTMASK1, \
		 IDE_R_MISSIONINTSTATUSSET1, \
		 IDE_R_MISSIONINTSTATUS1, \
		 &genpld_waddr_parity_items, ARRAY_SIZE(genpld_waddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi0_genpld_raddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi0_genpld_raddr_parity",	\
		 IDE_R_MISSIONINTMASK1, \
		 IDE_R_MISSIONINTSTATUSSET1, \
		 IDE_R_MISSIONINTSTATUS1, \
		 &genpld_raddr_parity_items, ARRAY_SIZE(genpld_raddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi0_apb_out_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi0_apb_out_parity",	\
		 IDE_R_MISSIONINTMASK1, \
		 IDE_R_MISSIONINTSTATUSSET1, \
		 IDE_R_MISSIONINTSTATUS1, \
		 &apb_out_parity_items, ARRAY_SIZE(apb_out_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi0_edpi_out_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi0_edpi_out_parity",	\
		 IDE_R_MISSIONINTMASK1, \
		 IDE_R_MISSIONINTSTATUSSET1, \
		 IDE_R_MISSIONINTSTATUS1, \
		 &edpi_out_parity_items, ARRAY_SIZE(edpi_out_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi1_dpi_waddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi1_dpi_waddr_parity",	\
		 IDE_R_MISSIONINTMASK2, \
		 IDE_R_MISSIONINTSTATUSSET2, \
		 IDE_R_MISSIONINTSTATUS2, \
		 &dpi_waddr_parity_items, ARRAY_SIZE(dpi_waddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi1_dpi_raddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi1_dpi_raddr_parity",	\
		 IDE_R_MISSIONINTMASK2, \
		 IDE_R_MISSIONINTSTATUSSET2, \
		 IDE_R_MISSIONINTSTATUS2, \
		 &dpi_raddr_parity_items, ARRAY_SIZE(dpi_raddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi1_genread_waddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi1_genread_waddr_parity",	\
		 IDE_R_MISSIONINTMASK2, \
		 IDE_R_MISSIONINTSTATUSSET2, \
		 IDE_R_MISSIONINTSTATUS2, \
		 &genread_waddr_parity_items, ARRAY_SIZE(genread_waddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi1_genread_raddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi1_genread_raddr_parity",	\
		 IDE_R_MISSIONINTMASK2, \
		 IDE_R_MISSIONINTSTATUSSET2, \
		 IDE_R_MISSIONINTSTATUS2, \
		 &genread_raddr_parity_items, ARRAY_SIZE(genread_raddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi1_genpld_waddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi1_genpld_waddr_parity",	\
		 IDE_R_MISSIONINTMASK2, \
		 IDE_R_MISSIONINTSTATUSSET2, \
		 IDE_R_MISSIONINTSTATUS2, \
		 &genpld_waddr_parity_items, ARRAY_SIZE(genpld_waddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi1_genpld_raddr_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi1_genpld_raddr_parity",	\
		 IDE_R_MISSIONINTMASK2, \
		 IDE_R_MISSIONINTSTATUSSET2, \
		 IDE_R_MISSIONINTSTATUS2, \
		 &genpld_raddr_parity_items, ARRAY_SIZE(genpld_raddr_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi1_apb_out_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi1_apb_out_parity",	\
		 IDE_R_MISSIONINTMASK2, \
		 IDE_R_MISSIONINTSTATUSSET2, \
		 IDE_R_MISSIONINTSTATUS2, \
		 &apb_out_parity_items, ARRAY_SIZE(apb_out_parity_items), 1),
};

static struct mipi_dsi_error_source_s dsi1_edpi_out_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_SOURCE(0, "mipi_dsi1_edpi_out_parity",	\
		 IDE_R_MISSIONINTMASK2, \
		 IDE_R_MISSIONINTSTATUSSET2, \
		 IDE_R_MISSIONINTSTATUS2, \
		 &edpi_out_parity_items, ARRAY_SIZE(edpi_out_parity_items), 1),
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct mipi_dsi_error_desp_s mipi_dsi0_error_table[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_DIAG_INTERRUPT, \
			"mipi_dsi_host0_diag_interrupt", \
			MIPI_DSI_HOST0_DIAG_INTERRUPT, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_interrupt_source), diag_interrupt_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_selfcheck_cb, \
			diag_int_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_DPIWADDRPARITY, \
			"mipi_dsi_host0_dpi_waddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST0_REG_DPIWADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi0_dpi_waddr_parity_source), dsi0_dpi_waddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_DPIRADDRPARITY, \
			"mipi_dsi_host0_dpi_raddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST0_REG_DPIRADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi0_dpi_raddr_parity_source), dsi0_dpi_raddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_GENREADWADDRPARITY, \
			"mipi_dsi_host0_genread_waddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST0_REG_GENREADWADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi0_genread_waddr_parity_source), dsi0_genread_waddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_GENREADRADDRPARITY, \
			"mipi_dsi_host0_genread_raddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST0_REG_GENREADRADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi0_genread_raddr_parity_source), dsi0_genread_raddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_GENPLDWADDRPARITY, \
			"mipi_dsi_host0_genpld_waddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST0_REG_GENPLDWADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi0_genpld_waddr_parity_source), dsi0_genpld_waddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_GENPLDRADDRPARITY, \
			"mipi_dsi_host0_genpld_raddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST0_REG_GENPLDRADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi0_genpld_raddr_parity_source), dsi0_genpld_raddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_DSI_APB_OUT_PARITY, \
			"mipi_dsi_host0_apb_out_parity", \
			FCHM_NUM_MIPI_DSI_HOST0_REG_DSI_APB_OUT_PARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi0_apb_out_parity_source), dsi0_apb_out_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_EDPI_OUT_PARITY, \
			"mipi_dsi_host0_edpi_out_parity", \
			FCHM_NUM_MIPI_DSI_HOST0_REG_EDPI_OUT_PARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi0_edpi_out_parity_source), dsi0_edpi_out_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct mipi_dsi_error_desp_s mipi_dsi1_error_table[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_DIAG_INTERRUPT, \
			"mipi_dsi_host1_diag_interrupt", \
			MIPI_DSI_HOST1_DIAG_INTERRUPT, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_interrupt_source), diag_interrupt_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_selfcheck_cb, \
			diag_int_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_DPIWADDRPARITY, \
			"mipi_dsi_host1_dpi_waddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST1_REG_DPIWADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi1_dpi_waddr_parity_source), dsi1_dpi_waddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_DPIRADDRPARITY, \
			"mipi_dsi_host1_dpi_raddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST1_REG_DPIRADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi1_dpi_raddr_parity_source), dsi1_dpi_raddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_GENREADWADDRPARITY, \
			"mipi_dsi_host1_genread_waddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST1_REG_GENREADWADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi1_genread_waddr_parity_source), dsi1_genread_waddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_GENREADRADDRPARITY, \
			"mipi_dsi_host1_genread_raddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST1_REG_GENREADRADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi1_genread_raddr_parity_source), dsi1_genread_raddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_GENPLDWADDRPARITY, \
			"mipi_dsi_host1_genpld_waddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST1_REG_GENPLDWADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi1_genpld_waddr_parity_source), dsi1_genpld_waddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_GENPLDRADDRPARITY, \
			"mipi_dsi_host1_genpld_raddr_parity", \
			FCHM_NUM_MIPI_DSI_HOST1_REG_GENPLDRADDRPARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi1_genpld_raddr_parity_source), dsi1_genpld_raddr_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_DSI_APB_OUT_PARITY, \
			"mipi_dsi_host1_apb_out_parity", \
			FCHM_NUM_MIPI_DSI_HOST1_REG_DSI_APB_OUT_PARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi1_apb_out_parity_source), dsi1_apb_out_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_DSI_ERR_D(DSI_REG_EDPI_OUT_PARITY, \
			"mipi_dsi_host1_edpi_out_parity", \
			FCHM_NUM_MIPI_DSI_HOST1_REG_EDPI_OUT_PARITY, \
			NCF_LEVEL, \
			ARRAY_SIZE(dsi1_edpi_out_parity_source), dsi1_edpi_out_parity_source, \
			tx_wrapper_dsi_fault_parse_cb, \
			tx_wrapper_dsi_inject_cb, \
			tx_wrapper_dsi_selfcheck_cb, \
			tx_wrapper_dsi_fault_clear_cb, \
			NULL),
};

static uint32_t mipi_dsi_stl_read_dsi_reg(void *regbase, enum mipi_dsi_host_reg_name reg)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	return mipi_read_reg(regbase, mipi_dsi_host_regs[reg].offset);
}

static void mipi_dsi_stl_write_dsi_reg(struct mipi_dsi_stl_priv_s *stl, enum mipi_dsi_host_reg_name reg, uint32_t value)
{
	uint32_t readback_val = 0;
	struct fchm_info fchm_err = { 0 };
	uint32_t i = 0;

	if (0 == g_reg_writecheck) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		mipi_write_reg(stl->iomem, mipi_dsi_host_regs[reg].offset, value);
	} else {
		for (i = 0; i < (uint32_t)REG_WRITE_CHECK_TIME; i++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			mipi_write_reg(stl->iomem, mipi_dsi_host_regs[reg].offset, value);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			readback_val = mipi_read_reg(stl->iomem, mipi_dsi_host_regs[reg].offset);

			if (readback_val == value) {
				/* update reg value record */
				break;
			}
		}

		if (REG_WRITE_CHECK_TIME == i) {
			MIPI_ERR("write-readback ckecking failed:[0x%x] wish[0x%x] but[0x%x].\n",
			mipi_dsi_host_regs[reg].offset, value, readback_val);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			diag_send_event_hardware(stl->module_id, EventId_RBackErr, NCF_LEVEL, EventStaFail, &fchm_err);
		}
	}

	MIPI_DBG("write [0x%x] [0x%x]\n", mipi_dsi_host_regs[reg].offset, value);
}

static uint32_t  mipi_dsi_stl_read_ide_reg(enum ide_reg_name r)
{
	uint32_t val = 0;
	const struct ide_reg_info_t *info = &ide_regs[r];
	volatile uint32_t *ptr_reg;
	void __iomem *reg_base = ide_get_ioreg_addr();
	if (reg_base == NULL) {
		MIPI_ERR("[MIPIDSI STL]IDE base addr is NULL\n");
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		ptr_reg = (volatile uint32_t *)(reg_base + info->offset);
		val = readl(ptr_reg);
	}

	return val;
}

static void mipi_dsi_stl_write_ide_reg(struct mipi_dsi_stl_priv_s *stl, enum ide_reg_name r, uint32_t v)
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
		MIPI_ERR("[MIPIDSI STL]IDE base addr is NULL\n");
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
			MIPI_ERR("write-readback ckecking failed:[%pK] wish[0x%x] but[0x%x].\n",
			ptr_reg, v, readback_val);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			diag_send_event_hardware(stl->module_id, EventId_RBackErr, NCF_LEVEL, EventStaFail, &fchm_err);
		}
	}
}

__attribute__((unused)) static uint32_t mipi_dsi_stl_read_ide_field(enum ide_field_name f)
{
	uint32_t *ptr_reg;
	uint32_t val = 0;
	uint64_t flags;
	const struct ide_reg_field_info_t *info = &ide_fields[f];
	void __iomem *reg_base = NULL;
	osal_raw_spinlock_t *ide_hw_lock = ide_get_hw_lock();

	osal_raw_spin_lock_irqsave(ide_hw_lock, &flags);
	reg_base = ide_get_ioreg_addr();
	if (reg_base == NULL) {
		MIPI_ERR("[MIPIDSI STL]IDE base addr is NULL\n");
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
		ptr_reg = (uint32_t *)(reg_base + info->reg);
		val = readl(ptr_reg);
		val = ide_get_field_val(val, f);
	}
	osal_raw_spin_unlock_irqrestore(ide_hw_lock, &flags);

	return val;
}

__attribute__((unused)) static void mipi_dsi_stl_write_ide_field(enum ide_field_name f, uint32_t v)
{
	const struct ide_reg_field_info_t *info = &ide_fields[f];
	uint32_t *ptr_reg;
	uint32_t val = 0;
	uint64_t flags;
	void __iomem *reg_base = NULL;
	osal_raw_spinlock_t *ide_hw_lock = ide_get_hw_lock();

	osal_raw_spin_lock_irqsave(ide_hw_lock, &flags);

	reg_base = ide_get_ioreg_addr();
	if (reg_base == NULL) {
		MIPI_ERR("[MIPIDSI STL]IDE base addr is NULL\n");
		osal_raw_spin_unlock_irqrestore(ide_hw_lock, &flags);
		return;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	ptr_reg = (uint32_t *)(reg_base + info->reg);
	val = readl(ptr_reg);
	switch (info->attr) {
	case ATTR_RO:
	case ATTR_RC:
		break;
	default:
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		val = (val & ~(ide_field_mask(f))) |
		      ((v << info->offset) & (uint32_t)ide_field_mask(f));
		writel(val, ptr_reg);
	}

	osal_raw_spin_unlock_irqrestore(ide_hw_lock, &flags);
}

static void mipi_dsi_stl_write_ide_fusa_mask(struct mipi_dsi_stl_priv_s *stl, enum ide_reg_name r, uint32_t enable, uint32_t mask)
{
	const struct ide_reg_info_t *info = &ide_regs[r];
	volatile uint32_t *ptr_reg;
	uint32_t val = 0;
	void __iomem *reg_base = NULL;
	uint64_t flags;
	osal_raw_spinlock_t *ide_hw_lock = ide_get_hw_lock();

	reg_base = ide_get_ioreg_addr();
	if (reg_base == NULL) {
		MIPI_ERR("[MIPI DSI STL]IDE base addr is NULL\n");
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

	MIPI_DBG("[MIPI DSI STL]wirte ide fusa mask [0x%x] mask[%x] val[%x]\n", info->offset, mask, val);
}

static struct mipi_dsi_error_desp_s *mipi_dsi_get_error_desp(struct mipi_dsi_stl_priv_s *stl, uint16_t code)
{
	struct mipi_dsi_error_desp_s *desp = NULL;
	uint32_t i;

	if (IS_ERR_OR_NULL(stl)) {
		MIPI_ERR("stl pointer is invalid\n");

		return NULL;
	}

	if (IS_ERR_OR_NULL(stl->err_info)) {
		MIPI_ERR("stl err info is invalid\n");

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

static void mipi_dsi_err_source_parse(uint32_t err_source, uint32_t *src_id, uint32_t *item_id)
{
	*src_id = err_source / 100U;
	*item_id = err_source % 100U;
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t diag_int_fault_parse_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_stl_priv_s *stl = (struct mipi_dsi_stl_priv_s *)data;
	void *regbase = NULL;
	uint32_t i, j, is_fault = 0;
	uint32_t fault_status;
	struct mipi_dsi_error_source_s *src;
	struct mipi_dsi_error_item_s *item;
	int32_t ret = 0;

	regbase = stl->iomem;

	for (i = 0; i < desp->src_cnt; i++) {
		src = (struct mipi_dsi_error_source_s *)&desp->src_ptr[i];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		fault_status = mipi_dsi_stl_read_dsi_reg(regbase, src->reg_status);
		for (j = 0; j < src->item_cnt; j++) {
			item = &src->items[j];
			if (fault_status & item->mask) {
				is_fault = 1;
				MIPI_INFO("[%d]Find [%s] source[%s] item[%s], fault status[0x%x]\n",
						stl->port, desp->name, src->name, item->name, fault_status);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				ret = diag_send_event_hardware(stl->module_id, item->event_id, desp->err_type, EventStaFail, fchm_err);
				if (ret) {
					MIPI_ERR("[%d]Send %s error failed[%d]\n", stl->port, desp->name, ret);
				}
				//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
				if (osal_test_bit((uint32_t)MIPI_DSI_INJECT_FAULT, &stl->fusa_status))
					osal_sema_up(&stl->fusa_sem);
			}
		}
	}

	if (0U == is_fault) {
		MIPI_ERR("[%d]No match error source, fchm_id=%d, err_code=%d\n",stl->port,
				fchm_err->fchm_id, fchm_err->fchm_err_code);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_IPStatusMismatchErr, NCF_LEVEL, EventStaFail, fchm_err);
		if (ret) {
			MIPI_ERR("[%d]Send EventId_IPStatusMismatchErr failed[%d]\n", stl->port, ret);
		}
	}

	return 0;
}

static int32_t tx_wrapper_dsi_fault_parse_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_stl_priv_s *stl = (struct mipi_dsi_stl_priv_s *)data;
	int32_t ret = 0;
	uint32_t fault_status;
	struct mipi_dsi_error_source_s *src;
	struct mipi_dsi_error_item_s *item;

	src = (struct mipi_dsi_error_source_s *)&desp->src_ptr[0];
	item = &src->items[0];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	fault_status = mipi_dsi_stl_read_ide_reg(src->reg_status);
	if (fault_status & item->mask) {
		MIPI_INFO("[%d]Find [%s] source[%s] item[%s], fault status[0x%x]\n",
						stl->port, desp->name, src->name, item->name, fault_status);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, item->event_id, desp->err_type, EventStaFail, fchm_err);
		if (ret)
			MIPI_ERR("[%d]Send %s error failed[%d]\n", stl->port, desp->name, ret);
		//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
		if (osal_test_bit((uint32_t)MIPI_DSI_INJECT_FAULT, &stl->fusa_status))
			osal_sema_up(&stl->fusa_sem);

	} else {
		MIPI_ERR("[%d]No match error source:[fchm_id=%d][err_code=%d][offset=0x%x][status=0x%x]\n",
				stl->port, fchm_err->fchm_id, fchm_err->fchm_err_code,
				src->reg_status, fault_status);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_IPStatusMismatchErr, NCF_LEVEL, EventStaFail, fchm_err);
		if (ret) {
			MIPI_ERR("[%d]Send EventId_IPStatusMismatchErr failed[%d]\n", stl->port, ret);
		}
	}


	return 0;
}

static int32_t tx_wrapper_dsi_selfcheck_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_stl_priv_s *stl = (struct mipi_dsi_stl_priv_s *)data;
	int32_t ret = 0;

	stl->is_selfcheck = 0;

	return ret;
}

static int32_t tx_wrapper_dsi_inject_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct diag_cb_info* info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_stl_priv_s *stl = (struct mipi_dsi_stl_priv_s *)data;
	const struct mipi_dsi_error_source_s *src;
	struct mipi_dsi_error_item_s *item;
	uint32_t src_id = 0, item_id = 0;

	mipi_dsi_err_source_parse(info->err_source_id, &src_id, &item_id);

	if (src_id >= desp->src_cnt) {
		MIPI_ERR("%s error only has %d source,but inject index %d\n",
		 		desp->name,
				desp->src_cnt,
				info->err_source_id);
		return -EINVAL;
	}

	src = &desp->src_ptr[src_id];

	if (item_id >= src->item_cnt) {
		MIPI_ERR("%s source only has %d item,but inject index %d\n",
		 		src->name,
				src->item_cnt,
				item_id);
		return -EINVAL;
	}
	item = &src->items[item_id];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dsi_stl_write_ide_reg(stl, src->reg_set, item->mask);

	return 0;
}

static int32_t tx_wrapper_dsi_fault_clear_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_stl_priv_s *stl = (struct mipi_dsi_stl_priv_s *)data;
	int32_t ret = 0;
	uint32_t fault_status;
	struct mipi_dsi_error_source_s *src;
	struct mipi_dsi_error_item_s *item;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	src = (struct mipi_dsi_error_source_s *)&desp->src_ptr[0];
	item = &src->items[0];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dsi_stl_write_ide_reg(stl, src->reg_status, item->mask);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	fault_status = mipi_dsi_stl_read_ide_reg(src->reg_status);
	if (0U == (fault_status & item->mask)) {
		if (desp->inject_selfcheck == 1U) {
			desp->inject_selfcheck = 0;
			return 0;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, item->event_id, desp->err_type, EventStaSuccess, fchm_err);
		if (ret) {
			MIPI_ERR("[%d]Send %s clear success[%d]\n", stl->port, desp->name, ret);
		}
	} else {
		MIPI_ERR("[%d]Clear fault status failed[%d]\n",stl->port, ret);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_ClearErr, NCF_LEVEL, EventStaFail, fchm_err);
		if (ret) {
			MIPI_ERR("[%d]Send EventId_ClearErr failed[%d]\n", stl->port, ret);
		}

		return -EFAULT;
	}

	return ret;
}

static int32_t hobot_mipi_dsi_stl_callback(void *dev, struct diag_cb_info* cb_info)
{
	struct fchm_info fchm_err;
	struct mipi_dsi_error_desp_s *desp;
	struct mipi_dsi_stl_priv_s *stl;
	int32_t ret;

	if (dev == NULL || cb_info == NULL) {
		MIPI_ERR("%s: parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct mipi_dsi_stl_priv_s *)dev;

	memcpy(&fchm_err, &cb_info->fchm_err, sizeof(struct fchm_info));

	if (stl->module_id != cb_info->module_id) {
		MIPI_ERR("[%d]diag info module_id[%d] not match, except[%d]\n",
		 		stl->port, cb_info->module_id, stl->module_id);
		return -EINVAL;
	}

	desp = mipi_dsi_get_error_desp(stl, fchm_err.fchm_err_code);
	if (desp != NULL) {
		MIPI_INFO("[%d]Find fusa error[%s], fchm_id=%d, err_code=%d\n", stl->port,
				desp->name, fchm_err.fchm_id, fchm_err.fchm_err_code);

		if(desp->fault_parse_cb != NULL)
			desp->fault_parse_cb(stl, desp, &fchm_err);

		if (desp->fault_clear_cb != NULL)
			desp->fault_clear_cb(stl, desp, &fchm_err);
	} else {
		MIPI_ERR("[%d]No match error code, fchm_id=%d, err_code=%d\n",stl->port,
				fchm_err.fchm_id, fchm_err.fchm_err_code);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_CheckErr, NCF_LEVEL, EventStaFail, &fchm_err);
		if (ret) {
			MIPI_ERR("[%d]Send EventId_CheckErr failed[%d]\n", stl->port, ret);
		}
	}

	return 0;
}

static int32_t hobot_mipi_dsi_stl_selfcheck(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	uint32_t i;
	struct mipi_dsi_error_desp_s *err;
	struct mipi_dsi_stl_priv_s *stl;

	if(dev == NULL || cb_info == NULL) {
		MIPI_ERR("%s: parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct mipi_dsi_stl_priv_s *)dev;

	osal_set_bit(MIPI_DSI_SELFCHECK, &stl->fusa_status);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)hobot_mipi_dsi_clear_fusa(stl->port);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)hobot_mipi_dsi_enable_fusa(stl->port);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i <= DSI_REG_EDPI_OUT_PARITY; i++) {
		err = &stl->err_info[i];
		if (err->fault_inject_cb == NULL)
			continue;
		cb_info->err_source_id = 0;
		err->inject_selfcheck = 1;
		ret = err->fault_inject_cb(stl, err, cb_info);
		if (ret != 0) {
			MIPI_ERR("[P%d]selfchek inject fault fail\n", stl->port);
			return -EFAULT;
		}
		(void)osal_sema_down_timeout(&stl->fusa_sem, MIPI_DSI_INT_WAIT_MS);
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)hobot_mipi_dsi_disable_fusa(stl->port);
	osal_clear_bit(MIPI_DSI_SELFCHECK, &stl->fusa_status);

	MIPI_INFO("[MIPI DSI%d] STL selfcheck success\n", stl->port);

	return ret;
}

static int32_t hobot_mipi_dsi_stl_fault_clear(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret;
	struct mipi_dsi_error_desp_s *desp;
	struct mipi_dsi_stl_priv_s *stl;

	if(dev == NULL || cb_info == NULL) {
		MIPI_ERR("%s: parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct mipi_dsi_stl_priv_s *)dev;
	desp = mipi_dsi_get_error_desp(stl, cb_info->fchm_err.fchm_err_code);
	if (desp != NULL) {
		if(desp->fault_clear_cb != NULL) {
			ret = desp->fault_clear_cb(stl, desp, &cb_info->fchm_err);
			if(ret) {
				MIPI_ERR("[%d][%s]clear fault failed\n", stl->port, desp->name);
			}
		}
	} else {
		MIPI_ERR("[%d]Unexpect error inject, fchm_id=%d, err_code=%d\n",stl->port,
				cb_info->fchm_err.fchm_id, cb_info->fchm_err.fchm_err_code);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_ClearErr, NCF_LEVEL, EventStaFail, &cb_info->fchm_err);
		if (ret) {
			MIPI_ERR("[%d]Send EventId_ClearErr failed[%d]\n", stl->port, ret);
		}
	}

	if (osal_test_bit((uint32_t)MIPI_DSI_SELFCHECK, &stl->fusa_status))
		osal_sema_up(&stl->fusa_sem);


	return 0;
}

static int32_t hobot_mipi_dsi_periodic_check(void *dev, struct diag_cb_info* cb_info)
{
	uint32_t check_value;
	struct mipi_dsi_stl_priv_s *stl;

	if(dev == NULL) {
		MIPI_ERR("%s: dev parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct mipi_dsi_stl_priv_s *)dev;

	check_value = mipi_dsi_stl_read_dsi_reg(stl->iomem, MIPI_DSI_HOST_R_VERSION);
	if (check_value != stl->dsi_version) {
		MIPI_ERR("[MIPI DSI%d]STL periodic check DSI_VERSION failed except[%d] actual[%d]\n",stl->port,
				stl->dsi_version, check_value);

		return -EFAULT;
	}
	MIPI_DBG("[MIPI DSI%d] STL periodic check DSI_VERSION[%d] success\n", stl->port, check_value);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t hobot_mipi_dsi_stl_fault_injection(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	struct mipi_dsi_stl_priv_s *stl;
	struct mipi_dsi_error_desp_s *desp;

	if(dev == NULL || cb_info == NULL) {
		MIPI_ERR("%s: parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct mipi_dsi_stl_priv_s *)dev;
	desp = mipi_dsi_get_error_desp(stl, cb_info->fchm_err.fchm_err_code);
	if (desp != NULL) {
		if(desp->fault_inject_cb != NULL) {
			MIPI_INFO("[P%d]begin inject %s", stl->port, desp->name);

			osal_set_bit(MIPI_DSI_INJECT_FAULT, &stl->fusa_status);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)hobot_mipi_dsi_clear_fusa(stl->port);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)hobot_mipi_dsi_enable_fusa(stl->port);

			ret = desp->fault_inject_cb(stl, desp, cb_info);
			if(ret) {
				MIPI_ERR("[%d][%s]fault inject failed\n", stl->port, desp->name);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				ret = diag_send_event_hardware(stl->module_id, EventId_InjectErr, NCF_LEVEL, EventStaFail, &cb_info->fchm_err);
				if (ret) {
					MIPI_ERR("[%d]Send EventId_InjectErr failed[%d]\n", stl->port, ret);
				}
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				(void)hobot_mipi_dsi_disable_fusa(stl->port);
				osal_clear_bit(MIPI_DSI_INJECT_FAULT, &stl->fusa_status);

				return -EFAULT;
			}

			(void)osal_sema_down_timeout(&stl->fusa_sem, MIPI_DSI_INT_WAIT_MS);

			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)hobot_mipi_dsi_disable_fusa(stl->port);
			osal_clear_bit(MIPI_DSI_INJECT_FAULT, &stl->fusa_status);

			MIPI_INFO("[P%d]finish inject %s", stl->port, desp->name);
		}
	} else {
		MIPI_ERR("[%d]Unexpect error inject, fchm_id=%d, err_code=%d\n",stl->port,
				cb_info->fchm_err.fchm_id, cb_info->fchm_err.fchm_err_code);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_InjectErr, NCF_LEVEL, EventStaFail, &cb_info->fchm_err);
		if (ret) {
			MIPI_ERR("[%d]Send EventId_InjectErr failed[%d]\n", stl->port, ret);
		}
	}

	return ret;
}

static int32_t diag_int_fault_selfcheck_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{

	return 0;
}

static int32_t diag_int_fault_inject_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct diag_cb_info* info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_stl_priv_s *stl = (struct mipi_dsi_stl_priv_s *)data;
	const struct mipi_dsi_error_source_s *src;
	struct mipi_dsi_error_item_s *item;
	uint32_t src_id = 0, item_id = 0;

	mipi_dsi_err_source_parse(info->err_source_id, &src_id, &item_id);

	if (src_id >= desp->src_cnt) {
		MIPI_ERR("%s error only has %d source,but inject index %d\n",
		 		desp->name,
				desp->src_cnt,
				info->err_source_id);
		return -EINVAL;
	}

	src = &desp->src_ptr[src_id];

	if (item_id >= src->item_cnt) {
		MIPI_ERR("%s source only has %d item,but inject index %d\n",
		 		src->name,
				src->item_cnt,
				item_id);
		return -EINVAL;
	}
	item = &src->items[item_id];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dsi_stl_write_dsi_reg(stl, src->reg_set, item->mask);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t diag_int_fault_clear_cb(void *data,
		 struct mipi_dsi_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_stl_priv_s *stl = (struct mipi_dsi_stl_priv_s *)data;
	void *regbase = NULL;
	uint32_t i = 0, j = 0;
	uint32_t fault_status;
	struct mipi_dsi_error_source_s *src;
	struct mipi_dsi_error_item_s *item;
	int32_t is_fault = 0, ret = 0;

	regbase = stl->iomem;

	for (i = 0; i < desp->src_cnt; i++) {
		src = (struct mipi_dsi_error_source_s *)&desp->src_ptr[i];
		if (desp->inject_selfcheck == 1U)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_dsi_stl_read_dsi_reg(regbase, src->reg_status);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		fault_status = mipi_dsi_stl_read_dsi_reg(regbase, src->reg_status);
		for (j = 0U; j < src->item_cnt; j++) {
			item = &src->items[j];
			if ((fault_status & item->mask)) {
				MIPI_ERR("[%d]Send %s clear failed[%d]\n", stl->port, desp->name, ret);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				ret = diag_send_event_hardware(stl->module_id, EventId_ClearErr, NCF_LEVEL, EventStaFail, fchm_err);
				if (ret) {
					MIPI_ERR("[%d]Send source[%s] item[%s] EventId_ClearErr failed[%d]\n",
						stl->port, src->name, item->name, ret);
				}
				is_fault = 1;
			}
		}
	}

	if (is_fault) {
		desp->inject_selfcheck = 0;
		return -EFAULT;
	}

	if (desp->inject_selfcheck == 1U) {
		desp->inject_selfcheck = 0;
		return 0;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = diag_send_event_hardware(stl->module_id, EventId_ClearErr, desp->err_type, EventStaSuccess, fchm_err);
	if (0 == ret) {
		MIPI_DBG("[%d]Send %s clear success[%d]\n", stl->port, desp->name, ret);
	} else {
		MIPI_ERR("[%d]Send clear [%s] success event failed[%d]\n",
						stl->port, src->name, ret);
		return ret;
	}

	return 0;
}

static int32_t hobot_mipi_dsi_enable_fusa(int32_t port)
{
	struct mipi_dsi_stl_priv_s *stl = NULL;
	void __iomem *base = NULL;
	uint32_t i, j, k, val;
	struct mipi_dsi_error_desp_s *err = NULL;
	struct mipi_dsi_error_item_s *item = NULL;
	const struct mipi_dsi_error_source_s *src = NULL;
	enum ide_reg_name reg_ctrl[MAX_MIPI_TX] = {IDE_R_FUSA_CTRL0, IDE_R_FUSA_CTRL1};

	if (port < 0 || port >= MAX_MIPI_TX) {
		MIPI_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_mipi_dsi_stl[port];
	base = stl->iomem;

	if (osal_atomic_inc_return(&stl->fusa_enable) != 1)
		return 0;

	mipi_dsi_stl_write_ide_reg(stl, IDE_R_PASSWORD, IDE_PASSWORD);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dsi_stl_write_ide_fusa_mask(stl, reg_ctrl[port], 1, IDE_MIPI_DSI_FUSA_CTRL_MASK);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = (uint32_t)DSI_DIAG_INTERRUPT; i < DSI_REG_DPIWADDRPARITY; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			val = mipi_dsi_stl_read_dsi_reg(base, src->reg_mask);
			for (k = 0; k < src->item_cnt; k++) {
				item = &src->items[k];
				val |= item->mask;
			}
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_dsi_stl_write_dsi_reg(stl, src->reg_mask, val);
		}
	}

	for (i = (uint32_t)DSI_REG_DPIWADDRPARITY; i < stl->err_cnt; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			item = &src->items[0];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_dsi_stl_write_ide_fusa_mask(stl, src->reg_mask, 1U, item->mask);
		}
	}

	return 0;
}

static int32_t hobot_mipi_dsi_disable_fusa(int32_t port)
{
	struct mipi_dsi_stl_priv_s *stl = NULL;
	void __iomem *base = NULL;
	uint32_t i, j, k, val;
	struct mipi_dsi_error_desp_s *err = NULL;
	const struct mipi_dsi_error_source_s *src = NULL;
	struct mipi_dsi_error_item_s *item = NULL;

	if (port < 0 || port >= MAX_MIPI_TX) {
		MIPI_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_mipi_dsi_stl[port];
	base = stl->iomem;

	if (osal_atomic_dec_return(&stl->fusa_enable) != 0)
		return 0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = (uint32_t)DSI_DIAG_INTERRUPT; i < DSI_REG_DPIWADDRPARITY; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			val = mipi_dsi_stl_read_dsi_reg(base,src->reg_mask);
			for (k = 0; k < src->item_cnt; k++) {
				item = &src->items[k];
				val &= ~(item->mask);
			}
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_dsi_stl_write_dsi_reg(stl, src->reg_mask, val);
		}
	}

	for (i = (uint32_t)DSI_REG_DPIWADDRPARITY; i < stl->err_cnt; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			item = &src->items[0];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_dsi_stl_write_ide_fusa_mask(stl, src->reg_mask, 0U, item->mask);
		}
	}

	return 0;
}

static int32_t hobot_mipi_dsi_clear_fusa(int32_t port)
{
	struct mipi_dsi_stl_priv_s *stl = NULL;
	void __iomem *base = NULL;
	uint32_t i, j, val;
	struct mipi_dsi_error_desp_s *err = NULL;
	const struct mipi_dsi_error_source_s *src = NULL;
	struct mipi_dsi_error_item_s *item = NULL;

	if (port < 0 || port >= MAX_MIPI_TX) {
		MIPI_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_mipi_dsi_stl[port];
	base = stl->iomem;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i < DSI_REG_DPIWADDRPARITY; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			val = mipi_dsi_stl_read_dsi_reg(base,src->reg_mask);
		}
	}

	for (i = (uint32_t)DSI_REG_DPIWADDRPARITY; i < stl->err_cnt; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			item = &src->items[0];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_dsi_stl_write_ide_reg(stl, src->reg_status, item->mask);
		}
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct mipi_dsi_host_fusa_ops fusa_ops = {
	.fusa_start = &hobot_mipi_dsi_enable_fusa,
	.fusa_stop = &hobot_mipi_dsi_disable_fusa,
	.fusa_clear = &hobot_mipi_dsi_clear_fusa,
};

static int32_t hb_mipi_dsi_host_stl_init(struct mipi_dsi_stl_priv_s *stl)
{
	int32_t ret = 0;
	struct diag_fusa_register *register_info = NULL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	diag_set_stl_location(stl->module_id, KERNEL_SPACE_STL);

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	register_info= (struct diag_fusa_register *)osal_kzalloc(sizeof(struct diag_fusa_register), OSAL_KMALLOC_KERNEL);
	if (IS_ERR(register_info) || register_info == NULL) {
		MIPI_ERR("failed to alloc register info\n");
		return -EFAULT;
	}
	register_info->module_id = stl->module_id;
	register_info->fusa_handler_cb = hobot_mipi_dsi_stl_callback;
	register_info->inject_cb = hobot_mipi_dsi_stl_fault_injection;
	register_info->selfcheck_cb = hobot_mipi_dsi_stl_selfcheck;
	register_info->clear_cb = hobot_mipi_dsi_stl_fault_clear;
	register_info->periodic_check_cb = hobot_mipi_dsi_periodic_check;
	register_info->data = (void *)stl;

	ret = diag_fusa_func_register(register_info);
	if (ret) {
		MIPI_ERR("register stl fuc failed[%d]", ret);
		osal_kfree(register_info);
		return ret;
	}
	stl->register_info = register_info;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = mipi_dsi_host_fusa_register(stl->port, &fusa_ops);
	if (ret) {
		MIPI_ERR("[P%d] Failed to register mipi dsi fusa ops (ret = %d)\n",
			 stl->port, ret);
		diag_fusa_func_unregister(stl->module_id);
	}

	return ret;

}

static void hb_mipi_dsi_host_stl_deinit(struct mipi_dsi_stl_priv_s *stl)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dsi_host_fusa_unregister(stl->port);
	diag_fusa_func_unregister(stl->module_id);
	osal_kfree(stl->register_info);
	stl->register_info = NULL;
}
 //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_mipi_dsi_stl_init(void)
{
	struct mipi_dsi_stl_priv_s *stl = NULL;
	struct mipi_dsi_host_priv_s *dsi_priv = NULL;
	int32_t ret = 0;
	uint32_t i, j;
	void *iomem;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i < MAX_MIPI_TX; i++) {
		stl = &g_mipi_dsi_stl[i];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		dsi_priv = mipi_dsi_host_get_priv_data(i);
		if (IS_ERR_OR_NULL(dsi_priv)) {
			MIPI_ERR("[P%d]Failed to get mipi dsi priv data.\n", i);
			return -ENOMEM;
		}

		iomem = dsi_priv->regs;
		if (iomem == NULL) {
			MIPI_ERR("[P%d]mipi dsi iomem get error\n", i);
			return -EINVAL;
		}

		stl->iomem = iomem;
		stl->port = i;
		if (i == 0U) {
			stl->err_info = (struct mipi_dsi_error_desp_s *)mipi_dsi0_error_table;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			stl->err_cnt = sizeof(mipi_dsi0_error_table) / sizeof(struct mipi_dsi_error_desp_s);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			stl->module_id = ModuleId_Mipidsi0;
		} else {
			stl->err_info = (struct mipi_dsi_error_desp_s *)mipi_dsi1_error_table;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			stl->err_cnt = sizeof(mipi_dsi1_error_table) / sizeof(struct mipi_dsi_error_desp_s);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			stl->module_id = ModuleId_Mipidsi1;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		stl->dsi_version = mipi_dsi_stl_read_dsi_reg(stl->iomem, MIPI_DSI_HOST_R_VERSION);

		osal_mutex_init(&stl->fusa_lock);
		osal_atomic_set(&stl->fusa_enable, 0);
		osal_sema_init(&stl->fusa_sem, 0);
		ret = hb_mipi_dsi_host_stl_init(stl);
		if (ret) {
			MIPI_ERR("P[%d] mipi dsi stl init error\n", i);
			for (j = 0; j < i; j++) {
				stl = &g_mipi_dsi_stl[j];
				hb_mipi_dsi_host_stl_deinit(stl);
			}

			return ret;
		}
	}

	return 0;
}
#ifdef __linux__
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_init(hobot_mipi_dsi_stl_init);
#endif
 //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void hobot_mipi_dsi_stl_exit(void)
{
	uint32_t i;
	struct mipi_dsi_stl_priv_s *stl = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i < MAX_MIPI_TX; i ++) {
		stl = &g_mipi_dsi_stl[i];
		hb_mipi_dsi_host_stl_deinit(stl);
	}
}
#ifdef __linux__
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_exit(hobot_mipi_dsi_stl_exit);

MODULE_LICENSE("GPL v2");
#endif