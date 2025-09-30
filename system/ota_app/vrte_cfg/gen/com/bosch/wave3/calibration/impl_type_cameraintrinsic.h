#ifndef IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_CAMERAINTRINSIC_H
#define IMPL_TYPE_COM_BOSCH_WAVE3_CALIBRATION_CAMERAINTRINSIC_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    com/bosch/wave3/calibration/impl_type_cameraintrinsic.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/array.h>
#include <cstdint>
#include "com/bosch/wave3/calibration/impl_type_cameramodel.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace com {
    namespace bosch {
        namespace wave3 {
            namespace calibration {
                // RULECHECKER_comment(1, 13, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
                using CameraIntrinsic = struct CameraIntrinsic {
                                           ara::core::Array<int8_t, 32> serial_num;
                                           uint16_t width;
                                           uint16_t height;
                                           float fx;
                                           float fy;
                                           float cx;
                                           float cy;
                                           double mean_reprojection_error;
                                           double max_reprojection_error;
                                           com::bosch::wave3::calibration::CameraModel camera_model;
                                           ara::core::Array<float, 30> parameters;
                                         };
            }
        }
    }
}

#endif

