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
#ifndef SNPS_DDRCTL_API_H_
#define SNPS_DDRCTL_API_H_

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
extern struct ddr_ctrl_para ctrl_para;

int8_t ddrc_get_addrmap_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* pair);
int8_t ddrc_get_after_train_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* pair);
int8_t ddrc_get_common_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);
#if defined(CONFIG_IORETENTION)
int8_t ddrc_get_ioretention_save_reg_list(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);
#endif
int8_t ddrc_get_perf_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);
int8_t ddrc_get_time_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);
int8_t ddrc_get_time2_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);



#endif  // SNPS_DDRCTL_API_H_
