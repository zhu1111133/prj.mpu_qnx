#include "BlockCipherImpl.hpp"

#include "CryptoLog.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
BlockCipherImpl::BlockCipherImpl(keystore::IKeyStorageProvider& ksp): BlockCipher(), mKsp{ksp}
{
}

BlockCipherImpl::~BlockCipherImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mActiveKeyId));
}

ara::crypto::CryptoErrc BlockCipherImpl::SetKey(std::uint32_t keyId,
                                                ara::crypto::CryptoTransform transform)
{
    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mActiveKeyId, keyId);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", keyId, res.Error().Message().data());

        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    auto key = mKsp.GetCryptoObjectData(keyId);
    if (!key)
    {
        CLOG_ERROR("failed to get key data: %s", key.Error().Message().data());

        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
    if (!contentProps)
    {
        CLOG_ERROR("failed to get content props for %u: %s",
                   keyId,
                   contentProps.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->mProvider != ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)
    {
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("key has incompatible crypto provider %hu",
                   static_cast<uint16_t>(contentProps->mProvider));
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    mDirection = (transform == ara::crypto::CryptoTransform::kEncrypt);
    mActiveKeyId = keyId;

    return SetKey(key->data(), key->size(), nullptr, mDirection);
}

ara::crypto::CryptoErrc BlockCipherImpl::SetKey(const std::uint8_t* key,
                                                const std::size_t keySize,
                                                const std::uint8_t* iv,
                                                const bool direction)
{
    static_cast<void>(iv); // static_cast added to avoid SCA warnings (unused_parameter)

    mDirection = direction;
    int aesDirection =
        (direction ? static_cast<int>(AES_ENCRYPTION) : static_cast<int>(AES_DECRYPTION));
    int rc = wc_AesSetKeyDirect(&mAes, key, static_cast<word32>(keySize), nullptr, aesDirection);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesSetKeyDirect", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc BlockCipherImpl::ProcessBlock(const std::uint8_t* in, std::uint8_t* out)
{
    if (mDirection)
    {
        wc_AesEncryptDirect(&mAes, out, in);
    }
    else
    {
        wc_AesDecryptDirect(&mAes, out, in);
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc BlockCipherImpl::ProcessBlocks(const std::uint8_t* in,
                                                       const std::size_t inSize,
                                                       std::uint8_t* out,
                                                       const std::size_t outSize)
{
    if (outSize < inSize)
    {
        CLOG_ERROR("ouput buffer len smaller then input buffer len");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if ((in == nullptr) || (out == nullptr))
    {
        CLOG_ERROR("null pointers");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    auto processFunc = (mDirection) ? wc_AesEncryptDirect : wc_AesDecryptDirect;

    unsigned int blocks =
        static_cast<unsigned int>(inSize / static_cast<std::size_t>(AES_BLOCK_SIZE));
    while (blocks > 0U)
    {
        processFunc(&mAes, out, in);
        out = out + 16;
        in = in + 16;
        blocks--;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
