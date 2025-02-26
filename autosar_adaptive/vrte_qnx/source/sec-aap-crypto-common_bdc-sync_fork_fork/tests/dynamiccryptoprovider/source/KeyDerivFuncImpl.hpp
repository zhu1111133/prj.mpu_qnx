#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_KEYDERIVFUNCIMPL_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_KEYDERIVFUNCIMPL_HPP_

#include "BlockCipherImpl.hpp"
#include "datastore/Kdf.hpp"
#include "providers/KeyDerivFunc.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{

class KeyDerivFuncImpl final : public KeyDerivFunc
{
public:
    KeyDerivFuncImpl(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                     ksp::IKeyStorageProvider& ksp,
                     ara::crypto::CryptoAlgId algId);

    ara::crypto::CryptoErrc Init(const ara::crypto::CryptoAlgId targetAlgId,
                                 const std::size_t targetKeySize,
                                 const ara::crypto::AllowedUsageFlags targetAllowedUsage,
                                 const ara::crypto::ReadOnlyMemRegion ctxLabel) override;

    ara::crypto::CryptoErrc AddSalt(const ara::crypto::ReadOnlyMemRegion salt) override;

    ara::crypto::CryptoErrc AddSecretSalt(const std::uint32_t seedId) override;

    ara::crypto::CryptoErrc ConfigIterations(const std::uint32_t iterations) override;

    ara::crypto::CryptoErrc SetSourceKeyMaterial(const std::uint32_t keyId) override;

    ara::crypto::CryptoErrc Derive(const bool isSession,
                                   const bool isExportable,
                                   ara::crypto::cryp::CryptoObject::COIdentifier& coid) override;

    void SetDataWrapper(const datastore::kdf::DataWrapper::Sptr& dataWrapper)
    {
        mDataWrapper = dataWrapper;
    }

    void SetSHEConst(const std::uint8_t c)
    {
        mSheConst = c;
    }

private:
    ksp::IKeyStorageProvider& mKsp;

    datastore::kdf::DataWrapper::Sptr mDataWrapper;
    BlockCipherImpl mBlockCipher;
    std::uint8_t mSheConst{0U};
};

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
