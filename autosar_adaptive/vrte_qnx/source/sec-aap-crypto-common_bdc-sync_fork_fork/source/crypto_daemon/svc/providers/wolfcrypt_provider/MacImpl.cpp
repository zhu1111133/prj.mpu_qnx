/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "MacImpl.hpp"
#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "IpcCommonTypes.hpp"
#include "SafeMemFunctions.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BitwiseUtil.hpp"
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

MacImpl::MacImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    Mac(),
    mKsp{ksp},
    mAlgId{algId}
{
}

MacImpl::~MacImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc MacImpl::SetKey(const std::uint32_t id,
                                        const ara::crypto::CryptoTransform transform)
{
    const auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, id);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << id << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    mKeyId = id;
    mTransform = transform;

    ara::crypto::CryptoErrc result{};

    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CMAC_AES_128:
    case ara::crypto::CtxAlgId::CMAC_AES_192:
    case ara::crypto::CtxAlgId::CMAC_AES_256:
        result = aesCmacSetKey();
        break;
    case ara::crypto::CtxAlgId::GMAC_AES_128:
    case ara::crypto::CtxAlgId::GMAC_AES_192:
    case ara::crypto::CtxAlgId::GMAC_AES_256:
        result = aesGmacSetKey();
        break;
    case ara::crypto::CtxAlgId::HMAC_SHA_1:
        mHashAlg = WC_SHA;
        result = hmacSetKey(WC_SHA);
        break;
    case ara::crypto::CtxAlgId::HMAC_SHA_256:
        mHashAlg = WC_SHA256;
        result = hmacSetKey(WC_SHA256);
        break;
    case ara::crypto::CtxAlgId::HMAC_SHA_384:
        mHashAlg = WC_SHA384;
        result = hmacSetKey(WC_SHA384);
        break;
    case ara::crypto::CtxAlgId::HMAC_SHA_512:
        mHashAlg = WC_SHA512;
        result = hmacSetKey(WC_SHA512);
        break;
    default:
        LOG_ERROR << "unknown algId" << mAlgId;
        result = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }

    return result;
}

ara::crypto::CryptoErrc MacImpl::Start(const ara::crypto::ReadOnlyMemRegion in)
{
    ara::crypto::CryptoErrc result{};

    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CMAC_AES_128:
    case ara::crypto::CtxAlgId::CMAC_AES_192:
    case ara::crypto::CtxAlgId::CMAC_AES_256:
        result = aesCmacSetKey();
        break;
    case ara::crypto::CtxAlgId::GMAC_AES_128:
    case ara::crypto::CtxAlgId::GMAC_AES_192:
    case ara::crypto::CtxAlgId::GMAC_AES_256:
        result = aesGmacStart(in);
        break;

    case ara::crypto::CtxAlgId::HMAC_SHA_1:
    case ara::crypto::CtxAlgId::HMAC_SHA_256:
    case ara::crypto::CtxAlgId::HMAC_SHA_384:
    case ara::crypto::CtxAlgId::HMAC_SHA_512:
        result = hmacSetKey(mHashAlg);
        break;
    default:
        LOG_ERROR << "unknown algId" << mAlgId;
        result = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }

    return result;
}

ara::crypto::CryptoErrc MacImpl::Start(std::uint32_t objId)
{
    ara::crypto::CryptoErrc result{};

    if ((mAlgId == ara::crypto::CtxAlgId::GMAC_AES_128) ||
        (mAlgId == ara::crypto::CtxAlgId::GMAC_AES_192) ||
        (mAlgId == ara::crypto::CtxAlgId::GMAC_AES_256))
    {
        result = aesGmacStart(objId);
    }
    else
    {
        LOG_ERROR << "unknown algId" << mAlgId;
        result = ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return result;
}

ara::crypto::CryptoErrc MacImpl::Update(const ara::crypto::ReadOnlyMemRegion in)
{
    ara::crypto::CryptoErrc result{};

    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CMAC_AES_128:
    case ara::crypto::CtxAlgId::CMAC_AES_192:
    case ara::crypto::CtxAlgId::CMAC_AES_256:
        result = aesCmacUpdate(in);
        break;
    case ara::crypto::CtxAlgId::GMAC_AES_128:
    case ara::crypto::CtxAlgId::GMAC_AES_192:
    case ara::crypto::CtxAlgId::GMAC_AES_256:
        result = aesGmacUpdate(in);
        break;

    case ara::crypto::CtxAlgId::HMAC_SHA_1:
    case ara::crypto::CtxAlgId::HMAC_SHA_256:
    case ara::crypto::CtxAlgId::HMAC_SHA_384:
    case ara::crypto::CtxAlgId::HMAC_SHA_512:
        result = hmacUpdate(in);
        break;
    default:
        LOG_ERROR << "unknown algId" << mAlgId;
        result = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }

    return result;
}

ara::crypto::CryptoErrc MacImpl::Update(const std::uint32_t objId)
{
    ara::crypto::CryptoErrc result{};

    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CMAC_AES_128:
    case ara::crypto::CtxAlgId::CMAC_AES_192:
    case ara::crypto::CtxAlgId::CMAC_AES_256:
        result = aesCmacUpdate(objId);
        break;
    case ara::crypto::CtxAlgId::GMAC_AES_128:
    case ara::crypto::CtxAlgId::GMAC_AES_192:
    case ara::crypto::CtxAlgId::GMAC_AES_256:
        result = aesGmacUpdate(objId);
        break;
    case ara::crypto::CtxAlgId::HMAC_SHA_1:
    case ara::crypto::CtxAlgId::HMAC_SHA_256:
    case ara::crypto::CtxAlgId::HMAC_SHA_384:
    case ara::crypto::CtxAlgId::HMAC_SHA_512:
        result = hmacUpdate(objId);
        break;
    default:
        LOG_ERROR << "unknown algId" << mAlgId;
        result = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }

    return result;
}

ara::crypto::CryptoErrc MacImpl::Finish(bool makeSignature,
                                        size_t& outSize,
                                        ara::crypto::cryp::CryptoObject::COIdentifier& outCoid)
{
    ara::crypto::CryptoErrc result{};

    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::CMAC_AES_128:
    case ara::crypto::CtxAlgId::CMAC_AES_192:
    case ara::crypto::CtxAlgId::CMAC_AES_256:
        result = aesCmacFinish(makeSignature, outSize, outCoid);
        break;
    case ara::crypto::CtxAlgId::GMAC_AES_128:
    case ara::crypto::CtxAlgId::GMAC_AES_192:
    case ara::crypto::CtxAlgId::GMAC_AES_256:
        result = aesGmacFinish(makeSignature, outSize, outCoid);
        break;
    case ara::crypto::CtxAlgId::HMAC_SHA_1:
    case ara::crypto::CtxAlgId::HMAC_SHA_256:
    case ara::crypto::CtxAlgId::HMAC_SHA_384:
    case ara::crypto::CtxAlgId::HMAC_SHA_512:
        result = hmacFinish(makeSignature, outSize, outCoid);
        break;
    default:
        LOG_ERROR << "unknown algId" << mAlgId;
        result = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }

    return result;
}

ara::crypto::CryptoErrc MacImpl::GetDigest(std::uint8_t* out, size_t& outSize)
{
    LOG_INFO << "digest" << api::utils::bytes::toHex(mDigest) << mDigest.size();
    const ara::core::Span<uint8_t> buf{out, outSize};

    const auto copyRes = ara::crypto::util::safemem::Copy(buf, mDigest, mDigest.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy";
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }
    outSize = mDigest.size();
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
MacImpl::Compare(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result)
{
    if (offset >= in.size())
    {
        return ara::crypto::CryptoErrc::kAboveBoundary;
    }
    const auto input = in.subspan(offset);
    result =
        api::utils::bytes::eq(input.data(), input.size(), mDigest.data(), mDigest.size() - offset);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesCmacSetKey()
{
    const auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        LOG_ERROR << "failed to get key:" << key.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
    auto rc = wc_InitCmac(&mCmac, key->data(), static_cast<word32>(key->size()), 1, nullptr);
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitCmac", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacSetKey()
{
    const auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        LOG_ERROR << "failed to get key:" << key.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
    auto rc = wc_GmacSetKey(&mGmac, key->data(), static_cast<word32>(key->size()));
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_GmacSetKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacStart(std::uint32_t objId)
{
    auto iv = mKsp.GetCryptoObjectData(objId);
    if (!iv)
    {
        LOG_ERROR << "failed to get key:" << iv.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(iv.Error().Value());
    }
    mIV.assign(iv.Value().cbegin(), iv.Value().cend());
    mMsg.clear();

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacStart(const ara::crypto::ReadOnlyMemRegion iv)
{
    mIV.assign(iv.cbegin(), iv.cend());
    mMsg.clear();
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacUpdate(const ara::crypto::ReadOnlyMemRegion in)
{

    static_cast<void>(mMsg.insert(mMsg.cend(), in.cbegin(), in.cend()));

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesGmacUpdate(const std::uint32_t objId)
{
    const auto obj = mKsp.GetCryptoObjectData(objId);
    if (!obj)
    {
        LOG_ERROR << "failed to get key:" << obj.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(obj.Error().Value());
    }
    return aesGmacUpdate(*obj);
}

ara::crypto::CryptoErrc MacImpl::aesCmacUpdate(const ara::crypto::ReadOnlyMemRegion in)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
    int rc = wc_CmacUpdate(&mCmac, in.data(), static_cast<word32>(in.size()));
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_CmacUpdate", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::aesCmacUpdate(const std::uint32_t objId)
{
    const auto obj = mKsp.GetCryptoObjectData(objId);
    if (!obj)
    {
        LOG_ERROR << "failed to get key:" << obj.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(obj.Error().Value());
    }
    return aesCmacUpdate(*obj);
}

ara::crypto::CryptoErrc
MacImpl::aesCmacFinish(bool makeSignature,
                       size_t& outSize,
                       ara::crypto::cryp::CryptoObject::COIdentifier& outCoid)
{
    mDigest.resize(api::utils::AES_BLOCK_SIZE_16);

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
    word32 digestSize{static_cast<word32>(mDigest.size())};
    // clang-format on

    auto rc = wc_CmacFinal(&mCmac, mDigest.data(), &digestSize);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_CmacFinal", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (!makeSignature)
    {
        return ara::crypto::CryptoErrc::kNoError;
    }

    return createSignature(outSize, outCoid);
}

ara::crypto::CryptoErrc
MacImpl::aesGmacFinish(bool makeSignature,
                       size_t& outSize,
                       ara::crypto::cryp::CryptoObject::COIdentifier& outCoid)
{
    mDigest.resize(api::utils::AES_BLOCK_SIZE_16);

    auto rc = wc_GmacUpdate(&mGmac,
                           mIV.data(),
                           // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                           static_cast<word32>(mIV.size()),
                           mMsg.data(),
                           // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                           static_cast<word32>(mMsg.size()),
                           mDigest.data(),
                           // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                           static_cast<word32>(mDigest.size()));

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_GmacUpdate", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (!makeSignature)
    {
        return ara::crypto::CryptoErrc::kNoError;
    }
    return createSignature(outSize, outCoid);
}

ara::crypto::CryptoErrc
MacImpl::createSignature(size_t& outSize, ara::crypto::cryp::CryptoObject::COIdentifier& outCoid)
{
    outCoid.mCouid = Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps{};
    outKeyContentProps.mObjectType = ara::crypto::CryptoObjectType::kSignature;
    outKeyContentProps.mObjectSize = mDigest.size();
    outKeyContentProps.mContentAllowedUsage = ara::crypto::kAllowVerification;
    outKeyContentProps.mAlgId = mAlgId;
    outKeyContentProps.mObjectUid = outCoid.mCouid;
    outKeyContentProps.mIsSession = true;
    outKeyContentProps.mIsExportable = true;
    outKeyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    outKeyContentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    const auto id = mKsp.InsertCryptoObject(outKeyContentProps, mDigest.data(), mDigest.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    outCoid.mHandleId = *id;
    outSize = api::utils::AES_BLOCK_SIZE_16;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::hmacSetKey(const int hashAlg)
{
    const auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        LOG_ERROR << "failed to get key:" << key.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, key size cannot be > word32 max
    auto rc = wc_HmacSetKey(&mHmac, hashAlg, key->data(), static_cast<word32>(key->size()));
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HmacSetKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::hmacUpdate(const ara::crypto::ReadOnlyMemRegion in)
{
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
    auto rc = wc_HmacUpdate(&mHmac, in.data(), static_cast<word32>(in.size()));
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HmacUpdate", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MacImpl::hmacUpdate(const std::uint32_t objId)
{
    const auto obj = mKsp.GetCryptoObjectData(objId);
    if (!obj)
    {
        LOG_ERROR << "failed to get key:" << obj.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(obj.Error().Value());
    }
    return hmacUpdate(*obj);
}

ara::crypto::CryptoErrc MacImpl::hmacFinish(bool makeSignature,
                                            size_t& outSize,
                                            ara::crypto::cryp::CryptoObject::COIdentifier& outCoid)
{
    mDigest.resize(ara::crypto::DigestSizeFromAlgId(mAlgId));

    auto rc = wc_HmacFinal(&mHmac, mDigest.data());
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HmacFinal", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (!makeSignature)
    {
        return ara::crypto::CryptoErrc::kNoError;
    }

    return createSignature(outSize, outCoid);
}

ara::core::Result<bool>
MacImpl::Verify(ara::crypto::ReadOnlyMemRegion dataIn,
                std::size_t truncationLength,
                ara::crypto::ReadOnlyMemRegion expectedMAC,
                ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept
{
    // start
    if (iv.has_value())
    {
        const auto err = Start(*iv);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return ara::core::Result<bool>::FromError(err);
        }
    }

    // update
    {
        const auto err = Update(dataIn);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return ara::core::Result<bool>::FromError(err);
        }
    }

    // finish
    {
        size_t outSize{};
        ara::crypto::cryp::CryptoObject::COIdentifier outCoid{};
        const auto err = Finish(false, outSize, outCoid);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return ara::core::Result<bool>::FromError(err);
        }
    }

    if (truncationLength == 0U)
    {
        // no comparison => return false
        return false;
    }

    // compare
    return ara::crypto::BitwiseCompare(expectedMAC, mDigest, truncationLength);
}

ara::core::Result<std::size_t>
MacImpl::Generate(ara::crypto::ReadOnlyMemRegion dataIn,
                  std::size_t truncationLength,
                  ara::crypto::ReadWriteMemRegion out,
                  ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept
{
    // start
    if (iv.has_value())
    {
        const auto err = Start(*iv);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return ara::core::Result<std::size_t>::FromError(err);
        }
    }

    // update
    {
        const auto err = Update(dataIn);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return ara::core::Result<std::size_t>::FromError(err);
        }
    }

    // finish
    {
        size_t outSize{};
        ara::crypto::cryp::CryptoObject::COIdentifier outCoid{};
        const auto err = Finish(false, outSize, outCoid);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return ara::core::Result<std::size_t>::FromError(err);
        }
    }

    if (truncationLength == 0U)
    {
        // no copy => return 0
        return {0U};
    }

    // copy MAC
    return ara::crypto::BitwiseCopy(out, mDigest, truncationLength);
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
