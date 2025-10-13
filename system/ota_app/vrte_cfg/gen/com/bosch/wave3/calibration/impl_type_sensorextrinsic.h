#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_SENSOREXTRINSIC_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_SENSOREXTRINSIC_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_sensorextrinsic.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/array.h>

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
                using SensorExtrinsic = struct SensorExtrinsic {
                                           double rx;
                                           double ry;
                                           double rz;
                                           double tx;
                                           double ty;
                                           double tz;
                                           ara::core::Array<double, 16> transform_world;
                                           ara::core::Array<double, 16> transform_vehicle;
                                         };
            }
        }
    }
}

#endif

