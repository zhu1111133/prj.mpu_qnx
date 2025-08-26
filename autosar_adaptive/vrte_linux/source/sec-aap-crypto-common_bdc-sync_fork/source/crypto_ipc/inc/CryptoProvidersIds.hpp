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
const CryptoProviderId PROVIDER_NOT_DEFINED = 0U;
// clang-format off

const CryptoProviderId WOLFCRYPT_PROVIDER = 1U;

const CryptoProviderId DUMMY_LCP = 2U;

const CryptoProviderId DUMMY_CP = 3U;

const CryptoProviderId PROVIDER_END = 4U;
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
    const auto it = std::find_if(names.begin(), names.end(), [v](auto elem) -> bool {
        return core::StringView{elem} == v;
    });
    if (it == std::end(names))
    {
        return PROVIDER_NOT_DEFINED;
    }
    auto i = std::distance(names.begin(), it);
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
