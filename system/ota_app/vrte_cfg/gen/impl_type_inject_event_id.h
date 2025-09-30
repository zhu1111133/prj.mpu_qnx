#ifndef IMPL_TYPE_INJECT_EVENT_ID_H
#define IMPL_TYPE_INJECT_EVENT_ID_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_inject_event_id.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using INJECT_EVENT_ID = enum class INJECT_EVENT_ID:uint32_t {
                           CAMERA_TEST_EVENT = 0U, 
                           LCM_TEST_EVENT = 1U, 
                           HWSYS_TEST_EVENT = 2U, 
                           THERMAL_M_TEST_EVENT = 3U, 
                           EINC_TEST_EVENT = 4U, 
                           DEBUG_TEST_EVENT = 5U, 
                           CAMERA_S_TEST_EVENT = 6U, 
                           LCM_S_TEST_EVENT = 7U, 
                           HWSYS_S_TEST_EVENT = 8U, 
                           EINC_S_TEST_EVENT = 9U, 
                           THERMAL_S_TEST_EVENT = 10U
                         };

#endif

