#ifndef IMPL_TYPE_PD_CAMERA_POWER_STATUS_H
#define IMPL_TYPE_PD_CAMERA_POWER_STATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_pd_camera_power_status.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_pd_power_type.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 15, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using PD_CAMERA_POWER_STATUS = struct PD_CAMERA_POWER_STATUS {
                                  PD_POWER_TYPE CAM_PWR_POC01;
                                  PD_POWER_TYPE CAM_PWR_POC02;
                                  PD_POWER_TYPE CAM_PWR_POC03;
                                  PD_POWER_TYPE CAM_PWR_POC04;
                                  PD_POWER_TYPE CAM_PWR_POC05;
                                  PD_POWER_TYPE CAM_PWR_POC06;
                                  PD_POWER_TYPE CAM_PWR_POC07;
                                  PD_POWER_TYPE CAM_PWR_POC08;
                                  PD_POWER_TYPE CAM_PWR_POC09;
                                  PD_POWER_TYPE CAM_PWR_POC10;
                                  PD_POWER_TYPE CAM_PWR_POC11;
                                  PD_POWER_TYPE CAM_PWR_POC12;
                                  PD_POWER_TYPE CAM_PWR_POC13;
                                };

#endif

