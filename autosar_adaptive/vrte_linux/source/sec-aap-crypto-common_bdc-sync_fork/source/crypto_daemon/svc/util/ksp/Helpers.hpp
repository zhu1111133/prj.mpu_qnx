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
ara::core::Result<void>
ExtendKeyLifetime(keystore::IKeyStorageProvider& ksp, std::uint32_t oldKey, std::uint32_t newKey);

} // namespace ksp
} // namespace util
} // namespace crypto
} // namespace svc

#endif
