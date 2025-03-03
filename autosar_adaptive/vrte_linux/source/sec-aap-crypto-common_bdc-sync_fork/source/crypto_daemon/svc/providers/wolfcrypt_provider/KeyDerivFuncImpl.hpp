#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYDERIVFUNCIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_KEYDERIVFUNCIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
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
                     keystore::IKeyStorageProvider& ksp);

    ara::crypto::CryptoErrc Init(std::uint64_t algId, std::size_t keySize) override;
    ara::crypto::CryptoErrc AddSalt(const std::uint8_t* salt, const std::size_t saltSize) override;
    ara::crypto::CryptoErrc AddSecretSalt(const std::uint32_t id) override;
    ara::crypto::CryptoErrc ConfigIterations(std::uint32_t iterations) override;
    ara::crypto::CryptoErrc SetSourceKeyMaterial(const std::uint32_t keyGuid) override;
    ara::crypto::CryptoErrc
    Derive(std::uint32_t& keyId, ara::crypto::Guid& generator, std::uint64_t& version) override;

    void SetDataWrapper(const datastore::kdf::DataWrapper::Sptr& dataWrapper)
    {
        mDataWrapper = dataWrapper;
    }

    void SetSHEConst(const std::uint8_t c) override
    {
        mSheConst = c;
    }

private:
    ara::crypto::CryptoErrc deriveMP(datastore::kdf::Data& data,
                                     std::uint32_t& keyId,
                                     ara::crypto::Guid& generator,
                                     std::uint64_t& version);
    ara::crypto::CryptoErrc derivePBKDF2(const datastore::kdf::Data& data,
                                         std::uint32_t& keyId,
                                         ara::crypto::Guid& generator,
                                         std::uint64_t& version);

private:
    keystore::IKeyStorageProvider& mKsp;

    datastore::kdf::DataWrapper::Sptr mDataWrapper;
    BlockCipherImpl mBlockCipher;
    std::uint8_t mSheConst{0U};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
