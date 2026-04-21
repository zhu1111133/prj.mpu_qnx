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
#include <snps_ctl_para.h>
#include "drivers/ddr/ddr_para.h"
#include "drivers/interface/sys_console.h"
#include <interface/sys_console.h>
#include "snps_ctl_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
/**
 * ddrctl control register set that needs to be configured, suitable for LPDDR4/5
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ddrctl_common_reg_offset[] = {
	DDRCTL_REGPARCFG_OFFSET,
	DDRCTL_OCCAPCFG_OFFSET,
	DDRCTL_OCPARCFG0_OFFSET,
	DDRCTL_OCSAPCFG0_OFFSET,
	DDRCTL_OPCTRL1_OFFSET,
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
	DDRCTL_PCTRL_OFFSET,
#elif defined(CONFIG_SIGIB)
	DDRCTL_PORT0_PCTRL_OFFSET,
	DDRCTL_PORT1_PCTRL_OFFSET,
	DDRCTL_PORT2_PCTRL_OFFSET,
#endif
	DDRCTL_MSTR0_OFFSET,
	DDRCTL_MSTR4_OFFSET,
	DDRCTL_CLKGATECTL_OFFSET,
	DDRCTL_RFSHMOD0_OFFSET,
	DDRCTL_CH0_ECCCFG0_OFFSET,
	DDRCTL_ADDRMAP1_OFFSET,
	DDRCTL_ADDRMAP3_OFFSET,
	DDRCTL_ADDRMAP4_OFFSET,
	DDRCTL_ADDRMAP5_OFFSET,
	DDRCTL_ADDRMAP6_OFFSET,
	DDRCTL_ADDRMAP7_OFFSET,
	DDRCTL_ADDRMAP8_OFFSET,
	DDRCTL_ADDRMAP9_OFFSET,
	DDRCTL_ADDRMAP10_OFFSET,
	DDRCTL_ADDRMAP11_OFFSET,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ddrctl_common_para ddrctl_common_reg_val = {
	.regparcfg = {
		.bits.reg_par_en = 1,
		.bits.reg_par_err_intr_en = 1,
	},
	.occapcfg = {
		.bits.occap_en = 1,
		.bits.occap_arb_intr_en = 1,
	},
	.ocparcfg0 = {
		.bits.oc_parity_en = 1,
		.bits.oc_parity_type = 1,
		.bits.par_wdata_err_intr_en = 1,
		.bits.par_wdata_slverr_en = 1,
		.bits.par_rdata_slverr_en = 1,
		.bits.par_rdata_err_intr_en = 1,
		.bits.par_addr_slverr_en = 1,
		.bits.par_waddr_err_intr_en = 1,
		.bits.par_raddr_err_intr_en = 1,
	},
	.ocsapcfg0 = {
		.bits.ocsap_par_en = 1,
	},
	.opctrl1 = {
		.bits.dis_dq = 0x1,
		.bits.dis_hif = 0x1,
	},
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
 	.pctrl = {
 		.bits.port_en = 0x0,
 	},
#elif defined(CONFIG_SIGIB)
	.port0_pctrl = {
		.bits.port_en = 0x0,
	},
	.port1_pctrl = {
		.bits.port_en = 0x0,
	},
	.port2_pctrl = {
		.bits.port_en = 0x0,
	},
#endif
	.mstr0 = {
		.bits = {
			.lpddr5 = 0x1,
			.burst_rdwr = 0x8,
			/* FIXME: */
			.active_ranks = 0x1,
		},
	},
	.mstr4 = {
		.bits = {
			.wck_on = 0x1,
			.wck_suspend_en = 0x0,
			.ws_off_en = 0x0,
		},
	},
	.clkgatectl = {
		.bits = {
			.bsm_clk_on = 0x0,
		},
	},
	.rfshmod0 = {
		.bits = {
			.refresh_burst = 0x37,
			.auto_refab_en = 0x3,
			.per_bank_refresh = 0x1,
			.per_bank_refresh_opt_en = 0x1,
		},
	},
	.ecccfg0 = {
		.bits = {
		#if defined (CONFIG_INLINE_ECC)
			.ecc_mode = 0x4,
		#else
			.ecc_mode = 0x0,
		#endif
			.test_mode = 0x0,
			.ecc_ap_en = 0x1,
			.ecc_region_remap_en = 0x1,
			.ecc_region_map = CONFIG_INLINE_ECC_REGION_MAP,
			.blk_channel_idle_time_x32 = 0x3f,
			.ecc_ap_err_threshold = 0x1,
			.ecc_region_map_other = CONFIG_INLINE_ECC_REGION_MAP_OTHER,
			.ecc_region_map_granu = CONFIG_INLINE_ECC_REGION_MAP_GRANU,
		},
	},
	.addrmap1 =
	{
		.bits =
		{
			.addrmap_cs_bit0 = 0x3f,
		}
	},
	.addrmap3 =
	{
		.bits =
		{
			.addrmap_bank_b0 = 0x06,
			.addrmap_bank_b1 = 0x06,
			.addrmap_bank_b2 = 0x3f,
		}
	},

	.addrmap4 =
	{
		.bits =
		{
			.addrmap_bg_b0 = 0x04,
			.addrmap_bg_b1 = 0x04,
		}
	},

	.addrmap5 =
	{
		.bits =
		{
			.addrmap_col_b7 = 0x4,
			.addrmap_col_b8 = 0x4,
			.addrmap_col_b9 = 0x4,
			.addrmap_col_b10 = 0x1f,
		}
	},

	.addrmap6 =
	{
		.bits =
		{
			.addrmap_col_b3 = 0x0,
			.addrmap_col_b4 = 0x00,
			.addrmap_col_b5 = 0x0,
			.addrmap_col_b6 = 0x0,
		}
	},

	.addrmap7 =
	{
		.bits =
		{
			.addrmap_row_b14 = 0x08,
			.addrmap_row_b15 = 0x08,
			.addrmap_row_b16 = 0x1f,
			.addrmap_row_b17 = 0x1f,
		}
	},

	.addrmap8 =
	{
		.bits =
		{
			.addrmap_row_b10 = 0x08,
			.addrmap_row_b11 = 0x08,
			.addrmap_row_b12 = 0x08,
			.addrmap_row_b13 = 0x08,
		}
	},

	.addrmap9 =
	{
		.bits =
		{
			.addrmap_row_b6 = 0x08,
			.addrmap_row_b7 = 0x08,
			.addrmap_row_b8 = 0x08,
			.addrmap_row_b9 = 0x08,
		}
	},

	.addrmap10 =
	{
		.bits =
		{
			.addrmap_row_b2 = 0x08,
			.addrmap_row_b3 = 0x08,
			.addrmap_row_b4 = 0x08,
			.addrmap_row_b5 = 0x08,
		}
	},

	.addrmap11 =
	{
		.bits =
		{
			.addrmap_row_b0 = 0x08,
			.addrmap_row_b1 = 0x08,
		}
	},

};

/* Static Check:
 * We need to ensure that the number of offset data elements and para data elements is consistent,
 * and that they correspond one-to-one.
 */
static_assert((sizeof(ddrctl_common_reg_offset)/sizeof(uint32_t))== (sizeof(ddrctl_common_reg_val)/sizeof(uint32_t)), \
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
int8_t ddrc_get_common_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config)
{
	/* FIXME: add lpddr4 */
	union reg_ecccfg0 usr_ecc_cfg;
	if (input->ddr_type != (uint8_t)LPDDR5) {
		return -1;
	}

	if (input->cs_num == (uint8_t)2) {
		ddrctl_common_reg_val.mstr0.bits.active_ranks = 0x3;
	}

	usr_ecc_cfg.configs = sys_get_inline_ecc_cfg();
	if ((usr_ecc_cfg.bits.ecc_mode == 0x4U)
		|| (usr_ecc_cfg.bits.ecc_mode == 0x0U)) {
		ddrctl_common_reg_val.ecccfg0.bits.ecc_mode =
			usr_ecc_cfg.bits.ecc_mode;
		ddrctl_common_reg_val.ecccfg0.bits.ecc_region_map_granu =
			usr_ecc_cfg.bits.ecc_region_map_granu;
		ddrctl_common_reg_val.ecccfg0.bits.ecc_region_map_other =
			usr_ecc_cfg.bits.ecc_region_map_other;
		ddrctl_common_reg_val.ecccfg0.bits.ecc_region_map =
			usr_ecc_cfg.bits.ecc_region_map;
	}

	config->offset_array = ddrctl_common_reg_offset;
	config->value_array = (uint32_t*)&ddrctl_common_reg_val;
	config->array_size = (uint32_t)ARRAY_SIZE(ddrctl_common_reg_offset);

	return 0;
}
