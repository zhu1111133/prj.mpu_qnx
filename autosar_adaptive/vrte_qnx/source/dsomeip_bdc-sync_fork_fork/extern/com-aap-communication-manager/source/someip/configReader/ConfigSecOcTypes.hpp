//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef CONFIG_SECOC_TYPES_HPP
#define CONFIG_SECOC_TYPES_HPP

#include "ara/core/instance_specifier.h"
#include "ara/core/string.h"

#include <cstdint>
#include <string>

namespace com
{
namespace someip
{
/**
 * @brief The SecOCState of the ElementSecOcConfig.
 */
enum class SecOCState : uint8_t
{
    kCryptoKeySlotSet = 1U,       /** @brief SecOC CryptoKeySlot cfg has been set . */
    kElementSecOCSet  = 1U << 1U, /** @brief SecOC Element cfg has been set. */
    kInstanceSecOCSet = 1U << 2U, /** @brief SecOC Instance cfg has been set. */
    kS2SSecOCSet      = 1U << 3U, /** @brief SecOC S2S cfg has been set. */
    kSomeipOk         = kCryptoKeySlotSet | kElementSecOCSet
                | kInstanceSecOCSet,  /** @brief Value to compare against if all mandatory SOMEIP SecOC has been set. */
    kS2SOk = kSomeipOk | kS2SSecOCSet /** @brief Value to compare against if all mandatory S2S SecOC has been set. */
};

/// @brief Element SecOc config struct.
/// @param keySlotSpecifier Element secoc instance specifier.
/// @param authAlgorithm Authentication algorithm.
/// @param dataID Element data Id.
/// @param freshnessValueId Element freshness value id.
/// @param authInfoTxLength  Length in bits of the authentication code.
/// @param freshnessValueLength  Complete length in bits of the Freshness Value.
/// @param freshnessValueTxLength Length in bits of the FreshnessValue to be included in the payload.
/// @param authenticationBuildAttempts Number of times to attempt to create the SecOC MAC.
/// @param verificationBuildAttempts Number of times to attempt to verify the SecOC MAC.
/// @param secOCState The state of this structure.
struct ElementSecOcConfig
{
    ara::core::InstanceSpecifier keySlotSpecifier{ara::core::StringView("unused")};
    ara::core::String authAlgorithm{"unused"};
    uint16_t dataID{0xFFFFU};
    uint16_t freshnessValueId{0xFFFFU};
    uint16_t authInfoTxLength{0xFFFFU};
    uint16_t freshnessValueLength{0xFFFFU};
    uint16_t freshnessValueTxLength{0xFFFFU};
    uint16_t authenticationBuildAttempts{1U};
    uint16_t verificationBuildAttempts{1U};
    uint8_t secOCState{0U};

    /** @brief Equal operator. */
    bool operator==(const ElementSecOcConfig& other) const
    {
        return (other.keySlotSpecifier == keySlotSpecifier) && (other.authAlgorithm == authAlgorithm)
               && (other.dataID == dataID) && (other.freshnessValueId == freshnessValueId)
               && (other.authInfoTxLength == authInfoTxLength) && (other.freshnessValueLength == freshnessValueLength)
               && (other.freshnessValueTxLength == freshnessValueTxLength)
               && (other.authenticationBuildAttempts == authenticationBuildAttempts)
               && (other.verificationBuildAttempts == verificationBuildAttempts) && (other.secOCState == secOCState);
    }
};

/// @brief Instance SecOc config struct.
/// @param authAlgorithm Authentication algorithm.
/// @param authInfoTxLength  Length in bits of the authentication code.
/// @param freshnessValueLength  Complete length in bits of the Freshness Value.
/// @param freshnessValueTxLength Length in bits of the FreshnessValue to be included in the payload.
/// @param authenticationBuildAttempts Number of times to attempt to create the SecOC MAC.
/// @param verificationBuildAttempts Number of times to attempt to verify the SecOC MAC.
struct InstanceSecOcConfig
{
    ara::core::String authAlgorithm{"unused"};
    uint16_t authInfoTxLength{0xFFFFU};
    uint16_t freshnessValueLength{0xFFFFU};
    uint16_t freshnessValueTxLength{0xFFFFU};
    uint16_t authenticationBuildAttempts{1U};
    uint16_t verificationBuildAttempts{1U};

    /** @brief Equal operator. */
    bool operator==(const InstanceSecOcConfig& other) const
    {
        return (other.authAlgorithm == authAlgorithm) && (other.authInfoTxLength == authInfoTxLength)
               && (other.freshnessValueLength == freshnessValueLength)
               && (other.freshnessValueTxLength == freshnessValueTxLength)
               && (other.authenticationBuildAttempts == authenticationBuildAttempts)
               && (other.verificationBuildAttempts == verificationBuildAttempts);
    }
};

} // namespace someip
} // namespace com

#endif
