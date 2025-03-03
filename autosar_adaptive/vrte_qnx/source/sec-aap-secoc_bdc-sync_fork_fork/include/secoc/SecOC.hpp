/// @file SecOC.hpp
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef SECOC_HPP_
#define SECOC_HPP_

#include <cstdint>
#include <string>
#include <unordered_map>
namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
const uint16_t k_freshnessLength{64U}; // In Bit
const uint16_t k_macLength{128U};      // In Bit;
// coverity[autosar_cpp14_a0_1_1_violation] Initialization required and variable used for condition statements
const uint16_t k_macLengthBytes{k_macLength / 8U};

struct SecOCAuthenticatorCfg
{
    std::uint16_t dataID;
    std::uint16_t authInfoTxLength;
    std::uint16_t freshnessValID;
    std::uint16_t freshnessValueLength;
    std::uint16_t freshnessValueTxLength;
};

struct SecOCCryptoCfg
{
    std::string authAlgo;
    std::string cryptoProvider;
    std::string keySlot;
};

struct AuthCfg
{
    SecOCAuthenticatorCfg authenticatorCfg;
    std::uint16_t SecOCAuthenticationBuildAttempts;
};

struct VerifyCfg
{
    SecOCAuthenticatorCfg authenticatorCfg;
    std::uint16_t SecOCAuthenticationBuildAttempts;
    std::uint16_t SecOCAuthenticationVerifyAttempts;
};

/// @brief The enumeration class defines the status of a verification

enum class SecOcStatusResult : std::uint8_t
{
    kSecOcVerificationSuccess        = 0x00, ///< Verification successful
    kSecOcVerificationFailure        = 0x01, ///< Verification not successful
    kSecOcFreshnessFailure           = 0x02, ///< Verification not successful because of wrong freshness value.
    kSecOcAuthenticationBuildFailure = 0x03, ///< Verification not successful because of wrong build authentication codes
    kSecOcNoVerification
    = 0x04, ///< Verification has been skipped and the data has been provided to the application as is.
    kSecOcVerificationFailureOverwritten = 0x05, ///< Verification failed, but the message was passed on to the
                                                 ///< application due to the override status for this message.
};

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /*SECOC_HPP_*/
