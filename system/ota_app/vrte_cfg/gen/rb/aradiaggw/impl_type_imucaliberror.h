#ifndef IMPL_TYPE_RB_ARADIAGGW_IMUCALIBERROR_H
#define IMPL_TYPE_RB_ARADIAGGW_IMUCALIBERROR_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    rb/aradiaggw/impl_type_imucaliberror.h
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
        using ImuCalibError = enum class ImuCalibError:uint8_t {
                                 CALIB_SUCCESS = 0U, 
                                 CALIB_ERROR_CALI_TIMEOUT, 
                                 CALIB_ERROR_POWER_MODE, 
                                 CALIB_ERROR_SUSPENSION_LEVEL, 
                                 CALIB_ERROR_TYRE_PRESSURE, 
                                 CALIB_ERROR_REULT_OUT_OF_RANGE, 
                                 CALIB_ERROR_VEHICLE_NOT_STANDSTILL, 
                                 CALIB_ERROR_SINGAL_INVALID, 
                                 CALIB_ERROR_MAX, 
                                 CALIB_ONGOING
                               };
    }
}

#endif

