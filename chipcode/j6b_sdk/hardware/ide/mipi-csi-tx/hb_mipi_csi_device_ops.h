/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HB_MIPI_CSI_DEVICE_OPS_H
#define HB_MIPI_CSI_DEVICE_OPS_H
#ifdef __linux__
#include <linux/types.h>
#else
#include <stdint.h>
#endif
#include "hb_mipi_common.h"
#include "hb_mipi_csi_device.h"
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#include "hardware/hb_mipi_csi_device_reg.h"
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#include "hardware/hb_mipi_csi_device_reg_j6p.h"
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#include "hardware/hb_mipi_csi_device_reg_v4_j6b.h"
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define MIPI_CSI_TX_CFGCLK_MHZ		26000000UL
#else
#define MIPI_CSI_TX_CFGCLK_MHZ		24000000UL
#endif

#ifdef CONFIG_HOBOT_CHIP_J6X
#define MIPI_CSI_TX_REFCLK_MHZ		26000000UL
#else
#define MIPI_CSI_TX_REFCLK_MHZ		24000000UL
#endif

#define MIPI_CSI_TX_APBCLK_MHZ		24000000UL

#ifdef CONFIG_DISP_SPARKLER_DEBUG
#define  MIPI_DEV_SPARKLER_CLK	6250000
#endif

void mipi_csi_dev_reset_phy(uint32_t id, void *regbase);
void mipi_csi_dev_irq_func(uint32_t id);

extern uint8_t mipi_csi_dev_dphy_testdata_read(uint32_t id, void *regbase, uint16_t testcode);
extern void mipi_csi_dev_dphy_testdata(uint32_t id, void *regbase, uint16_t testcode, uint8_t testdata);
struct mipi_csi_dev_priv_s* mipi_csi_get_priv_data(int32_t port);
struct mipi_csi_dev_priv_s *mipi_csi_dev_register(int32_t port,
						  struct device *dev);
int32_t mipi_csi_dev_fusa_register(int32_t port, struct mipi_csi_tx_fusa_ops *ops);
int32_t mipi_csi_dev_fusa_unregister(int32_t port);
int32_t mipi_csi_dev_unregister(struct mipi_csi_dev_priv_s *priv);
int32_t mipi_csi_clock_configure(struct mipi_csi_dev_priv_s *priv, struct clk* clk, uint64_t freq);
uint32_t mipi_csi_dev_get_ipi_fifo_status(int32_t port, void *regbase);
uint32_t mipi_csi_dev_get_idi_fifo_status(int32_t port, void *regbase);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
void mipi_csi_dev_cmm_assert_ctrl(uint32_t id, uint32_t on_off);
#endif
extern struct mipi_csi_device_ops mipi_csi_dev_ops;
#endif //HB_MIPI_CSI_DEVICE_OPS_H
