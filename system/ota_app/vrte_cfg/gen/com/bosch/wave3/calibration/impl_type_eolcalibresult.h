#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_EOLCALIBRESULT_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_EOLCALIBRESULT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_eolcalibresult.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/vector.h>
#include "com/bosch/wave3/calibration/impl_type_deltasensorextrinsic.h"
#include "com/bosch/wave3/calibration/impl_type_caliberror.h"
#include "com/bosch/wave3/calibration/impl_type_resultstatus.h"
#include "com/bosch/wave3/calibration/impl_type_sensorid.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace com {
    namespace bosch {
        namespace wave3 {
            namespace calibration {
                // RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
                using EolCalibResult = struct EolCalibResult {
                                          ara::core::Vector<com::bosch::wave3::calibration::SensorId> sensor_ids;
                                          ara::core::Vector<com::bosch::wave3::calibration::ResultStatus> eol_calib_statuses;
                                          ara::core::Vector<com::bosch::wave3::calibration::DeltaSensorExtrinsic> delta_sensor_extrinsics;
                                          ara::core::Vector<com::bosch::wave3::calibration::CalibError> eol_calib_errors;
                                        };
            }
        }
    }
}

#endif

