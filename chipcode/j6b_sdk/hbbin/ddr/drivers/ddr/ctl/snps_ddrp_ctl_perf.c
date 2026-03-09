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
#include <snps_ctl_para.h>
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
static uint32_t ddrctl_perf_reg_offset[] = {
	DDRCTL_SCHEDTMG0_OFFSET,
	DDRCTL_PERFLPR1_OFFSET,
	DDRCTL_PERFWR1_OFFSET,
	DDRCTL_SCHED0_OFFSET,
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
 	DDRCTL_SCHED3_OFFSET,
 	DDRCTL_SCHED4_OFFSET,
#elif defined(CONFIG_SIGIB)
	DDRCTL_ADDRMAP12_OFFSET,
	DDRCTL_SCHED5_OFFSET,
#endif
};

#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ddrctl_perf_para ddrctl_perf_reg_val_single = {
	.schedtmg0 = {
		.bits.pageclose_timer = 0,
	},
	.perflpr1 = {
		.bits.lpr_max_starve = 2048,
		.bits.lpr_xact_run_length = 0,
	},
	.perfwr1 = {
		.bits.w_max_starve = 2048,
		.bits.w_xact_run_length = 0,
	},
	.sched0 = {
		.bits.opt_vprw_sch = 1,
		.bits.lpddr5_opt_act_timing = 1,
		.bits.lpr_num_entries = 62,
		.bits.pageclose = 0x1,
		.bits.opt_wrcam_fill_level = 1,
	},
	.sched3 = {
		.bits.rd_pghit_num_thresh = 4,
		.bits.wr_pghit_num_thresh = 8,
		.bits.wrcam_highthresh = 2,
		.bits.wrcam_lowthresh = 8,
	},
	.sched4 = {
		.bits.rd_act_idle_gap = 16,
		.bits.wr_act_idle_gap = 16,
		.bits.rd_page_exp_cycles = 4,
		.bits.wr_page_exp_cycles = 4,
	},
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ddrctl_perf_para ddrctl_perf_reg_val_dual = {
	.schedtmg0 = {
		.bits.pageclose_timer = 0,
	},
	.perflpr1 = {
		.bits.lpr_max_starve = 512,
		.bits.lpr_xact_run_length = 64,
	},
	.perfwr1 = {
		.bits.w_max_starve = 512,
		.bits.w_xact_run_length = 64,
	},
	.sched0 = {
		.bits.opt_vprw_sch = 1,
		.bits.lpddr5_opt_act_timing = 1,
		.bits.lpr_num_entries = 63,
		.bits.pageclose = 0x1,
		.bits.opt_wrcam_fill_level = 1,
	},
	/* Default value */
	.sched3 = {
		.bits.rd_pghit_num_thresh = 4,
		.bits.wr_pghit_num_thresh = 4,
		.bits.wrcam_highthresh = 2,
		.bits.wrcam_lowthresh = 8,
	},
	/* Default value */
	.sched4 = {
		.bits.rd_act_idle_gap = 16,
		.bits.wr_act_idle_gap = 0x8,
		.bits.rd_page_exp_cycles = 0x40,
		.bits.wr_page_exp_cycles = 0x8,
	},
};

#elif defined(CONFIG_SIGIB)
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct ddrctl_perf_para ddrctl_perf_reg_val_single = {
	.schedtmg0 = {
		.bits.pageclose_timer = 0,
	},
	.perflpr1 = {
		.bits.lpr_max_starve = 251,
		.bits.lpr_xact_run_length = 64,
	},
	.perfwr1 = {
		.bits.w_max_starve = 251,
		.bits.w_xact_run_length = 64,
	},
	.sched0 = {
		.bits.pageclose = 1,
		.bits.opt_wrcam_fill_level = 1,
		.bits.opt_vprw_sch = 1,
		.bits.lpddr5_opt_act_timing = 1,
		.bits.lpr_num_entries = 0x3f,
		.bits.lpddr4_opt_act_timing = 1,
	},
	.addrmap12 = {
		.bits.bank_hash_en = 1,
	},
	.sched5 = {
		.bits.wrecc_cam_lowthresh = 0x4,
		.bits.wrecc_cam_highthresh = 0x2,
		.bits.dis_opt_loaded_wrecc_cam_fill_level = 0x0,
		.bits.dis_opt_valid_wrecc_cam_fill_level = 0x0,
	},
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct ddrctl_perf_para ddrctl_perf_reg_val_dual = {
	.schedtmg0 = {
		.bits.pageclose_timer = 0,
	},
	.perflpr1 = {
		.bits.lpr_max_starve = 512,
		.bits.lpr_xact_run_length = 64,
	},
	.perfwr1 = {
		.bits.w_max_starve = 512,
		.bits.w_xact_run_length = 64,
	},
	.sched0 = {
		.bits.pageclose = 1,
		.bits.opt_wrcam_fill_level = 1,
		.bits.opt_vprw_sch = 1,
		.bits.lpddr5_opt_act_timing = 1,
		.bits.lpr_num_entries = 0x3f,
		.bits.lpddr4_opt_act_timing = 1,
	},
	.addrmap12 = {
		.bits.bank_hash_en = 1,
	},
	.sched5 = {
		.bits.wrecc_cam_lowthresh = 0x4,
		.bits.wrecc_cam_highthresh = 0x2,
		.bits.dis_opt_loaded_wrecc_cam_fill_level = 0x0,
		.bits.dis_opt_valid_wrecc_cam_fill_level = 0x0,
	},
};
#endif


/* Static Check:
 * We need to ensure that the number of offset data elements and para data elements is consistent,
 * and that they correspond one-to-one.
 */
static_assert((sizeof(ddrctl_perf_reg_offset)/sizeof(uint32_t))== (sizeof(ddrctl_perf_reg_val_dual)/sizeof(uint32_t)), \
				"Please revise the definition of ddrctl control related parameters!!");
static_assert((sizeof(ddrctl_perf_reg_offset)/sizeof(uint32_t))== (sizeof(ddrctl_perf_reg_val_single)/sizeof(uint32_t)), \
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
int8_t ddrc_get_perf_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config)
{
	/* FIXME: add lpddr4 */
	if (input->ddr_type != (uint8_t)LPDDR5) {
		return -1;
	}

	if (input->cs_num == 2U) {
		config->offset_array = ddrctl_perf_reg_offset;
		config->value_array = (uint32_t*)&ddrctl_perf_reg_val_dual;
	} else {
		config->offset_array = ddrctl_perf_reg_offset;
		config->value_array = (uint32_t*)&ddrctl_perf_reg_val_single;

	}
	config->array_size = (uint32_t)ARRAY_SIZE(ddrctl_perf_reg_offset);

	return 0;
}
