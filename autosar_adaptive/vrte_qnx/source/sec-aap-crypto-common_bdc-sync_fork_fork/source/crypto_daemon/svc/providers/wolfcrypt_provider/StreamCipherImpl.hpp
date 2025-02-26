/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_STREAMCIPHERIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_STREAMCIPHERIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "crypto_error_domain.h"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/StreamCipher.hpp"
#include "wolfssl/wolfcrypt/aes.h"
#include <vector>
#include <wolfssl/wolfcrypt/ecc.h>
#include <wolfssl/wolfcrypt/integer.h>
#include <wolfssl/wolfcrypt/settings.h>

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
    StreamCipherImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);

    ~StreamCipherImpl() override;

    StreamCipherImpl(const StreamCipherImpl&) = delete;
    StreamCipherImpl& operator=(const StreamCipherImpl&) = delete;

    StreamCipherImpl(StreamCipherImpl&&) = delete;
    StreamCipherImpl& operator=(StreamCipherImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t keyId,
                                   const ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion iv) override;

    ara::crypto::CryptoErrc Start(const std::uint32_t objId) override;

    ara::crypto::CryptoErrc Seek(const std::int64_t offset, const bool fromBegin) override;

    ara::crypto::CryptoErrc ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                          ara::crypto::ReadWriteMemRegion out) override;

    ara::crypto::CryptoErrc FinishBlock(const ara::crypto::ReadOnlyMemRegion in,
                                        ara::crypto::ReadWriteMemRegion out) override;

    std::vector<std::uint8_t> IV()
    {
        return mCtrIv.Bytes();
    }

    ara::crypto::CryptoErrc
    ProcessSingleShot(const ara::crypto::ReadWriteMemRegion dataOut,
                      const ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) override;

private:
    ara::crypto::CryptoErrc ctrStart(const ara::crypto::ReadOnlyMemRegion iv);

    ara::crypto::CryptoErrc ctrSeek(const std::int64_t offset, const bool fromBegin);

    ara::crypto::CryptoErrc ctrProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                             ara::crypto::ReadWriteMemRegion out);

    ara::crypto::CryptoErrc cbcStart(const ara::crypto::ReadOnlyMemRegion iv);

    ara::crypto::CryptoErrc cbcProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                             ara::crypto::ReadWriteMemRegion out);

private:
    ksp::IKeyStorageProvider& mKsp;
    ara::crypto::CryptoAlgId mAlgId{};

    Aes mAes{};
    std::uint32_t mKeyId{0U};
    bool mDirection{false};
    CtrIV mCtrIv{};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
