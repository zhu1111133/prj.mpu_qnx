#ifndef IMPL_TYPE_RB_ARADIAGGW_CALIBCOMPLETESTATUS_H
#define IMPL_TYPE_RB_ARADIAGGW_CALIBCOMPLETESTATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    rb/aradiaggw/impl_type_calibcompletestatus.h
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
        using CalibCompleteStatus = enum class CalibCompleteStatus:uint8_t {
                                       CS_UNKNOWN = 0U, 
                                       CS_CALIB_COMPLETED, 
                                       /**********************************************
                                        * 0106: zeeker
                                        */
                                       CS_CALIB_ABORTED, 
                                       /**********************************************
                                        * 0106: zeeker
                                        */
                                       CS_CALIB_Execeted, 
                                       /**********************************************
                                        * 0106: zeeker
                                        */
                                       CS_MAX
                                     };
    }
}

#endif

