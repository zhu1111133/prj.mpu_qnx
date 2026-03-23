
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hb_mipi_csi_tx_stl_drv.c
 *
 * @NO{S12E01C07}
 * @ASIL{B}
 * @Requirement ID { SYSSW-SSR-S12E01C07-00056 , SYSSW-SSR-S12E01C07-00057, SYSSW-SSR-S12E01C07-00058 }
 */
#ifdef __linux__
#include <linux/platform_device.h>
#include <linux/completion.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/device.h>
#include <linux/of_device.h>

#include <linux/hobot_diag.h>
#include <linux/hobot_diag_id.h>
#else
#include "hobot_diag.h"
#endif

#include "hb_mipi_csi_device_ops.h"
#include "hb_mipi_csi_tx_stl.h"

#ifdef MIPI_PRINT_INFO
#undef MIPI_PRINT_INFO
#endif
#define MIPI_PRINT_INFO "MIPI CSI STL"

#define DRIVER_NAME "hobot-mipi-csi-tx-stl"
#define REG_WRITE_CHECK_TIME 3U
#ifdef CONFIG_IDU_STL_WRITECHECK
static int32_t g_reg_writecheck = 1;		//TODO: use debugfs control this flag
#else
static int32_t g_reg_writecheck = 0;
#endif

static struct mipi_csi_tx_stl_priv_s g_mipi_tx_stl[MAX_MIPI_TX] = {0, };

#define AMBAAPBINTF_REG_FAULT_ENABLE			(0x00000003)
#define PHY_IF_CTRL_REG_FAULT_ENABLE			(0x00000073)
#define PKT_IF_REG_FAULT_ENABLE				(0x00000031)
#define REG_BANK_REG_FAULT_ENABLE			(0x00000003)
#define PKT_BUILDER_REG_FAULT_ENABLE			(0x00000021)
#define IDI_REG_FAULT_ENABLE				(0x00000001)
#define IPI_REG_FAULT_ENABLE				(0x00000001)
#define SYNC_REG_FAULT_ENABLE				(0x00000008)
#define ERR_HANDLER_REG_FAULT_ENABLE			(0x00000008)
#define IDI_FIFOCTRL_REG_FAULT_ENABLE			(0x00000011)
#define IPI_FIFOCTRL_REG_FAULT_ENABLE			(0x00000011)
#define IDI_FIFOCTRL_ECC_ERR_CORR_ENABLE		(0x000000A0)
#define IPI_FIFOCTRL_ECC_ERR_CORR_ENABLE		(0x000000A0)
#define IDI_FIFOCTRL_ECC_ERR_NOTCORR_ENABLE		(0x00000140)
#define IPI_FIFOCTRL_ECC_ERR_NOTCORR_ENABLE		(0x00000140)
#define PKT_BUILDER_CRC_ERR_ENABLE			(0x00000010)
#define IDI_PARITY_ERR_ENABLE 				(0x00000004)
#define IPI_PARITY_ERR_ENABLE				(0x00000004)
#define AMBAAPBINTF_PARITY_ERR_ENABLE			(0x00000004)
#define DIAG0_SYNC_ERR_ENABLE				(0x00000200)
#define FAP_PHY_ENABLE					(0x00000007)
#define FAP_IDI_ENABLE					(0x000003FF)
#define FAP_IPI_ENABLE					(0x0F0F0F1F)
#define IDI_MEM_RADDR_PARITY_ENABLE			(0x00008000)
#define IPI_MEM_RADDR_PARITY_ENABLE			(0x00004000)
#define IDI_MEM_WADDR_PARITY_ENABLE			(0x00002000)
#define IPI_MEM_WADDR_PARITY_ENABLE			(0x00001000)
#define APB_OUT_PARITY_ENABLE				(0x00000800)
#define VC_FILTER_PARITY_ENABLE				(0x00000020)
#define FRM_ID_PARITY_ENABLE				(0x00000010)
#define IDI_DCLS_ENABLE					(0x00000004)
#define IPI_DCLS_ENABLE					(0x00000001)
#define DPI2IDI_DCLS_ENABLE				(0x00000001)
#define IDIMEM_ODD_PARITY_ENABLE			(0x00002000)
#define IDIMEM_EVN_PARITY_ENABLE			(0x00008000)
#define DPI2IDI_PARITY_ENABLE				(0x00000100)
#define IDE_MIPI_TX_FUSA_MASK				(0x7FC000)
#define IDE_MIPI_TX_DIAG_INT_MASK			(0x400000)
#define MIPI_DEV_INT_WAIT_MS				(100)
#define IDI_MEM_PARITY_ERRCODE_OFFSET			(13)
#define IDI_PATH_ERRCODE_OFFSET				(2)
#define IDI_DCLS_ERRCODE_OFFSET				(4)
#define DPI_IPI_SEL_OFFSET				(3)
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define IDE_MIPI_CSI_FUSA_CTRL_MASK			(0x7FC000U)
#else
#define IDE_MIPI_CSI_FUSA_CTRL_MASK			(0x403FC0U)
#endif

static int32_t diag_int_fault_parse_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t diag_int_fault_clear_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t diag_int_fault_inject_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct diag_cb_info* info);
static int32_t tx_wrapper_csi_fault_parse_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t tx_wrapper_csi_inject_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct diag_cb_info* info);
static int32_t tx_wrapper_csi_fault_clear_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct fchm_info *fchm_err);
static int32_t hobot_mipi_csi_tx_enable_fusa(int32_t port, uint32_t all);
static int32_t hobot_mipi_csi_tx_disable_fusa(int32_t port);
static int32_t hobot_mipi_csi_tx_clear_fusa(int32_t port);

static const struct mipi_csi_tx_error_item_s diag_interrupt_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "st_diag0"),
	MIPI_CSI_TX_ERR_I(0x2, EventId_IntMisinfoErr, "fap_vpg"),
	MIPI_CSI_TX_ERR_I(0x4, EventId_IntMisinfoErr, "fap_idi"),
	MIPI_CSI_TX_ERR_I(0x8, EventId_IntMisinfoErr, "fap_ipi"),
	MIPI_CSI_TX_ERR_I(0x10, EventId_IntMisinfoErr, "fap_phy"),
	MIPI_CSI_TX_ERR_I(0x20, EventId_IntMisinfoErr, "fap_mt_ipi"),
};

static const struct mipi_csi_tx_error_item_s apb_interface_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
	MIPI_CSI_TX_ERR_I(0x2, EventId_IntMisinfoErr, "sig_pulse_err"),
};

static const struct mipi_csi_tx_error_item_s phy_interface_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
	MIPI_CSI_TX_ERR_I(0x2, EventId_IntMisinfoErr, "sig_pulse_err"),
	MIPI_CSI_TX_ERR_I(0x10, EventId_IntMisinfoErr, "lane_mgr_reg_parity_err"),
	MIPI_CSI_TX_ERR_I(0x20, EventId_IntMisinfoErr, "elastbuf_duplicate_err"),
	MIPI_CSI_TX_ERR_I(0x40, EventId_IntMisinfoErr, "scrambler_duplicate_err"),
};

static const struct mipi_csi_tx_error_item_s pkt_interface_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
	MIPI_CSI_TX_ERR_I(0x10, EventId_IntMisinfoErr, "chn_sel_duplicate_err"),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	MIPI_CSI_TX_ERR_I(0x20, EventId_IntMisinfoErr, "idi_ipi_ctrl_reg_parity_err"),
#endif
};

static const struct mipi_csi_tx_error_item_s reg_bank_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
	MIPI_CSI_TX_ERR_I(0x2, EventId_IntMisinfoErr, "sig_pulse_err"),
};

static const struct mipi_csi_tx_error_item_s cmu_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
};

static const struct mipi_csi_tx_error_item_s ecf_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
};

static const struct mipi_csi_tx_error_item_s pkt_builder_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
	MIPI_CSI_TX_ERR_I(0x20, EventId_IntMisinfoErr, "elastbuf_duplicate_err"),
};

static const struct mipi_csi_tx_error_item_s idi_reg_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
};

static const struct mipi_csi_tx_error_item_s idi_fifoctrl_reg_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
	MIPI_CSI_TX_ERR_I(0x10, EventId_IntMisinfoErr, "elastbuf_duplicate_err"),
};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct mipi_csi_tx_error_item_s ipi_reg_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
};

static const struct mipi_csi_tx_error_item_s ipi_fifoctrl_reg_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "reg_parity_err"),
	MIPI_CSI_TX_ERR_I(0x10, EventId_IntMisinfoErr, "elastbuf_duplicate_err"),
};
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
static const struct mipi_csi_tx_error_item_s sync_reg_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x8, EventId_IntMisinfoErr, "duplicate_err"),
};
#endif

static const struct mipi_csi_tx_error_item_s handler_reg_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x8, EventId_IntMisinfoErr, "duplicate_err"),
};

static const struct mipi_csi_tx_error_item_s idi_fifo_ctrl_ecc_cf_items[] = {
	MIPI_CSI_TX_ERR_I(0x20, EventId_IntMisinfoErr, "hddp_ecc_err"),
	MIPI_CSI_TX_ERR_I(0x80, EventId_IntMisinfoErr, "pldp_ecc_err"),
};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct mipi_csi_tx_error_item_s ipi_fifo_ctrl_ecc_cf_items[] = {
	MIPI_CSI_TX_ERR_I(0x20, EventId_IntMisinfoErr, "hddp_ecc_err"),
	MIPI_CSI_TX_ERR_I(0x80, EventId_IntMisinfoErr, "pldp_ecc_err"),
};
#endif
static const struct mipi_csi_tx_error_item_s idi_fifo_ctrl_ecc_ncf_items[] = {
	MIPI_CSI_TX_ERR_I(0x40, EventId_IntMisinfoErr, "hddp_eccmul_err"),
	MIPI_CSI_TX_ERR_I(0x100, EventId_IntMisinfoErr, "pldp_eccmul_err"),
};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct mipi_csi_tx_error_item_s ipi_fifo_ctrl_ecc_ncf_items[] = {
	MIPI_CSI_TX_ERR_I(0x40, EventId_IntMisinfoErr, "hddp_eccmul_err"),
	MIPI_CSI_TX_ERR_I(0x100, EventId_IntMisinfoErr, "pldp_eccmul_err"),
};
#endif
static const struct mipi_csi_tx_error_item_s pkt_builder_crc_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x10, EventId_IntMisinfoErr, "pldp_crc_err"),
};

static const struct mipi_csi_tx_error_item_s idi_input_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x4, EventId_IntMisinfoErr, "idi_input_parity_err"),
};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct mipi_csi_tx_error_item_s ipi_input_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x4, EventId_IntMisinfoErr, "ipi_input_parity_err"),
};
#endif
static const struct mipi_csi_tx_error_item_s apb_input_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x4, EventId_IntMisinfoErr, "apb_input_parity_err"),
};

static const struct mipi_csi_tx_error_item_s sync_diag0_fault_items[] = {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	MIPI_CSI_TX_ERR_I(0x200, EventId_IntMisinfoErr, "sync_diag0_err"),
#else
	MIPI_CSI_TX_ERR_I(0x8, EventId_IntMisinfoErr, "sync_diag0_err"),
#endif
};

static const struct mipi_csi_tx_error_item_s phy_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "to_hs_tx_err"),
	MIPI_CSI_TX_ERR_I(0x2, EventId_IntMisinfoErr, "contention_lp0_err"),
	MIPI_CSI_TX_ERR_I(0x4, EventId_IntMisinfoErr, "contention_lp1_err"),
};
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
static const struct mipi_csi_tx_error_item_s idi_protocol_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "idi_errwc"),
	MIPI_CSI_TX_ERR_I(0x2, EventId_IntMisinfoErr, "idi_vc0_errf_seq"),
	MIPI_CSI_TX_ERR_I(0x4, EventId_IntMisinfoErr, "idi_vc1_errf_seq"),
	MIPI_CSI_TX_ERR_I(0x8, EventId_IntMisinfoErr, "idi_vc2_errf_seq"),
	MIPI_CSI_TX_ERR_I(0x10, EventId_IntMisinfoErr, "idi_vc3_errf_seq"),
	MIPI_CSI_TX_ERR_I(0x20, EventId_IntMisinfoErr, "idi_vc0_errl_seq"),
	MIPI_CSI_TX_ERR_I(0x40, EventId_IntMisinfoErr, "idi_vc1_errl_seq"),
	MIPI_CSI_TX_ERR_I(0x80, EventId_IntMisinfoErr, "idi_vc2_errl_seq"),
	MIPI_CSI_TX_ERR_I(0x100, EventId_IntMisinfoErr, "idi_vc3_errl_seq"),
	MIPI_CSI_TX_ERR_I(0x200, EventId_IntMisinfoErr, "idi_fifo_overflow_err"),
};
#else
static const struct mipi_csi_tx_error_item_s idi_protocol_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "idi_errwc"),
	MIPI_CSI_TX_ERR_I(0x2, EventId_IntMisinfoErr, "idi_vc0_errf_seq"),
	MIPI_CSI_TX_ERR_I(0x4, EventId_IntMisinfoErr, "idi_vc1_errf_seq"),
	MIPI_CSI_TX_ERR_I(0x8, EventId_IntMisinfoErr, "idi_vc2_errf_seq"),
	MIPI_CSI_TX_ERR_I(0x10, EventId_IntMisinfoErr, "idi_vc3_errf_seq"),
	MIPI_CSI_TX_ERR_I(0x20, EventId_IntMisinfoErr, "idi_fifo_overflow_err"),
};
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct mipi_csi_tx_error_item_s ipi_protocol_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "ipi_errpixel"),
	MIPI_CSI_TX_ERR_I(0x2, EventId_IntMisinfoErr, "ipi_fifo_overflow"),
	MIPI_CSI_TX_ERR_I(0x4, EventId_IntMisinfoErr, "ipi_errline"),
	MIPI_CSI_TX_ERR_I(0x8, EventId_IntMisinfoErr, "ipi_fifo_underflow"),
	MIPI_CSI_TX_ERR_I(0x10, EventId_IntMisinfoErr, "ipi_trans_conflict"),
	MIPI_CSI_TX_ERR_I(0x100, EventId_IntMisinfoErr, "ipi2_errpixel"),
	MIPI_CSI_TX_ERR_I(0x200, EventId_IntMisinfoErr, "ipi2_fifo_overflow"),
	MIPI_CSI_TX_ERR_I(0x400, EventId_IntMisinfoErr, "ipi2_errline"),
	MIPI_CSI_TX_ERR_I(0x800, EventId_IntMisinfoErr, "ipi2_fifo_underflow"),
	MIPI_CSI_TX_ERR_I(0x1000, EventId_IntMisinfoErr, "ipi3_errpixel"),
	MIPI_CSI_TX_ERR_I(0x2000, EventId_IntMisinfoErr, "ipi3_fifo_overflow"),
	MIPI_CSI_TX_ERR_I(0x4000, EventId_IntMisinfoErr, "ipi3_errline"),
	MIPI_CSI_TX_ERR_I(0x8000, EventId_IntMisinfoErr, "ipi3_fifo_underflow"),
	MIPI_CSI_TX_ERR_I(0x1000000, EventId_IntMisinfoErr, "ipi4_errpixel"),
	MIPI_CSI_TX_ERR_I(0x2000000, EventId_IntMisinfoErr, "ipi4_fifo_overflow"),
	MIPI_CSI_TX_ERR_I(0x4000000, EventId_IntMisinfoErr, "ipi4_errline"),
	MIPI_CSI_TX_ERR_I(0x8000000, EventId_IntMisinfoErr, "ipi4_fifo_underflow"),
};
#endif
static const struct mipi_csi_tx_error_item_s vpg_protocol_fault_items[] = {
	MIPI_CSI_TX_ERR_I(0x1, EventId_IntMisinfoErr, "vpg_pkt_lost"),
};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct mipi_csi_tx_error_item_s idi_raddr_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(IDI_MEM_RADDR_PARITY_ENABLE, EventId_IntMisinfoErr, "idi_raddr_parity_err"),
};

static const struct mipi_csi_tx_error_item_s idi_waddr_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(IDI_MEM_WADDR_PARITY_ENABLE, EventId_IntMisinfoErr, "idi_waddr_parity_err"),
};

static const struct mipi_csi_tx_error_item_s ipi_raddr_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(IPI_MEM_RADDR_PARITY_ENABLE, EventId_IntMisinfoErr, "ipi_raddr_parity_err"),
};

static const struct mipi_csi_tx_error_item_s ipi_waddr_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(IPI_MEM_WADDR_PARITY_ENABLE, EventId_IntMisinfoErr, "ipi_waddr_parity_err"),
};
#endif

static const struct mipi_csi_tx_error_item_s apb_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(APB_OUT_PARITY_ENABLE, EventId_IntMisinfoErr, "apb_parity_err"),
};

static const struct mipi_csi_tx_error_item_s vc_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(VC_FILTER_PARITY_ENABLE, EventId_IntMisinfoErr, "vc_parity_err"),
};

static const struct mipi_csi_tx_error_item_s frmid_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(FRM_ID_PARITY_ENABLE, EventId_IntMisinfoErr, "frmid_parity_err"),
};

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct mipi_csi_tx_error_item_s idi_dcls_fault_items[] = {
	MIPI_CSI_TX_ERR_I(IDI_DCLS_ENABLE, EventId_IntMisinfoErr, "idi_dcls_err"),
};

static const struct mipi_csi_tx_error_item_s ipi_dcls_fault_items[] = {
	MIPI_CSI_TX_ERR_I(IPI_DCLS_ENABLE, EventId_IntMisinfoErr, "ipi_dcls_err"),
};
#endif

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
static const struct mipi_csi_tx_error_item_s dpi2idi_dcls_fault_items[] = {
	MIPI_CSI_TX_ERR_I(DPI2IDI_DCLS_ENABLE, EventId_IntMisinfoErr, "dpi2idi_dcls_err"),
};

static const struct mipi_csi_tx_error_item_s idimem_odd_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(IDIMEM_ODD_PARITY_ENABLE, EventId_IntMisinfoErr, "idimem_odd_parity"),
};

static const struct mipi_csi_tx_error_item_s idimem_evn_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(IDIMEM_EVN_PARITY_ENABLE, EventId_IntMisinfoErr, "idimem_evn_parity"),
};

static const struct mipi_csi_tx_error_item_s dpi2idi_parity_fault_items[] = {
	MIPI_CSI_TX_ERR_I(DPI2IDI_PARITY_ENABLE, EventId_IntMisinfoErr, "dpi2idi_parity"),
};
#endif

static const struct mipi_csi_tx_error_source_s diag_interrupt_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "diag_main_interrupt", \
		MIPI_CSI_DEV_REG_CNT, \
		MIPI_CSI_DEV_REG_CNT, \
		MIPI_CSI_DEV_R_INT_ST_DIAG_MAIN, \
	 	&diag_interrupt_items, ARRAY_SIZE(diag_interrupt_items)),
};

static const struct mipi_csi_tx_error_source_s diag_fault0_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "amba_apb_interface_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_AMBAAPBINTF_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_AMBAAPBINTF_AP_STATUS, \
		MIPI_CSI_DEV_R_AMBAAPBINTF_AP_STATUS, \
	 	&apb_interface_fault_items, ARRAY_SIZE(apb_interface_fault_items)),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(1, "phy_interface_ctrl_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_PHY_IF_CTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_PHY_IF_CTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_PHY_IF_CTRL_AP_STATUS, \
	 	&phy_interface_fault_items, ARRAY_SIZE(phy_interface_fault_items)),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(2, "packt_interface_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_PKT_IF_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_PKT_IF_AP_STATUS, \
		MIPI_CSI_DEV_R_PKT_IF_AP_STATUS, \
	 	&pkt_interface_fault_items, ARRAY_SIZE(pkt_interface_fault_items)),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(3, "register_bank_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_REG_BANK_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_REG_BANK_AP_STATUS, \
		MIPI_CSI_DEV_R_REG_BANK_AP_STATUS, \
	 	&reg_bank_fault_items, ARRAY_SIZE(reg_bank_fault_items)),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(4, "cmu_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_CMU_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_CMU_AP_STATUS, \
		MIPI_CSI_DEV_R_CMU_AP_STATUS, \
	 	&cmu_fault_items, ARRAY_SIZE(cmu_fault_items)),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(5, "ecf_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_ECF_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_ECF_AP_STATUS, \
		MIPI_CSI_DEV_R_ECF_AP_STATUS, \
	 	&ecf_fault_items, ARRAY_SIZE(ecf_fault_items)),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(6, "packet_builder_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_PKT_BUILDER_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_PKT_BUILDER_AP_STATUS, \
		MIPI_CSI_DEV_R_PKT_BUILDER_AP_STATUS, \
	 	&pkt_builder_fault_items, ARRAY_SIZE(pkt_builder_fault_items)),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(7, "idi_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_IDI_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_IDI_AP_STATUS, \
		MIPI_CSI_DEV_R_IDI_AP_STATUS, \
	 	&idi_reg_fault_items, ARRAY_SIZE(idi_reg_fault_items)),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(8, "idi_fifo_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_IDI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_IDI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_IDI_FIFOCTRL_AP_STATUS, \
	 	&idi_fifoctrl_reg_fault_items, ARRAY_SIZE(idi_fifoctrl_reg_fault_items)),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(9, "ipi_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_IPI_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_IPI_AP_STATUS, \
		MIPI_CSI_DEV_R_IPI_AP_STATUS, \
	 	&ipi_reg_fault_items, ARRAY_SIZE(ipi_reg_fault_items)),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(10, "ipi_fifo_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_IPI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_IPI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_IPI_FIFOCTRL_AP_STATUS, \
	 	&ipi_fifoctrl_reg_fault_items, ARRAY_SIZE(ipi_fifoctrl_reg_fault_items)),
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(11, "sync_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_SYNC_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_SYNC_AP_STATUS, \
		MIPI_CSI_DEV_R_SYNC_AP_STATUS, \
	 	&sync_reg_fault_items, ARRAY_SIZE(sync_reg_fault_items)),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(12, "err_handler_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_ERR_HANDLER_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_ERR_HANDLER_AP_STATUS, \
		MIPI_CSI_DEV_R_ERR_HANDLER_AP_STATUS, \
	 	&handler_reg_fault_items, ARRAY_SIZE(handler_reg_fault_items)),
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(11, "err_handler_register_fault", \
		MIPI_CSI_DEV_R_MASK_N_ERR_HANDLER_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_ERR_HANDLER_AP_STATUS, \
		MIPI_CSI_DEV_R_ERR_HANDLER_AP_STATUS, \
	 	&handler_reg_fault_items, ARRAY_SIZE(handler_reg_fault_items)),
#endif
};

static const struct mipi_csi_tx_error_source_s diag_fault1_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "idi_fifo_ctrl_ecc_cf", \
		MIPI_CSI_DEV_R_MASK_N_IDI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_IDI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_IDI_FIFOCTRL_AP_STATUS, \
	 	&idi_fifo_ctrl_ecc_cf_items, ARRAY_SIZE(idi_fifo_ctrl_ecc_cf_items)),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(1, "ipi_fifo_ctrl_ecc_cf", \
		MIPI_CSI_DEV_R_MASK_N_IPI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_IPI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_IPI_FIFOCTRL_AP_STATUS, \
	 	&ipi_fifo_ctrl_ecc_cf_items, ARRAY_SIZE(ipi_fifo_ctrl_ecc_cf_items)),
#endif
};

static const struct mipi_csi_tx_error_source_s diag_fault2_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "idi_fifo_ctrl_ecc_ncf", \
		MIPI_CSI_DEV_R_MASK_N_IDI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_IDI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_IDI_FIFOCTRL_AP_STATUS, \
	 	&idi_fifo_ctrl_ecc_ncf_items, ARRAY_SIZE(idi_fifo_ctrl_ecc_ncf_items)),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(1, "ipi_fifo_ctrl_ecc_ncf", \
		MIPI_CSI_DEV_R_MASK_N_IPI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_IPI_FIFOCTRL_AP_STATUS, \
		MIPI_CSI_DEV_R_IPI_FIFOCTRL_AP_STATUS, \
	 	&ipi_fifo_ctrl_ecc_ncf_items, ARRAY_SIZE(ipi_fifo_ctrl_ecc_ncf_items)),
#endif
};

static const struct mipi_csi_tx_error_source_s diag_fault3_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "packet_builder_crc", \
		MIPI_CSI_DEV_R_MASK_N_PKT_BUILDER_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_PKT_BUILDER_AP_STATUS, \
		MIPI_CSI_DEV_R_PKT_BUILDER_AP_STATUS, \
	 	&pkt_builder_crc_fault_items, ARRAY_SIZE(pkt_builder_crc_fault_items)),
};

static const struct mipi_csi_tx_error_source_s diag_fault4_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "idi_input_parity", \
		MIPI_CSI_DEV_R_MASK_N_IDI_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_IDI_AP_STATUS, \
		MIPI_CSI_DEV_R_IDI_AP_STATUS, \
	 	&idi_input_parity_fault_items, ARRAY_SIZE(idi_input_parity_fault_items)),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(1, "ipi_input_parity", \
		MIPI_CSI_DEV_R_MASK_N_IPI_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_IPI_AP_STATUS, \
		MIPI_CSI_DEV_R_IPI_AP_STATUS, \
	 	&ipi_input_parity_fault_items, ARRAY_SIZE(ipi_input_parity_fault_items)),
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(2, "apb_input_parity", \
		MIPI_CSI_DEV_R_MASK_N_AMBAAPBINTF_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_AMBAAPBINTF_AP_STATUS, \
		MIPI_CSI_DEV_R_AMBAAPBINTF_AP_STATUS, \
	 	&apb_input_parity_fault_items, ARRAY_SIZE(apb_input_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s diag_fault5_source[] = {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "sync_diag0", \
		MIPI_CSI_DEV_R_INT_MASK_N_DIAG0, \
		MIPI_CSI_DEV_R_INT_FORCE_DIAG0, \
		MIPI_CSI_DEV_R_INT_ST_DIAG0, \
	 	&sync_diag0_fault_items, ARRAY_SIZE(sync_diag0_fault_items)),
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "sync_diag0", \
		MIPI_CSI_DEV_R_MASK_N_SYNC_AP_STATUS, \
		MIPI_CSI_DEV_R_FORCE_SYNC_AP_STATUS, \
		MIPI_CSI_DEV_R_SYNC_AP_STATUS, \
	 	&sync_diag0_fault_items, ARRAY_SIZE(sync_diag0_fault_items)),
#endif
};

static const struct mipi_csi_tx_error_source_s diag_fault6_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "phy_fault", \
		MIPI_CSI_DEV_R_INT_MASK_N_FAP_PHY, \
		MIPI_CSI_DEV_R_INT_FORCE_FAP_PHY, \
		MIPI_CSI_DEV_R_INT_ST_FAP_PHY, \
	 	&phy_fault_items, ARRAY_SIZE(phy_fault_items)),
};

static const struct mipi_csi_tx_error_source_s diag_fault7_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "idi_protocol_fault", \
		MIPI_CSI_DEV_R_INT_MASK_N_FAP_IDI, \
		MIPI_CSI_DEV_R_INT_FORCE_FAP_IDI, \
		MIPI_CSI_DEV_R_INT_ST_FAP_IDI, \
	 	&idi_protocol_fault_items, ARRAY_SIZE(idi_protocol_fault_items)),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "ipi_protocol_fault", \
		MIPI_CSI_DEV_R_INT_MASK_N_FAP_IPI, \
		MIPI_CSI_DEV_R_INT_FORCE_FAP_IPI, \
		MIPI_CSI_DEV_R_INT_ST_FAP_IPI, \
	 	&ipi_protocol_fault_items, ARRAY_SIZE(ipi_protocol_fault_items)),
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "vpg_protocol_fault", \
		MIPI_CSI_DEV_R_INT_MASK_N_FAP_VPG, \
		MIPI_CSI_DEV_R_INT_FORCE_FAP_VPG, \
		MIPI_CSI_DEV_R_INT_ST_FAP_VPG, \
	 	&vpg_protocol_fault_items, ARRAY_SIZE(vpg_protocol_fault_items)),
};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct mipi_csi_tx_error_source_s tx0_idi_mem_raddr_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "idi_mem_raddr_parity", \
		IDE_R_MISSIONINTMASK1, \
		IDE_R_MISSIONINTSTATUSSET1, \
		IDE_R_MISSIONINTSTATUS1, \
	 	&idi_raddr_parity_fault_items, ARRAY_SIZE(idi_raddr_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx0_idi_mem_waddr_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "idi_mem_waddr_parity", \
		IDE_R_MISSIONINTMASK1, \
		IDE_R_MISSIONINTSTATUSSET1, \
		IDE_R_MISSIONINTSTATUS1, \
	 	&idi_waddr_parity_fault_items, ARRAY_SIZE(idi_waddr_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx0_ipi_mem_raddr_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "ipi_mem_raddr_parity", \
		IDE_R_MISSIONINTMASK1, \
		IDE_R_MISSIONINTSTATUSSET1, \
		IDE_R_MISSIONINTSTATUS1, \
	 	&ipi_raddr_parity_fault_items, ARRAY_SIZE(ipi_raddr_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx0_ipi_mem_waddr_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "ipi_mem_waddr_parity", \
		IDE_R_MISSIONINTMASK1, \
		IDE_R_MISSIONINTSTATUSSET1, \
		IDE_R_MISSIONINTSTATUS1, \
	 	&ipi_waddr_parity_fault_items, ARRAY_SIZE(ipi_waddr_parity_fault_items)),
};
#endif

static const struct mipi_csi_tx_error_source_s tx0_apb_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "apb_parity", \
		IDE_R_MISSIONINTMASK1, \
		IDE_R_MISSIONINTSTATUSSET1, \
		IDE_R_MISSIONINTSTATUS1, \
	 	&apb_parity_fault_items, ARRAY_SIZE(apb_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx0_vc_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "vc_parity", \
		IDE_R_MISSIONINTMASK1, \
		IDE_R_MISSIONINTSTATUSSET1, \
		IDE_R_MISSIONINTSTATUS1, \
	 	&vc_parity_fault_items, ARRAY_SIZE(vc_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx0_frm_id_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "frm_id_parity", \
		IDE_R_MISSIONINTMASK1, \
		IDE_R_MISSIONINTSTATUSSET1, \
		IDE_R_MISSIONINTSTATUS1, \
	 	&frmid_parity_fault_items, ARRAY_SIZE(frmid_parity_fault_items)),
};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
static const struct mipi_csi_tx_error_source_s tx0_dpi2ipi_idi_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "dpi2ipi_idi_dcls",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			&idi_dcls_fault_items, ARRAY_SIZE(idi_dcls_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx0_dpi2ipi_ipi_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "dpi2ipi_ipi_dcls",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			&ipi_dcls_fault_items, ARRAY_SIZE(ipi_dcls_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx1_idi_mem_raddr_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "idi_mem_raddr_parity", \
		IDE_R_MISSIONINTMASK2, \
		IDE_R_MISSIONINTSTATUSSET2, \
		IDE_R_MISSIONINTSTATUS2, \
	 	&idi_raddr_parity_fault_items, ARRAY_SIZE(idi_raddr_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx1_idi_mem_waddr_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "idi_mem_waddr_parity", \
		IDE_R_MISSIONINTMASK2, \
		IDE_R_MISSIONINTSTATUSSET2, \
		IDE_R_MISSIONINTSTATUS2, \
	 	&idi_waddr_parity_fault_items, ARRAY_SIZE(idi_waddr_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx1_ipi_mem_raddr_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "ipi_mem_raddr_parity", \
		IDE_R_MISSIONINTMASK2, \
		IDE_R_MISSIONINTSTATUSSET2, \
		IDE_R_MISSIONINTSTATUS2, \
	 	&ipi_raddr_parity_fault_items, ARRAY_SIZE(ipi_raddr_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx1_ipi_mem_waddr_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "ipi_mem_waddr_parity", \
		IDE_R_MISSIONINTMASK2, \
		IDE_R_MISSIONINTSTATUSSET2, \
		IDE_R_MISSIONINTSTATUS2, \
	 	&ipi_waddr_parity_fault_items, ARRAY_SIZE(ipi_waddr_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx1_apb_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "apb_parity", \
		IDE_R_MISSIONINTMASK2, \
		IDE_R_MISSIONINTSTATUSSET2, \
		IDE_R_MISSIONINTSTATUS2, \
	 	&apb_parity_fault_items, ARRAY_SIZE(apb_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx1_vc_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "vc_parity", \
		IDE_R_MISSIONINTMASK2, \
		IDE_R_MISSIONINTSTATUSSET2, \
		IDE_R_MISSIONINTSTATUS2, \
	 	&vc_parity_fault_items, ARRAY_SIZE(vc_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx1_frm_id_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "frm_id_parity", \
		IDE_R_MISSIONINTMASK2, \
		IDE_R_MISSIONINTSTATUSSET2, \
		IDE_R_MISSIONINTSTATUS2, \
	 	&frmid_parity_fault_items, ARRAY_SIZE(frmid_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx1_dpi2ipi_idi_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "dpi2ipi_idi_dcls",
			IDE_R_MISSIONINTMASK2,
			IDE_R_MISSIONINTSTATUSSET2,
			IDE_R_MISSIONINTSTATUS2,
			&idi_dcls_fault_items, ARRAY_SIZE(idi_dcls_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx1_dpi2ipi_ipi_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "dpi2ipi_ipi_dcls",
			IDE_R_MISSIONINTMASK2,
			IDE_R_MISSIONINTSTATUSSET2,
			IDE_R_MISSIONINTSTATUS2,
			&ipi_dcls_fault_items, ARRAY_SIZE(ipi_dcls_fault_items)),
};
#endif

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
static const struct mipi_csi_tx_error_source_s tx0_dpi2idi_dcls_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "dpi2idi_dcls",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			&dpi2idi_dcls_fault_items, ARRAY_SIZE(dpi2idi_dcls_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx0_idimem_odd_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "idimem_odd_parity",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			&idimem_odd_parity_fault_items, ARRAY_SIZE(idimem_odd_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx0_idimem_evn_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "idimem_evn_parity",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			&idimem_evn_parity_fault_items, ARRAY_SIZE(idimem_evn_parity_fault_items)),
};

static const struct mipi_csi_tx_error_source_s tx0_dpi2idi_parity_source[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_SOURCE(0, "dpi2idi_parity",
			IDE_R_MISSIONINTMASK1,
			IDE_R_MISSIONINTSTATUSSET1,
			IDE_R_MISSIONINTSTATUS1,
			&dpi2idi_parity_fault_items, ARRAY_SIZE(dpi2idi_parity_fault_items)),
};
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct mipi_csi_tx_error_desp_s mipi_csi_tx0_error_table[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_INT, 1,\
			"mipi_csi_tx0_diag_interrupt", \
			MIPI_CSI_TX0_DIAG_INT_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_interrupt_source), &diag_interrupt_source, \
			diag_int_fault_parse_cb, \
			NULL, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT0, 1, \
			"mipi_csi_tx0_diag_fault0", \
			MIPI_CSI_TX0_DIAG_FAULT0_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault0_source), &diag_fault0_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT1, 1, \
			"mipi_csi_tx0_diag_fault1", \
			MIPI_CSI_TX0_DIAG_FAULT1_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault1_source), &diag_fault1_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT2, 1, \
			"mipi_csi_tx0_diag_fault2", \
			MIPI_CSI_TX0_DIAG_FAULT2_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault2_source), &diag_fault2_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT3, 1, \
			"mipi_csi_tx0_diag_fault3", \
			MIPI_CSI_TX0_DIAG_FAULT3_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault3_source), &diag_fault3_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT4, 1, \
			"mipi_csi_tx0_diag_fault4", \
			MIPI_CSI_TX0_DIAG_FAULT4_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault4_source), &diag_fault4_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT5, 1, \
			"mipi_csi_tx0_diag_fault5", \
			MIPI_CSI_TX0_DIAG_FAULT5_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault5_source), &diag_fault5_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT6, 1, \
			"mipi_csi_tx0_diag_fault6", \
			MIPI_CSI_TX0_DIAG_FAULT6_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault6_source), &diag_fault6_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT7, 1, \
			"mipi_csi_tx0_diag_fault7", \
			MIPI_CSI_TX0_DIAG_FAULT7_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault7_source), &diag_fault7_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_IDI_RMEM_PARITY, 1, \
			"mipi_csi_tx0_idi_mem_raddr_parity", \
			MIPI_CSI_TX0_IDI_RMEM_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx0_idi_mem_raddr_source), &tx0_idi_mem_raddr_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_IPI_RMEM_PARITY, 1, \
			"mipi_csi_tx0_ipi_mem_raddr_parity", \
			MIPI_CSI_TX0_IPI_RMEM_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx0_ipi_mem_raddr_source), &tx0_ipi_mem_raddr_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_IDI_WMEM_PARITY, 1, \
			"mipi_csi_tx0_idi_mem_waddr_parity", \
			MIPI_CSI_TX0_IDI_WMEM_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx0_idi_mem_waddr_source), &tx0_idi_mem_waddr_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_IPI_WMEM_PARITY, 1, \
			"mipi_csi_tx0_ipi_mem_waddr_parity", \
			MIPI_CSI_TX0_IPI_WMEM_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx0_ipi_mem_waddr_source), &tx0_ipi_mem_waddr_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DPI2IDI_DCLS, 1, \
			"mipi_csi_tx0_dpi2idi_dcls", \
			MIPI_CSI_TX0_DIAG_DPI2IDI_DCLS_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx0_dpi2idi_dcls_source), &tx0_dpi2idi_dcls_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_IDIMEM_ODD_PARITY, 1, \
			"mipi_csi_tx0_idimem_odd_parity", \
			MIPI_CSI_TX0_DIAG_IDIMEM_ODDPARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx0_idimem_odd_parity_source), &tx0_idimem_odd_parity_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_IDIMEM_EVN_PARITY, 1, \
			"mipi_csi_tx0_idimem_evn_parity", \
			MIPI_CSI_TX0_DIAG_IDIMEM_EVNPARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx0_idimem_evn_parity_source), &tx0_idimem_evn_parity_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_APB_OUT_PARITY, 1, \
			"mipi_csi_tx0_apb_output_parity", \
			MIPI_CSI_TX0_APB_OUT_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx0_apb_parity_source), &tx0_apb_parity_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_VC_REG_PARITY, 1, \
			"mipi_csi_tx0_vc_reg_parity_error", \
			MIPI_CSI_TX0_VC_REG_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx0_vc_parity_source), &tx0_vc_parity_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_FRMID_REG_PARITY, 1, \
			"mipi_csi_tx0_frmid_reg_parity_error", \
			MIPI_CSI_TX0_FRMID_REG_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx0_frm_id_parity_source), &tx0_frm_id_parity_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DPI2IPI_IDI_DCLS_ERR, 1, \
			"dpi2ipi0_idi_dcls_error",
			MIPI_CSI_TX0_IDI_LOCKSTEP_ERR,
			NCF_LEVEL,
			ARRAY_SIZE(tx0_dpi2ipi_idi_dcls_source), &tx0_dpi2ipi_idi_dcls_source,
			tx_wrapper_csi_fault_parse_cb, tx_wrapper_csi_inject_cb,
			tx_wrapper_csi_fault_clear_cb, NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DPI2IPI_IPI_DCLS_ERR, 1, \
			"dpi2ipi0_ipi_dcls_error",
			MIPI_CSI_TX0_IPI_LOCKSTEP_ERR,
			NCF_LEVEL,
			ARRAY_SIZE(tx0_dpi2ipi_ipi_dcls_source), &tx0_dpi2ipi_ipi_dcls_source,
			tx_wrapper_csi_fault_parse_cb, tx_wrapper_csi_inject_cb,
			tx_wrapper_csi_fault_clear_cb, NULL),
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DPI2IDI_PARITY_ERR, 1, \
			"dpi2idi_dcls_error",
			MIPI_CSI_TX0_DIAG_DPI2IDI_PARITY_ERRCODE,
			NCF_LEVEL,
			ARRAY_SIZE(tx0_dpi2idi_parity_source), &tx0_dpi2idi_parity_source,
			tx_wrapper_csi_fault_parse_cb, tx_wrapper_csi_inject_cb,
			tx_wrapper_csi_fault_clear_cb, NULL),
#endif
};

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct mipi_csi_tx_error_desp_s mipi_csi_tx1_error_table[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_INT, 1, \
			"mipi_csi_tx1_diag_interrupt", \
			MIPI_CSI_TX1_DIAG_INT_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_interrupt_source), &diag_interrupt_source, \
			diag_int_fault_parse_cb, \
			NULL, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT0, 1, \
			"mipi_csi_tx1_diag_fault0", \
			MIPI_CSI_TX1_DIAG_FAULT0_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault0_source), &diag_fault0_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT1, 1, \
			"mipi_csi_tx1_diag_fault1", \
			MIPI_CSI_TX1_DIAG_FAULT1_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault1_source), &diag_fault1_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT2, 1, \
			"mipi_csi_tx1_diag_fault2", \
			MIPI_CSI_TX1_DIAG_FAULT2_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault2_source), &diag_fault2_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT3, 1, \
			"mipi_csi_tx1_diag_fault3", \
			MIPI_CSI_TX1_DIAG_FAULT3_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault3_source), &diag_fault3_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT4, 1, \
			"mipi_csi_tx1_diag_fault4", \
			MIPI_CSI_TX1_DIAG_FAULT4_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault4_source), &diag_fault4_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT5, 1, \
			"mipi_csi_tx1_diag_fault5", \
			MIPI_CSI_TX1_DIAG_FAULT5_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault5_source), &diag_fault5_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT6, 1, \
			"mipi_csi_tx1_diag_fault6", \
			MIPI_CSI_TX1_DIAG_FAULT6_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault6_source), &diag_fault6_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DIAG_FAULT7, 1, \
			"mipi_csi_tx1_diag_fault7", \
			MIPI_CSI_TX1_DIAG_FAULT7_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(diag_fault7_source), &diag_fault7_source, \
			diag_int_fault_parse_cb, \
			diag_int_fault_inject_cb, \
			diag_int_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_IDI_RMEM_PARITY, 1, \
			"mipi_csi_tx1_idi_mem_raddr_parity", \
			MIPI_CSI_TX1_IDI_RMEM_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx1_idi_mem_raddr_source), &tx1_idi_mem_raddr_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_IPI_RMEM_PARITY, 1, \
			"mipi_csi_tx1_ipi_mem_raddr_parity", \
			MIPI_CSI_TX1_IPI_RMEM_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx1_ipi_mem_raddr_source), &tx1_ipi_mem_raddr_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_IDI_WMEM_PARITY, 1, \
			"mipi_csi_tx1_idi_mem_waddr_parity", \
			MIPI_CSI_TX1_IDI_WMEM_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx1_idi_mem_waddr_source), &tx1_idi_mem_waddr_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_IPI_WMEM_PARITY, 1, \
			"mipi_csi_tx1_ipi_mem_waddr_parity", \
			MIPI_CSI_TX1_IPI_WMEM_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx1_ipi_mem_waddr_source), &tx1_ipi_mem_waddr_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_APB_OUT_PARITY, 1, \
			"mipi_csi_tx1_apb_output_parity", \
			MIPI_CSI_TX1_APB_OUT_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx1_apb_parity_source), &tx1_apb_parity_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_VC_REG_PARITY, 1, \
			"mipi_csi_tx1_vc_reg_parity_error", \
			MIPI_CSI_TX1_VC_REG_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx1_vc_parity_source), &tx1_vc_parity_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_FRMID_REG_PARITY, 1, \
			"mipi_csi_tx1_frmid_reg_parity_error", \
			MIPI_CSI_TX1_FRMID_REG_PARITY_ERRCODE, \
			NCF_LEVEL, \
			ARRAY_SIZE(tx1_frm_id_parity_source), &tx1_frm_id_parity_source, \
			tx_wrapper_csi_fault_parse_cb, \
			tx_wrapper_csi_inject_cb, \
			tx_wrapper_csi_fault_clear_cb, \
			NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DPI2IPI_IDI_DCLS_ERR, 1, \
		"dpi2ipi1_idi_dcls_error",
		MIPI_CSI_TX1_IDI_LOCKSTEP_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx0_dpi2ipi_idi_dcls_source), &tx1_dpi2ipi_idi_dcls_source,
		tx_wrapper_csi_fault_parse_cb, tx_wrapper_csi_inject_cb,
		tx_wrapper_csi_fault_clear_cb, NULL),

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	MIPI_CSI_TX_ERR_D(CSI_TX_DPI2IPI_IPI_DCLS_ERR, 1, \
		"dpi2ipi1_ipi_dcls_error",
		MIPI_CSI_TX1_IPI_LOCKSTEP_ERR,
		NCF_LEVEL,
		ARRAY_SIZE(tx0_dpi2ipi_ipi_dcls_source), &tx1_dpi2ipi_ipi_dcls_source,
		tx_wrapper_csi_fault_parse_cb, tx_wrapper_csi_inject_cb,
		tx_wrapper_csi_fault_clear_cb, NULL),
};
#endif

static uint32_t mipi_csi_stl_read_mipi_reg(void *regbase, enum mipi_csi_dev_reg_name reg)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	return mipitx_read_reg(regbase, mipi_csi_dev_regs[reg].offset);
}

static void mipi_csi_stl_write_mipi_reg(uint32_t id, struct mipi_csi_tx_stl_priv_s *stl, enum mipi_csi_dev_reg_name reg, uint32_t value)
{
	uint32_t readback_val = 0;
	struct fchm_info fchm_err = { 0 };
	uint32_t i = 0;

	MIPI_DBG("[P%d]write [0x%x] [0x%x]\n", id, mipi_csi_dev_regs[reg].offset, value);

	if (0 == g_reg_writecheck) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		mipitx_write_reg(stl->iomem, mipi_csi_dev_regs[reg].offset, value);
	} else {
		for (i = 0; i < (uint32_t)REG_WRITE_CHECK_TIME; i++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			mipitx_write_reg(stl->iomem, mipi_csi_dev_regs[reg].offset, value);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			readback_val = mipitx_read_reg(stl->iomem, mipi_csi_dev_regs[reg].offset);

			if (readback_val == value) {
				/* update reg value record */
				break;
			}
		}

		if (REG_WRITE_CHECK_TIME == i) {
			MIPI_ERR("[P%d]write-readback ckecking failed:[0x%x] wish[0x%x] but[0x%x].\n",
			id, mipi_csi_dev_regs[reg].offset, value, readback_val);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			diag_send_event_hardware(stl->module_id, EventId_RBackErr, NCF_LEVEL, EventStaFail, &fchm_err);
		}
	}
}

static uint32_t  mipi_csi_stl_read_ide_reg(enum ide_reg_name r)
{
	uint32_t val = 0;
	const struct ide_reg_info_t *info = &ide_regs[r];
	volatile uint32_t *ptr_reg;
	void __iomem *reg_base = ide_get_ioreg_addr();

	if (reg_base == NULL) {
		MIPI_ERR("[MIPITX STL]IDE base addr is NULL\n");
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		ptr_reg = (volatile uint32_t *)(reg_base + info->offset);
		val = readl(ptr_reg);
	}

	return val;
}

static void mipi_csi_stl_write_ide_reg(struct mipi_csi_tx_stl_priv_s *stl, enum ide_reg_name r, uint32_t v)
{
	const struct ide_reg_info_t *info = &ide_regs[r];
	volatile uint32_t *ptr_reg;
	uint32_t readback_val = 0;
	struct fchm_info fchm_err = { 0 };
	uint32_t i = 0;
	void __iomem *reg_base = NULL;
	uint64_t flags;
	osal_raw_spinlock_t *ide_hw_lock = ide_get_hw_lock();

	osal_raw_spin_lock_irqsave(ide_hw_lock, &flags);
	reg_base = ide_get_ioreg_addr();
	if (reg_base == NULL) {
		osal_raw_spin_unlock_irqrestore(ide_hw_lock, &flags);
		MIPI_ERR("[MIPITX STL]IDE base addr is NULL\n");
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
			MIPI_ERR("[P%d]write-readback ckecking failed:[%pK] wish[0x%x] but[0x%x].\n",
			stl->port, ptr_reg, v, readback_val);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			diag_send_event_hardware(stl->module_id, EventId_RBackErr, NCF_LEVEL, EventStaFail, &fchm_err);
		}
	}

	MIPI_DBG("[MIPI TX STL]wirte ide [0x%x] vaule[%x]\n", info->offset, v);
}

__attribute__((unused)) static uint32_t mipi_csi_stl_read_ide_field(enum ide_field_name f)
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
#ifdef __linux__
		MIPI_ERR("[MIPITX STL]IDE base addr is NULL\n");
#endif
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

static void mipi_csi_stl_write_ide_field(enum ide_field_name f, uint32_t v)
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
		osal_raw_spin_unlock_irqrestore(ide_hw_lock, &flags);
		MIPI_ERR("[MIPITX STL]IDE base addr is NULL\n");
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

static void mipi_csi_stl_write_ide_fusa_mask(struct mipi_csi_tx_stl_priv_s *stl, enum ide_reg_name r, uint32_t enable, uint32_t mask)
{
	const struct ide_reg_info_t *info = &ide_regs[r];
	volatile uint32_t *ptr_reg;
	uint32_t val = 0;
	void __iomem *reg_base = NULL;
	uint64_t flags;
	osal_raw_spinlock_t *ide_hw_lock = ide_get_hw_lock();

	reg_base = ide_get_ioreg_addr();
	if (reg_base == NULL) {
		MIPI_ERR("[MIPITX STL]IDE base addr is NULL\n");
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

	MIPI_DBG("[MIPI TX STL]wirte ide fusa mask [0x%x] mask[%x] val[%x]\n", info->offset, mask, val);
}

static struct mipi_csi_tx_error_desp_s *mipi_csi_tx_get_error_desp(struct mipi_csi_tx_stl_priv_s *stl, uint16_t code)
{
	struct mipi_csi_tx_error_desp_s *desp = NULL;
	uint32_t i;

	if (IS_ERR_OR_NULL(stl)) {
		MIPI_ERR("[P%d]stl pointer is invalid\n", stl->port);

		return NULL;
	}

	if (IS_ERR_OR_NULL(stl->err_info)) {
		MIPI_ERR("[P%d]stl err info is invalid\n", stl->port);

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

static void mipi_csi_err_source_parse(uint32_t err_source, uint32_t *src_id, uint32_t *item_id)
{
	*src_id = err_source / 100U;
	*item_id = err_source % 100U;
}

/**
 * @NO{S12E01C07}
 * @ASIL{B}
 * @brief diag interrupt fault parse
 *
 * @param[in] data: fault source data
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
 //coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t diag_int_fault_parse_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_tx_stl_priv_s *stl = (struct mipi_csi_tx_stl_priv_s *)data;
	void *regbase = NULL;
	uint32_t i, j, is_fault = 0;
	uint32_t fault_status;
	struct mipi_csi_tx_error_source_s *src;
	struct mipi_csi_tx_error_item_s *item;
	int32_t ret = 0;

	regbase = stl->iomem;

	MIPI_INFO("[P%d]Diag Find %d\n", stl->port, fchm_err->fchm_err_code);

	for (i = 0; i < desp->src_cnt; i++) {
		src = (struct mipi_csi_tx_error_source_s *)&desp->src_ptr[i];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		fault_status = mipi_csi_stl_read_mipi_reg(regbase, src->reg_status);
		for (j = 0; j < src->item_cnt; j++) {
			item = &src->items[j];
			if (fault_status & item->mask) {
				is_fault = 1;
				MIPI_INFO("[P%d]Find [%s] source[%s] item[%s], fault status[0x%x]\n",
						stl->port, desp->name, src->name, item->name, fault_status);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				ret = diag_send_event_hardware(stl->module_id, item->event_id, desp->err_type, EventStaFail, fchm_err);
				if (ret) {
					MIPI_ERR("[P%d]Send %s error failed[%d]\n", stl->port, desp->name, ret);
				}

				//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
				if (osal_test_bit((uint32_t)MIPI_CSI_DEV_INJECT_FAULT, &stl->fusa_status))
					osal_sema_up(&stl->fusa_sem);

			}
		}
	}

	if (0U == is_fault) {
		MIPI_ERR("[P%d]No match error source, fchm_id=%d, err_code=%d\n",stl->port,
				fchm_err->fchm_id, fchm_err->fchm_err_code);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_IPStatusMismatchErr, NCF_LEVEL, EventStaFail, fchm_err);
		if (ret) {
			MIPI_ERR("[P%d]Send EventId_IPStatusMismatchErr EventStaSuccess failed[%d]\n", stl->port, ret);
		}

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_IPStatusMismatchErr, NCF_LEVEL, EventStaSuccess, fchm_err);
		if (ret) {
			MIPI_ERR("[P%d]Send EventId_IPStatusMismatchErr EventStaSuccess failed[%d]\n", stl->port, ret);
		}
	}

	return 0;
}

static int32_t diag_int_fault_inject_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct diag_cb_info* info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_tx_stl_priv_s *stl = (struct mipi_csi_tx_stl_priv_s *)data;
	struct mipi_csi_tx_error_source_s *src;
	struct mipi_csi_tx_error_item_s *item;
	uint32_t src_id = 0, item_id = 0;

	mipi_csi_err_source_parse(info->err_source_id, &src_id, &item_id);

	if (src_id >= desp->src_cnt) {
		MIPI_ERR("[P%d]%s error only has %d source,but inject index %d\n",
		 		stl->port,
				desp->name,
				desp->src_cnt,
				src_id);
		return -EINVAL;
	}

	src = &desp->src_ptr[src_id];

	if (item_id >= src->item_cnt) {
		MIPI_ERR("[P%d]%s source only has %d item,but inject index %d\n",
				stl->port,
		 		src->name,
				src->item_cnt,
				item_id);
		return -EINVAL;
	}
	item = &src->items[item_id];

	MIPI_DBG("INJECT source[%s] item[%s]\n", src->name, item->name);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_csi_stl_write_mipi_reg(stl->port, stl, src->reg_set, item->mask);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t diag_int_fault_clear_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_tx_stl_priv_s *stl = (struct mipi_csi_tx_stl_priv_s *)data;
	void *regbase = NULL;
	uint32_t i = 0, j = 0;
	uint32_t fault_status;
	struct mipi_csi_tx_error_source_s *src;
	struct mipi_csi_tx_error_item_s *item = NULL;
	int32_t is_fault = 0, ret = 0;

	regbase = stl->iomem;

	for (i = 0; i < desp->src_cnt; i++) {
		src = (struct mipi_csi_tx_error_source_s *)&desp->src_ptr[i];
		if (desp->inject_selfcheck == 1U)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_csi_stl_read_mipi_reg(regbase, src->reg_status);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		fault_status = mipi_csi_stl_read_mipi_reg(regbase, src->reg_status);
		for (j = 0; j < src->item_cnt; j++) {
			item = &src->items[j];
			if ((fault_status & item->mask)) {
				MIPI_INFO("[P%d]Send %s clear failed[%d]\n", stl->port, desp->name, fault_status);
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

	if (item != NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, item->event_id, desp->err_type, EventStaSuccess, fchm_err);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_ClearErr, desp->err_type, EventStaSuccess, fchm_err);
	}


	if (0 == ret) {
		MIPI_DBG("[P%d]Send %s clear success[%d]\n", stl->port, desp->name, ret);
	}

	return 0;
}

/**
 * @NO{S12E01C07}
 * @ASIL{B}
 * @brief diag_fault[0-7] fault parse
 *
 * @param[in] data: fault source data
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t tx_wrapper_csi_fault_parse_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_tx_stl_priv_s *stl = (struct mipi_csi_tx_stl_priv_s *)data;
	int32_t ret = 0;
	uint32_t fault_status;
	struct mipi_csi_tx_error_source_s *src;
	struct mipi_csi_tx_error_item_s *item;

	src = (struct mipi_csi_tx_error_source_s *)&desp->src_ptr[0];
	item = &src->items[0];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	fault_status = mipi_csi_stl_read_ide_reg(src->reg_status);
	if (fault_status & item->mask) {
		MIPI_INFO("[P%d]Find [%s] source[%s] item[%s], fault status[0x%x]\n",
						stl->port, desp->name, src->name, item->name, fault_status);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, item->event_id, desp->err_type, EventStaFail, fchm_err);
		if (ret) {
			MIPI_ERR("[P%d]Send %s error failed[%d]\n", stl->port, desp->name, ret);
		}
		//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
		if (osal_test_bit((uint32_t)MIPI_CSI_DEV_INJECT_FAULT, &stl->fusa_status))
			osal_sema_up(&stl->fusa_sem);

	} else {
		MIPI_ERR("[P%d]No match error source:[fchm_id=%d][err_code=%d][offset=0x%x][status=0x%x]\n",
				stl->port, fchm_err->fchm_id, fchm_err->fchm_err_code,
				src->reg_status, fault_status);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_IPStatusMismatchErr, NCF_LEVEL, EventStaFail, fchm_err);
		if (ret) {
			MIPI_ERR("[P%d]Send EventId_IPStatusMismatchErr EventStaFail failed[%d]\n", stl->port, ret);
		}

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, EventId_IPStatusMismatchErr, NCF_LEVEL, EventStaSuccess, fchm_err);
		if (ret) {
			MIPI_ERR("[P%d]Send EventId_IPStatusMismatchErr EventStaSuccess failed[%d]\n", stl->port, ret);
		}
	}


	return 0;
}

static int32_t tx_wrapper_csi_inject_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct diag_cb_info* info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_tx_stl_priv_s *stl = (struct mipi_csi_tx_stl_priv_s *)data;
	struct mipi_csi_tx_error_source_s *src;
	struct mipi_csi_tx_error_item_s *item;
	uint32_t src_id = 0, item_id = 0;

	mipi_csi_err_source_parse(info->err_source_id, &src_id, &item_id);

	if (src_id >= desp->src_cnt) {
		MIPI_ERR("[P%d]%s error only has %d source,but inject index %d\n",
				stl->port,
		 		desp->name,
				desp->src_cnt,
				src_id);
		return -EINVAL;
	}

	src = &desp->src_ptr[src_id];

	if (item_id >= src->item_cnt) {
		MIPI_ERR("[P%d]%s source only has %d item,but inject index %d\n",
				stl->port,
		 		src->name,
				src->item_cnt,
				item_id);
		return -EINVAL;
	}
	item = &src->items[item_id];

	MIPI_DBG("INJECT source[%s] item[%s]\n", src->name, item->name);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_031615
	mipi_csi_stl_write_ide_reg(stl, src->reg_set, item->mask);

	return 0;
}

static int32_t tx_wrapper_csi_fault_clear_cb(void *data,
		 struct mipi_csi_tx_error_desp_s *desp,
		 struct fchm_info *fchm_err)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_tx_stl_priv_s *stl = (struct mipi_csi_tx_stl_priv_s *)data;
	int32_t ret = 0;
	uint32_t fault_status;
	struct mipi_csi_tx_error_source_s *src;
	struct mipi_csi_tx_error_item_s *item;

	src = (struct mipi_csi_tx_error_source_s *)&desp->src_ptr[0];
	item = &src->items[0];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_csi_stl_write_ide_reg(stl, src->reg_status, item->mask);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	fault_status = mipi_csi_stl_read_ide_reg(src->reg_status);
	if (0U == (fault_status & item->mask)) {
		if (desp->inject_selfcheck == 1U) {
			desp->inject_selfcheck = 0;
			return 0;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(stl->module_id, item->event_id, desp->err_type, EventStaSuccess, fchm_err);
		if (ret) {
			MIPI_ERR("[P%d]Send %s clear success[%d]\n", stl->port, desp->name, ret);
		}
	} else {
		MIPI_ERR("[P%d]Clear %s status failed[%d]\n",stl->port, desp->name, fault_status);
		ret = -EFAULT;
	}

	return ret;
}

/**
 * @NO{S12E01C07}
 * @ASIL{B}
 * @brief FCHM interrupt callback function for mipi csi-tx module
 *
 * @param[in] dev: mipi csi-tx device data
 * @param[in] info: diagnose information
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_mipi_csi_tx_stl_callback(void *dev, struct diag_cb_info* cb_info)
{
	struct fchm_info fchm_err;
	struct mipi_csi_tx_error_desp_s *desp;
	struct mipi_csi_tx_stl_priv_s *stl;

	if (dev == NULL || cb_info == NULL) {
		MIPI_ERR("parameters is NULL\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct mipi_csi_tx_stl_priv_s *)dev;

	memcpy(&fchm_err, &cb_info->fchm_err, sizeof(struct fchm_info));

	if (stl->module_id != cb_info->module_id) {
		MIPI_ERR("[P%d]diag info module_id[%d] not match, except[%d]\n",
		 		stl->port, cb_info->module_id, stl->module_id);
		return -EINVAL;
	}

	desp = mipi_csi_tx_get_error_desp(stl, fchm_err.fchm_err_code);
	if (desp != NULL) {
		MIPI_INFO("[P%d]Find fusa error[%s], fchm_id=%d, err_code=%d\n", stl->port,
				desp->name, fchm_err.fchm_id, fchm_err.fchm_err_code);

		if(desp->fault_parse_cb != NULL)
			desp->fault_parse_cb(stl, desp, &fchm_err);

		if (desp->fault_clear_cb != NULL)
			desp->fault_clear_cb(stl, desp, &fchm_err);
	} else {
		MIPI_ERR("[P%d]No match error code, fchm_id=%d, err_code=%d\n",stl->port,
				fchm_err.fchm_id, fchm_err.fchm_err_code);
		return -EFAULT;
	}

	return 0;
}

/**
 * @NO{S12E01C07}
 * @ASIL{B}
 * @brief mipi csi-tx self test callback
 *
 * @param[in] dev: mipi csi-tx device data
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_csi_tx_stl_selfcheck(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	uint32_t i;
	struct mipi_csi_tx_error_desp_s *err = NULL;
	struct mipi_csi_tx_stl_priv_s *stl = NULL;

	if(dev == NULL || cb_info == NULL) {
		MIPI_ERR("parameters is NULL\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct mipi_csi_tx_stl_priv_s *)dev;

	osal_set_bit(MIPI_CSI_DEV_SELFCHECK, &stl->fusa_status);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)hobot_mipi_csi_tx_clear_fusa(stl->port);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)hobot_mipi_csi_tx_enable_fusa(stl->port, 1U);

	mipi_csi_stl_write_ide_field(IDE_R_FUSA_CTRL0_F_REG_MIPI_TX0_DIAG_INT_MASK, 0x1);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	mipi_csi_stl_write_ide_field(IDE_R_FUSA_CTRL0_F_REG_MIPI_TX1_DIAG_INT_MASK, 0x1);
#endif
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i <= CSI_TX_DIAG_FAULT7; i++) {
		err = &stl->err_info[i];
		if (err->fault_inject_cb == NULL)
			continue;
		cb_info->err_source_id = 0;

		ret = err->fault_inject_cb(stl, err, cb_info);
		if (ret != 0) {
			MIPI_ERR("[P%d]selfchek inject fault failed\n", stl->port);
			return -EFAULT;
		}

		ret = osal_sema_down_timeout(&stl->fusa_sem, MIPI_DEV_INT_WAIT_MS);
		if (ret < 0) {
			MIPI_ERR("[P%d] %s selfcheck timeout\n", stl->port, err->name);
		}
	}

	for (; i < stl->err_cnt; i++) {
		err = &stl->err_info[i];
		if (err->fault_inject_cb == NULL)
			continue;
		cb_info->err_source_id = 0;
		ret = err->fault_inject_cb(stl, err, cb_info);
		if (ret != 0) {
			MIPI_ERR("[P%d]selfchek inject fault failed\n", stl->port);
			return -EFAULT;
		}

		ret = osal_sema_down_timeout(&stl->fusa_sem, MIPI_DEV_INT_WAIT_MS);
		if (ret < 0) {
			MIPI_ERR("[P%d] %s selfcheck timeout\n", stl->port, err->name);
		}
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)hobot_mipi_csi_tx_disable_fusa(stl->port);

	osal_clear_bit(MIPI_CSI_DEV_SELFCHECK, &stl->fusa_status);

	MIPI_INFO("[P%d] STL selfcheck success\n", stl->port);

	return ret;
}

/**
 * @NO{S12E01C07}
 * @ASIL{B}
 * @brief mipi csi tx clear self test status callback
 *
 * @param[in] dev: mipi csi tx device data
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_mipi_csi_tx_stl_fault_clear(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	struct mipi_csi_tx_error_desp_s *desp;
	struct mipi_csi_tx_stl_priv_s *stl;

	if(dev == NULL || cb_info == NULL) {
		MIPI_ERR("parameters is NULL\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct mipi_csi_tx_stl_priv_s *)dev;
	desp = mipi_csi_tx_get_error_desp(stl, cb_info->fchm_err.fchm_err_code);
	if (desp != NULL) {
		if(desp->fault_clear_cb != NULL) {
			ret = desp->fault_clear_cb(stl, desp, &cb_info->fchm_err);
			if(ret) {
				MIPI_ERR("[P%d][%s]clear fault failed\n", stl->port, desp->name);
				return ret;
			}
		}
	} else {
		MIPI_ERR("[P%d]Unexpect error clear, fchm_id=%d, err_code=%d\n",stl->port,
				cb_info->fchm_err.fchm_id, cb_info->fchm_err.fchm_err_code);
		ret = -EFAULT;
	}

	if (osal_test_bit((uint32_t)MIPI_CSI_DEV_SELFCHECK, &stl->fusa_status))
		osal_sema_up(&stl->fusa_sem);

	return ret;
}

/**
 * @NO{S12E01C07}
 * @ASIL{B}
 * @brief mipi csi_tx fault injection callback
 *
 * @param[in] dev: mipi csi_tx device data
 * @param[in] buf: mipi csi_tx fault injection option
 * @param[in] count: buffer count
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
 //coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t hobot_mipi_csi_tx_stl_fault_injection(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	struct mipi_csi_tx_stl_priv_s *stl;
	struct mipi_csi_tx_error_desp_s *desp;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	uint32_t diag_main_mask[MAX_MIPI_TX] = {IDE_R_FUSA_CTRL0_F_REG_MIPI_TX0_DIAG_INT_MASK, IDE_R_FUSA_CTRL0_F_REG_MIPI_TX1_DIAG_INT_MASK};
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	uint32_t diag_main_mask[MAX_MIPI_TX] = {IDE_R_FUSA_CTRL0_F_REG_MIPI_TX0_DIAG_INT_MASK};
#endif

	if(dev == NULL || cb_info == NULL) {
		MIPI_ERR("parameters is NULL\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct mipi_csi_tx_stl_priv_s *)dev;

	desp = mipi_csi_tx_get_error_desp(stl, cb_info->fchm_err.fchm_err_code);
	if (desp != NULL) {
		if(desp->fault_inject_cb != NULL) {
			MIPI_INFO("[P%d]begin inject %s\n", stl->port, desp->name);

			osal_set_bit(MIPI_CSI_DEV_INJECT_FAULT, &stl->fusa_status);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)hobot_mipi_csi_tx_clear_fusa(stl->port);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)hobot_mipi_csi_tx_enable_fusa(stl->port, 1U);
			mipi_csi_stl_write_ide_field(diag_main_mask[stl->port], 0x1);

			ret = desp->fault_inject_cb(stl, desp, cb_info);
			if(ret) {
				MIPI_ERR("[P%d][%s]fault inject failed\n", stl->port, desp->name);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				(void)hobot_mipi_csi_tx_disable_fusa(stl->port);
				osal_clear_bit(MIPI_CSI_DEV_INJECT_FAULT, &stl->fusa_status);

				return -EFAULT;
			}

			(void)osal_sema_down_timeout(&stl->fusa_sem, MIPI_DEV_INT_WAIT_MS);

			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)hobot_mipi_csi_tx_disable_fusa(stl->port);
			osal_clear_bit(MIPI_CSI_DEV_INJECT_FAULT, &stl->fusa_status);

			MIPI_INFO("[P%d]finish inject %s\n", stl->port, desp->name);
		}
	} else {
		MIPI_ERR("[P%d]Unexpect error inject, fchm_id=%d, err_code=%d\n",stl->port,
				cb_info->fchm_err.fchm_id, cb_info->fchm_err.fchm_err_code);
		ret = -EFAULT;
	}

	return ret;
}

/**
 * @NO{S12E01C07}
 * @ASIL{B}
 * @brief Runtime check of D-PHY
 *
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
__attribute__((unused)) static int32_t hobot_mipi_csi_tx_phy_status_check(void)
{
	return 0;
}

__attribute__((unused)) static int32_t hobot_mipi_csi_tx_fifo_full_check(struct mipi_csi_tx_stl_priv_s *stl)
{
	int32_t ret = 0;
	uint32_t ipi_fifo, idi_fifo;
	struct fchm_info fchm_err = { 0 };
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	ipi_fifo = mipi_csi_stl_read_mipi_reg(stl, MIPI_CSI_DEV_R_IPI_FIFO_STATUS);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	idi_fifo = mipi_csi_stl_read_mipi_reg(stl, MIPI_CSI_DEV_R_IDI_FIFO_STATUS);

	if (((ipi_fifo & (MIPI_CSI_TX_HD_FIFO_FULL| MIPI_CSI_TX_PL_FIFO_FULL)) != 0U))
	{
		MIPI_ERR("[P%d] IPI FIFO full ,status[%d]\n", stl->port, ipi_fifo);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		diag_send_event_hardware(stl->module_id, EventId_FifoErr, NCF_LEVEL, EventStaFail, &fchm_err);
		ret = -1;
	}
	if((idi_fifo & (MIPI_CSI_TX_HD_FIFO_FULL | MIPI_CSI_TX_PL_FIFO_FULL)) != 0U) {
		MIPI_ERR("[P%d] IDI FIFO full ,status[%d]\n", stl->port, idi_fifo);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		diag_send_event_hardware(stl->module_id, EventId_FifoErr, NCF_LEVEL, EventStaFail, &fchm_err);
		ret = -1;
	}

	MIPI_ERR("[P%d]fifo full check %s",stl->port, (ret != 0) ? "error" : "done");

	return ret;
}

__attribute__((unused)) static int32_t hobot_mipi_csi_tx_fifo_full_empty(struct mipi_csi_tx_stl_priv_s *stl)
{
	int32_t ret = 0;
	uint32_t ipi_fifo, idi_fifo;
	struct fchm_info fchm_err = { 0 };
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	ipi_fifo = mipi_csi_stl_read_mipi_reg(stl, MIPI_CSI_DEV_R_IPI_FIFO_STATUS);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	idi_fifo = mipi_csi_stl_read_mipi_reg(stl, MIPI_CSI_DEV_R_IDI_FIFO_STATUS);

	if (((ipi_fifo & (MIPI_CSI_TX_HD_FIFO_EMPTYZ| MIPI_CSI_TX_PL_FIFO_EMPTYZ)) != 0U))
	{
		MIPI_ERR("[P%d] IPI FIFO empty ,status[%d]\n", stl->port, ipi_fifo);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		diag_send_event_hardware(stl->module_id, EventId_FifoErr, NCF_LEVEL, EventStaFail, &fchm_err);
		ret = -1;
	}
	if((idi_fifo & (MIPI_CSI_TX_HD_FIFO_EMPTYZ | MIPI_CSI_TX_PL_FIFO_EMPTYZ)) != 0U) {
		MIPI_ERR("[P%d] IDI FIFO empty ,status[%d]\n", stl->port, ipi_fifo);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		diag_send_event_hardware(stl->module_id, EventId_FifoErr, NCF_LEVEL, EventStaFail, &fchm_err);
		ret = -1;
	}

	MIPI_ERR("[P%d]fifo full check %s",stl->port, (ret != 0) ? "error" : "done");

	return ret;
}

static int32_t hobot_mipi_csi_tx_periodic_check(void *dev, struct diag_cb_info* cb_info)
{
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	uint32_t check_value = 0u;
	struct mipi_csi_tx_stl_priv_s *stl;

	if(dev == NULL) {
		MIPI_ERR("dev parameters is NULL\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	stl = (struct mipi_csi_tx_stl_priv_s *)dev;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	check_value = mipi_csi_stl_read_mipi_reg(stl->iomem, MIPI_CSI_DEV_R_VERSION);
	if (check_value != stl->csi_dev_version) {
		MIPI_ERR("[P%d]STL periodic check CSI_VERSION failed except[%d] actual[%d]\n",stl->port,
				stl->csi_dev_version, check_value);

		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]STL periodic check CSI_VERSION[%d] success\n", stl->port, check_value);

	return 0;
}

static int32_t mipi_err_is_idi_path(int32_t port, uint16_t code)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (code == (uint16_t)(MIPI_CSI_TX0_IDI_RMEM_PARITY_ERRCODE - IDI_MEM_PARITY_ERRCODE_OFFSET * port))
		return 1;
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (code == (uint16_t)(MIPI_CSI_TX0_IDI_WMEM_PARITY_ERRCODE - IDI_MEM_PARITY_ERRCODE_OFFSET * port))
		return 1;
#endif
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (code == (uint16_t)(MIPI_CSI_TX0_VC_REG_PARITY_ERRCODE + IDI_PATH_ERRCODE_OFFSET * port))
		return 1;
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (code == (uint16_t)(MIPI_CSI_TX0_FRMID_REG_PARITY_ERRCODE + IDI_PATH_ERRCODE_OFFSET * port))
		return 1;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (code == (uint16_t)(MIPI_CSI_TX0_IDI_LOCKSTEP_ERR - IDI_DCLS_ERRCODE_OFFSET * port))
		return 1;
#endif
	return 0;
}

static int32_t hobot_mipi_csi_tx_enable_fusa(int32_t port, uint32_t all)
{
	struct mipi_csi_tx_stl_priv_s *stl = NULL;
	void __iomem *base = NULL;
	uint32_t i, j, k, val;
	uint32_t idi_enable = 0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	uint32_t idi_reg[] = {IDE_R_MIPI_TX0_DPI2IPI, IDE_R_MIPI_TX1_DPI2IPI};
	enum ide_reg_name reg_ctrl[MAX_MIPI_TX] = {IDE_R_FUSA_CTRL0, IDE_R_FUSA_CTRL1};
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	enum ide_reg_name reg_ctrl[MAX_MIPI_TX] = {IDE_R_FUSA_CTRL0};
#endif
	struct mipi_csi_tx_error_desp_s *err = NULL;
	struct mipi_csi_tx_error_item_s *item = NULL;
	const struct mipi_csi_tx_error_source_s *src = NULL;

	if (port < 0 || port >= MAX_MIPI_TX) {
		MIPI_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_mipi_tx_stl[port];
	base = stl->iomem;

	if (osal_atomic_inc_return(&stl->fusa_enable) != 1)
		return 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_csi_stl_write_ide_reg(stl, IDE_R_PASSWORD, IDE_PASSWORD);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_csi_stl_write_ide_fusa_mask(stl, reg_ctrl[port], 1, IDE_MIPI_CSI_FUSA_CTRL_MASK);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	val = mipi_csi_stl_read_ide_reg(idi_reg[port]);
	if (0U == (val & BIT(DPI_IPI_SEL_OFFSET)))
		idi_enable = 1U;
#endif
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = (uint32_t)CSI_TX_DIAG_FAULT0; i <= CSI_TX_DIAG_FAULT7; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			val = mipi_csi_stl_read_mipi_reg(base, src->reg_mask);
			for (k = 0; k < src->item_cnt; k++) {
				item = &src->items[k];
				val |= item->mask;
			}
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_csi_stl_write_mipi_reg(stl->port, stl, src->reg_mask, val);
		}
	}

	for (; i < stl->err_cnt; i++) {
		err = &stl->err_info[i];
		if ((all == 0U) && (mipi_err_is_idi_path(port, err->code) != 0) && (idi_enable == 0U))
			continue;

		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			item = &src->items[0];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_csi_stl_write_ide_fusa_mask(stl, src->reg_mask, 1U, item->mask);
		}
	}

	return 0;
}

static int32_t hobot_mipi_csi_tx_disable_fusa(int32_t port)
{
	struct mipi_csi_tx_stl_priv_s *stl = NULL;
	void __iomem *base = NULL;
	uint32_t i, j, k, val;
	struct mipi_csi_tx_error_desp_s *err = NULL;
	const struct mipi_csi_tx_error_source_s *src = NULL;
	struct mipi_csi_tx_error_item_s *item = NULL;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	enum ide_reg_name reg_ctrl[MAX_MIPI_TX] = {IDE_R_FUSA_CTRL0, IDE_R_FUSA_CTRL1};
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	enum ide_reg_name reg_ctrl[MAX_MIPI_TX] = {IDE_R_FUSA_CTRL0};
#endif

	if (port < 0 || port >= MAX_MIPI_TX) {
		MIPI_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_mipi_tx_stl[port];
	base = stl->iomem;

	if (osal_atomic_dec_return(&stl->fusa_enable) != 0)
		return 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_csi_stl_write_ide_reg(stl, IDE_R_PASSWORD, IDE_PASSWORD);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = (uint32_t)CSI_TX_DIAG_FAULT0; i <= CSI_TX_DIAG_FAULT7; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			val = mipi_csi_stl_read_mipi_reg(base,src->reg_mask);
			for (k = 0; k < src->item_cnt; k++) {
				item = &src->items[k];
				val &= ~(item->mask);
			}
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_csi_stl_write_mipi_reg(stl->port, stl, src->reg_mask, val);
		}
	}

	for (; i < stl->err_cnt; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			item = &src->items[0];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_csi_stl_write_ide_fusa_mask(stl, src->reg_mask, 0U, item->mask);
		}
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_csi_stl_write_ide_fusa_mask(stl, reg_ctrl[port], 0, IDE_MIPI_CSI_FUSA_CTRL_MASK);

	return 0;
}

static int32_t hobot_mipi_csi_tx_clear_fusa(int32_t port)
{
	struct mipi_csi_tx_stl_priv_s *stl = NULL;
	void __iomem *base = NULL;
	uint32_t i, j;
	struct mipi_csi_tx_error_desp_s *err = NULL;
	const struct mipi_csi_tx_error_source_s *src = NULL;
	struct mipi_csi_tx_error_item_s *item = NULL;

	if (port < 0 || port >= MAX_MIPI_TX) {
		MIPI_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	stl = &g_mipi_tx_stl[port];
	base = stl->iomem;

	mipi_csi_stl_write_ide_reg(stl, IDE_R_PASSWORD, IDE_PASSWORD);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i <= CSI_TX_DIAG_FAULT7; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_csi_stl_read_mipi_reg(base, src->reg_status);
		}
	}

	for (; i < stl->err_cnt; i++) {
		err = &stl->err_info[i];
		for (j = 0; j < err->src_cnt; j++) {
			src = &err->src_ptr[j];
			item = &src->items[0];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			mipi_csi_stl_write_ide_reg(stl, src->reg_status, item->mask);
		}
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct mipi_csi_tx_fusa_ops fusa_ops = {
	.fusa_start = &hobot_mipi_csi_tx_enable_fusa,
	.fusa_stop = &hobot_mipi_csi_tx_disable_fusa,
	.fusa_clear = &hobot_mipi_csi_tx_clear_fusa,
};

static int32_t hb_mipi_csi_tx_stl_init(struct mipi_csi_tx_stl_priv_s *stl)
{
	int32_t ret = 0;
	struct diag_fusa_register *register_info = NULL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	diag_set_stl_location(stl->module_id, KERNEL_SPACE_STL);

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	register_info= (struct diag_fusa_register *)osal_kzalloc(sizeof(struct diag_fusa_register), OSAL_KMALLOC_KERNEL);
	if (IS_ERR(register_info) || register_info == NULL) {
		MIPI_ERR("[P%d]failed to alloc register info\n", stl->port);
		return -EFAULT;
	}
	register_info->module_id = stl->module_id;
	register_info->fusa_handler_cb = hobot_mipi_csi_tx_stl_callback;
	register_info->inject_cb = hobot_mipi_csi_tx_stl_fault_injection;
	register_info->selfcheck_cb = hobot_mipi_csi_tx_stl_selfcheck;
	register_info->clear_cb = hobot_mipi_csi_tx_stl_fault_clear;
	register_info->periodic_check_cb = hobot_mipi_csi_tx_periodic_check;
	register_info->data = (void *)stl;

	ret = diag_fusa_func_register(register_info);
	if (ret) {
		MIPI_ERR("[P%d]register stl fuc failed[%d]", stl->port, ret);
		osal_kfree(register_info);
		return ret;
	}
	stl->register_info = register_info;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = mipi_csi_dev_fusa_register(stl->port, &fusa_ops);
	if (ret) {
		MIPI_ERR("[P%d] Failed to register mipi csi tx fusa ops (ret = %d)\n",
			 stl->port, ret);
		diag_fusa_func_unregister(stl->module_id);
	}

	return 0;
}

static void hb_mipi_csi_tx_stl_deinit(struct mipi_csi_tx_stl_priv_s *stl)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_csi_dev_fusa_unregister(stl->port);
	diag_fusa_func_unregister(stl->module_id);
	osal_kfree(stl->register_info);
	stl->register_info = NULL;
}

/**
 * @NO{S12E01C07}
 * @ASIL{B}
 * @brief mipi csi_tx stl driver probe
 *
 * @param[in] pdev: pointor to platform_devce structure
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_mipi_csi_tx_stl_init(void)
{

	struct mipi_csi_tx_stl_priv_s *stl = NULL;
	struct mipi_csi_dev_priv_s *csi_priv = NULL;
	int32_t ret = 0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t i, j;
#else
	uint32_t i;
#endif
	void *iomem;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i < MAX_MIPI_TX; i++) {
		stl = &g_mipi_tx_stl[i];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		csi_priv = mipi_csi_get_priv_data(i);
		if (IS_ERR_OR_NULL(csi_priv)) {
			MIPI_ERR("[P%d]Failed to get mipi csi dev priv data.\n", i);
			return -ENOMEM;
		}

		iomem = csi_priv->regs;
		if (iomem == NULL) {
			MIPI_ERR("[P%d]mipi csi tx iomem get error\n", i);
			return -EINVAL;
		}

		stl->iomem = iomem;
		stl->port = i;
		if (i == 0U) {
			stl->err_info = (struct mipi_csi_tx_error_desp_s *)mipi_csi_tx0_error_table;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			stl->err_cnt = sizeof(mipi_csi_tx0_error_table) / sizeof(struct mipi_csi_tx_error_desp_s);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			stl->module_id = ModuleId_Mipitxcsi0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		} else {
			stl->err_info = (struct mipi_csi_tx_error_desp_s *)mipi_csi_tx1_error_table;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			stl->err_cnt = sizeof(mipi_csi_tx1_error_table) / sizeof(struct mipi_csi_tx_error_desp_s);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			stl->module_id = ModuleId_Mipitxcsi1;
#endif
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
		stl->csi_dev_version = mipi_csi_stl_read_mipi_reg(stl->iomem, MIPI_CSI_DEV_R_VERSION);

		osal_mutex_init(&stl->fusa_lock);
		osal_atomic_set(&stl->fusa_enable, 0);
		osal_sema_init(&stl->fusa_sem, 0);
		ret = hb_mipi_csi_tx_stl_init(stl);
		if (ret) {
			MIPI_ERR("P[%d] mipi csi tx stl init error\n", i);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
			for (j = 0; j < i; j++) {
				stl = &g_mipi_tx_stl[j];
				hb_mipi_csi_tx_stl_deinit(stl);
			}
#endif

			return ret;
		}

		// ret = mipi_csi_dev_fusa_register

		/* TODO: check fifo full err */
		#if 0
			ret = hobot_mipi_csi_tx_fifo_full_check(stl);
			if (ret) {
				MIPI_ERR("[P%d]Check fifo status error", port);
				osal_kfree(register_info);
				return ret;
			}
		#endif

	}

	return 0;
}
#ifdef __linux__
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_init(hobot_mipi_csi_tx_stl_init);
#endif

/**
 * @NO{S12E01C07}
 * @ASIL{B}
 * @brief mipi csi_tx stl driver exit
 *
 * @param[in] pdev: pointor to platform_devce structure
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void hobot_mipi_csi_tx_stl_exit(void)
{
	uint32_t i;
	struct mipi_csi_tx_stl_priv_s *stl = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0U; i < MAX_MIPI_TX; i ++) {
		stl = &g_mipi_tx_stl[i];
		hb_mipi_csi_tx_stl_deinit(stl);
	}
}
#ifdef __linux__
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_exit(hobot_mipi_csi_tx_stl_exit);

MODULE_LICENSE("GPL v2");
#endif