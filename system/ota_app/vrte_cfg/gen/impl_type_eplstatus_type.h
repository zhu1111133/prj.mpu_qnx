#ifndef IMPL_TYPE_EPLSTATUS_TYPE_H
#define IMPL_TYPE_EPLSTATUS_TYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_eplstatus_type.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using eplStatus_type = enum class eplStatus_type:uint8_t {
                          EPL_EVENT_STATUS_PASSED = 0x00U, 
                          EPL_EVENT_STATUS_TIMEOUT_ERROR = 0x01U, 
                          EPL_EVENT_STATUS_EINC_ERROR = 0x02U
                        };

#endif

