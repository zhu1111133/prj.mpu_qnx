#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_IMU_CALIBERROR_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_IMU_CALIBERROR_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_imu_caliberror.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace com {
    namespace bosch {
        namespace wave3 {
            namespace calibration {
                using imu_CalibError = enum class imu_CalibError:uint8_t {
                                          CALIB_SUCCESS = 0U, 
                                          CALIB_ERROR_Cali_Timeout, 
                                          CALIB_ERROR_PowerMode, 
                                          CALIB_ERROR_Suspension_Level, 
                                          CALIB_ERROR_Tyre_Pressure, 
                                          CALIB_ERROR_Result_Out_Of_Range, 
                                          CALIB_ERROR_Vehilcle_Not_Standstill, 
                                          CALIB_ERROR_Signal_Invalid, 
                                          CALIB_ERROR_MAX
                                        };
            }
        }
    }
}

#endif

