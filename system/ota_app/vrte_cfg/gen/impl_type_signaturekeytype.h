#ifndef IMPL_TYPE_SIGNATUREKEYTYPE_H
#define IMPL_TYPE_SIGNATUREKEYTYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_signaturekeytype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
using SignatureKeyType = enum class SignatureKeyType:uint8_t {
                            SIGNATURE_KEY_NONE = 0x00U, 
                            SIGNATURE_KEY_CUSTOMER_OFFICIAL = 0x01U, 
                            SIGNATURE_KEY_BOSCH_OFFICIAL = 0x02U, 
                            SIGNATURE_KEY_BOTH = 0x03U
                          };

#endif

