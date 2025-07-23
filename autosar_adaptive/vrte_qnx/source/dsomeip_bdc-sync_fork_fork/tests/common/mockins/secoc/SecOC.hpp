/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
const uint16_t k_freshnessLength = 8;
const uint16_t k_macLength       = 16;

struct SecOCAuthenticatorCfg
{
    uint16_t authInfoTxLength;
    uint16_t freshnessValID;
    uint16_t freshnessValueLength;
    uint16_t freshnessValueTxLength;
};

struct SecOCCryptoCfg
{
    std::string authAlgo;
    std::string cryptoProvider;
    std::string keySlot;
};

using authCfgMap = std::unordered_map<uint16_t, SecOCAuthenticatorCfg>;

struct AuthCfg
{
    authCfgMap mAuthCfgMap;
    std::uint16_t SecOCAuthenticationBuildAttempts;
};

struct VerifyCfg
{
    authCfgMap mAuthCfgMap;
    std::uint16_t SecOCAuthenticationBuildAttempts;
    std::uint16_t SecOCAuthenticationVerifyAttempts;
};

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /*SECOC_HPP_*/