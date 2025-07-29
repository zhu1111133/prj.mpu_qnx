/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
AuthCipherImpl::AuthCipherImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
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

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto data = mKsp.GetCryptoObjectData(keyId);
    if (!data)
    {
        LOG_ERROR << "failed to get object data:" << data.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(data.Error().Value());
    }

    // clang-format off
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
    const int rc = wc_AesGcmSetKey(&mAes, data->data(), static_cast<word32>(data->size()));
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesGcmSetKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    mKeyId = keyId;

    mAssociatedData.clear();

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Encrypt(const ara::crypto::ReadOnlyMemRegion in,
                                                ara::crypto::ReadWriteMemRegion out)
{
    ara::crypto::ReadOnlyMemRegion iv{mIv};
    if (mIvSeedId != 0U)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        const auto ivRes = mKsp.GetCryptoObjectData(mIvSeedId);
        if (!ivRes)
        {
            LOG_ERROR << "failed to get object data:" << ivRes.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(ivRes.Error().Value());
        }
        iv = *ivRes;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    const word32 inSize{static_cast<word32>(in.size())};

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    const word32 ivSize{static_cast<word32>(iv.size())};

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    const word32 authTagSize{static_cast<word32>(mAuthTag.size())};

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    const word32 associatedDataSize{static_cast<word32>(mAssociatedData.size())};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_AesGcmEncrypt(&mAes,
                               out.data(),
                               in.data(),
                               inSize,
                               iv.data(),
                               ivSize,
                               mAuthTag.data(),
                               authTagSize,
                               mAssociatedData.data(),
                               associatedDataSize);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesGcmEncrypt", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Decrypt(const ara::crypto::ReadOnlyMemRegion in,
                                                const ara::crypto::ReadOnlyMemRegion authTag,
                                                ara::crypto::ReadWriteMemRegion out)
{
    ara::crypto::ReadOnlyMemRegion iv{mIv};
    if (mIvSeedId != 0U)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        const auto ivRes = mKsp.GetCryptoObjectData(mIvSeedId);
        if (!ivRes)
        {
            LOG_ERROR << "failed to get object data:" << ivRes.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(ivRes.Error().Value());
        }
        iv = *ivRes;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    const word32 inSize{static_cast<word32>(in.size())};

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    const word32 ivSize{static_cast<word32>(iv.size())};

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    const word32 authTagSize{static_cast<word32>(authTag.size())};

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    const word32 associatedDataSize{static_cast<word32>(mAssociatedData.size())};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_AesGcmDecrypt(&mAes,
                               out.data(),
                               in.data(),
                               inSize,
                               iv.data(),
                               ivSize,
                               authTag.data(),
                               authTagSize,
                               mAssociatedData.data(),
                               associatedDataSize);
    if (rc < 0)
    {
        if (rc == static_cast<int>(AES_GCM_AUTH_E))
        {
            LOG_ERROR << "auth tag not valid";
            return ara::crypto::CryptoErrc::kAuthTagNotValid;
        }

        LOG_WC_ERROR("wc_AesGcmDecrypt", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Start(const ara::crypto::ReadOnlyMemRegion iv)
{
    if (iv.empty())
    {
        LOG_ERROR << "iv is empty";
        return ara::crypto::CryptoErrc::kInvalidInputSize;
    }

    mIv.assign(iv.cbegin(), iv.cend());

    // Reset m_ActiveSecretSeedId in case this is the last IV set request
    mIvSeedId = 0U;

    mAssociatedData.clear();

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::Start(const uint32_t objId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto obj = mKsp.GetCryptoObjectData(objId);
    if (!obj)
    {
        LOG_ERROR << "invalid id";
        return static_cast<ara::crypto::CryptoErrc>(obj.Error().Value());
    }

    mIvSeedId = objId;

    mAssociatedData.clear();

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
AuthCipherImpl::UpdateAssociatedData(const ara::crypto::ReadOnlyMemRegion in)
{
    if (in.empty())
    {
        LOG_ERROR << "empty input provided";
        return ara::crypto::CryptoErrc::kInvalidInputSize;
    }

    static_cast<void>(mAssociatedData.insert(mAssociatedData.cend(), in.cbegin(), in.cend()));

    // Reset m_ActiveKeyMaterialId in case this is the last Authenticate Tag In
    mAssociatedDataRestrictedObjId = 0U;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::UpdateAssociatedData(const uint32_t objId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto data = mKsp.GetCryptoObjectData(objId);
    if (!data)
    {
        LOG_ERROR << "failed to get object data:" << data.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(data.Error().Value());
    }

    mAssociatedDataRestrictedObjId = objId;

    static_cast<void>(mAssociatedData.insert(mAssociatedData.cend(), data->begin(), data->end()));

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::GetDigest(uint8_t* out, size_t& outSize)
{
    const ara::core::Span<uint8_t> buf{out, outSize};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto copyRes = ara::crypto::util::safemem::Copy(buf, mAuthTag, mAuthTag.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy";
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }
    outSize = mAuthTag.size();
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc AuthCipherImpl::CompareTag(const ara::crypto::ReadOnlyMemRegion in,
                                                   const size_t offset,
                                                   bool& result)
{
    if (offset >= in.size())
    {
        return ara::crypto::CryptoErrc::kAboveBoundary;
    }
    const auto input = in.subspan(offset);
    result = api::utils::bytes::eq(input.data(),
                                   input.size(),
                                   mAuthTag.data(),
                                   mAuthTag.size() - offset);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
AuthCipherImpl::SingleShotDecrypt(const ara::crypto::ReadOnlyMemRegion associatedData,
                                  const ara::crypto::ReadOnlyMemRegion iv,
                                  const ara::crypto::ReadWriteMemRegion inOut,
                                  const ara::crypto::ReadOnlyMemRegion authTag)
{
    auto res = Start(iv);
    if (res != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "Failed to start";
        return res;
    }
    if (!associatedData.empty())
    {
        res = UpdateAssociatedData(associatedData);
        if (res != ara::crypto::CryptoErrc::kNoError)
        {
            LOG_ERROR << "Failed to update";
            return res;
        }
    }

    ara::crypto::ReadOnlyMemRegion input{inOut};
    return Decrypt(input, authTag, inOut);
}
ara::crypto::CryptoErrc
AuthCipherImpl::SingleShotEncrypt(const ara::crypto::ReadOnlyMemRegion associatedData,
                                  const ara::crypto::ReadOnlyMemRegion iv,
                                  const ara::crypto::ReadWriteMemRegion inOut,
                                  const ara::crypto::ReadWriteMemRegion tagOut)
{
    auto res = Start(iv);
    if (res != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "Failed to start";
        return res;
    }

    if (!associatedData.empty())
    {
        res = UpdateAssociatedData(associatedData);
        if (res != ara::crypto::CryptoErrc::kNoError)
        {
            LOG_ERROR << "Failed to update";
            return res;
        }
    }

    ara::crypto::ReadOnlyMemRegion input{inOut};
    res = Encrypt(input, inOut);
    if (res != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "Failed to encrypt";
        return res;
    }

    auto tagSize = tagOut.size();
    res = GetDigest(tagOut.data(), tagSize);
    if (res != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "Failed to get digest";
        return res;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
