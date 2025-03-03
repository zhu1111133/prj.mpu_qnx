#include "AuthCipherImpl.hpp"

#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/util/Conversions.hpp"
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
AuthCipherImpl::AuthCipherImpl(keystore::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    AuthCipher(),
    mKsp{ksp},
    mAlgId{algId}
{
}

AuthCipherImpl::~AuthCipherImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc AuthCipherImpl::SetKey(const uint32_t keyId,
                                               ara::crypto::CryptoTransform transform)
{
    static_cast<void>(transform); // static_cast added to avoid SCA warnings (unused_parameter)

    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, keyId);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", keyId, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    auto data = mKsp.GetCryptoObjectData(keyId);
    if (!data)
    {
        CLOG_ERROR("failed to get object data: %s", data.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(data.Error().Value());
    }

    int rc = wc_AesGcmSetKey(&mAes, data->data(), static_cast<word32>(data->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesGcmSetKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    mKeyId = keyId;

    mAssociatedData.clear();

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
AuthCipherImpl::Encrypt(const uint8_t* in, const size_t inSize, uint8_t* out, const size_t outSize)
{
    static_cast<void>(outSize); // static_cast added to avoid SCA warnings (unused_parameter)

    if (mIvSeedId == 0U)
    {
        int rc = wc_AesGcmEncrypt(&mAes,
                                  out,
                                  in,
                                  static_cast<word32>(inSize),
                                  mIv.data(),
                                  static_cast<word32>(mIv.size()),
                                  mAuthTag.data(),
                                  static_cast<word32>(mAuthTag.size()),
                                  mAssociatedData.data(),
                                  static_cast<word32>(mAssociatedData.size()));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_AesGcmEncrypt", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        // Use SecretSeed as IV for GMAC

        auto iv = mKsp.GetCryptoObjectData(mIvSeedId);
        if (!iv)
        {
            CLOG_ERROR("failed to get object data: %s", iv.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(iv.Error().Value());
        }

        int rc = wc_AesGcmEncrypt(&mAes,
                                  out,
                                  in,
                                  static_cast<word32>(inSize),
                                  iv->data(),
                                  static_cast<word32>(iv->size()),
                                  mAuthTag.data(),
                                  static_cast<word32>(mAuthTag.size()),
                                  mAssociatedData.data(),
                                  static_cast<word32>(mAssociatedData.size()));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_AesGcmEncrypt", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Decrypt(const uint8_t* in,
                                                const size_t inSize,
                                                const uint8_t* authTag,
                                                const size_t authTagSize,
                                                uint8_t* out,
                                                const size_t outSize)
{
    static_cast<void>(outSize); // static_cast added to avoid SCA warnings (unused_parameter)

    if (mIvSeedId == 0U)
    {
        int rc = wc_AesGcmDecrypt(&mAes,
                                  out,
                                  in,
                                  static_cast<word32>(inSize),
                                  mIv.data(),
                                  static_cast<word32>(mIv.size()),
                                  authTag,
                                  static_cast<word32>(authTagSize),
                                  mAssociatedData.data(),
                                  static_cast<word32>(mAssociatedData.size()));
        if (rc < 0)
        {
            if (rc == AES_GCM_AUTH_E)
            {
                return ara::crypto::CryptoErrc::kAuthTagNotValid;
            }

            LOG_WC_ERROR("wc_AesGcmDecrypt", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        // Use SecretSeed as IV for GMAC

        auto iv = mKsp.GetCryptoObjectData(mIvSeedId);
        if (!iv)
        {
            CLOG_ERROR("failed to get object data: %s", iv.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(iv.Error().Value());
        }

        int rc = wc_AesGcmDecrypt(&mAes,
                                  out,
                                  in,
                                  static_cast<word32>(inSize),
                                  iv->data(),
                                  static_cast<word32>(iv->size()),
                                  authTag,
                                  static_cast<word32>(authTagSize),
                                  mAssociatedData.data(),
                                  static_cast<word32>(mAssociatedData.size()));
        if (rc < 0)
        {
            if (rc == AES_GCM_AUTH_E)
            {
                return ara::crypto::CryptoErrc::kAuthTagNotValid;
            }

            LOG_WC_ERROR("wc_AesGcmDecrypt", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Start(const uint8_t* iIV, const size_t sizeIV)
{
    mIv.resize(sizeIV);

    auto copyRes =
        ara::crypto::util::safemem::Copy(mIv, ara::core::Span<const uint8_t>{iIV, sizeIV}, sizeIV);
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy");
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }

    // Reset m_ActiveSecretSeedId in case this is the last IV set request
    mIvSeedId = 0U;

    mAssociatedData.clear();

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Start(const uint32_t seedId)
{
    auto obj = mKsp.GetCryptoObjectData(seedId);
    if (!obj)
    {
        CLOG_ERROR("invalid id");
        return static_cast<ara::crypto::CryptoErrc>(obj.Error().Value());
    }

    mIvSeedId = seedId;

    mAssociatedData.clear();

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::UpdateAssociatedData(const uint8_t* in, const size_t inSize)
{
    static_cast<void>(mAssociatedData.insert(mAssociatedData.end(), in, in + inSize));

    // Reset m_ActiveKeyMaterialId in case this is the last Authenticate Tag In
    mAssociatedDataRestrictedObjId = 0U;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::UpdateAssociatedData(const uint32_t restrictedObjId)
{
    auto data = mKsp.GetCryptoObjectData(restrictedObjId);
    if (!data)
    {
        CLOG_ERROR("failed to get object data: %s", data.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(data.Error().Value());
    }

    mAssociatedDataRestrictedObjId = restrictedObjId;

    static_cast<void>(mAssociatedData.insert(mAssociatedData.end(), data->begin(), data->end()));

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::GetDigest(uint8_t* out, size_t& outSize)
{
    const ara::core::Span<uint8_t> buf{out, outSize};
    auto copyRes = ara::crypto::util::safemem::Copy(buf, mAuthTag, mAuthTag.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy");
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }
    outSize = mAuthTag.size();
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
AuthCipherImpl::CompareTag(const uint8_t* in, const size_t inSize, bool& result)
{
    result = api::utils::bytes::eq(in, inSize, mAuthTag.data(), mAuthTag.size());
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
