#ifndef IMPL_TYPE_EFAULTEVENTSTATUS_H
#define IMPL_TYPE_EFAULTEVENTSTATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_efaulteventstatus.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using EFaultEventStatus = enum class EFaultEventStatus:uint8_t {
                             FAULT_STATUS_PASSED = 0U, 
                             FAULT_STATUS_FAILED, 
                             FAULT_STATUS_PREPASSED, 
                             FAULT_STATUS_PREFAILED, 
                             FAULT_STATUS_INVALID
                           };

#endif

