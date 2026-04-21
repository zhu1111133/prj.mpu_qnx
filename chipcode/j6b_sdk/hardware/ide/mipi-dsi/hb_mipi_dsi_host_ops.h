/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef __MIPI_DSI_HOST_OPS_H__
#define __MIPI_DSI_HOST_OPS_H__
#ifdef __linux__
#include <linux/types.h>
#endif
#include "hb_mipi_dsi_host.h"
#include "hb_mipi_dsi_host_hsi.h"
#include "hb_ide_wrapper_hardware.h"

#define MIPI_DSI_HOST_CFGCLK_MHZ	24000000UL
#define MIPI_DSI_HOST_APBCLK_MHZ	24000000UL
#define MIPI_DSI_HOST_REFCLK_MHZ	26000000UL
#ifdef CONFIG_DISP_SPARKLER_DEBUG
#define  MIPI_DSI_HOST_SPARKLER_CLK	6250000
#endif

void mipi_dsi_host_irq_func(uint8_t id, void *regbase, struct mipi_dsi_host_irq_t *irq);
void mipi_dsi_host_fusa_clear(uint8_t id, void *regbase);
//int32_t mipi_dsi_host_start(uint8_t id, void *regbase, struct mipi_dsi_host_cfg_t *cfg);
int32_t mipi_dsi_host_long_cmd(uint8_t id, void *regbase, struct mipi_dsi_host_long_cmd_t *long_cmd);
int32_t mipi_dsi_host_short_cmd(uint8_t id, void *regbase, struct mipi_dsi_host_short_cmd_t *short_cmd);
int32_t mipi_dsi_host_read_cmd(uint8_t id, void *regbase, struct mipi_dsi_host_read_cmd_t *read_cmd);

struct mipi_dsi_host_priv_s* hb_mipi_dsi_host_register(int32_t port,
						struct device *dev);
int32_t hb_mipi_dsi_host_unregister(struct mipi_dsi_host_priv_s *priv);
int32_t mipi_dsi_host_fusa_register(int32_t port, struct mipi_dsi_host_fusa_ops *fusa_ops);
int32_t mipi_dsi_host_fusa_unregister(int32_t port);
struct mipi_dsi_host_priv_s* mipi_dsi_host_get_priv_data(int32_t port);
int32_t mipi_dsi_host_clock_configure(struct mipi_dsi_host_priv_s *priv, struct clk* clk, uint64_t freq);
int32_t dsi_color_coding_to_ide_format(uint32_t color_coding);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
void mipi_dsi_host_cmm_ctrl(uint32_t id, uint32_t on_off);
#endif
extern struct mipi_dsi_host_hw_ops hobot_mipi_dsi_host_hw_ops;
#endif
