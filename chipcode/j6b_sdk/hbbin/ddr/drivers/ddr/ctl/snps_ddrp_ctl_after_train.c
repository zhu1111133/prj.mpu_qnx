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
struct ddrctl_after_train_para {
	union reg_rfshctl0 rfshctl0;
	union reg_pwrctl pwrctl;
	union reg_zqctl0 zqctl0;
	union reg_deratectl0 deratectl0;
	union reg_opctrl1 opctrl1;
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
	union reg_pctrl		pctrl;
#elif defined(CONFIG_SIGIB)
	union reg_pctrl		port0_pctrl;
	union reg_pctrl		port1_pctrl;
	union reg_pctrl		port2_pctrl;
#endif
};

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
/**
 * ddrctl control register set that needs to be configured, suitable for LPDDR4/5
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ddrctl_after_train_reg_offset[] = {
	DDRCTL_RFSHCTL0_OFFSET,
	DDRCTL_PWRCTL_OFFSET,
	DDRCTL_ZQCTL0_OFFSET,
	DDRCTL_DERATECTL0_OFFSET,
	DDRCTL_OPCTRL1_OFFSET,
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
	DDRCTL_PCTRL_OFFSET,
#elif defined(CONFIG_SIGIB)
	DDRCTL_PORT0_PCTRL_OFFSET,
	DDRCTL_PORT1_PCTRL_OFFSET,
	DDRCTL_PORT2_PCTRL_OFFSET,
#endif
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ddrctl_after_train_para ddrctl_after_train_reg_val = {
	.rfshctl0 = {
		.bits.dis_auto_refresh = 0,
	},
	.pwrctl = {
		.bits.selfref_sw = 0x0,
		.bits.selfref_en = 0x0,
		.bits.powerdown_en = 0x0,
		.bits.en_dfi_dram_clk_disable = 0x1,
		.bits.stay_in_selfref = 0x0,
		.bits.dis_cam_drain_selfref = 0x0,
		.bits.lpddr4_sr_allowed = 0x1,
		.bits.dsm_en = 0x0,
	},
	.zqctl0 = {
		.bits.dis_auto_zq = 0,
	},
	.deratectl0 = {
		.bits.use_slow_rm_in_low_temp = 1,
		.bits.derate_enable = 1,
	},
	.opctrl1 = {
		.bits.dis_dq = 0,
		.bits.dis_hif = 0,
	},
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
 	.pctrl = {
 		.bits.port_en = 0x1,
 	},
#elif defined(CONFIG_SIGIB)
	.port0_pctrl = {
		.bits.port_en = 0x1,
	},
	.port1_pctrl = {
		.bits.port_en = 0x1,
	},
	.port2_pctrl = {
		.bits.port_en = 0x1,
	},
#endif
};


/* Static Check:
 * We need to ensure that the number of offset data elements and para data elements is consistent,
 * and that they correspond one-to-one.
 */
static_assert((sizeof(ddrctl_after_train_reg_offset)/sizeof(uint32_t))== (sizeof(ddrctl_after_train_reg_val)/sizeof(uint32_t)), \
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
int8_t ddrc_get_after_train_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* pair)
{
	/* FIXME: add lpddr4 */
	if (input->ddr_type != (uint8_t)LPDDR5) {
		return -1;
	}

	pair->offset_array = ddrctl_after_train_reg_offset;
	pair->value_array = (uint32_t*)&ddrctl_after_train_reg_val;
	pair->array_size = (uint32_t)ARRAY_SIZE(ddrctl_after_train_reg_offset);

	return 0;
}
