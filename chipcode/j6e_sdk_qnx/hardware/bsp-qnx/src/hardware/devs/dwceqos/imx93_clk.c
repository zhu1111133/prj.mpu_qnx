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

#include <soc/nxp/imx9/common/imx_anatop.h>
#include <soc/nxp/imx9/common/imx_ccm.h>
#include "imx_ccm.h"

/* Module clock sources */
typedef enum {
	IMX_24M_REF,
	IMX_ARM_PLL,
	IMX_SYS_PLL_PFD0,
	IMX_SYS_PLL_PFD0_DIV2,
	IMX_SYS_PLL_PFD1,
	IMX_SYS_PLL_PFD1_DIV2,
	IMX_SYS_PLL_PFD2,
	IMX_SYS_PLL_PFD2_DIV2,
	IMX_AUDIO_PLL,
	IMX_DRAM_PLL,
	IMX_VIDEO_PLL,
	IMX_LAST_PLL
} imx93_clk_source_t;

/* Clock sources from PLLs */
#define IMX_24M_REF_CLK             (IMX_CCM_SET_SOURCE_ROOT(IMX_24M_REF))
#define IMX_ARM_PLL_CLK             (IMX_CCM_SET_SOURCE_ROOT(IMX_ARM_PLL))
#define IMX_SYS_PLL_PFD0_CLK        (IMX_CCM_SET_SOURCE_ROOT(IMX_SYS_PLL_PFD0))
#define IMX_SYS_PLL_PFD0_DIV2_CLK   (IMX_CCM_SET_SOURCE_ROOT(IMX_SYS_PLL_PFD0_DIV2))
#define IMX_SYS_PLL_PFD1_CLK        (IMX_CCM_SET_SOURCE_ROOT(IMX_SYS_PLL_PFD1))
#define IMX_SYS_PLL_PFD1_DIV2_CLK   (IMX_CCM_SET_SOURCE_ROOT(IMX_SYS_PLL_PFD1_DIV2))
#define IMX_SYS_PLL_PFD2_CLK        (IMX_CCM_SET_SOURCE_ROOT(IMX_SYS_PLL_PFD2))
#define IMX_SYS_PLL_PFD2_DIV2_CLK   (IMX_CCM_SET_SOURCE_ROOT(IMX_SYS_PLL_PFD2_DIV2))
#define IMX_AUDIO_PLL_CLK           (IMX_CCM_SET_SOURCE_ROOT(IMX_AUDIO_PLL))
#define IMX_VIDEO_PLL_CLK           (IMX_CCM_SET_SOURCE_ROOT(IMX_VIDEO_PLL))

static const struct imx_target_root imx93_device_clock_root[] = {
	[IMX_ENET_QOS] = {.target_clock_sources = {[0]=IMX_24M_REF_CLK, [1]=IMX_SYS_PLL_PFD0_DIV2_CLK,
	    [2]=IMX_SYS_PLL_PFD1_DIV2_CLK, [3]=IMX_SYS_PLL_PFD2_DIV2_CLK},
	.target_idx = IMX_CCM_TARGET_ENET,
	.clk_gate_mapping = IMX_CCM_LPCG_ENET_QOS},
	[IMX_ENET_QOS_PTP] = {.target_clock_sources = {[0]=IMX_24M_REF_CLK, [1]=IMX_SYS_PLL_PFD0_DIV2_CLK,
	    [2]=IMX_SYS_PLL_PFD1_DIV2_CLK, [3]=IMX_VIDEO_PLL_CLK},
	.target_idx = IMX_CCM_TARGET_ENET_TIMER2,
	.clk_gate_mapping = IMX_CCM_LPCG_ENET_QOS}
};

static unsigned long
imx93_anatop_get_sys_pll_freq(struct imx_ccm_softc *sc, imx93_clk_source_t clk_src)
{
	uint32_t ctrl_reg_ofset, div_reg_ofset, mfn_reg_ofset,
	    mfd_reg_ofset, dfs_ctrl_reg_offset, dfs_div_reg_offset;
	uint32_t ctrl_reg, div_reg, dfs_ctrl_reg, dfs_div_reg, rdiv,
	    odiv, mfi, mfn, mfd;
	unsigned long freq = 0U;
	bool pfd_pll_type = FALSE;
	bool pfd_pll_div2_type = FALSE;
	bool valid_clk_src = TRUE;

	switch (clk_src) {
	case IMX_SYS_PLL_PFD0_DIV2:
		dfs_ctrl_reg_offset = IMX_ANATOP_SYS_DFS_CTRLn(0);
		dfs_div_reg_offset = IMX_ANATOP_SYS_DFS_DIVn(0);
		pfd_pll_type = TRUE;
		pfd_pll_div2_type = TRUE;
		break;
	case IMX_SYS_PLL_PFD1_DIV2:
		dfs_ctrl_reg_offset = IMX_ANATOP_SYS_DFS_CTRLn(1);
		dfs_div_reg_offset = IMX_ANATOP_SYS_DFS_DIVn(1);
		pfd_pll_type = TRUE;
		pfd_pll_div2_type = TRUE;
		break;
	default:
		valid_clk_src = FALSE;
		device_printf(sc->dev, "Unsupported clock source value %u\n", clk_src);
		break;
	}

	if (valid_clk_src) {
		if (pfd_pll_type) {
			ctrl_reg_ofset = IMX_ANATOP_SYS_PLL_CTRL;
			div_reg_ofset = IMX_ANATOP_SYS_PLL_DIV;
			mfn_reg_ofset = IMX_ANATOP_SYS_PLL_NUMERATOR;
			mfd_reg_ofset = IMX_ANATOP_SYS_PLL_DENOMINATOR;
		}

		ctrl_reg = SYSCON_READ_4(sc->anatop, ctrl_reg_ofset);
		div_reg = SYSCON_READ_4(sc->anatop, div_reg_ofset);

		if (((uint64_t)ctrl_reg & IMX_ANATOP_SYS_PLL_CTRL_POWERUP_MASK) == 0) {
			freq = 0;
		} else if (((uint64_t)ctrl_reg & IMX_ANATOP_SYS_PLL_CTRL_CLKMUX_BYPASS_MASK) != 0) {
			freq = IMX_OSC_24M;
		} else {
			mfi = (uint32_t)(((uint64_t)div_reg & IMX_ANATOP_SYS_PLL_DIV_MFI_MASK) >> IMX_ANATOP_SYS_PLL_DIV_MFI_SHIFT);
			rdiv = (uint32_t)(((uint64_t)div_reg & IMX_ANATOP_SYS_PLL_DIV_RDIV_MASK) >> IMX_ANATOP_SYS_PLL_DIV_RDIV_SHIFT);
			rdiv = (rdiv == 0U) ? 1U : rdiv;
			odiv = (uint32_t)(((uint64_t)div_reg & IMX_ANATOP_SYS_PLL_DIV_ODIV_MASK) >> IMX_ANATOP_SYS_PLL_DIV_ODIV_SHIFT);
			if (odiv == 0U) {
				odiv = 2U;
			} else if (odiv == 1U) {
				odiv = 3U;
			} else {
				odiv = odiv;
			}
			mfn = (uint32_t)(((uint64_t)SYSCON_READ_4(sc->anatop, mfn_reg_ofset) & IMX_ANATOP_SYS_PLL_NUMERATOR_MFN_MASK) >>
				IMX_ANATOP_SYS_PLL_NUMERATOR_MFN_SHIFT);
			mfd = (uint32_t)(((uint64_t)SYSCON_READ_4(sc->anatop, mfd_reg_ofset) & IMX_ANATOP_SYS_PLL_DENOMINATOR_MFN_MASK) >>
				IMX_ANATOP_SYS_PLL_DENOMINATOR_MFN_SHIFT);
			freq = IMX_OSC_24M * (mfi * mfd + mfn) / mfd / rdiv;

			if (pfd_pll_type) {
				dfs_ctrl_reg = SYSCON_READ_4(sc->anatop, dfs_ctrl_reg_offset);
				dfs_div_reg = SYSCON_READ_4(sc->anatop, dfs_div_reg_offset);
				if ((dfs_ctrl_reg & IMX_ANATOP_SYS_PLL_DFS_BYPASS_EN_MASK) != 0U) {
					freq = 0U;
					goto done;
				}
				if ((dfs_ctrl_reg & IMX_ANATOP_SYS_PLL_DFS_ENABLE_MASK) == 0U) {
					freq = 0U;
					goto done;
				}
				mfi = (dfs_div_reg & IMX_ANATOP_SYS_PLL_DFS_MFI_MASK) >>
					IMX_ANATOP_SYS_PLL_DFS_MFI_SHIFT;
				mfn = (dfs_div_reg & IMX_ANATOP_SYS_PLL_DFS_MFN_MASK);
				if (mfn > 3U) {
					freq = 0U;
					goto done;
				}
				if ((mfi == 0U) || (mfi == 1U)) {
					freq = 0U;
					goto done;
				}
				freq = ((freq * 5) / ((mfi * 5) + mfn));
				if (pfd_pll_div2_type) {
					freq >>= 1;
				}
			} else {
				freq /= odiv;
			}
		}
	}

done:
	return freq;
}

unsigned long
imx93_ccm_read_clock_from_pll(struct imx_ccm_softc *sc, uint8_t clk_root_idx)
{
	uint32_t clk_root_reg, module_clk_info;
	uint32_t divider;
	imx93_clk_source_t clk_src;
	unsigned long inp_freq = 0;

	clk_root_reg = READ4(sc, IMX_CCM_CLOCK_ROOTn_CONTROL(imx93_device_clock_root[clk_root_idx].target_idx));
	module_clk_info = imx93_device_clock_root[clk_root_idx].target_clock_sources[
	    ((clk_root_reg & IMX_CCM_CLOCK_ROOT_CONTROL_MUX_MASK) >> IMX_CCM_CLOCK_ROOT_CONTROL_MUX_SHIFT)];

	if ((clk_root_reg & IMX_CCM_CLOCK_ROOT_CONTROL_OFF_MASK) == 0) {
		divider = clk_root_reg & IMX_CCM_CLOCK_ROOT_CONTROL_DIV_MASK;
		clk_src = IMX_CCM_GET_SOURCE_ROOT((uint64_t)module_clk_info);
		if ((clk_src > IMX_ARM_PLL) && (clk_src < IMX_LAST_PLL)) {
			inp_freq = imx93_anatop_get_sys_pll_freq(sc, clk_src);
			inp_freq /= (divider + 1);
		} else {
			device_printf(sc->dev, "Unsupported clock source!\n");
		}
	}

	return inp_freq;
}
#endif
