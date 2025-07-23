/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "StreamCipherImpl.hpp"

#include "AlgId.hpp"
#include "SafeMemFunctions.hpp"
#include "base_id_types.h"
#include "crypto_error_domain.h"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BytesUtil.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

StreamCipherImpl::StreamCipherImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    StreamCipher(),
    mKsp{ksp},
    mAlgId{algId}
{
}

StreamCipherImpl::~StreamCipherImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc StreamCipherImpl::SetKey(const std::uint32_t keyId,
                                                 const ara::crypto::CryptoTransform transform)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
    if (!contentProps)
    {
        LOG_ERROR << "failed to get content props:" << keyId << contentProps.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->ContainerProps.TargetProvider !=
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)
    {
        LOG_ERROR << "key has incompatible crypto provider"
                  << contentProps->ContainerProps.TargetProvider;
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    mKeyId = keyId;
    mDirection = (transform == ara::crypto::CryptoTransform::kEncrypt);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::Start(const ara::crypto::ReadOnlyMemRegion iv)
{
    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CBC_AES_128_PKCS7:
    case ara::crypto::CtxAlgId::CBC_AES_192_PKCS7:
    case ara::crypto::CtxAlgId::CBC_AES_256_PKCS7:
        return cbcStart(iv);
    case ara::crypto::CtxAlgId::CTR_AES_128:
    case ara::crypto::CtxAlgId::CTR_AES_192:
    case ara::crypto::CtxAlgId::CTR_AES_256:
        return ctrStart(iv);
    default:
    {
        LOG_ERROR << "unexpected algId:" << mAlgId;
        return ara::crypto::CryptoErrc::kUnexpectedValue;
    }
    }
}

ara::crypto::CryptoErrc StreamCipherImpl::Start(const std::uint32_t objId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto iv = mKsp.GetCryptoObjectData(objId);
    if (!iv)
    {
        LOG_ERROR << "failed to get key data:" << iv.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(iv.Error().Value());
    }
    return Start(*iv);
}

ara::crypto::CryptoErrc StreamCipherImpl::Seek(const std::int64_t offset, const bool fromBegin)
{
    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CTR_AES_128:
    case ara::crypto::CtxAlgId::CTR_AES_192:
    case ara::crypto::CtxAlgId::CTR_AES_256:
        return ctrSeek(offset, fromBegin);
    default:
    {
        LOG_ERROR << "unsupported operation for algId:" << mAlgId;
        return ara::crypto::CryptoErrc::kUnsupported;
    }
    }
}

ara::crypto::CryptoErrc StreamCipherImpl::ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                                        ara::crypto::ReadWriteMemRegion out)
{
    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CBC_AES_128_PKCS7:
    case ara::crypto::CtxAlgId::CBC_AES_192_PKCS7:
    case ara::crypto::CtxAlgId::CBC_AES_256_PKCS7:
        return cbcProcessBlocks(in, out);
    case ara::crypto::CtxAlgId::CTR_AES_128:
    case ara::crypto::CtxAlgId::CTR_AES_192:
    case ara::crypto::CtxAlgId::CTR_AES_256:
        return ctrProcessBlocks(in, out);
    default:
    {
        LOG_ERROR << "unexpected algId:" << mAlgId;
        return ara::crypto::CryptoErrc::kUnexpectedValue;
    }
    }
}

ara::crypto::CryptoErrc StreamCipherImpl::FinishBlock(const ara::crypto::ReadOnlyMemRegion in,
                                                      ara::crypto::ReadWriteMemRegion out)
{
    return ProcessBlocks(in, out);
}

ara::crypto::CryptoErrc StreamCipherImpl::ctrProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                                           ara::crypto::ReadWriteMemRegion out)
{
    // coverity[autosar_cpp14_a4_7_1_violation] -> no data loss, size cannot be > word32
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_AesCtrEncrypt(&mAes, out.data(), in.data(), static_cast<word32>(in.size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesCtrEncrypt", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::ctrStart(const ara::crypto::ReadOnlyMemRegion iv)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto initRes = mCtrIv.Init(iv.data(), iv.size());
    if (initRes != ara::crypto::CryptoErrc::kNoError)
    {
        return initRes;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        LOG_ERROR << "failed to get key data:" << key.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    // coverity[autosar_cpp14_a4_7_1_violation] -> no data loss, size cannot be > word32
    const word32 keySize{static_cast<word32>(key->size())};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_AesSetKeyDirect(&mAes, key->data(), keySize, iv.data(), AES_ENCRYPTION);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesSetKeyDirect", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::ctrSeek(const int64_t offset, const bool fromBegin)
{
    if (fromBegin)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        const auto resetRes = mCtrIv.Reset();
        if (resetRes != ara::crypto::CryptoErrc::kNoError)
        {
            return resetRes;
        }
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto updateRes = mCtrIv.Update(offset / static_cast<int64_t>(AES_BLOCK_SIZE));

    if (updateRes != ara::crypto::CryptoErrc::kNoError)
    {
        return updateRes;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        LOG_ERROR << "failed to get key data:" << key.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto iv = mCtrIv.Bytes();

    LOG_DEBUG << "SETTING IV:" << api::utils::bytes::toHex(iv);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_AesSetKeyDirect(&mAes,
                                 key->data(),
                                 // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not
                                 // possible, buffer size cannot be > word32 max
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

ara::crypto::CryptoErrc StreamCipherImpl::cbcProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                                           ara::crypto::ReadWriteMemRegion out)
{
    // coverity[autosar_cpp14_a4_7_1_violation] -> no data loss, size cannot be > word32
    const word32 inSize{static_cast<word32>(in.size())};

    if (mDirection)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto rc = wc_AesCbcEncrypt(&mAes, out.data(), in.data(), inSize);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_AesCbcEncrypt", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto rc = wc_AesCbcDecrypt(&mAes, out.data(), in.data(), inSize);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_AesCbcDecrypt", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc StreamCipherImpl::cbcStart(const ara::crypto::ReadOnlyMemRegion iv)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        LOG_ERROR << "failed to get key data:" << key.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    const int direction{
        (mDirection ? static_cast<int>(AES_ENCRYPTION) : static_cast<int>(AES_DECRYPTION))};

    LOG_DEBUG << "size:" << key->size();

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    // coverity[autosar_cpp14_a4_7_1_violation] -> no data loss, size cannot be > word32
    auto rc =
        wc_AesSetKey(&mAes, key->data(), static_cast<word32>(key->size()), iv.data(), direction);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesSetKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
StreamCipherImpl::ProcessSingleShot(const ara::crypto::ReadWriteMemRegion dataOut,
                                    const ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv)
{
    ara::crypto::CryptoErrc res{ara::crypto::CryptoErrc::kNoError};
    if (iv.has_value())
    {
        res = Start(*iv);
        if (res != ara::crypto::CryptoErrc::kNoError)
        {
            LOG_ERROR << "Failed to start";
            return res;
        }
    }
    ara::crypto::ReadOnlyMemRegion input{dataOut};
    res = ProcessBlocks(input, dataOut);
    if (res != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "Failed to process";
        return res;
    }

    return res;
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

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto copyRes =
        ara::crypto::util::safemem::Copy(mInitialIv,
                                         ara::core::Span<const uint8_t>{iv, ivSize},
                                         ivSize);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy";
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }

    LOG_DEBUG << "new counter from byte array:" << api::utils::bytes::toHex(mInitialIv);

    static_cast<void>(mp_init(&mIv));

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    // coverity[autosar_cpp14_a4_7_1_violation] -> no data loss, size cannot be > word32
    const auto rc = mp_read_unsigned_bin(&mIv, iv, static_cast<word32>(ivSize));
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc CtrIV::Reset()
{
    static_cast<void>(mp_init(&mIv));

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    // coverity[autosar_cpp14_a4_7_1_violation] -> no data loss, size cannot be > word32
    const auto rc =
        mp_read_unsigned_bin(&mIv, mInitialIv.data(), static_cast<word32>(mInitialIv.size()));

    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc CtrIV::Update(int64_t nblocks)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto binSize = mp_unsigned_bin_size(&mIv);
    LOG_DEBUG << "binSize:" << binSize;

    // clang-format off
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> Initialize a Vector by Specifying the Size and Value- PWI 52378
    std::vector<uint8_t> bin(AES_BLOCK_SIZE, 0);
    // clang-format oN

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - Arithmetic on pointer needed - PWI #62176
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
