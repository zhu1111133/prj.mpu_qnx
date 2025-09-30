#ifndef IMPL_TYPE_PD_POWER_TYPE_H
#define IMPL_TYPE_PD_POWER_TYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_pd_power_type.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using PD_POWER_TYPE = enum class PD_POWER_TYPE:uint8_t {
                         NORMAL = 0U, 
                         UNDER_VOLTAGE = 1U, 
                         OVER_VOLTAGE = 2U, 
                         OVER_CURRENT = 3U, 
                         UNDEFINED = 4U
                       };

#endif

