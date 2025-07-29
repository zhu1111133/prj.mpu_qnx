/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYWRAPPERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYWRAPPERIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "crypto_error_domain.h"
#include "datastore/KeyWrapper.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/KeyWrapper.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

class KeyWrapperImpl : public KeyWrapper
{
public:
    KeyWrapperImpl(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                   ksp::IKeyStorageProvider& ksp);
    ~KeyWrapperImpl() override;

    KeyWrapperImpl(const KeyWrapperImpl&) = delete;
    KeyWrapperImpl& operator=(const KeyWrapperImpl&) = delete;
    KeyWrapperImpl(KeyWrapperImpl&&) = delete;
    KeyWrapperImpl& operator=(KeyWrapperImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId) override;

    ara::crypto::CryptoErrc
    WrapKeyMaterial(std::uint32_t keyId, std::uint8_t* out, size_t& outSize) override;

    ara::crypto::CryptoErrc UnwrapSeed(const ara::crypto::ReadOnlyMemRegion in,
                                       const ara::crypto::CryptoAlgId algId,
                                       const ara::crypto::AllowedUsageFlags allowedUsage,
                                       ara::crypto::CryptoObjectUid& couid,
                                       std::uint32_t& seedId,
                                       std::size_t& seedSize) override;

    ara::crypto::CryptoErrc UnwrapKey(const ara::crypto::ReadOnlyMemRegion in,
                                      const ara::crypto::CryptoAlgId algId,
                                      const ara::crypto::AllowedUsageFlags allowedUsage,
                                      ara::crypto::CryptoObjectUid& couid,
                                      std::uint32_t& keyId,
                                      std::size_t& keySize) override;

    ara::crypto::CryptoErrc
    WrapData(const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize) override;

    ara::crypto::CryptoErrc UnwrapData(const ara::crypto::ReadOnlyMemRegion in,
                                       std::uint8_t* out,
                                       size_t& outSize) override;

private:
    ara::core::Result<std::uint32_t> getPublicKeyFromPrivate(const std::uint32_t privKeyId,
                                                             size_t pubKeySize);

    ksp::IKeyStorageProvider& mKsp;
    datastore::keywrapper::DataWrapper::Sptr mDataWrapper;
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
