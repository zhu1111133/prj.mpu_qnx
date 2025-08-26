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

#include <cstdint>
#include <string>

namespace com
{
namespace someip
{
/**
 * @brief The SecOCState of the ElementSecOcConfig.
 */
enum SecOCState : uint8_t
{
    kCryptoKeySlotSet = 1,      /** @brief SecOC CryptoKeySlot cfg has been set . */
    kElementSecOCSet  = 1 << 1, /** @brief SecOC Element cfg has been set. */
    kInstanceSecOCSet = 1 << 2, /** @brief SecOC Instance cfg has been set. */
    kS2SSecOCSet      = 1 << 3, /** @brief SecOC S2S cfg has been set. */
    kSomeipOk         = kCryptoKeySlotSet | kElementSecOCSet
                | kInstanceSecOCSet,  /** @brief Value to compare against if all mandatory SOMEIP SecOC has been set. */
    kS2SOk = kSomeipOk | kS2SSecOCSet /** @brief Value to compare against if all mandatory S2S SecOC has been set. */
};

/// @brief Element SecOc config struct.
/// @param cryptoProvider Element crypto provider.
/// @param keySlot Element key slot.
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
    std::string cryptoProvider           = "unused";
    std::string keySlot                  = "unused";
    std::string authAlgorithm            = "unused";
    uint16_t dataID                      = 0xFFFFU;
    uint16_t freshnessValueId            = 0xFFFFU;
    uint16_t authInfoTxLength            = 0xFFFFU;
    uint16_t freshnessValueLength        = 0xFFFFU;
    uint16_t freshnessValueTxLength      = 0xFFFFU;
    uint16_t authenticationBuildAttempts = 1U;
    uint16_t verificationBuildAttempts   = 1U;
    uint8_t secOCState                   = 0;

    /** @brief Equal operator. */
    bool operator==(const ElementSecOcConfig& other) const
    {
        return (other.cryptoProvider == cryptoProvider) && (other.keySlot == keySlot)
               && (other.authAlgorithm == authAlgorithm) && (other.authAlgorithm == authAlgorithm)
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
    std::string authAlgorithm            = "unused";
    uint16_t authInfoTxLength            = 0xFFFFU;
    uint16_t freshnessValueLength        = 0xFFFFU;
    uint16_t freshnessValueTxLength      = 0xFFFFU;
    uint16_t authenticationBuildAttempts = 1U;
    uint16_t verificationBuildAttempts   = 1U;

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
