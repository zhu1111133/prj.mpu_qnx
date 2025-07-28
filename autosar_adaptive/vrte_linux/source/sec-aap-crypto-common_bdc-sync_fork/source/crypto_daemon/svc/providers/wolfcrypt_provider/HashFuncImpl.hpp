#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_HASHFUNCIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_HASHFUNCIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
#include <wolfssl/options.h>

#include <memory>

#include "wolfssl/wolfcrypt/hash.h"

#include "datastore/HashFunc.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/HashFunc.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class HashFuncImpl : public HashFunc
{
public:
    HashFuncImpl(const datastore::hashfunc::DataWrapper::Sptr& dataWrapper,
                 keystore::IKeyStorageProvider& ksp);

    ara::crypto::CryptoErrc
    Start(std::uint64_t shaAlg, const std::uint8_t* in, const size_t inSize) override;
    ara::crypto::CryptoErrc Start(std::uint64_t shaAlg, std::uint32_t id) override;
    ara::crypto::CryptoErrc Update(const std::uint8_t* in, size_t inSize) override;
    ara::crypto::CryptoErrc Update(const std::uint32_t id) override;
    ara::crypto::CryptoErrc Finish() override;
    ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) override;
    ara::crypto::CryptoErrc
    Compare(const std::uint8_t* in, const size_t inSize, bool& result) override;

private:
    keystore::IKeyStorageProvider& mKsp;
    datastore::hashfunc::DataWrapper::Sptr mDataWrapper;

    wc_HashAlg mHashAlg{};
    wc_HashType mShaType{};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
