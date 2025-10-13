#ifndef IMPL_TYPE_CHIP_ID_H
#define IMPL_TYPE_CHIP_ID_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_chip_id.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using Chip_ID = enum class Chip_ID:uint8_t {
                   CHIP_IMAGE_SENSOR = 0U, 
                   CHIP_SERIALIZER, 
                   CHIP_96717_0X40, 
                   CHIP_96717_0X42, 
                   CHIP_DESERIALIZER, 
                   CHIP_POWER_LOAD_SWITCH, 
                   CHIP_96793, 
                   UNKNOWN_CHIP_ID = 255U
                 };

#endif

