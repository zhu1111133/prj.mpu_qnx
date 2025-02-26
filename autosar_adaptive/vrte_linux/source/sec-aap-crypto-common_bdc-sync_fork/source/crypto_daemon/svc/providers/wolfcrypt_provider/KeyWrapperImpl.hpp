#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYWRAPPERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYWRAPPERIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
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
                   keystore::IKeyStorageProvider& ksp);
    ~KeyWrapperImpl() override;

    KeyWrapperImpl(const KeyWrapperImpl&) = delete;
    KeyWrapperImpl& operator=(const KeyWrapperImpl&) = delete;
    KeyWrapperImpl(KeyWrapperImpl&&) = delete;
    KeyWrapperImpl& operator=(KeyWrapperImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(std::uint32_t id) override;
    ara::crypto::CryptoErrc
    WrapKeyMaterial(std::uint32_t objId, std::uint8_t* out, size_t& outSize) override;
    ara::crypto::CryptoErrc UnwrapSeed(const std::uint8_t* in,
                                       size_t inSize,
                                       std::uint64_t algId,
                                       std::uint32_t allowedUsage,
                                       std::uint32_t& keyId,
                                       ara::crypto::Guid& generator,
                                       std::size_t& keyActualSize,
                                       std::uint64_t& version) override;
    ara::crypto::CryptoErrc UnwrapKey(const std::uint8_t* in,
                                      size_t inSize,
                                      std::uint64_t algId,
                                      std::uint32_t allowedUsage,
                                      std::uint32_t& keyId1,
                                      std::uint32_t& keyId2,
                                      ara::crypto::Guid& generator,
                                      std::size_t& keyActualSize1,
                                      std::size_t& keyActualSize2,
                                      std::uint64_t& version) override;
    ara::crypto::CryptoErrc
    UnwrapData(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize) override;

    ara::crypto::CryptoErrc
    WrapData(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize) override;

private:
    ara::core::Result<std::uint32_t> getPublicKeyFromPrivate(const std::uint32_t privKeyId);

    keystore::IKeyStorageProvider& mKsp;
    datastore::keywrapper::DataWrapper::Sptr mDataWrapper;
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
