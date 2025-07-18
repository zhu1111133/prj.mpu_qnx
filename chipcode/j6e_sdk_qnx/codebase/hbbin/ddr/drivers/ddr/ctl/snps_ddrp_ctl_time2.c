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
#include "snps_sys_api.h"
#include "snps_ctl_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
struct ddrctl_time2_para {
	union reg_deratectl1 deratectl1;
	union reg_deratectl2 deratectl2;
	union reg_deratectl6 deratectl6;
	union reg_derateint derateint;
	union reg_derateval0 derateval0;
	union reg_derateval1 derateval1;
	union reg_rfshctl0 rfshctl0;
	union reg_dqsoscruntime dqsoscruntime;
	union reg_pwrctl pwrctl;
};
/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
/**
 * ddrctl control register set that needs to be configured, suitable for LPDDR4/5
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ddrctl_time2_reg_offset[] = {
	DDRCTL_DERATECTL1_OFFSET,
	DDRCTL_DERATECTL2_OFFSET,
	DDRCTL_DERATECTL6_OFFSET,
	DDRCTL_DERATEINT_OFFSET,
	DDRCTL_DERATEVAL0_OFFSET,
	DDRCTL_DERATEVAL1_OFFSET,
	DDRCTL_RFSHCTL0_OFFSET,
	DDRCTL_DQSOSCRUNTIME_OFFSET,
	DDRCTL_PWRCTL_OFFSET,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ddrctl_time2_para ddrctl_time2_reg_val_6400 = {
	.deratectl1 = {
		.bits.active_derate_byte_rank0 = 0x3,
	},
	.deratectl2 = {
		.bits.active_derate_byte_rank1 = 0x3,
	},
	.deratectl6 = {
		.bits.derate_mr4_tuf_dis = 0x1,
	},
	.derateint = {
		.bits.mr4_read_interval = 0x7f69300,
	},
	.derateval0 = {
		.bits.derated_t_rrd = 0x6,
		.bits.derated_t_rp = 0x10,
		.bits.derated_t_ras_min = 0x24,
		.bits.derated_t_rcd = 0x10,
	},
	.derateval1 = {
		.bits.derated_t_rc = 0x33,
	},
	.rfshctl0 = {
		.bits.dis_auto_refresh = 0x1,
	},
	.dqsoscruntime = {
		.bits.wck2dqo_runtime = 0x4,
		.bits.dqsosc_runtime = 0x4,
	},
	.pwrctl = {
		.bits.selfref_en = 0x0,
		.bits.powerdown_en = 0x0,
		.bits.en_dfi_dram_clk_disable = 0x0,
		.bits.selfref_sw = 0x1,
		.bits.stay_in_selfref = 0x0,
		.bits.dis_cam_drain_selfref = 0x0,
		.bits.lpddr4_sr_allowed = 0x1,
		.bits.dsm_en = 0x0,
	},
};


/* Static Check:
 * We need to ensure that the number of offset data elements and para data elements is consistent,
 * and that they correspond one-to-one.
 */
static_assert((sizeof(ddrctl_time2_reg_offset)/sizeof(uint32_t))== (sizeof(ddrctl_time2_reg_val_6400)/sizeof(uint32_t)), \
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
/* coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01 */
int8_t ddrc_get_time2_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config)
{
	const uint8_t* byte_swap_config;

	/* FIXME: add lpddr4 */
	struct ddrctl_time2_para* para;
	if (input->ddr_type != (uint8_t)LPDDR5) {
		return -1;
	}
	if (input->freq != (uint32_t)FREQ_6400) {
		return -1;
	}

	if (input->freq == (uint32_t)FREQ_6400) {
		config->offset_array = ddrctl_time2_reg_offset;
		config->value_array = (uint32_t*)&ddrctl_time2_reg_val_6400;
		config->array_size = (uint32_t)ARRAY_SIZE(ddrctl_time2_reg_offset);
	} else {
		return -1;
	}

	/* FIXME: change swap type */
	byte_swap_config = sys_get_byte_swap_config(input->ddrsys, (uint8_t)SWAP_TYPE0);
	if (byte_swap_config == NULL) {
		return -1;
	}

	para = (struct ddrctl_time2_para*)config->value_array;
	if (input->channel == 0U) {
		if (byte_swap_config[0] == (uint8_t)BYTE0) {
			para->deratectl1.configs = 0x1;
			para->deratectl2.configs = 0x1;
		} else {
			para->deratectl1.configs = 0x2;
			para->deratectl2.configs = 0x2;
		}
	} else {
		if (byte_swap_config[2] == (uint8_t)BYTE2) {
			para->deratectl1.configs = 0x1;
			para->deratectl2.configs = 0x1;
		} else {
			para->deratectl1.configs = 0x2;
			para->deratectl2.configs = 0x2;
		}
	}

	return 0;
}
