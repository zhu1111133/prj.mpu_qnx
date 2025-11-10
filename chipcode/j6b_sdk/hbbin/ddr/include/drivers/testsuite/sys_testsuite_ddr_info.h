/**
 * @file        sys_testsuite_ddr_info.h
 * @brief       header file template
 * @details     header file to reference
 * @todo        Pending Reviews
 * @author      yuewen.li@horizon.ai
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef SYS_TESTSUITE_DDR_INFO_H_
#define SYS_TESTSUITE_DDR_INFO_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include "../../drivers/ddr/Snps/dwc_ap_lpddr54/include/snps_ddr.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
struct DDR_BASE_PARA {
	uintptr_t ddr_base_addr[DDR_SYS_MAX];
	uintptr_t ddr_size[DDR_SYS_MAX];
	uint8_t ddr_sys_is_enable[DDR_SYS_MAX];
	uint8_t ddr_is_dual_rank;
};

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

#endif  // SYS_TESTSUITE_DDR_INFO_H_
