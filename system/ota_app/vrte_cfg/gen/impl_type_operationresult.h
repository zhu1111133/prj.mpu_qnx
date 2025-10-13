#ifndef IMPL_TYPE_OPERATIONRESULT_H
#define IMPL_TYPE_OPERATIONRESULT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_operationresult.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using operationResult = enum class operationResult:uint8_t {
                           E_SUCCESS = 0U, 
                           E_ERROR = 1U, 
                           E_ONGOING = 2U
                         };

#endif

