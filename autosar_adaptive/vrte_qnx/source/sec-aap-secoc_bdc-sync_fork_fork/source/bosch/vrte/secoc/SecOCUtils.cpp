//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "secoc/SecOCUtils.hpp"
#include "secoc/SecOCHelper.hpp"
#include <iostream>

#define SECOC_DEBUG

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
/* Return effective freshness length that will be part of the message in Bit*/
uint16_t SecOCUtils::freshnessLengthInMsg(SecOCAuthenticatorCfg& authData)
{
    uint16_t freshnessLen {0U};
    if (authData.freshnessValueLength > 0U)
    {
        /* If truncated, return truncated length else the entire freshness message */
        freshnessLen = (authData.freshnessValueTxLength > 0U) ? authData.freshnessValueTxLength :
                                                                authData.freshnessValueLength;
    }
    return freshnessLen;
}

/* Returns the length of authenticator (freshness + mac value) which will be added by SecOC at the
 * end of authentic message in Byte*/
uint16_t SecOCUtils::authenticationLengthInMsg(SecOCAuthenticatorCfg& authData)
{
    uint16_t authenticationLength {0U}; /* For incorrect dataID length returned will be 0 */

    // TODO: This logic needs to be revisited once trunacted FV and Auth support sizes which are
    // non-multiples of 8
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto fvLengthBits = freshnessLengthInMsg(authData);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto fvLengthBytes = getMinBytesToStoreBits(fvLengthBits);

    
    std::uint16_t authLengthBits {authData.authInfoTxLength};
    if (authLengthBits == 0U)
    {
        authLengthBits = k_macLength;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto authLengthBytes = getMinBytesToStoreBits(authLengthBits);
    // coverity[autosar_cpp14_a4_7_1_violation] authenticationLength never stores a value larger than uint16
    authenticationLength = static_cast<uint16_t>(authLengthBytes + fvLengthBytes);
    //  }
    return authenticationLength;
}

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
