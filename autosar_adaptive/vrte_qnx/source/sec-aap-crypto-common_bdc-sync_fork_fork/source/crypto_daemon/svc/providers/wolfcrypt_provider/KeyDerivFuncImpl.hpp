/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYDERIVFUNCIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYDERIVFUNCIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "datastore/Kdf.hpp"
#include "providers/KeyDerivFunc.hpp"
#include "providers/wolfcrypt_provider/BlockCipherImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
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

    void SetSHEConst(std::uint8_t c)
    {
        mSheConst = c;
    }

private:
    ara::crypto::CryptoErrc deriveAESMP(datastore::kdf::Data& data,
                                        ara::crypto::cryp::CryptoObject::COIdentifier& coid,
                                        bool isSession,
                                        bool isExportable);

    ara::crypto::CryptoErrc derivePBKDF2(const datastore::kdf::Data& data,
                                         ara::crypto::cryp::CryptoObject::COIdentifier& coid,
                                         bool isSession,
                                         bool isExportable);

    ara::crypto::CryptoErrc deriveHKDF(const datastore::kdf::Data& data,
                                       ara::crypto::cryp::CryptoObject::COIdentifier& coid,
                                       bool isSession,
                                       bool isExportable);

private:
    ksp::IKeyStorageProvider& mKsp;
    datastore::kdf::DataWrapper::Sptr mDataWrapper;
    BlockCipherImpl mBlockCipher;
    std::uint8_t mSheConst{0U};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
