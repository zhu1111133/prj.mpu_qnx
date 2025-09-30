#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_IMU_CALIBRATE_PARAMETER_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_IMU_CALIBRATE_PARAMETER_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_imu_calibrate_parameter.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/vector.h>
#include "com/bosch/wave3/calibration/impl_type_imu_caliberror.h"
#include "com/bosch/wave3/calibration/impl_type_type_imu_cali_res_code.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace com {
    namespace bosch {
        namespace wave3 {
            namespace calibration {
                // RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
                using IMU_Calibrate_Parameter = struct IMU_Calibrate_Parameter {
                                                   double roll;
                                                   double pitch;
                                                   double yaw;
                                                   com::bosch::wave3::calibration::TYPE_IMU_CALI_RES_CODE code;
                                                   ara::core::Vector<com::bosch::wave3::calibration::imu_CalibError> calib_errors;
                                                 };
            }
        }
    }
}

#endif

