#ifndef IMPL_TYPE_RSA_PUBLIC_KEY_LIST_H
#define IMPL_TYPE_RSA_PUBLIC_KEY_LIST_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_rsa_public_key_list.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using rsa_public_key_list = enum class rsa_public_key_list:uint8_t {
                               SECURE_FLASH_PUB_KEY = 0U
                             };

#endif

