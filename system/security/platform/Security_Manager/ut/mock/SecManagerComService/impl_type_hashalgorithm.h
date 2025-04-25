#ifndef IMPL_TYPE_HASHALGORITHM_H
#define IMPL_TYPE_HASHALGORITHM_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_hashalgorithm.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using hashalgorithm = enum class hashalgorithm:uint8_t {
                         SHA_256 = 0U, 
                         SHA_512 = 1U,
                         RESERVED = 0xff
                       };

#endif

