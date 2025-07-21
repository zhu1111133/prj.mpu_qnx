#ifndef IMPL_TYPE_ARA_COM_SECOC_OVERRIDESTATUS_H
#define IMPL_TYPE_ARA_COM_SECOC_OVERRIDESTATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/com/secoc/impl_type_overridestatus.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace com {
        namespace secoc {
            using OverrideStatus = enum class OverrideStatus:uint8_t {
                                      kSecOcOverrideDropUntilNotice = 0x00U, 
                                      kSecOcOverrideDropUntilLimit = 0x01U, 
                                      kSecOcOverrideCancel = 0x02U, 
                                      kSecOcOverridePassUntilNotice = 0x40U, 
                                      kSecOcOverrideSkipUntilLimit = 0x41U, 
                                      kSecOcOverridePassUntilLimit = 0x42U, 
                                      kSecOcOverrideSkipUntilNotice = 0x43U
                                    };
        }
    }
}

#endif

