#ifndef IMPL_TYPE_RB_ARADIAGGW_DIGNOSEREQUEST_H
#define IMPL_TYPE_RB_ARADIAGGW_DIGNOSEREQUEST_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    rb/aradiaggw/impl_type_dignoserequest.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/vector.h>
#include <cstdint>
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
        // RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
        using DignoseRequest = struct DignoseRequest {
                                  rb::aradiaggw::RoutineID routine_id;
                                  rb::aradiaggw::SubFunction sub_function;
                                  ara::core::Vector<rb::aradiaggw::SensorId> sensor_ids;
                                  uint8_t room_number;
                                  uint8_t target_ids;
                                  uint8_t fatory_id;
                                };
    }
}

#endif

