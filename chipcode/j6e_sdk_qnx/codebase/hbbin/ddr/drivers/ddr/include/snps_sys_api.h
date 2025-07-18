/**
 * @file        snps_ddrctl_para.h
 * @brief       Provide ddrctl parameter structure definition
 * @details     Provide ddrctl parameter structure definition, include control, pstate, port and addrmap
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0 : base in DWC LPDDR5/4/4X Controller Version: 1.20a-lca00
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SNPS_DDRSYS_API_H_
#define SNPS_DDRSYS_API_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include "snps_ctl_reg_union.h"
#include "drivers/ddr/ddr_para.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

uint8_t* sys_get_byte_swap_config(uint8_t sys, uint8_t swap_type);
int8_t
sys_parser_adc(uint32_t board_id, uint8_t* out_board_id, uint8_t *ddr_type,
		uint8_t *cs_num, uint8_t *swap_type, uint8_t *board_ddr_num);
int8_t sys_get_dqsel_config(uint8_t sys, uint8_t swap_type, uint8_t** val_array, uint32_t** offset_array, uint32_t* array_size);
uint8_t sys_set_inline_ecc_config(uint32_t input_inline_ecc);
int8_t sys_get_ssmod_config(union ddr_ssmod_cfg *ssmod_cfg_para);
int32_t sys_get_ddr_check_config(uint32_t* max_fail_cnt,
				 uint32_t* check_range_num,
				 uint32_t** offset_array,
				 uint32_t* array_size);
int32_t sys_ddr_check_max_fail_callback(uint32_t fail_cnt);

extern struct ddr_sys_para sys_para;

#endif  // SNPS_DDRSYS_API_H_
