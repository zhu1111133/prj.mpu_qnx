#ifndef IMPL_TYPE_LIFECYCLESTATE_H
#define IMPL_TYPE_LIFECYCLESTATE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_lifecyclestate.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using LifecycleState = enum class LifecycleState:uint8_t {
                          RB_LIFECYCLE_STATE_INIT = 0U, 
                          RB_LIFECYCLE_STATE_PRODUCTION = 1U, 
                          RB_LIFECYCLE_STATE_CUSTOM = 2U, 
                          RB_LIFECYCLE_STATE_SERIES = 3U, 
                          RB_LIFECYCLE_STATE_RETURN = 4U, 
                          RB_LIFECYCLE_STATE_INVALID = 0xffU
                        };

#endif

