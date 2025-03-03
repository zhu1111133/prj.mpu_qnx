#ifndef CRYPTO_DAEMON_COMMON_SVC_UTIL_KSP_CRYPTOOBJECTCLEANUP_HPP
#define CRYPTO_DAEMON_COMMON_SVC_UTIL_KSP_CRYPTOOBJECTCLEANUP_HPP

#include <cstdint>

#include "ksp/IKeyStorageProvider.hpp"
namespace svc
{
namespace crypto
{
namespace util
{
namespace ksp
{
class CryptoObjectCleanup
{
public:
    CryptoObjectCleanup(keystore::IKeyStorageProvider& ksp, std::uint32_t objId);
    ~CryptoObjectCleanup();

    CryptoObjectCleanup(const CryptoObjectCleanup&) = delete;
    CryptoObjectCleanup& operator=(const CryptoObjectCleanup&) = delete;
    CryptoObjectCleanup(CryptoObjectCleanup&&) = delete;
    CryptoObjectCleanup& operator=(CryptoObjectCleanup&&) = delete;

private:
    keystore::IKeyStorageProvider& mKsp;
    std::uint32_t mObjId;
};
} // namespace ksp
} // namespace util
} // namespace crypto
} // namespace svc

#endif
