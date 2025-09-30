#ifndef IMPL_TYPE_PORTSPEED_H
#define IMPL_TYPE_PORTSPEED_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_portspeed.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using PortSpeed = enum class PortSpeed:uint8_t {
                     SPEED_10M = 0U, 
                     SPEED_100M = 1U, 
                     SPEED_1G = 2U, 
                     SPEED_10G = 3U
                   };

#endif

