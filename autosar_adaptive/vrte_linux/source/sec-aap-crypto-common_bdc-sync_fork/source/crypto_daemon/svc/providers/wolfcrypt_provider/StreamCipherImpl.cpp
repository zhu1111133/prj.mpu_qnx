#include "StreamCipherImpl.hpp"

#include "SafeMemFunctions.hpp"
#include "base_id_types.h"
#include "crypto_error_domain.h"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BytesUtil.hpp"
#include "util/ksp/Helpers.hpp"
#include "wolfssl/wolfcrypt/aes.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
StreamCipherImpl::StreamCipherImpl(keystore::IKeyStorageProvider& ksp): StreamCipher(), mKsp{ksp}
{
}

StreamCipherImpl::~StreamCipherImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mActiveSymmKeyId));
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrEncrypt(const uint8_t* in,
                                                     const size_t inSize,
                                                     uint8_t* out,
                                                     const size_t outSize)
{
    static_cast<void>(outSize); // static_cast added to avoid SCA warnings (unused_parameter)

    int rc = wc_AesCtrEncrypt(&mAes, out, in, static_cast<word32>(inSize));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesCtrEncrypt", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrDecrypt(const uint8_t* in,
                                                     const size_t inSize,
                                                     uint8_t* out,
                                                     const size_t outSize)
{
    static_cast<void>(outSize); // static_cast added to avoid SCA warnings (unused_parameter)

    int rc = wc_AesCtrEncrypt(&mAes, out, in, static_cast<word32>(inSize));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesCtrEncrypt", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrSetKey(const uint32_t iKeyId,
                                                    ara::crypto::CryptoTransform transform)
{
    static_cast<void>(transform); // static_cast added to avoid SCA warnings (unused_parameter)

    auto contentProps = mKsp.GetCryptoObjectContentProps(iKeyId);
    if (!contentProps)
    {
        CLOG_ERROR("failed to get content props for %u: %s",
                   iKeyId,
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

    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mActiveSymmKeyId, iKeyId);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", iKeyId, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mActiveSymmKeyId = iKeyId;
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrSetIV(const uint8_t* iIV, const size_t sizeIV)
{
    auto initRes = mCtrIv.Init(iIV, sizeIV);
    if (initRes != ara::crypto::CryptoErrc::kNoError)
    {
        return initRes;
    }

    auto key = mKsp.GetCryptoObjectData(mActiveSymmKeyId);
    if (!key)
    {
        CLOG_ERROR("failed to get key data: %s", key.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    int rc = wc_AesSetKeyDirect(&mAes,
                                key->data(),
                                static_cast<word32>(key->size()),
                                iIV,
                                AES_ENCRYPTION);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesSetKeyDirect", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrSetIV(const uint32_t iKeyId)
{
    auto iv = mKsp.GetCryptoObjectData(iKeyId);
    if (!iv)
    {
        CLOG_ERROR("failed to get key data: %s", iv.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(iv.Error().Value());
    }
    return CtrSetIV(iv->data(), iv->size());
}

ara::crypto::CryptoErrc StreamCipherImpl::CtrSeek(const int64_t offset, bool fromBegin)
{
    if (fromBegin)
    {
        auto resetRes = mCtrIv.Reset();
        if (resetRes != ara::crypto::CryptoErrc::kNoError)
        {
            return resetRes;
        }
    }

    auto updateRes = mCtrIv.Update(offset / static_cast<int64_t>(AES_BLOCK_SIZE));

    if (updateRes != ara::crypto::CryptoErrc::kNoError)
    {
        return updateRes;
    }

    auto key = mKsp.GetCryptoObjectData(mActiveSymmKeyId);
    if (!key)
    {
        CLOG_ERROR("failed to get key data: %s", key.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    const auto iv = mCtrIv.Bytes();

    CLOG_INFO("SETTING IV: %s", api::utils::bytes::toHex(iv).c_str());

    int rc = wc_AesSetKeyDirect(&mAes,
                                key->data(),
                                static_cast<word32>(key->size()),
                                iv.data(),
                                AES_ENCRYPTION);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesSetKeyDirect", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CbcEncrypt(const uint8_t* in,
                                                     const size_t inSize,
                                                     uint8_t* out,
                                                     const size_t outSize)
{
    static_cast<void>(outSize); // static_cast added to avoid SCA warnings (unused_parameter)

    int rc = wc_AesCbcEncrypt(&mAes, out, in, static_cast<word32>(inSize));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesCbcEncrypt", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CbcDecrypt(const uint8_t* in,
                                                     const size_t inSize,
                                                     uint8_t* out,
                                                     const size_t outSize)
{
    static_cast<void>(outSize); // static_cast added to avoid SCA warnings (unused_parameter)

    int rc = wc_AesCbcDecrypt(&mAes, out, in, static_cast<word32>(inSize));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesCbcDecrypt", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CbcSetKey(const uint32_t iKeyId,
                                                    ara::crypto::CryptoTransform transform)
{
    auto contentProps = mKsp.GetCryptoObjectContentProps(iKeyId);
    if (!contentProps)
    {
        CLOG_ERROR("failed to get content props for %u: %s",
                   iKeyId,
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

    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mActiveSymmKeyId, iKeyId);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", iKeyId, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mActiveSymmKeyId = iKeyId;
    mDirection = (transform == ara::crypto::CryptoTransform::kEncrypt);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CbcSetIV(const uint8_t* iIV, const size_t sizeIV)
{
    static_cast<void>(sizeIV); // static_cast added to avoid SCA warnings (unused_parameter)

    auto key = mKsp.GetCryptoObjectData(mActiveSymmKeyId);
    if (!key)
    {
        CLOG_ERROR("failed to get key data: %s", key.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    int direction =
        (mDirection ? static_cast<int>(AES_ENCRYPTION) : static_cast<int>(AES_DECRYPTION));

    CLOG_INFO("size=%zu", key->size());
    int rc = wc_AesSetKey(&mAes, key->data(), static_cast<word32>(key->size()), iIV, direction);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesSetKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::CbcSetIV(const uint32_t iKeyId)
{
    auto iv = mKsp.GetCryptoObjectData(iKeyId);
    if (!iv)
    {
        CLOG_ERROR("failed to get key data: %s", iv.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(iv.Error().Value());
    }
    return CbcSetIV(iv->data(), iv->size());
}

CtrIV::CtrIV()
{
    static_cast<void>(mp_init(&mIv));
    static_cast<void>(mp_init(&mLhs));
    static_cast<void>(mp_init(&mRhs));
}

CtrIV::~CtrIV()
{
    mp_clear(&mIv);
    mp_clear(&mLhs);
    mp_clear(&mRhs);
}

ara::crypto::CryptoErrc CtrIV::Init(const uint8_t* iv, size_t ivSize)
{
    mInitialIv.resize(ivSize);

    auto copyRes = ara::crypto::util::safemem::Copy(mInitialIv,
                                                    ara::core::Span<const uint8_t>{iv, ivSize},
                                                    ivSize);
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy");
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }

    CLOG_INFO("new counter from byte array: %s", api::utils::bytes::toHex(mInitialIv).c_str());

    int rc = mp_read_unsigned_bin(&mIv, iv, static_cast<int>(ivSize));
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc CtrIV::Reset()
{
    auto rc = mp_read_unsigned_bin(&mIv, mInitialIv.data(), static_cast<int>(mInitialIv.size()));
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc CtrIV::Update(int64_t nblocks)
{
    auto rc = mp_copy(&mIv, &mLhs);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_copy", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    rc = mp_set_int(&mRhs, static_cast<unsigned long>(std::abs(nblocks)));
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_set_int", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (nblocks > 0)
    {
        rc = mp_add(&mLhs, &mRhs, &mIv);
        if (rc != MP_OKAY)
        {
            LOG_WC_ERROR("mp_add", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else if (nblocks < 0)
    {
        rc = mp_sub(&mLhs, &mRhs, &mIv);
        if (rc != MP_OKAY)
        {
            LOG_WC_ERROR("mp_sub", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    return ara::crypto::CryptoErrc::kNoError;
}

std::vector<uint8_t> CtrIV::Bytes()
{
    const auto binSize = mp_unsigned_bin_size(&mIv);
    CLOG_INFO("binSize=%d", binSize);

    std::vector<uint8_t> bin(AES_BLOCK_SIZE, 0);

    auto rc = mp_to_unsigned_bin(&mIv, bin.data() + bin.size() - binSize);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_to_unsigned_bin", rc);
    }

    return bin;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
