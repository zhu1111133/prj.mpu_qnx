#ifndef IMPL_TYPE_RB_ARADIAGGW_DYNAMICCALIBERROR_H
#define IMPL_TYPE_RB_ARADIAGGW_DYNAMICCALIBERROR_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    rb/aradiaggw/impl_type_dynamiccaliberror.h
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
        using DynamicCalibError = enum class DynamicCalibError:uint8_t {
                                     CALIB_SUCCESS = 0U, 
                                     CALIB_ERROR_INIT_FAIL, 
                                     CALIB_ERROR_HIGH_SPPED, 
                                     CALIB_ERROR_ANGLE_OVER_RANGE, 
                                     CALIB_ERROR_TRANSLATION_OVER_RANGE, 
                                     CALIB_ERROR_FAIL_TO_GET_INTRINSIC, 
                                     CALIB_ERROR_TARGET_DETECTION_FAILURE, 
                                     CALIB_ERROR_2D_3D_POINT_MATCH_FAILURE, 
                                     CALIB_ERROR_BAD_CONVERGENT_RESULT, 
                                     CALIB_ERROR_TIME_SYNC_ERROR, 
                                     CALIB_ERROR_SUBSCRIBE_CALIBRATION_PARAMETER_FAIL, 
                                     CALIB_ERROR_DATA_INSUFFICENT, 
                                     CALIB_ERROR_MAX, 
                                     CALIB_ONGOING
                                   };
    }
}

#endif

