/**
 * @file        snps_ddrp_ctl_freq.c
 * @brief       ddr parameters related to per pstate
 * @details     Provides pstate parameters related to DDR initialization parameters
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
#include "ddrp_api.h"
#include "snps_sys_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * @struct pcb_info
 * @brief Pcb information determines sdram information
 *        According to the voltage value of adc, detect the sdram type
 * @NO{S03E04C02}
 */
struct pcb_info {
	uint32_t		adc_min_mv;	/**< ADC minimum value for specified sdram type*/
	uint32_t		adc_max_mv;	/**< ADC maximum value for specified sdram type*/
	enum ddr_type_e		ddr_type;	/**< Sdram type */
	enum ddr_rank		cs_num;		/**< Sdram rank number */
	enum ddr_swap_type	swap_type;	/**< Swap type */
	uint8_t 		board_ddr_num;  /**< Board ddr number */
};

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
/**
 * List valid pcb data sets
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct pcb_info pcb_info_table[] = {
	{0,	40,  	LPDDR4,  	SINGLE_RANK, 	SWAP_TYPE0,	3},
	{41,  	80,  	LPDDR4,  	DUAL_RANK, 	SWAP_TYPE0,	3},
	{81,  	140,  	LPDDR4,  	SINGLE_RANK, 	SWAP_TYPE1,	3},
	{141,  	220,  	LPDDR4,  	DUAL_RANK,	SWAP_TYPE1,	3},
	{221,  	320,  	LPDDR4x,  	SINGLE_RANK,	SWAP_TYPE0,	3},
	{321,  	420,  	LPDDR4x,  	DUAL_RANK,	SWAP_TYPE0,	3},
	{421,  	540,  	LPDDR4x,  	SINGLE_RANK,	SWAP_TYPE1,	3},
	{541,  	680,  	LPDDR4x,  	DUAL_RANK,	SWAP_TYPE1,	3},
	{681,  	820,  	LPDDR5,  	SINGLE_RANK,	SWAP_TYPE0,	3},
	{821,  	960,  	LPDDR5,  	DUAL_RANK,	SWAP_TYPE0,	3},
	{961,  	1100,  	LPDDR5,  	SINGLE_RANK,	SWAP_TYPE1,	3},
	{1101,  1240,  	LPDDR5,  	DUAL_RANK,	SWAP_TYPE1,	3},
	{1241,  1380,  	LPDDR5,  	SINGLE_RANK,	SWAP_TYPE0,	2},
	{1381,  1520,  	LPDDR5,  	DUAL_RANK,	SWAP_TYPE0,	2},
	{1521,  1660,  	TYPE_RESERVED,  SINGLE_RANK,	SWAP_TYPE0,	3},
	{1661,  1800,  	TYPE_RESERVED,  SINGLE_RANK,	SWAP_TYPE0,	3},
};

#if defined(CONFIG_PARA_R52)
int8_t sys_parser_adc(uint32_t adc, uint8_t* board_id, uint8_t *ddr_type, uint8_t *cs_num, uint8_t *swap_type)
{
	uint32_t i;
	const struct pcb_info *pcb_info = NULL;

	for (i = 0; i < ARRAY_SIZE(pcb_info_table); i++) {
		if (adc >= pcb_info_table[i].adc_min_mv && adc <= pcb_info_table[i].adc_max_mv) {
			pcb_info = &pcb_info_table[i];
			break;
		}
	}

	if (pcb_info == NULL) {
		return -1;
	}

	if (board_id != NULL) {
		*board_id = i;
	}

	if (ddr_type != NULL) {
		*ddr_type = pcb_info->ddr_type;
	}

	if (cs_num != NULL) {
		*cs_num = pcb_info->cs_num;
	}

	if (swap_type != NULL) {
		*swap_type = pcb_info->swap_type;
	}

	return 0;
}
#else
int8_t
sys_parser_adc(uint32_t board_id, uint8_t* out_board_id, uint8_t *ddr_type,
		uint8_t *cs_num, uint8_t *swap_type, uint8_t *board_ddr_num)
{
	const struct pcb_info *pcb_info_ptr = NULL;

	if (board_id >= ARRAY_SIZE(pcb_info_table)) {
		return -1;
	}

	pcb_info_ptr = &pcb_info_table[board_id];

	if (out_board_id != NULL) {
		*out_board_id = (uint8_t)board_id;
	}

	if (ddr_type != NULL) {
		*ddr_type = (uint8_t)pcb_info_ptr->ddr_type;
	}

	if (cs_num != NULL) {
		*cs_num = (uint8_t)pcb_info_ptr->cs_num;
	}

	if (swap_type != NULL) {
		*swap_type = (uint8_t)pcb_info_ptr->swap_type;
	}

	if (board_ddr_num != NULL) {
		*board_ddr_num = pcb_info_ptr->board_ddr_num;
	}

	return 0;
}
#endif



