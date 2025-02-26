/// @copyright  2017-2023 Robert Bosch GmbH & DENSO Corporation. All rights reserved.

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
    /// @brief Constructor
    /// @param[in] ksp key storage provider
    /// @param[in] objId object identifier
    /// @returns CryptoObjectCleanup object
    CryptoObjectCleanup(svc::crypto::ksp::IKeyStorageProvider& ksp, std::uint32_t objId);

    /// @brief Destructor
    ~CryptoObjectCleanup();

    /// @brief Copy constructor
    CryptoObjectCleanup(const CryptoObjectCleanup&) = delete;
    /// @brief Assignment operator
    CryptoObjectCleanup& operator=(const CryptoObjectCleanup&) = delete;
    /// @brief Move constructor
    CryptoObjectCleanup(CryptoObjectCleanup&&) = delete;
    /// @brief Move assignment operator
    CryptoObjectCleanup& operator=(CryptoObjectCleanup&&) = delete;

private:
    svc::crypto::ksp::IKeyStorageProvider& mKsp;
    std::uint32_t mObjId;
};
} // namespace ksp
} // namespace util
} // namespace crypto
} // namespace svc

#endif
