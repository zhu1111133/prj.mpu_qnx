#ifndef IMPL_TYPE_RB_ARADIAGGW_DIGNOSERESPONSE_H
#define IMPL_TYPE_RB_ARADIAGGW_DIGNOSERESPONSE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    rb/aradiaggw/impl_type_dignoseresponse.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/vector.h>
#include <cstdint>
#include "rb/aradiaggw/impl_type_deltasensorextrinsic.h"
#include "rb/aradiaggw/impl_type_calibcompletestatus.h"
#include "rb/aradiaggw/impl_type_caliberror.h"
#include "rb/aradiaggw/impl_type_calibstatus.h"
#include "rb/aradiaggw/impl_type_dynamiccaliberror.h"
#include "rb/aradiaggw/impl_type_imucaliberror.h"
#include "rb/aradiaggw/impl_type_routineid.h"
#include "rb/aradiaggw/impl_type_sensorid.h"
#include "rb/aradiaggw/impl_type_subfunction.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace rb {
    namespace aradiaggw {
        // RULECHECKER_comment(1, 18, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
        using DignoseResponse = struct DignoseResponse {
                                   rb::aradiaggw::RoutineID routine_id;
                                   rb::aradiaggw::SubFunction sub_function;
                                   ara::core::Vector<rb::aradiaggw::SensorId> sensor_ids;
                                   ara::core::Vector<rb::aradiaggw::CalibStatus> calib_status;
                                   rb::aradiaggw::CalibStatus all_calib_status;
                                   ara::core::Vector<uint8_t> side_targets;
                                   ara::core::Vector<uint8_t> surround_targets;
                                   uint8_t is_capture_success;
                                   bool is_verification;
                                   rb::aradiaggw::CalibCompleteStatus Calib_Complete_Status;
                                   ara::core::Vector<rb::aradiaggw::CalibError> calib_errors;
                                   ara::core::Vector<rb::aradiaggw::DynamicCalibError> FWC_calib_errors;
                                   ara::core::Vector<rb::aradiaggw::DynamicCalibError> FNC_calib_errors;
                                   ara::core::Vector<rb::aradiaggw::DynamicCalibError> RC_calib_errors;
                                   ara::core::Vector<rb::aradiaggw::DeltaSensorExtrinsic> delta_sensor_extrinsics;
                                   ara::core::Vector<rb::aradiaggw::ImuCalibError> Imu_calib_errors;
                                 };
    }
}

#endif

