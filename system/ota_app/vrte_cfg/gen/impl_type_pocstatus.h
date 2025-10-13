#ifndef IMPL_TYPE_POCSTATUS_H
#define IMPL_TYPE_POCSTATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_pocstatus.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 15, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using PocStatus = struct PocStatus {
                     uint8_t CAM_PWR_POC01;
                     uint8_t CAM_PWR_POC02;
                     uint8_t CAM_PWR_POC03;
                     uint8_t CAM_PWR_POC04;
                     uint8_t CAM_PWR_POC05;
                     uint8_t CAM_PWR_POC06;
                     uint8_t CAM_PWR_POC07;
                     uint8_t CAM_PWR_POC08;
                     uint8_t CAM_PWR_POC09;
                     uint8_t CAM_PWR_POC10;
                     uint8_t CAM_PWR_POC11;
                     uint8_t CAM_PWR_POC12;
                     uint8_t CAM_PWR_POC13;
                   };

#endif

