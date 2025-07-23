/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_MACIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_MACIMPL_HPP_

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include <array>
#include <memory>
#include <vector>

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/Mac.hpp"
#include "wolfssl/wolfcrypt/cmac.h"
#include "wolfssl/wolfcrypt/hmac.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class MacImpl : public Mac
{
public:
    MacImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId);
    ~MacImpl() override;

    MacImpl(const MacImpl&) = delete;
    MacImpl& operator=(const MacImpl&) = delete;
    MacImpl(MacImpl&&) = delete;
    MacImpl& operator=(MacImpl&&) = delete;

    ara::crypto::CryptoErrc SetKey(const std::uint32_t id,
                                   const ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc Start(const ara::crypto::ReadOnlyMemRegion in) override;

    ara::crypto::CryptoErrc Start(const std::uint32_t objId) override;

    ara::crypto::CryptoErrc Update(const ara::crypto::ReadOnlyMemRegion in) override;

    ara::crypto::CryptoErrc Update(const std::uint32_t objId) override;

    ara::crypto::CryptoErrc Finish(bool makeSignature,
                                   size_t& outSize,
                                   ara::crypto::cryp::CryptoObject::COIdentifier& outCoid) override;

    ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) override;

    ara::crypto::CryptoErrc
    Compare(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result) override;

    ara::core::Result<bool>
    Verify(ara::crypto::ReadOnlyMemRegion dataIn,
           std::size_t truncationLength,
           ara::crypto::ReadOnlyMemRegion expectedMAC,
           ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept override;

    ara::core::Result<std::size_t>
    Generate(ara::crypto::ReadOnlyMemRegion dataIn,
             std::size_t truncationLength,
             ara::crypto::ReadWriteMemRegion out,
             ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept override;

private:
    ara::crypto::CryptoErrc aesCmacSetKey();
    ara::crypto::CryptoErrc aesGmacSetKey();
    ara::crypto::CryptoErrc hmacSetKey(const int hashAlgId);
    ara::crypto::CryptoErrc aesGmacStart(std::uint32_t objId);
    ara::crypto::CryptoErrc aesGmacStart(const ara::crypto::ReadOnlyMemRegion iv);
    ara::crypto::CryptoErrc aesGmacUpdate(const ara::crypto::ReadOnlyMemRegion in);
    ara::crypto::CryptoErrc aesGmacUpdate(std::uint32_t objId);
    ara::crypto::CryptoErrc aesCmacUpdate(const ara::crypto::ReadOnlyMemRegion in);
    ara::crypto::CryptoErrc aesCmacUpdate(std::uint32_t objId);
    ara::crypto::CryptoErrc hmacUpdate(const ara::crypto::ReadOnlyMemRegion in);
    ara::crypto::CryptoErrc hmacUpdate(std::uint32_t objId);

    ara::crypto::CryptoErrc aesCmacFinish(bool makeSignature,
                                          size_t& outSize,
                                          ara::crypto::cryp::CryptoObject::COIdentifier& outCoid);
    ara::crypto::CryptoErrc aesGmacFinish(bool makeSignature,
                                          size_t& outSize,
                                          ara::crypto::cryp::CryptoObject::COIdentifier& outCoid);

    ara::crypto::CryptoErrc hmacFinish(bool makeSignature,
                                       size_t& outSize,
                                       ara::crypto::cryp::CryptoObject::COIdentifier& outCoid);

    ara::crypto::CryptoErrc createSignature(size_t& outSize,
                                            ara::crypto::cryp::CryptoObject::COIdentifier& outCoid);

private:
    ksp::IKeyStorageProvider& mKsp;

    Cmac mCmac{};
    Gmac mGmac{};
    Hmac mHmac{};

    std::uint32_t mKeyId{0U};
    ara::crypto::CryptoAlgId mAlgId{ara::crypto::kAlgIdUndefined};
    int mHashAlg{0};

    std::vector<std::uint8_t> mIV{};
    std::vector<std::uint8_t> mDigest{};
    std::vector<std::uint8_t> mMsg{};

    ara::crypto::CryptoTransform mTransform{};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
