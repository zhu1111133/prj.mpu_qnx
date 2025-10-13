#ifndef IMPL_TYPE_ESMRESULT_H
#define IMPL_TYPE_ESMRESULT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_esmresult.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using EsmResult = enum class EsmResult:uint8_t {
                     SUCCESS = 0U, 
                     TEST_MODE_NOT_SUPPORT = 0x81U, 
                     INVALID_PORT_ID = 0x82U, 
                     INVALID_PORT_SPEED = 0x83U, 
                     FAIL = 0xFFU
                   };

#endif

