#ifndef IMPL_TYPE_RB_ARADIAGGW_ROUTINEID_H
#define IMPL_TYPE_RB_ARADIAGGW_ROUTINEID_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    rb/aradiaggw/impl_type_routineid.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace rb {
    namespace aradiaggw {
        using RoutineID = enum class RoutineID:uint8_t {
                             RI_UNKNOWN = 0U, 
                             /**********************************************
                              * no define
                              */
                             EOL_CALIBRATION, 
                             /**********************************************
                              * 0x4081
                              */
                             AFTERSALES_CALIBRATION, 
                             /**********************************************
                              * 0x4082
                              */
                             TARGET_INQUIRE, 
                             /**********************************************
                              * 0x4083
                              */
                             TARGET_CAPTURE, 
                             /**********************************************
                              * 0x4088
                              */
                             ONLINE_CALIBRATION, 
                             /**********************************************
                              * 0x4084
                              */
                             SVS_EOL_CALIBRATION, 
                             /**********************************************
                              * 0x306D Zeeker new add
                              */
                             IMU_EOL_CALIBRATION, 
                             /**********************************************
                              * 0xDC15 Zeeker new add
                              */
                             DYNAMIC_EOL_CALIBRATION, 
                             /**********************************************
                              * 0x3055 Zeeker new add
                              */
                             ROUTINE_ID_MAX
                           };
    }
}

#endif

