#include "util/ksp/Helpers.hpp"

#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace util
{
namespace ksp
{
ara::core::Result<void>
ExtendKeyLifetime(keystore::IKeyStorageProvider& ksp, std::uint32_t oldKey, std::uint32_t newKey)
{
    auto res = ksp.IncrementRefCountCryptoObject(newKey);
    if (!res)
        return res;
    if (oldKey == 0U)
        return {};
    return ksp.DecrementRefCountCryptoObject(oldKey);
}

} // namespace ksp
} // namespace util
} // namespace crypto
} // namespace svc
