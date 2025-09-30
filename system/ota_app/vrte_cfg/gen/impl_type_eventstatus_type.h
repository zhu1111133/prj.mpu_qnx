#ifndef IMPL_TYPE_EVENTSTATUS_TYPE_H
#define IMPL_TYPE_EVENTSTATUS_TYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_eventstatus_type.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using EventStatus_type = enum class EventStatus_type:uint8_t {
                            FAULT_STATUS_PASSED, 
                            FAULT_STATUS_FAILED, 
                            FAULT_STATUS_PREPASSED, 
                            FAULT_STATUS_PREFAILED, 
                            FAULT_STATUS_MAXVALUE
                          };

#endif

