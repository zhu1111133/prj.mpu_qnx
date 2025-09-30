#ifndef IMPL_TYPE_KEYID_H
#define IMPL_TYPE_KEYID_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_keyid.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using KeyID = enum class KeyID:uint8_t {
                 KEY_191A = 0x11U, 
                 KEY_0102 = 0x12U, 
                 KEY_RPA = 0x13U, 
                 KEY_PUBKEY = 0x14U, 
                 KEY_SWK1 = 0x15U, 
                 KEY_SWK2 = 0x16U
               };

#endif

