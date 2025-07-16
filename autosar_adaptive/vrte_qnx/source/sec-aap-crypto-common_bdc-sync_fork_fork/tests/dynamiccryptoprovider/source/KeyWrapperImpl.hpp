#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_KEYWRAPPERIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_KEYWRAPPERIMPL_HPP_

#include "datastore/KeyWrapper.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/KeyWrapper.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class KeyWrapperImpl : public KeyWrapper
{
public:
    KeyWrapperImpl(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                   ksp::IKeyStorageProvider& ksp);
    ~KeyWrapperImpl();

    ara::crypto::CryptoErrc SetKey(std::uint32_t id) override;

    ara::crypto::CryptoErrc
    WrapKeyMaterial(std::uint32_t objId, std::uint8_t* out, size_t& outSize) override;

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

    ara::crypto::CryptoErrc UnwrapData(const ara::crypto::ReadOnlyMemRegion in,
                                       std::uint8_t* out,
                                       size_t& outSize) override;

    ara::crypto::CryptoErrc
    WrapData(const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize) override;

private:
    ksp::IKeyStorageProvider& mKsp;
    datastore::keywrapper::DataWrapper::Sptr mDataWrapper;
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
