#ifndef IMPL_TYPE_LOAD_LEVEL_H
#define IMPL_TYPE_LOAD_LEVEL_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_load_level.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using LOAD_LEVEL = enum class LOAD_LEVEL:uint8_t {
                      LOAD_LEVEL_0 = 0U, 
                      LOAD_LEVEL_60 = 1U, 
                      LOAD_LEVEL_70 = 2U, 
                      LOAD_LEVEL_80 = 3U, 
                      LOAD_LEVEL_100 = 4U, 
                      LOAD_LEVEL_MAX
                    };

#endif

