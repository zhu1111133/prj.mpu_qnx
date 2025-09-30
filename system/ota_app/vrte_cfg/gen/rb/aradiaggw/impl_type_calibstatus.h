#ifndef IMPL_TYPE_RB_ARADIAGGW_CALIBSTATUS_H
#define IMPL_TYPE_RB_ARADIAGGW_CALIBSTATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    rb/aradiaggw/impl_type_calibstatus.h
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
        using CalibStatus = enum class CalibStatus:uint8_t {
                               CS_UNKNOWN = 0U, 
                               /**********************************************
                                * unknown
                                */
                               CALIB_SUCCESS, 
                               /**********************************************
                                * calibration success
                                */
                               ON_CALIB, 
                               /**********************************************
                                * on calibration
                                */
                               CALIB_FAIL, 
                               /**********************************************
                                * calibration failed
                                */
                               UNCONFIG, 
                               /**********************************************
                                * no configuration
                                */
                               AFTERSALES_FAIL, 
                               /**********************************************
                                * after sales failed
                                */
                               CALIB_STATUS_MAX
                             };
    }
}

#endif

