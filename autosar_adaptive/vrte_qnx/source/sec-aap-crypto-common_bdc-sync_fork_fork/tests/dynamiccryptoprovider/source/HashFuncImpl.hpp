#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_HASHFUNCIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_HASHFUNCIMPL_HPP_

#include <memory>

#include "datastore/HashFunc.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/HashFunc.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class HashFuncImpl : public HashFunc
{
public:
    HashFuncImpl(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                 ksp::IKeyStorageProvider& ksp,
                 ara::crypto::CryptoAlgId algId);
    ~HashFuncImpl();

    ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion in) override;
    ara::crypto::CryptoErrc Start(std::uint32_t id) override;
    ara::crypto::CryptoErrc Update(const ara::crypto::ReadOnlyMemRegion in) override;
    ara::crypto::CryptoErrc Update(const std::uint32_t id) override;
    ara::crypto::CryptoErrc Finish() override;
    ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) override;
    ara::crypto::CryptoErrc
    Compare(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result) override;
    ara::core::Result<std::size_t>
    Hash(ara::crypto::ReadOnlyMemRegion dataIn,
         std::size_t truncationLength,
         ara::crypto::ReadWriteMemRegion dataOut,
         ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept override;

private:
    ksp::IKeyStorageProvider& mKsp;
    datastore::hashfunc::DataWrapper::Sptr mDataWrapper;

    ara::crypto::CryptoAlgId mAlgId{};
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
