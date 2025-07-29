#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_STREAMCIPHERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_STREAMCIPHERIMPL_HPP_

// keep this as the first include
#include <wolfssl/options.h>

#include <vector>

#include "crypto_error_domain.h"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/StreamCipher.hpp"

#include <wolfssl/wolfcrypt/aes.h>
#include <wolfssl/wolfcrypt/integer.h>

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
// CtrIV is a wrapper class which is responsible
// for handling the CTR counter(IV) updates(add, substract, reset)
class CtrIV final
{
public:
    CtrIV();
    ~CtrIV();

    CtrIV(const CtrIV&) = default;
    CtrIV& operator=(const CtrIV&) = default;
    CtrIV(CtrIV&&) = default;
    CtrIV& operator=(CtrIV&&) = default;

    // Init counter with given IV
    ara::crypto::CryptoErrc Init(const uint8_t* iv, size_t ivSize);

    // Reset counter to initial value
    ara::crypto::CryptoErrc Reset();

    // Update counter
    // if nblocks > 0, add nblocks
    // if nblocks < 0, substract nblocks
    ara::crypto::CryptoErrc Update(int64_t nblocks);

    // Get counter as byte vector
    std::vector<uint8_t> Bytes();

private:
    std::vector<uint8_t> mInitialIv{};
    mp_int mIv{};
    mp_int mLhs{};
    mp_int mRhs{};
};

class StreamCipherImpl : public StreamCipher
{
public:
    StreamCipherImpl(keystore::IKeyStorageProvider& ksp);
    ~StreamCipherImpl() override;

    StreamCipherImpl(const StreamCipherImpl&) = delete;
    StreamCipherImpl& operator=(const StreamCipherImpl&) = delete;

    StreamCipherImpl(StreamCipherImpl&&) = delete;
    StreamCipherImpl& operator=(StreamCipherImpl&&) = delete;

    ara::crypto::CryptoErrc CtrEncrypt(const std::uint8_t* in,
                                       const size_t inSize,
                                       std::uint8_t* out,
                                       const size_t outSize) override;

    ara::crypto::CryptoErrc CtrDecrypt(const std::uint8_t* in,
                                       const size_t inSize,
                                       std::uint8_t* out,
                                       const size_t outSize) override;

    ara::crypto::CryptoErrc CtrSetKey(const std::uint32_t iKeyId,
                                      ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc CtrSetIV(const std::uint8_t* iIV, const size_t sizeIV) override;

    ara::crypto::CryptoErrc CtrSetIV(const std::uint32_t iKeyId) override;

    ara::crypto::CryptoErrc CtrSeek(const std::int64_t offset, bool fromBegin) override;

    ara::crypto::CryptoErrc CbcEncrypt(const std::uint8_t* in,
                                       const size_t inSize,
                                       std::uint8_t* out,
                                       const size_t outSize) override;

    ara::crypto::CryptoErrc CbcDecrypt(const std::uint8_t* in,
                                       const size_t inSize,
                                       std::uint8_t* out,
                                       const size_t outSize) override;

    ara::crypto::CryptoErrc CbcSetKey(const std::uint32_t iKeyId,
                                      ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc CbcSetIV(const std::uint8_t* iIV, const size_t sizeIV) override;

    ara::crypto::CryptoErrc CbcSetIV(const std::uint32_t iKeyId) override;

    std::vector<std::uint8_t> IV()
    {
        return mCtrIv.Bytes();
    }

private:
    keystore::IKeyStorageProvider& mKsp;

    Aes mAes{};
    std::uint32_t mActiveSymmKeyId{0U};
    bool mDirection{false};
    CtrIV mCtrIv{};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
