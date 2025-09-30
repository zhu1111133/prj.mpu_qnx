#ifndef IMPL_TYPE_TESTEVENT_H
#define IMPL_TYPE_TESTEVENT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_testevent.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/vector.h>
#include <cstdint>
#include "impl_type_inject_event_id.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using TestEvent = struct TestEvent {
                     INJECT_EVENT_ID tid;
                     uint32_t index;
                     ara::core::Vector<uint32_t> uInt32Data;
                     ara::core::Vector<int32_t> Int32Data;
                   };

#endif

