/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

// GENERATED FILE, DO NOT EDIT!

#ifndef CRYPTO_IPC_INC_CRYPTO_PROVIDERS_IDS_HPP
#define CRYPTO_IPC_INC_CRYPTO_PROVIDERS_IDS_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

#include "ara/core/string_view.h"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace crypto_providers
{
using CryptoProviderId = uint16_t;
const CryptoProviderId PROVIDER_NOT_DEFINED{0U};
// clang-format off

const CryptoProviderId WOLFCRYPT_PROVIDER { 1U };

const CryptoProviderId DUMMY_LCP { 2U };

const CryptoProviderId DUMMY_CP { 3U };

// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in CryptoProvidersIds.Hpp - PWI #49860
const CryptoProviderId PROVIDER_END { 4U };

// coverity[autosar_cpp14_m3_4_1_violation] public constant
const CryptoProviderId DEFAULT_PROVIDER{ WOLFCRYPT_PROVIDER };
// clang-format on

inline CryptoProviderId ServiceProviderFromString(core::StringView v)
{
    static std::array<const char*, PROVIDER_END> names{
        // clang-format off
        {
        "PROVIDER_NOT_DEFINED",
        "WOLFCRYPT_PROVIDER",
        
        "DUMMY_LCP",
        
        "DUMMY_CP",
        }
        // clang-format on
    };
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto it = std::find_if(names.begin(), names.end(), [v](auto elem) -> bool {
        return core::StringView{elem} == v;
    });
    if (it == std::end(names))
    {
        return PROVIDER_NOT_DEFINED;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto i = std::distance(names.begin(), it);
    // coverity[autosar_cpp14_a4_7_1_violation] cannot lead to data loss
    return static_cast<CryptoProviderId>(i);
}

inline const char* ServiceProviderToString(CryptoProviderId v)
{
    if (v == PROVIDER_NOT_DEFINED)
    {
        return "PROVIDER_NOT_DEFINED";
    }

    // clang-format off
    if (v == WOLFCRYPT_PROVIDER)
    {
        return "WOLFCRYPT_PROVIDER";
    }
    if (v == DUMMY_LCP)
    {
        return "DUMMY_LCP";
    }
    if (v == DUMMY_CP)
    {
        return "DUMMY_CP";
    }
    // clang-format on

    return "unknown";
}

} // namespace crypto_providers
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
