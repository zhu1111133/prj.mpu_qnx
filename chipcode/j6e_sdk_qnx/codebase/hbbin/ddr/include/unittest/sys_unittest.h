/**
 * @file        sys_unittest.h
 * @brief       header file template
 * @details     header file to reference
 * @todo        Pending Reviews
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef SYS_UNITTEST_H_
#define SYS_UNITTEST_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <generated/autoconf.h>
#include <ddr/ddr_info.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
// Test interface
void hobot_ddr_unittest(const struct ddrsys_info *ddr_info);

#endif  // SYS_UNITTEST_H_
