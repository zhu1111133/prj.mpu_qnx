/*
 * $QNXLicenseC:
 * Copyright 2023, QNX Software Systems.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"). You
 * may not reproduce, modify or distribute this software except in
 * compliance with the License. You may obtain a copy of the License
 * at: http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" basis,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

#ifndef	__IMX_CCM_H__
#define	__IMX_CCM_H__

#if 0
/* Clock source definitions */
#define IMX_OSC_24M	24000000UL

/* Target clock root coding macros */
#define IMX_CCM_SOURCE_ROOT_MASK	0xFFFF0000UL
#define IMX_CCM_SOURCE_ROOT_SHIFT	16U
#define IMX_CCM_SET_SOURCE_ROOT(x)	((x) << IMX_CCM_SOURCE_ROOT_SHIFT)
#define IMX_CCM_GET_SOURCE_ROOT(x)	(((x) & IMX_CCM_SOURCE_ROOT_MASK) >> IMX_CCM_SOURCE_ROOT_SHIFT)

#define IMX_CCM_SOURCE_DIVIDE_MASK	0xFFUL
#define IMX_CCM_SOURCE_DIVIDE_SHIFT	0U
#define IMX_CCM_SET_SOURCE_DIVIDE(x)	((x) << IMX_CCM_SOURCE_DIVIDE_SHIFT)
#define IMX_CCM_GET_SOURCE_DIVIDE(x)	(((x) & IMX_CCM_SOURCE_DIVIDE_MASK) >> IMX_CCM_SOURCE_DIVIDE_SHIFT)

typedef enum imx_ccm_clk_root_e{
	IMX_ENET_QOS = 0,
	IMX_ENET_QOS_PTP,
} imx_ccm_clk_root;

typedef enum imx_ccm_type_e{
	IMX8MP_CCM = 0,
	IMX93_CCM,
} imx_ccm_type;

struct imx_target_root {
	uint32_t target_clock_sources[8];
	uint8_t target_idx;
	uint8_t clk_gate_mapping;
};

struct imx_ccm_softc {
	struct resource *res;
	device_t dev;
	struct syscon *anatop;
	imx_ccm_type ccm_type;
};

unsigned long imx_ccm_read_clock_from_pll(uint8_t clk_root_idx);
void imx_ccm_set_clk_div(const unsigned long vco, const unsigned long dclk, uint8_t clk_root_idx);

unsigned long imx8mp_ccm_read_clock_from_pll(struct imx_ccm_softc *sc, uint8_t clk_root_idx);
void imx8mp_ccm_set_clk_div(struct imx_ccm_softc *sc, const unsigned long vco, const unsigned long dclk, uint8_t clk_root_idx);

unsigned long imx93_ccm_read_clock_from_pll(struct imx_ccm_softc *sc, uint8_t clk_root_idx);
#else
#define IMX_ENET_QOS	 0
#define IMX_ENET_QOS_PTP 0
unsigned long imx_ccm_read_clock_from_pll(uint8_t clk_root_idx);
void imx_ccm_set_clk_div(const unsigned long vco, const unsigned long dclk, uint8_t clk_root_idx);

#endif

#endif	/* __IMX_CCM_H__ */
