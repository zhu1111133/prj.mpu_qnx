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
#ifndef DDRP_API_H_
#define DDRP_API_H_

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

int32_t ddrp_get_para(struct ddr_config_para** para);

#endif  // DDRP_API_H_
