#ifndef IMPL_TYPE_PD_CAMERA_GPIO_RESULT_H
#define IMPL_TYPE_PD_CAMERA_GPIO_RESULT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_pd_camera_gpio_result.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_pd_gpio_type.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
/**********************************************
 * GPIO modification notes on 08-29-2023:1. Rename phyx to desx2. Rename ctrl_1v8 to err_local3. split one error local to four units4. add power down GPIO5. add more lock GPIO
 */
// RULECHECKER_comment(1, 17, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using PD_CAMERA_GPIO_RESULT = struct PD_CAMERA_GPIO_RESULT {
                                 PD_GPIO_TYPE soc1_des0_err_local0;
                                 PD_GPIO_TYPE soc1_des0_err_local1;
                                 PD_GPIO_TYPE soc1_des0_err_local2;
                                 PD_GPIO_TYPE soc1_des0_err_local3;
                                 PD_GPIO_TYPE soc1_des2_err_local0;
                                 PD_GPIO_TYPE soc1_des2_err_local1;
                                 PD_GPIO_TYPE soc1_des2_err_local2;
                                 PD_GPIO_TYPE soc1_des2_err_local3;
                                 PD_GPIO_TYPE soc1_des0_lock;
                                 PD_GPIO_TYPE soc1_des1_lock;
                                 PD_GPIO_TYPE soc1_des2_lock;
                                 PD_GPIO_TYPE soc1_ser1_pd;
                                 PD_GPIO_TYPE soc1_ser2_pd;
                                 PD_GPIO_TYPE soc2_des3_err_local0;
                                 PD_GPIO_TYPE soc2_des3_lock;
                               };

#endif

