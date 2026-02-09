/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HB_MIPI_CSI_DEVICE_H
#define HB_MIPI_CSI_DEVICE_H

#ifdef __linux__
#include <linux/reset.h>
#elif defined(HOBOT_MCU_CAMSYS)
#include <camsys_common.h>
#endif
#include <osal.h>

#include "hb_mipi_tx_dphy_ops.h"
#include "hb_mipi_common.h"

#ifdef CONFIG_HOBOT_MIPI_DEV_MAX_NUM
#define MIPITX_DEV_MAX_NUM CONFIG_HOBOT_MIPI_DEV_MAX_NUM
#else
#define MIPITX_DEV_MAX_NUM (2)
#endif

#define MIPI_CSI_DEV_CHANNEL_NUM  (4)
#define MIPI_CSI_DEV_CHANNEL_0    (0)
#define MIPI_CSI_DEV_CHANNEL_1    (1)
#define MIPI_CSI_DEV_CHANNEL_2    (2)
#define MIPI_CSI_DEV_CHANNEL_3    (3)

#define MIPI_CSI_DEVICE_IRQNAME_MAX (100)
#define DEBUG_NUM       (32)
#define IRQ_NAME_MAX    (128)

#define MIPI_CSI_DEV_FCHM_NUM					(9)
#define MIPI_CSI_DEV1_FCHM_START				(1509)
#define MIPI_CSI_DEV0_FCHM_START				(1519)
#define FCHM_ID_MAX								(MIPI_CSI_DEV0_FCHM_START - MIPI_CSI_DEV1_FCHM_START)

enum mipi_csi_dev_irq_type_e {
	MIPI_CSI_DEV_INT_VPG,
	MIPI_CSI_DEV_INT_IDI,
	MIPI_CSI_DEV_INT_IPI,
	MIPI_CSI_DEV_INT_PHY,
	MIPI_CSI_DEV_INT_DIAG0,
	MIPI_CSI_DEV_INT_FAP_VPG,
	MIPI_CSI_DEV_INT_FAP_IDI,
	MIPI_CSI_DEV_INT_FAP_IPI,
	MIPI_CSI_DEV_INT_FAP_PHY,
	MIPI_CSI_DEV_IPI_AP_STATUS,
	MIPI_CSI_DEV_IDI_AP_STATUS,
	MIPI_CSI_DEV_AMBAAPBINTF_AP_STATUS,
	MIPI_CSI_DEV_PHY_IF_CTRL_AP_STATUS,
	MIPI_CSI_DEV_REG_BANK_AP_STATUS,
	MIPI_CSI_DEV_IPI_FIFOCTRL_AP_STATUS,
	MIPI_CSI_DEV_IDI_FIFOCTRL_AP_STATUS,
	MIPI_CSI_DEV_PKT_BUILDER_AP_STATUS,
	MIPI_CSI_DEV_ERR_HANDLER_AP_STATUS,
	MIPI_CSI_DEV_SYNC_AP_STATUS,
	MIPI_CSI_DEV_PKT_IF_AP_STATUS,
	MIPI_CSI_DEV_ECF_AP_STATUS,
	MIPI_CSI_DEV_CMU_AP_STATUS,
	MIPI_CSI_DEV_INT_MAIN,
	MIPI_CSI_DEV_INT_DIAG_MAIN,
	MIPI_CSI_DEV_INT_MAX,
};

typedef enum {
	MIPI_CSI_DEV_DEINIT,
	MIPI_CSI_DEV_INIT,
	MIPI_CSI_DEV_START,
	MIPI_CSI_DEV_STOP
} mipi_csi_status_e;

struct mipi_csi_dev_cfg_t {
	uint16_t enable;
	uint16_t lanes; //lanes mode
	uint16_t fps; //mode to fps
	uint32_t datatype; //format to csi dt
	uint32_t bpp; //format to bpp
	uint16_t mipiclk; //
	uint16_t width; //w
	uint16_t height; //h
	uint16_t linelenth; //htotal
	uint16_t framelenth; //vtotal
	uint16_t settle; //
	uint16_t vpg; //
	uint16_t ipi_lines; //vstart+1
	uint16_t channel_num; //ipi channel
	uint8_t channel_sel[MIPI_CSI_DEV_CHANNEL_NUM]; // vc
	uint8_t lpclk_mode; //
	uint8_t vpg_mode; //
	uint8_t	vpg_hsyncpkt_en; //
	uint8_t rx_select;
	uint8_t vc_mask;
	uint8_t idi_enable;
	uint8_t frmid_enable;
	uint16_t frmid_val[4];
};

struct mipi_csi_vpg_cfg_s {
	uint32_t hfp;
	uint32_t hbp;
	uint32_t hs;
	uint32_t vfp;
	uint32_t vbp;
	uint32_t vs;
};

struct mipi_csi_dev_irq_t {
	uint32_t   irq[MIPI_CSI_DEV_INT_MAX];
};

struct mipi_csi_device_ops {
	int32_t (*init)(uint32_t id, void *regbase, void *phy_regbase, struct mipi_csi_dev_cfg_t *config);
	int32_t (*deinit)(uint32_t id, void *regbase);
	int32_t (*start)(uint32_t id, void *regbase, struct mipi_csi_dev_cfg_t *config);
	int32_t (*stop)(uint32_t id, void *regbase);
	int32_t (*conn_start)(uint32_t id, void *regbase, struct mipi_csi_dev_cfg_t *config);
};

struct mipi_csi_dev_debug_pri_t {
	uint32_t			id;
	uint32_t			trace_log;
	uint32_t			irq_list[MIPI_CSI_DEV_INT_MAX];
	enum mipi_csi_dev_irq_type_e	irq_type;
	struct mipi_csi_vpg_cfg_s	vpg_cfg;
};

struct mipi_csi_tx_fusa_ops {
	int32_t (*fusa_start)(int32_t id, uint32_t all);
	int32_t (*fusa_stop)(int32_t id);
	int32_t (*fusa_clear)(int32_t id);
};

struct mipi_csi_dev_priv_s {
	int32_t				port;
	void __iomem		       *regs;
	struct clk		       *cfgclk;
	struct clk		       *ipiclk;
	struct clk		       *refclk;
	struct clk		       *apbclk;
	struct mipi_csi_dev_cfg_t	cfg;
	struct mipi_csi_device_ops	ops;
#ifdef __linux__
	struct reset_control		*rst;
#endif
	int32_t				irq;
	struct hobot_mipi_tx_dphy_state state;
#define MIPI_CSI_DEV_IDLE 0U
#define MIPI_CSI_DEV_USED 1U
	uint32_t			hw_status;
	uint32_t			status;
	struct device		       *cur_dev;
	osal_spinlock_t			hw_lock;

	struct dentry		   *debugfs;
	struct mipi_csi_dev_debug_pri_t debug;
	struct mipi_csi_tx_fusa_ops fusa_ops;
	struct clk		       *gp_lanebyte_clk;
};

#endif //HB_MIPI_CSI_DEVICE_H
