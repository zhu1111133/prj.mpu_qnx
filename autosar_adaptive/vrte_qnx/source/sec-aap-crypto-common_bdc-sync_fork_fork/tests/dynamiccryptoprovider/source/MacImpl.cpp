#include "MacImpl.hpp"
#include "Globals.hpp"

#include "CryptoLog.hpp"

#include "SafeMemFunctions.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
using namespace ara::crypto;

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

CryptoErrc MacImpl::SetKey(const std::uint32_t id, const ara::crypto::CryptoTransform transform)
{
    static_cast<void>(transform);

    LOG_INFO << "MacImpl::SetKey reached.";
    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, id);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << id << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    mKeyId = id;

    if (mAlgId != CtxAlgId::CMAC_AES_128)
    {
        return CryptoErrc::kUnsupported;
    }

    auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        LOG_INFO << "failed to get key:" << key.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    // Call actuall implementation to initialize CMAC operation
    // key->data(), static_cast<word32>(key->size())

    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc MacImpl::Start(const ara::crypto::ReadOnlyMemRegion in)
{
    static_cast<void>(in);
    LOG_INFO << "MacImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc MacImpl::Start(const std::uint32_t objId)
{
    static_cast<void>(objId);
    LOG_INFO << "MacImpl::Start reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc MacImpl::Update(const ara::crypto::ReadOnlyMemRegion in)
{
    LOG_INFO << "MacImpl::Update reached.";
    if (mAlgId != CtxAlgId::CMAC_AES_128)
    {
        return CryptoErrc::kUnsupported;
    }

    mMsg.assign(in.cbegin(), in.cend());

    // Call actual implementation to run update on current CMAC state:
    // mMsg.data(), static_cast<word32>(mMsg.size())

    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc MacImpl::Update(const std::uint32_t objId)
{
    LOG_INFO << "MacImpl::Update reached.";
    if (mAlgId != CtxAlgId::CMAC_AES_128)
    {
        return CryptoErrc::kUnsupported;
    }

    auto obj = mKsp.GetCryptoObjectData(objId);
    if (!obj)
    {
        LOG_INFO << "failed to get key" << obj.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(obj.Error().Value());
    }

    // mMsg.assign(in, in + inSize);

    // Call actual implementation to run update on current CMAC state:
    // mMsg.data(), static_cast<word32>(mMsg.size())

    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc MacImpl::Finish(bool makeSignature,
                           size_t& outSize,
                           ara::crypto::cryp::CryptoObject::COIdentifier& outCoid)
{
    LOG_INFO << "MacImpl::Finish reached.";
    if (mAlgId != CtxAlgId::CMAC_AES_128)
    {
        return CryptoErrc::kUnsupported;
    }

    // std::uint32_t digestSize = static_cast<std::uint32_t>(mDigest.size());

    // Call actual implementation to run finalize on the current CMAC state:
    // CmacFinal(&mCmac, mDigest.data(), &digestSize);

    if (makeSignature)
    {
        return createSignature(outSize, outCoid);
    }

    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc MacImpl::GetDigest(std::uint8_t* out, size_t& outSize)
{
    LOG_INFO << "MacImpl::GetDigest reached.";
    const ara::core::Span<uint8_t> buf{out, outSize};
    auto copyRes = ara::crypto::util::safemem::Copy(buf, mDigest, mDigest.size());
    if (!copyRes)
    {
        LOG_INFO << "failed to copy";
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }
    outSize = mDigest.size();
    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc
MacImpl::Compare(const ara::crypto::ReadOnlyMemRegion in, const size_t offset, bool& result)
{
    LOG_INFO << "MacImpl::Compare reached.";
    result = api::utils::bytes::eq(in.data(), in.size(), mDigest.data(), mDigest.size() - offset);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
MacImpl::createSignature(size_t& outSize, ara::crypto::cryp::CryptoObject::COIdentifier& outCoid)
{
    outCoid.mCouid.mGeneratorUid = Globals::Get().GeneratorUID();
    outCoid.mCouid.mVersionStamp = Globals::Get().NextVersion();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps;
    outKeyContentProps.mObjectType = ara::crypto::CryptoObjectType::kSignature;
    outKeyContentProps.mObjectSize = mDigest.size();
    outKeyContentProps.mContentAllowedUsage = ara::crypto::kAllowVerification;
    outKeyContentProps.mAlgId = mAlgId;
    outKeyContentProps.mObjectUid = outCoid.mCouid;
    outKeyContentProps.mIsSession = true;
    outKeyContentProps.mIsExportable = true;
    outKeyContentProps.ContainerProps.DeploymentType = ksp::KeyDeploymentType::RT_HARDWARE;
    outKeyContentProps.ContainerProps.TargetProvider =
        providers::plugin_brnd::Globals::Get().GetMyProviderId();
    ;

    auto id = mKsp.InsertCryptoObject(outKeyContentProps, mDigest.data(), mDigest.size());
    if (!id)
    {
        LOG_INFO << "insert failed: " << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    outCoid.mHandleId = *id;
    outSize = api::utils::AES_BLOCK_SIZE_16;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::core::Result<bool>
MacImpl::Verify(ara::crypto::ReadOnlyMemRegion dataIn,
                std::size_t truncationLength,
                ara::crypto::ReadOnlyMemRegion expectedMAC,
                ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept
{
    (void)dataIn;
    (void)truncationLength;
    (void)expectedMAC;
    (void)iv;
    return {};
}

ara::core::Result<std::size_t>
MacImpl::Generate(ara::crypto::ReadOnlyMemRegion dataIn,
                  std::size_t truncationLength,
                  ara::crypto::ReadWriteMemRegion out,
                  ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv) noexcept
{
    (void)dataIn;
    (void)truncationLength;
    (void)out;
    (void)iv;
    return {};
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
