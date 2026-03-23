/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef MIPI_DSI_HOST_H
#define MIPI_DSI_HOST_H

#ifdef __linux__
#include <linux/types.h>
#include <linux/io.h>
#include <linux/cdev.h>
#include <linux/reset.h>
#endif

#include "osal.h"
#include "hb_mipi_tx_dphy_ops.h"
#include "hb_mipi_dsi_host_debug.h"

#define MIPI_DSI_HOST_DEV_NUM		(2)
#define MIPI_DSI_HOST_IRQNAME_MAX	(100)
#define MIPI_DSI_HOST_FCHM_NUM		(1)
/************************************************
* IOCTL Struct
************************************************/
struct mipi_dsi_host_edpi_cfg_t {
	uint16_t send_setup_packets;/* Send setup packets */
	uint16_t h_start;           /* Left most line position in the display*/
	uint16_t v_start;           /* Top horizontal pixel position in the display */
	uint16_t te;                /* Whether Tearing effect should be requested */
	uint16_t bta;               /* bta enable */
};

typedef enum {
	MIPI_DSI_HOST_DEINIT,
	MIPI_DSI_HOST_INIT,
	MIPI_DSI_HOST_START,
	MIPI_DSI_HOST_STOP
} mipi_dsi_status_e;

struct mipi_dsi_host_cfg_t {
	uint16_t enable;
	uint16_t lanes;
	uint32_t mipiclk;     /* units: Mbps*/
	uint32_t pixel_clock; /* units: khz*/
	uint16_t eotp_rx_en;
	uint16_t eotp_tx_en;
	uint16_t cntmode;

	uint16_t channel;
	uint16_t cmd_channel;
	uint16_t color_coding;
	uint8_t hsync_low;    /* 1: configures the dpihsync pin as active low*/
	uint8_t vsync_low;    /* 1: configures the dpivsync pin as active low*/
	uint8_t dataen_low;   /* 1: configures the dpidataen pin as active low*/

	uint16_t video_mode;
	uint16_t lp_cmd_en;
	uint16_t vpg;
	uint16_t width;
	uint16_t height;
	uint32_t hbp;   /* pixels*/
	uint32_t hsa;   /* pixels*/
	uint32_t hline; /* pixels*/
	uint32_t vfp;   /* lines*/
	uint32_t vbp;   /* lines*/
	uint32_t vsa;   /* lines*/

	struct mipi_dsi_host_edpi_cfg_t edpi;
};

struct mipi_dsi_host_irq_t {
	uint32_t   irq[MIPI_DSI_HOST_INT_MAX];
};

struct mipi_dsi_host_short_cmd_t {
	uint8_t vc;
	uint8_t datatype;
	uint8_t cmd;
	uint8_t para;
};

struct mipi_dsi_host_long_cmd_t {
	uint8_t vc;
	uint8_t datatype;
	uint8_t length;
	uint8_t *data;
};

struct mipi_dsi_host_read_cmd_t {
	uint8_t vc;
	uint8_t datatype;
	uint8_t cmd;
	uint8_t para;
	uint8_t rd_length;
	uint8_t *rd_data;
};

struct mipi_dsi_host_file_pri_t {
	void             *mipi_dsi_host_dev;
	uint8_t           polling;
	uint32_t          event;
	struct mipi_dsi_host_irq_t    irq;
	uint32_t          irqcnt;
	osal_spinlock_t   event_lock;
	osal_waitqueue_t  event_queue;
};

struct mipi_dsi_host_pdev_pri_t {
	struct platform_device 			*pdev;
	struct device          			*dev;
	struct cdev             		cdev;
	struct dentry         			*debugfs;
	dev_t                   		dev_id;
	uint32_t          			irq_num;
	uint8_t           			irq_name[MIPI_DSI_HOST_IRQNAME_MAX];
	struct clk            			*cfgclk;
	struct clk             			*refclk;
	struct mipi_dsi_host_file_pri_t 	*fpri;
	struct mipi_dsi_host_debug_pri_t    	debug;
	struct mipi_dsi_host_cfg_t	  	cfg;
	void __iomem           			*iomem;
	void __iomem           			*phy_iomem;
	uint64_t                		reg_addr;
	uint64_t                		reg_size;
	int32_t                     		id;
	uint32_t                		state;
#ifdef CONFIG_HOBOT_MIPI_DSI_TX_STL
	struct camsys_fchm_pin   fchm_pin[MIPI_DSI_HOST_FCHM_NUM];
#endif
};

struct mipi_dsi_host_cdev_pri_t {
	struct mipi_dsi_host_pdev_pri_t *pdev[MIPI_DSI_HOST_DEV_NUM];
	struct class 		   *class;
	struct cdev             cdev;
	int32_t                     major;
	int32_t                     minor;
	dev_t                   devno;
};

struct mipi_dsi_host_hw_ops {
	int32_t (*init)(uint8_t id, void *regbase, struct mipi_dsi_host_cfg_t *config);
	int32_t (*deinit)(uint8_t id, void *regbase);
	int32_t (*start)(uint8_t id, void *regbase, struct mipi_dsi_host_cfg_t *config);
	int32_t (*stop)(uint8_t id, void *regbase);
};

struct mipi_dsi_host_fusa_ops {
	int32_t (*fusa_start)(int32_t id);
	int32_t (*fusa_stop)(int32_t id);
	int32_t (*fusa_clear)(int32_t id);
};

struct mipi_dsi_host_priv_s {
	int32_t				port;
	void __iomem			*regs;
	struct clk			*cfgclk;
	struct clk		 	*apbclk;
	struct clk			*refclk;
	struct mipi_dsi_host_cfg_t	cfg;
	struct mipi_dsi_host_hw_ops	ops;
#ifdef __linux__
	struct reset_control		*rst;
#endif
	int32_t				irq;
	struct hobot_mipi_tx_dphy_state state;
	uint32_t			enabled;
#define MIPI_DSI_HOST_IDLE 0U
#define MIPI_DSI_HOST_USED 1U
	uint32_t			hw_status;
	uint32_t			status;
	struct device			*cur_dev;
	osal_spinlock_t			hw_lock;

	struct dentry		   	*debugfs;
	struct mipi_dsi_host_debug_pri_t debug;
	struct mipi_dsi_host_fusa_ops	fusa_ops;
	struct clk			*gp_lanebyte_clk;
};

int32_t mipi_dsi_host_fchm_register(struct mipi_dsi_host_pdev_pri_t *dpri);
#endif //MIPI_DSI_HOST_H
