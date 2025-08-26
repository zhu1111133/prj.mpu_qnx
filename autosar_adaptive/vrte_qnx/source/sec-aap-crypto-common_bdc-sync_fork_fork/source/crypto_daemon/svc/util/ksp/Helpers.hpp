/// @copyright  2017-2023 Robert Bosch GmbH & DENSO Corporation. All rights reserved.

#ifndef CRYPTO_DAEMON_COMMON_SVC_UTIL_KSP_HELPERS_HPP
#define CRYPTO_DAEMON_COMMON_SVC_UTIL_KSP_HELPERS_HPP

#include "ksp/IKeyStorageProvider.hpp"

namespace svc
{
namespace crypto
{
namespace util
{
namespace ksp
{

/// @brief extends the key lifetime
/// @param[in] ksp
/// @param[in] oldKey
/// @param[in] newKey
/// @returns no value but some errors propogated by layers below
inline ara::core::Result<void> ExtendKeyLifetime(svc::crypto::ksp::IKeyStorageProvider& ksp,
                                                 std::uint32_t oldKey,
                                                 std::uint32_t newKey)
{
    auto res = ksp.IncrementRefCountCryptoObject(newKey);
    if (!res)
    {
        return res;
    }
    if (oldKey == 0U)
    {
        return {};
    }
    return ksp.DecrementRefCountCryptoObject(oldKey);
}

} // namespace ksp
} // namespace util
} // namespace crypto
} // namespace svc

#endif
