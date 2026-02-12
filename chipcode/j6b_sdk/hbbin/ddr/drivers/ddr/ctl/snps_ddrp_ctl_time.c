/**
 * @file        snps_ddrp_ctl_ctrl.c
 * @brief       DDR parameters related to control
 * @details     Provides basic control parameters related to DDR initialization parameters
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <assert.h>
#include <snps_ddr.h>
#include "drivers/ddr/ddr_para.h"
#include "drivers/interface/sys_console.h"
#include "snps_ctl_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
struct ddrctl_time_para {
	union reg_dfilpcfg0 		dfilpcfg0;
	union reg_dfiupd0 		dfiupd0;
	union reg_dfimisc 		dfimisc;
	union reg_dfiphymstr 		dfiphymstr;
	union reg_lnkeccctl0 		lnkeccctl0;
	union reg_lnkeccctl1 		lnkeccctl1;
	union reg_dbictl 		dbictl;
	union reg_rankctl 		rankctl;
	union reg_inittmg0 		inittmg0;
	union reg_dramset1tmg0 		dramset1tmg0;
	union reg_dramset1tmg1 		dramset1tmg1;
	union reg_dramset1tmg2 		dramset1tmg2;
	union reg_dramset1tmg3 		dramset1tmg3;
	union reg_dramset1tmg4 		dramset1tmg4;
	union reg_dramset1tmg5 		dramset1tmg5;
	union reg_dramset1tmg6 		dramset1tmg6;
	union reg_dramset1tmg7 		dramset1tmg7;
	union reg_dramset1tmg9 		dramset1tmg9;
	union reg_dramset1tmg12 	dramset1tmg12;
	union reg_dramset1tmg13 	dramset1tmg13;
	union reg_dramset1tmg14 	dramset1tmg14;
	union reg_dramset1tmg23 	dramset1tmg23;
	union reg_dramset1tmg24 	dramset1tmg24;
	union reg_dramset1tmg25 	dramset1tmg25;
	union reg_dramset1tmg30 	dramset1tmg30;
	union reg_dramset1tmg32 	dramset1tmg32;
	union reg_dfitmg0 		dfitmg0;
	union reg_dfitmg1 		dfitmg1;
	union reg_dfitmg2 		dfitmg2;
	union reg_dfitmg4 		dfitmg4;
	union reg_dfitmg5 		dfitmg5;
	union reg_dfilptmg0 		dfilptmg0;
	union reg_dfilptmg1 		dfilptmg1;
	union reg_rfshset1tmg0 		rfshset1tmg0;
	union reg_rfshset1tmg1 		rfshset1tmg1;
	union reg_rfshset1tmg2 		rfshset1tmg2;
	union reg_rfshset1tmg3 		rfshset1tmg3;
	union reg_rfshset1tmg4 		rfshset1tmg4;
	union reg_rfmset1tmg0 		rfmset1tmg0;
	union reg_zqset1tmg0 		zqset1tmg0;
	union reg_zqset1tmg1 		zqset1tmg1;
	union reg_zqctl0 		zqctl0;
	union reg_ranktmg0 		ranktmg0;
	union reg_ranktmg1 		ranktmg1;
	union reg_pwrtmg 		pwrtmg;
	union reg_hwlptmg0 		hwlptmg0;
	union reg_tmgcfg 		tmgcfg;
};
/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
/**
 * ddrctl control register set that needs to be configured, suitable for LPDDR4/5
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ddrctl_time_reg_offset[] = {
	DDRCTL_DFILPCFG0_OFFSET,
	DDRCTL_DFIUPD0_OFFSET,
	DDRCTL_DFIMISC_OFFSET,
	DDRCTL_DFIPHYMSTR_OFFSET,
	DDRCTL_LNKECCCTL0_OFFSET,
	DDRCTL_LNKECCCTL1_OFFSET,
	DDRCTL_DBICTL_OFFSET,
	DDRCTL_RANKCTL_OFFSET,
	DDRCTL_INITTMG0_OFFSET,
	DDRCTL_DRAMSET1TMG0_OFFSET,
	DDRCTL_DRAMSET1TMG1_OFFSET,
	DDRCTL_DRAMSET1TMG2_OFFSET,
	DDRCTL_DRAMSET1TMG3_OFFSET,
	DDRCTL_DRAMSET1TMG4_OFFSET,
	DDRCTL_DRAMSET1TMG5_OFFSET,
	DDRCTL_DRAMSET1TMG6_OFFSET,
	DDRCTL_DRAMSET1TMG7_OFFSET,
	DDRCTL_DRAMSET1TMG9_OFFSET,
	DDRCTL_DRAMSET1TMG12_OFFSET,
	DDRCTL_DRAMSET1TMG13_OFFSET,
	DDRCTL_DRAMSET1TMG14_OFFSET,
	DDRCTL_DRAMSET1TMG23_OFFSET,
	DDRCTL_DRAMSET1TMG24_OFFSET,
	DDRCTL_DRAMSET1TMG25_OFFSET,
	DDRCTL_DRAMSET1TMG30_OFFSET,
	DDRCTL_DRAMSET1TMG32_OFFSET,
	DDRCTL_DFITMG0_OFFSET,
	DDRCTL_DFITMG1_OFFSET,
	DDRCTL_DFITMG2_OFFSET,
	DDRCTL_DFITMG4_OFFSET,
	DDRCTL_DFITMG5_OFFSET,
	DDRCTL_DFILPTMG0_OFFSET,
	DDRCTL_DFILPTMG1_OFFSET,
	DDRCTL_RFSHSET1TMG0_OFFSET,
	DDRCTL_RFSHSET1TMG1_OFFSET,
	DDRCTL_RFSHSET1TMG2_OFFSET,
	DDRCTL_RFSHSET1TMG3_OFFSET,
	DDRCTL_RFSHSET1TMG4_OFFSET,
	DDRCTL_RFMSET1TMG0_OFFSET,
	DDRCTL_ZQSET1TMG0_OFFSET,
	DDRCTL_ZQSET1TMG1_OFFSET,
	DDRCTL_ZQCTL0_OFFSET,
	DDRCTL_RANKTMG0_OFFSET,
	DDRCTL_RANKTMG1_OFFSET,
	DDRCTL_PWRTMG_OFFSET,
	DDRCTL_HWLPTMG0_OFFSET,
	DDRCTL_TMGCFG_OFFSET,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ddrctl_time_para ddrctl_time_reg_val_6400 = {
	.dfilpcfg0 = {
		.bits = {
			.dfi_lp_en_pd = 0x1,
			.dfi_lp_en_sr = 0x1,
			.dfi_lp_en_dsm = 0x1,
			.dfi_lp_en_data = 0x0,
			.dfi_lp_data_req_en = 0x0,
		},
	},
	.dfiupd0 = {
		.bits = {
			.dis_auto_ctrlupd_srx = 0x1,
			.dis_auto_ctrlupd = 0x1,
			.dfi_phyupd_en = 0x1,
		},
	},
	.dfimisc = {
		.bits = {
			.dfi_init_complete_en = 0x1,
			.phy_dbi_mode = 0x0,
			.dfi_data_cs_polarity = 0x1,
			.dfi_channel_mode = 0x0,
		#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
 			.dfi_freq_fsp = 0x1,
		#elif defined(CONFIG_SIGIB)
			.dfi_freq_fsp = 0x0,
		#endif
		},
	},
	.dfiphymstr = {
		.bits = {
			.dfi_phymstr_en = 0x1,
			.dfi_phymstr_blk_ref_x32 = 0x80,
		},
	},
	.lnkeccctl0 = {
		.bits = {
			.wr_link_ecc_enable = 0x1,
			.rd_link_ecc_enable = 0x1,
		},
	},
	.lnkeccctl1 = {
		.bits = {
			.rd_link_ecc_corr_intr_en = 0x1,
			.rd_link_ecc_uncorr_intr_en = 0x1,
		},
	},
	.dbictl = {
		.bits = {
			.wr_dbi_en = 0x1,
			.dm_en = 0x1,
		},
	},
	.rankctl = {
		.bits = {
			.max_rank_rd = 0xf,
			.max_rank_wr = 0xf,
		},
	},
	.inittmg0 = {
		.bits = {
			.skip_dram_init = 0x3,
			.post_cke_x1024 = 0x2, /* Default */
			.pre_cke_x1024 = 0x4e,
		},
	},
	.dramset1tmg0 = {
		.bits = {
			.t_ras_min = 0x22,
			.t_ras_max = 0x1b,
			.t_faw = 0x10,
			.wr2pre = 0x2b,
		},
	},
	.dramset1tmg1 = {
		.bits = {
			.t_rc = 0x30,
			.rd2pre = 0x6,
			.t_xp = 0x10,
		},
	},
	.dramset1tmg2 = {
		.bits = {
			.wr2rd = 0x1a,
			.rd2wr = 0x14,
			.read_latency = 0x13,
			.write_latency = 0x9,
		},
	},
	.dramset1tmg3 = {
		.bits = {
			.wr2mr = 0x32,
			.rd2mr = 0x26,
			.t_mr = 0xc,
		},
	},
	.dramset1tmg4 = {
		.bits = {
			.t_rp = 0xf,
			.t_rrd = 0x4,
			.t_rcd = 0xf,
			.t_ccd = 0x4,
		},
	},
	.dramset1tmg5 = {
		.bits = {
			.t_cke = 0x9,
			.t_ckesr = 0xc,
			.t_cksre = 0x6,
			.t_cksrx = 0x2,
		},
	},
	.dramset1tmg6 = {
		.bits = {
			.t_ckcsx = 0x8,
		},
	},
	.dramset1tmg7 = {
		.bits = {
			.t_csh = 0x3,
		},
	},
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
	.dramset1tmg9 = {
		.bits = {
			.wr2rd_s = 0x14,
			.t_rrd_s = 0x3,
			.t_ccd_s = 0x2,
		},
	},
#elif defined(CONFIG_SIGIB)
	.dramset1tmg9 = {
		.bits = {
			.wr2rd_s = 0x14,
			.t_rrd_s = 0x4,
			.t_ccd_s = 0x2,
		},
	},
#endif
	.dramset1tmg12 = {
		.bits = {
			.t_cmdcke = 0x3,
		},
	},
	.dramset1tmg13 = {
		.bits = {
			.t_ppd = 0x2,
			.t_ccd_mw = 0x10,
			.odtloff = 0xc,
		},
	},
	.dramset1tmg14 = {
		.bits = {
			.t_xsr = 0x136,
			.t_osco = 0x20,
		},
	},
	.dramset1tmg23 = {
		.bits = {
			.t_pdn = 0x9,//--0x8
			.t_xsr_dsm_x1024 = 0x9d,
		},
	},
	.dramset1tmg24 = {
		.bits = {
			.max_wr_sync = 0xe,
			.max_rd_sync = 0x18,
 			.rd2wr_s = 0x13,
			.bank_org = 0x0,
		},
	},
	.dramset1tmg25 = {
		.bits = {
			.rda2pre = 0x6,
			.wra2pre = 0x2b,//--0x30
		},
	},
	.dramset1tmg30 = {
		.bits = {
			.mrr2rd = 0x1a,//--0x18
			.mrr2wr = 0x15,//--0xf
			.mrr2mrw = 0x1a,//--0x18
		},
	},
	.dramset1tmg32 = {
		.bits = {
			.ws_fs2wck_sus = 0x8,
			.t_wcksus = 0x4,
			.ws_off2ws_fs = 0x3,
		},
	},
	.dfitmg0 = {
		.bits = {
			.dfi_tphy_wrlat = 0x1f,
			.dfi_tphy_wrdata = 0x2,
			.dfi_t_rddata_en = 0x47,
			.dfi_t_ctrl_delay = 0x3,
		},
	},
	.dfitmg1 = {
		.bits = {
			.dfi_t_dram_clk_enable = 0x6,
			.dfi_t_dram_clk_disable = 0x6,
			.dfi_t_wrdata_delay = 0x14,
		},
	},
	.dfitmg2 = {
		.bits = {
			.dfi_tphy_wrcslat = 0x1f,
			.dfi_tphy_rdcslat = 0x3f,//0x47
			.dfi_twck_delay = 0x24,
		},
	},
	.dfitmg4 = {
		.bits = {
			.dfi_twck_dis = 0x10,
			.dfi_twck_en_fs = 0x4,
			.dfi_twck_en_wr = 0xc,
			.dfi_twck_en_rd = 0x20,
		},
	},
	.dfitmg5 = {
		.bits = {
			.dfi_twck_toggle_post = 0xf,
			.dfi_twck_toggle_cs = 0x0,
			.dfi_twck_toggle = 0x10,
			.dfi_twck_fast_toggle = 0x4,
		},
	},
	.dfilptmg0 = {
		.bits = {
			.dfi_lp_wakeup_pd = 0x2,
			.dfi_lp_wakeup_sr = 0x2,
			.dfi_lp_wakeup_dsm = 0x2,
		},
	},
	.dfilptmg1 = {
		.bits = {
			.dfi_lp_wakeup_data = 0x1,
			.dfi_tlp_resp = 0x2,
		},
	},
	.rfshset1tmg0 = {
		.bits = {
			.t_refi_x1_x32 = 0xc34,
			.refresh_margin = 0x2, /* Default value */
			.refresh_to_x1_x32 = 0x3f,
			.refresh_to_x1_sel = 0x1,
			.t_refi_x1_sel = 0x1,
		},
	},
	.rfshset1tmg1 = {
		.bits = {
			.t_rfc_min = 0x70,
			.t_rfc_min_ab = 0xe0,
		},
	},
	.rfshset1tmg2 = {
		.bits = {
			.t_pbr2pbr = 0x48,
			.t_pbr2act = 0x6,
		},
	},
	.rfshset1tmg3 = {
		.bits = {
			.refresh_to_ab_x32 = 0x3f,//max
		},
	},
	.rfshset1tmg4 = {
		.bits = {
			.refresh_timer0_start_value_x32 = 0x0,
			.refresh_timer1_start_value_x32 = 0x0,
		},
	},
	.rfmset1tmg0 = {
		.bits = {
			.t_rfmpb = 0x98,
		},
	},
	.zqset1tmg0 = {
		.bits = {
			.t_zq_long_nop = 0x4ba,
			.t_zq_short_nop = 0x18,
		},
	},
	.zqset1tmg1 = {
		.bits = {
			.t_zq_short_interval_x1024 = 0x30e,//assume average 1ms, send ZQLAT
			.t_zq_reset_nop = 0x28,
		},
	},
	.zqctl0 = {
		.bits = {
			.dis_auto_zq = 0x1,
		},
	},
	.ranktmg0 = {
		.bits = {
			.diff_rank_rd_gap = 0x6,
			//"DQ ODT ON and NT-ODT OFF" setting for both ranks, CAS-WS_FS Broadcast ON, Link ECC ON (9nCK)
		#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
 			.diff_rank_wr_gap = 0xa,
		#elif defined(CONFIG_SIGIB)
			.diff_rank_wr_gap = 0x8,
		#endif
		},
	},
	.ranktmg1 = {
		.bits = {
			.wr2rd_dr = 0x2,//-----------------------
			.rd2wr_dr = 0x14,
		},
	},
	.pwrtmg = {
		.bits = {
			.powerdown_to_x32 = 0x20,
			.selfref_to_x32 = 0x20,
		},
	},
	.hwlptmg0 = {
		.bits = {
			.hw_lp_idle_x32 = 0x62d,
		},
	},
	.tmgcfg = {
		.bits = {
			.frequency_ratio = 0x1,
		},
	},
};


/* Static Check:
 * We need to ensure that the number of offset data elements and para data elements is consistent,
 * and that they correspond one-to-one.
 */
static_assert((sizeof(ddrctl_time_reg_offset)/sizeof(uint32_t))== (sizeof(ddrctl_time_reg_val_6400)/sizeof(uint32_t)), \
				"Please revise the definition of ddrctl control related parameters!!");

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/
/**
 * @NO{S03E04C02U0172}
 * @ASIL{D}
 * @brief Get ddrctl control parameter
 * @return A pointer for ddrctl control parameter
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
int8_t ddrc_get_time_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config)
{
	/* FIXME: add lpddr4 */
	if (input->ddr_type != (uint8_t)LPDDR5) {
		return -1;
	}
	if (input->freq != (uint32_t)FREQ_6400) {
		return -1;
	}

	if (input->freq == (uint32_t)FREQ_6400) {
		config->offset_array = ddrctl_time_reg_offset;
		config->value_array = (uint32_t*)&ddrctl_time_reg_val_6400;
		config->array_size = (uint32_t)ARRAY_SIZE(ddrctl_time_reg_offset);
	} else {
		return -1;
	}

	return 0;
}
