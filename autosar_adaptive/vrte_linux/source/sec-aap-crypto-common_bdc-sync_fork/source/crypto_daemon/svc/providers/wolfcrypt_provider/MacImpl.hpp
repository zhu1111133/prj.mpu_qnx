#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_MACIMPL_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_MACIMPL_HPP_

// For WolfSSL headers keep <option.h> as first include
#include <wolfssl/options.h>

#include <array>
#include <memory>
#include <vector>

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/Mac.hpp"
#include "wolfssl/wolfcrypt/cmac.h"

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
    MacImpl(keystore::IKeyStorageProvider& ksp);
    ~MacImpl() override;

    MacImpl(const MacImpl&) = delete;
    MacImpl& operator=(const MacImpl&) = delete;
    MacImpl(MacImpl&&) = delete;
    MacImpl& operator=(MacImpl&&) = delete;

    ara::crypto::CryptoErrc
    SetKey(std::uint32_t id, std::uint64_t algId, ara::crypto::CryptoTransform transform) override;

    ara::crypto::CryptoErrc Start(const std::uint8_t* in, size_t inSize) override;
    ara::crypto::CryptoErrc Start(std::uint32_t objId) override;
    ara::crypto::CryptoErrc Update(const std::uint8_t* in, size_t inSize) override;
    ara::crypto::CryptoErrc Update(const std::uint32_t objId) override;
    ara::crypto::CryptoErrc Finish(bool makeSignature,
                                   std::uint32_t& outKeyId,
                                   size_t& outSize,
                                   ara::crypto::Guid& generator,
                                   std::uint64_t& version) override;
    ara::crypto::CryptoErrc GetDigest(std::uint8_t* out, size_t& outSize) override;
    ara::crypto::CryptoErrc
    Compare(const std::uint8_t* in, const size_t inSize, bool& result) override;

private:
    ara::crypto::CryptoErrc aesCmacSetKey();
    ara::crypto::CryptoErrc aesGmacSetKey();
    ara::crypto::CryptoErrc aesGmacStart(std::uint32_t objId);
    ara::crypto::CryptoErrc aesGmacStart(const std::uint8_t* iv, size_t ivSize);
    ara::crypto::CryptoErrc aesGmacUpdate(const std::uint8_t* in, size_t inSize);
    ara::crypto::CryptoErrc aesGmacUpdate(std::uint32_t objId);
    ara::crypto::CryptoErrc aesCmacUpdate(const std::uint8_t* in, size_t inSize);
    ara::crypto::CryptoErrc aesCmacUpdate(std::uint32_t objId);
    ara::crypto::CryptoErrc aesCmacFinish(bool makeSignature,
                                          std::uint32_t& outKeyId,
                                          size_t& outSize,
                                          ara::crypto::Guid& generator,
                                          std::uint64_t& version);
    ara::crypto::CryptoErrc aesGmacFinish(bool makeSignature,
                                          std::uint32_t& outKeyId,
                                          size_t& outSize,
                                          ara::crypto::Guid& generator,
                                          std::uint64_t& version);

    ara::crypto::CryptoErrc createSignature(std::uint32_t& outKeyId,
                                            size_t& outSize,
                                            ara::crypto::Guid& generator,
                                            std::uint64_t& version);

private:
    keystore::IKeyStorageProvider& mKsp;

    Cmac mCmac{};
    Gmac mGmac{};

    std::uint32_t mKeyId{0U};
    std::uint32_t mSeedId{0U};
    std::uint64_t mAlgId{0U};

    std::vector<std::uint8_t> mIV{};
    std::vector<std::uint8_t> mMsg{};
    std::array<std::uint8_t, api::utils::AES_BLOCK_SIZE_16> mDigest{};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
