#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_SENSORXXTRINSIC_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_SENSORXXTRINSIC_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_sensorxxtrinsic.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/array.h>
#include "com/bosch/wave3/calibration/impl_type_sensorextrinsic.h"
#include "com/bosch/wave3/calibration/impl_type_vehiclesize.h"
#include "com/bosch/wave3/calibration/impl_type_vehiclestatus.h"
#include "com/bosch/wave3/calibration/impl_type_sensorid.h"
#include "com/bosch/wave3/calibration/impl_type_vehicleidentificationnumber.h"
#include "com/bosch/wave3/calibration/impl_type_calibinfo.h"
#include "com/bosch/wave3/calibration/impl_type_cameraintrinsic.h"
#include "com/bosch/wave3/calibration/impl_type_vehicleinfo.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace com {
    namespace bosch {
        namespace wave3 {
            namespace calibration {
                // RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
                using SensorXxtrinsic = struct SensorXxtrinsic {
                                           com::bosch::wave3::calibration::VehicleIdentificationNumber vin;
                                           com::bosch::wave3::calibration::VehicleInfo vehicle_info;
                                           com::bosch::wave3::calibration::VehicleSize vehicle_size;
                                           com::bosch::wave3::calibration::VehicleStatus vehicle_status;
                                           com::bosch::wave3::calibration::CalibInfo calib_info;
                                           ara::core::Array<com::bosch::wave3::calibration::SensorId, 16> sensor_ids;
                                           ara::core::Array<com::bosch::wave3::calibration::CameraIntrinsic, 16> sensor_intrinsics;
                                           ara::core::Array<com::bosch::wave3::calibration::SensorExtrinsic, 16> sensor_extrinsics;
                                         };
            }
        }
    }
}

#endif

