#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_TYPE_IMU_CALI_RES_CODE_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_TYPE_IMU_CALI_RES_CODE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_type_imu_cali_res_code.h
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
                /**********************************************
                 * imu data structure
                 */
                using TYPE_IMU_CALI_RES_CODE = enum class TYPE_IMU_CALI_RES_CODE:uint8_t {
                                                  Fully_Calibration = 0U, 
                                                  Intrinsic_Invalid = 1U, 
                                                  Extrinsic_Invalid = 2U, 
                                                  Both_Invalid = 3U
                                                };
            }
        }
    }
}

#endif

