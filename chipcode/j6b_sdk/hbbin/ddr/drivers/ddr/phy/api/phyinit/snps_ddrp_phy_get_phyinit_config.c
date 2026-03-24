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
#include "snps_phy_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/


/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/

int8_t ddrphy_get_phyinit_config_pll_fstrlock(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U)
			*config = phyinit_config_pll_fstrlock_lpddr5;
		else
			return -1;
	} else {
		return -1;
	}

	return 0;
}

int8_t ddrphy_get_phyinit_config_optimal_pll(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U)
			*config = phyinit_config_optimal_pll_lpddr5;
		else
			return -1;
	} else {
		return -1;
	}

	return 0;
}

/* coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01 */
int8_t ddrphy_get_phyinit_config_head(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
	uint32_t* offset_array;
	uint16_t* val_array;
#endif

#if defined(CONFIG_SIGIP)
	static uint16_t pptctlstatic_save_array[4] = {0};
#endif
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U) {
			if (input->cs_num == 1U)
				*config = init_5_6400_single_config_head;
			else
				*config = init_5_6400_dual_config_head;
		}
		else {
			return -1;
		}

	} else {
		return -1;
	}

#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
	uint8_t sys = 0;
	sys = input->ddrsys;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	offset_array = (uint32_t*)(config->offset_array);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	val_array = (uint16_t*)(config->value_array);
	for (uint32_t i = 0; i < config->array_size; i++) {
	#if defined(CONFIG_SIGIE)
		if (offset_array[i] == DWC_DDRPHYA_DBYTE0_p0_PptCtlStatic_OFFSET && input->ddrsys == 1U) {
			// swap val_array[i] with val_array[i+1]
			// swap val_array[i+2] with val_array[i+3]
			uint16_t tmp = val_array[i];
			val_array[i] = val_array[i + 1U];
			val_array[i + 1U] = tmp;
			tmp = val_array[i + 2U];
			val_array[i + 2U] = val_array[i + 3U];
			val_array[i + 3U] = tmp;
			break;
		}
	#else
		if (offset_array[i] == DWC_DDRPHYA_DBYTE0_p0_PptCtlStatic_OFFSET) {
			if (pptctlstatic_save_array[0] == 0x0U) {
				pptctlstatic_save_array[0] = val_array[i];
				pptctlstatic_save_array[1] = val_array[i + 1];
				pptctlstatic_save_array[2] = val_array[i + 2];
				pptctlstatic_save_array[3] = val_array[i + 3];
			}

			if ((sys == 0) || (sys == 3)
				|| (sys == 5) || (sys == 6)) {
				val_array[i] = pptctlstatic_save_array[0];
				val_array[i + 1] = pptctlstatic_save_array[1];
				val_array[i + 2] = pptctlstatic_save_array[2];
				val_array[i + 3] = pptctlstatic_save_array[3];
			} else {
				val_array[i] = pptctlstatic_save_array[1];
				val_array[i + 1] = pptctlstatic_save_array[0];
				val_array[i + 2] = pptctlstatic_save_array[3];
				val_array[i + 3] = pptctlstatic_save_array[2];
			}
			break;
		}
	#endif
	}
#endif

	return 0;
}

int8_t ddrphy_get_phyinit_config_psloop(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U) {
			if (input->cs_num == 1U)
				*config = init_5_6400_single_config_psloop;
			else
				*config = init_5_6400_dual_config_psloop;
		}
		else {
			return -1;
		}
	} else {
		return -1;
	}

	return 0;
}

int8_t ddrphy_get_phyinit_config_seq0bdly(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U) {
			if (input->cs_num == 1U)
				*config = init_5_6400_single_config_seq0bdly;
			else
				*config = init_5_6400_dual_config_seq0bdly;
		}
		else
			return -1;
	} else {
		return -1;
	}

	return 0;
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int8_t ddrphy_get_phyinit_dmem_head(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{

	if (input == NULL || config == NULL) {
		return -1;
	}


	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		struct pmu_smb_lpddr5_16b *lpddr5_dmem_para = NULL;
		if (input->freq == 6400U) {
			if (input->cs_num == 1U)
				*config = init_5_6400_single_dmem_head;
			else
				*config = init_5_6400_dual_dmem_head;
		}
		else
			return -1;

		/* Start config dmem head */
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		lpddr5_dmem_para = (struct pmu_smb_lpddr5_16b *)config->value_array;
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
		uint8_t sys = 0;
		sys = input->ddrsys;

	#if defined(CONFIG_SIGIE)
		if ((sys == 1U) || (sys == 2U))
			lpddr5_dmem_para->UpperLowerByte_VrefInc = 0xc01;
		else if (sys == 0U)
			lpddr5_dmem_para->UpperLowerByte_VrefInc = 0x301;
	#else
		if ((sys == 0) || (sys == 3)
			|| (sys == 5) || (sys == 6)) {
			lpddr5_dmem_para->UpperLowerByte_VrefInc = 0x1;
		} else if ((sys == 1) || (sys == 2)
			|| (sys == 4) || (sys == 7)) {
			lpddr5_dmem_para->UpperLowerByte_VrefInc = 0xf01;
		}
	#endif
		else
			return - 1;
#endif

		if ((CONFIG_TRAIN_MSG_LOG_LEVEL == 2) || (input->debug == 1U))
			lpddr5_dmem_para->Reserved13_HdtCtrl = (uint16_t)MAX_DETAILED_DEBUG;
		else
			lpddr5_dmem_para->Reserved13_HdtCtrl = (uint16_t)FIRMWARE_COMPLETE;
	} else {
		return -1;
	}

	return 0;
}

int8_t ddrphy_get_phyinit_pie_l(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U) {
			if (input->cs_num == 1U)
				*config = init_5_6400_single_pie_l;
			else
				*config = init_5_6400_dual_pie_l;
		}
		else
			return -1;
	} else {
		return -1;
	}

	return 0;
}

int8_t ddrphy_get_phyinit_pie_m(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U) {
			if (input->cs_num == 1U)
				*config = init_5_6400_single_pie_m;
			else
				*config = init_5_6400_dual_pie_m;
		}
		else
			return -1;
	} else {
		return -1;
	}

	return 0;
}

int8_t ddrphy_get_phyinit_pie_pstate_l(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U) {
			if (input->cs_num == 1U)
				*config = init_5_6400_single_pie_pstate_l;
			else
				*config = init_5_6400_dual_pie_pstate_l;
		}
		else
			return -1;
	} else {
		return -1;
	}

	return 0;
}

int8_t ddrphy_get_phyinit_pie_pstate(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U) {
			if (input->cs_num == 1U)
				*config = init_5_6400_single_pie_pstate;
			else
				*config = init_5_6400_dual_pie_pstate;
		}
		else
			return -1;
	} else {
		return -1;
	}

	return 0;
}

int8_t ddrphy_get_phyinit_pie_training(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U) {
			if (input->cs_num == 1U)
				*config = init_5_6400_single_pie_training;
			else
				*config = init_5_6400_dual_pie_training;
		}
		else
			return -1;
	} else {
		return -1;
	}

	return 0;
}

int8_t ddrphy_get_phyinit_pie(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		if (input->freq == 6400U) {
			if (input->cs_num == 1U)
				*config = init_5_6400_single_pie;
			else
				*config = init_5_6400_dual_pie;
		}
		else
			return -1;
	} else {
		return -1;
	}

	return 0;
}

