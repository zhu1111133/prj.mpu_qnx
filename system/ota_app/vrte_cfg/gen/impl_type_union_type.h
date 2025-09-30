#ifndef IMPL_TYPE_UNION_TYPE_H
#define IMPL_TYPE_UNION_TYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_union_type.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <ara/core/variant.h>
#include <cstdint>
#include "impl_type_string.h"
#include "impl_type_uint8_vec.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using UNION_Type = ara::core::Variant<bool, uint8_t, uint16_t, uint32_t, int8_t, int16_t, int32_t, float>;
using UNION_Type = ara::core::Variant<string, uint8_vec>;

#endif

