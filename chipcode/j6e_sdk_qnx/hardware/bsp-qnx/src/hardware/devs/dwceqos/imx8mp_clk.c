/*
 * Copyright (c) 2023, QNX Software Systems. All Rights Reserved.
 *
 * You must obtain a written license from and pay applicable license fees to QNX
 * Software Systems before you may reproduce, modify or distribute this software,
 * or any work that includes all or part of this software. Free development
 * licenses are available for evaluation and non-commercial purposes. For more
 * information visit http://licensing.qnx.com or email licensing@qnx.com.
 *
 * This file may contain contributions from others. Please review this entire
 * file for other proprietary rights or license notices, as well as the QNX
 * Development Suite License Guide at http://licensing.qnx.com/license-guide/
 * for other information.
 */

#if 0
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/kernel.h>
#include <sys/module.h>
#include <sys/bus.h>
#include <sys/rman.h>

#include <sys/kernel.h>
#include <sys/lock.h>
#include <sys/malloc.h>
#include <sys/mbuf.h>
#include <sys/module.h>
#include <sys/mutex.h>
#include <sys/rman.h>
#include <sys/socket.h>
#include <sys/sockio.h>
#include <sys/taskqueue.h>
#include <net/bpf.h>
#include <net/if.h>
#include <net/ethernet.h>
#include <net/if_dl.h>
#include <net/if_media.h>
#include <net/if_types.h>
#include <net/if_var.h>

#include <dev/ofw/ofw_bus.h>
#include <dev/ofw/ofw_bus_subr.h>

#include <machine/bus.h>

#include <dev/extres/syscon/syscon.h>
#include "syscon_if.h"

#include <if_dwceqosvar.h>
#include "dwceqos.h"

#include <soc/nxp/imx8/mp/imx_ccm.h>
#include <soc/nxp/imx8/mp/imx_ccm_analog.h>
#include "imx_ccm.h"

/* Module clock sources */
typedef enum {
	IMX_24M_REF,
	IMX_EXT_0,
	IMX_EXT_1,
	IMX_EXT_2,
	IMX_EXT_3,
	IMX_EXT_4,
	IMX_ARM_PLL,
	IMX_GPU_PLL,
	IMX_VPU_PLL,
	IMX_SYSTEM_PLL_1,
	IMX_SYSTEM_PLL_2,
	IMX_SYSTEM_PLL_3,
	IMX_AUDIO_PLL_1,
	IMX_AUDIO_PLL_2,
	IMX_DRAM_PLL,
	IMX_VIDEO_PLL
} imx8mp_clk_source_t;

/* Clock sources from PLLs */
#define IMX_24M_REF_CLK		(IMX_CCM_SET_SOURCE_ROOT(IMX_24M_REF))
#define IMX_EXT_0_CLK		(IMX_CCM_SET_SOURCE_ROOT(IMX_EXT_0))
#define IMX_EXT_1_CLK		(IMX_CCM_SET_SOURCE_ROOT(IMX_EXT_1))
#define IMX_EXT_2_CLK		(IMX_CCM_SET_SOURCE_ROOT(IMX_EXT_2))
#define IMX_EXT_3_CLK		(IMX_CCM_SET_SOURCE_ROOT(IMX_EXT_3))
#define IMX_EXT_4_CLK		(IMX_CCM_SET_SOURCE_ROOT(IMX_EXT_4))
#define IMX_SYSTEM_PLL1_CLK	(IMX_CCM_SET_SOURCE_ROOT(IMX_SYSTEM_PLL_1) | IMX_CCM_SET_SOURCE_DIVIDE(1))
#define IMX_SYSTEM_PLL1_DIV5	(IMX_CCM_SET_SOURCE_ROOT(IMX_SYSTEM_PLL_1) | IMX_CCM_SET_SOURCE_DIVIDE(5))
#define IMX_SYSTEM_PLL2_CLK	(IMX_CCM_SET_SOURCE_ROOT(IMX_SYSTEM_PLL_2) | IMX_CCM_SET_SOURCE_DIVIDE(1))
#define IMX_SYSTEM_PLL2_DIV8	(IMX_CCM_SET_SOURCE_ROOT(IMX_SYSTEM_PLL_2) | IMX_CCM_SET_SOURCE_DIVIDE(8))
#define IMX_SYSTEM_PLL2_DIV10	(IMX_CCM_SET_SOURCE_ROOT(IMX_SYSTEM_PLL_2) | IMX_CCM_SET_SOURCE_DIVIDE(10))
#define IMX_SYSTEM_PLL2_DIV20	(IMX_CCM_SET_SOURCE_ROOT(IMX_SYSTEM_PLL_2) | IMX_CCM_SET_SOURCE_DIVIDE(20))
#define IMX_AUDIO_PLL1_CLK	(IMX_CCM_SET_SOURCE_ROOT(IMX_AUDIO_PLL_1))
#define IMX_VIDEO_PLL_CLK	(IMX_CCM_SET_SOURCE_ROOT(IMX_VIDEO_PLL))

static const struct imx_target_root imx8mp_device_clock_root[] = {
	[IMX_ENET_QOS] = {.target_clock_sources = {IMX_24M_REF_CLK, IMX_SYSTEM_PLL2_DIV8, IMX_SYSTEM_PLL2_DIV20,
	    IMX_SYSTEM_PLL2_DIV10, IMX_SYSTEM_PLL1_DIV5, IMX_AUDIO_PLL1_CLK, IMX_VIDEO_PLL_CLK, IMX_EXT_4_CLK},
	.target_idx = IMX_CCM_TARGET_ENET_QOS,
	.clk_gate_mapping = IMX_CCM_CCGR_ENET_QOS},
	[IMX_ENET_QOS_PTP] = {.target_clock_sources = {IMX_24M_REF_CLK, IMX_SYSTEM_PLL2_DIV10, IMX_AUDIO_PLL1_CLK,
	    IMX_EXT_1_CLK, IMX_EXT_2_CLK, IMX_EXT_3_CLK, IMX_EXT_4_CLK, IMX_VIDEO_PLL_CLK},
	.target_idx = IMX_CCM_TARGET_ENET_QOS_TIMER,
	.clk_gate_mapping = IMX_CCM_CCGR_ENET_QOS}
};

static unsigned long
imx8mp_anatop_get_sys_pll_freq(struct imx_ccm_softc *sc, const int pll_num, const unsigned long div)
{
	uint32_t gen_ctrl_val, fdiv_val;
	unsigned long main_div, pre_div, post_div, freq = 0;
	int is_enabled = FALSE;

	if ((pll_num == 1) || (pll_num == 2)) {
		gen_ctrl_val = SYSCON_READ_4(sc->anatop, IMX_CCM_ANALOG_SYS_PLL1_GEN_CTRL + ((pll_num - 1) * 0x70U));
		fdiv_val = SYSCON_READ_4(sc->anatop, IMX_CCM_ANALOG_SYS_PLL1_FDIV_CTL0 + ((pll_num - 1) * 0x70U));

		switch (div) {
		case 8:
			is_enabled = ((gen_ctrl_val & IMX_CCM_ANALOG_SYS_PLL1_GEN_CTRL_PLL_DIV8_CLKE_OVERRIDE_MASK) ? TRUE : FALSE);
			break;
		case 10:
			is_enabled = ((gen_ctrl_val & IMX_CCM_ANALOG_SYS_PLL1_GEN_CTRL_PLL_DIV10_CLKE_OVERRIDE_MASK) ? TRUE : FALSE);
			break;
		default:
			is_enabled = FALSE;
			device_printf(sc->dev, "Unsupported divider value %lu of system %d PLL clock!\n", div, pll_num);
			break;
		}
	}
	if (is_enabled) {
		if ((gen_ctrl_val & IMX_CCM_ANALOG_SYS_PLL1_GEN_CTRL_PLL_BYPASS_MASK) != 0U) {
			freq = IMX_OSC_24M;
		} else {
			main_div = ((fdiv_val & IMX_CCM_ANALOG_SYS_PLL1_FDIV_CTL0_PLL_MAIN_DIV_MASK) >>
			    IMX_CCM_ANALOG_SYS_PLL1_FDIV_CTL0_PLL_MAIN_DIV_SHIFT);
			pre_div = ((fdiv_val & IMX_CCM_ANALOG_SYS_PLL1_FDIV_CTL0_PLL_PRE_DIV_MASK) >>
			    IMX_CCM_ANALOG_SYS_PLL1_FDIV_CTL0_PLL_PRE_DIV_SHIFT);
			post_div = ((fdiv_val & IMX_CCM_ANALOG_SYS_PLL1_FDIV_CTL0_PLL_POST_DIV_MASK) >>
			    IMX_CCM_ANALOG_SYS_PLL1_FDIV_CTL0_PLL_POST_DIV_SHIFT);
			freq = ((IMX_OSC_24M * main_div) / (pre_div * (0x01UL << post_div) * div));
		}
	}

	return freq;
}

unsigned long
imx8mp_ccm_read_clock_from_pll(struct imx_ccm_softc *sc, uint8_t clk_root_idx)
{
	uint32_t clk_root_reg, module_clk_info;
	unsigned long inp_freq = 0;

	clk_root_reg = READ4(sc, IMX_CCM_TARGET_ROOTn(imx8mp_device_clock_root[clk_root_idx].target_idx));

	module_clk_info = imx8mp_device_clock_root[clk_root_idx].target_clock_sources[
	    ((clk_root_reg & IMX_CCM_TARGET_ROOT_MUX_MASK) >> IMX_CCM_TARGET_ROOT_MUX_SHIFT)];
	/* Is enabled this clock? */
	if ((clk_root_reg & IMX_CCM_TARGET_ROOT_ENABLE_MASK) != 0) {
		/* Decode & get clock module source */
		switch (IMX_CCM_GET_SOURCE_ROOT((unsigned long)module_clk_info)) {
		case IMX_SYSTEM_PLL_2:
			inp_freq = imx8mp_anatop_get_sys_pll_freq(sc, 2, IMX_CCM_GET_SOURCE_DIVIDE((unsigned long)module_clk_info));
			break;
		default:
			device_printf(sc->dev, "Unsupported clock source!\n");
			break;
		}
	}

	return inp_freq;
}

void
imx8mp_ccm_set_clk_div(struct imx_ccm_softc *sc, const unsigned long vco, const unsigned long dclk, uint8_t clk_root_idx)
{
	uint32_t clk_root_reg, mux;
	uint32_t pre_podf = 1, post_podf = 1;
	bool supported_freq = false;

	if ((vco % dclk != 0) || !vco || !dclk) {
		return;
	}

	WRITE4(sc, IMX_CCM_CCGRn_CLR(imx8mp_device_clock_root[clk_root_idx].clk_gate_mapping), 0x03);

	pre_podf = (uint32_t)(vco/dclk);
	if (pre_podf > 0x08) {
		for (post_podf = 2; post_podf <= 0x3F; post_podf++) {
			if((pre_podf % post_podf == 0) && ((pre_podf / post_podf) <= 0x08)) {
				pre_podf = pre_podf / post_podf;
				supported_freq = true;
				break;
			}
		}
	} else {
		supported_freq = true;
	}

	if (supported_freq) {
		clk_root_reg =  READ4(sc, IMX_CCM_TARGET_ROOTn(imx8mp_device_clock_root[clk_root_idx].target_idx));
		mux = ((clk_root_reg & IMX_CCM_TARGET_ROOT_MUX_MASK) >> IMX_CCM_TARGET_ROOT_MUX_SHIFT);
		WRITE4(sc, IMX_CCM_TARGET_ROOTn(imx8mp_device_clock_root[clk_root_idx].target_idx),
		    (IMX_CCM_TARGET_ROOT_MUX_VALUE(mux)
		    | IMX_CCM_TARGET_ROOT_PRE_PODF(pre_podf)
		    | IMX_CCM_TARGET_ROOT_POST_PODF(post_podf)
		    | IMX_CCM_TARGET_ROOT_ENABLE_MASK));
	}

	WRITE4(sc, IMX_CCM_CCGRn_SET(imx8mp_device_clock_root[clk_root_idx].clk_gate_mapping), 0x03);
}
#endif
