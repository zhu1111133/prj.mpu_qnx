#include "CryptoProviderImpl.hpp"
#include "Globals.hpp"
#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
using namespace ara::core;
using namespace ara::crypto;

CryptoProviderImpl::CryptoProviderImpl(ksp::IKeyStorageProvider& ksp): CryptoProvider(), mKsp{ksp}
{
}

CryptoProviderImpl::~CryptoProviderImpl()
{
}

CryptoErrc CryptoProviderImpl::GenerateSymmetricKey(
    size_t keySize,
    ara::crypto::CryptoAlgId algId,
    ara::crypto::AllowedUsageFlags allowedUsageFlags,
    bool isSession,
    bool isExportable,
    ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    if ((algId != ara::crypto::KeyAlgId::kAes128) && (algId != ara::crypto::KeyAlgId::kAes192) &&
        (algId != ara::crypto::KeyAlgId::kAes256))
    {
        return ara::crypto::CryptoErrc::kUnsupported;
    }

    // Hardcoding a symmetric key to insert into ksp
    // Key data was taken from cmac_aes_128.json
    std::vector<std::uint8_t> keyMaterial =
        api::utils::bytes::fromHex(std::string("2b7e151628aed2a6abf7158809cf4f3c"));

    coid.mCouid.mGeneratorUid = providers::plugin_brnd::Globals::Get().GeneratorUID();
    coid.mCouid.mVersionStamp = providers::plugin_brnd::Globals::Get().NextVersion();
    coid.mCOType = ara::crypto::CryptoObjectType::kSymmetricKey;

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = coid.mCouid;
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = keySize;
    contentProps.mContentAllowedUsage = allowedUsageFlags;
    contentProps.mObjectType = coid.mCOType;
    contentProps.mIsSession = isSession;
    contentProps.mIsExportable = isExportable;
    contentProps.ContainerProps.TargetProvider =
        providers::plugin_brnd::Globals::Get().GetMyProviderId();

    auto id = mKsp.InsertCryptoObject(contentProps, keyMaterial.data(), keySize);
    if (!id)
    {
        LOG_INFO << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    LOG_INFO << "outId:" << coid.mHandleId;

    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc
CryptoProviderImpl::GeneratePrivateKey(const size_t keySize,
                                       const ara::crypto::CryptoAlgId algId,
                                       const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                                       const bool isSession,
                                       const bool isExportable,
                                       std::uint32_t& privKeyId,
                                       std::uint32_t& pubKeyId,
                                       ara::crypto::CryptoObjectUid& couid,
                                       std::size_t& privKeySize,
                                       std::size_t& pubKeySize) noexcept
{
    static_cast<void>(keySize);
    static_cast<void>(algId);
    static_cast<void>(allowedUsageFlags);
    static_cast<void>(isSession);
    static_cast<void>(isExportable);
    static_cast<void>(privKeyId);
    static_cast<void>(pubKeyId);
    static_cast<void>(couid);
    static_cast<void>(privKeySize);
    static_cast<void>(pubKeySize);
    LOG_INFO << "CryptoProviderImpl::GeneratePrivateKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc
CryptoProviderImpl::GenerateSeed(size_t iSize,
                                 ara::crypto::CryptoAlgId iAlgId,
                                 ara::crypto::AllowedUsageFlags iAllowedUsageFlags,
                                 bool isSession,
                                 bool isExportable,
                                 ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    static_cast<void>(iSize);
    static_cast<void>(iAlgId);
    static_cast<void>(iAllowedUsageFlags);
    static_cast<void>(isSession);
    static_cast<void>(isExportable);
    static_cast<void>(coid);
    LOG_INFO << "CryptoProviderImpl::GenerateSymmetricKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc CryptoProviderImpl::GenerateSignature(const ara::crypto::ReadOnlyMemRegion in,
                                                 std::uint64_t iSignAlg,
                                                 std::uint32_t& outId) noexcept
{
    static_cast<void>(in);
    static_cast<void>(iSignAlg);
    static_cast<void>(outId);
    LOG_INFO << "CryptoProviderImpl::GenerateSignature reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc CryptoProviderImpl::CreateHashDigest(const std::uint64_t algId,
                                                ReadOnlyMemRegion value,
                                                cryp::CryptoObject::COIdentifier& coid) noexcept
{
    static_cast<void>(algId);
    static_cast<void>(value);
    static_cast<void>(coid);
    LOG_INFO << "CryptoProviderImpl::CreateHashDigest reached.";
    return CryptoErrc::kUnsupported;
}

Result<void> CryptoProviderImpl::AllocVolatileContainer(const std::size_t capacity,
                                                        IOIHandle& handle,
                                                        IOIVersion& version) const noexcept
{
    static_cast<void>(capacity);
    static_cast<void>(handle);
    static_cast<void>(version);
    LOG_INFO << "CryptoProviderImpl::AllocVolatileContainer reached.";
    return Result<void>::FromError(CryptoErrc::kUnsupported);
}

Result<void>
CryptoProviderImpl::LoadObject(const ara::crypto::IOIHandle ioiHandle,
                               const ara::crypto::IOIVersion ioiVersion,
                               const ara::crypto::IOIInstanceHandle coHandle,
                               const ara::crypto::CryptoObjectType expectedType,
                               bool& isSession,
                               bool& isExportable,
                               ara::crypto::keys::KeySlotContentProps& contentProps,
                               ara::crypto::IOIInstanceHandle& instanceHandle,
                               ara::crypto::keys::KeySlotContentProps& pubKeyContentProps,
                               bool& hasPublicKey,
                               ara::crypto::IOIInstanceHandle& pubKeyInstanceHandle) const noexcept
{
    static_cast<void>(ioiHandle);
    static_cast<void>(ioiVersion);
    static_cast<void>(coHandle);
    static_cast<void>(expectedType);
    static_cast<void>(isSession);
    static_cast<void>(isExportable);
    static_cast<void>(contentProps);
    static_cast<void>(instanceHandle);
    static_cast<void>(pubKeyContentProps);
    static_cast<void>(hasPublicKey);
    static_cast<void>(pubKeyInstanceHandle);
    LOG_INFO << "CryptoProviderImpl::LoadObject reached.";
    return Result<void>::FromError(CryptoErrc::kUnsupported);
}

Result<void> CryptoProviderImpl::ImportSecuredObject(
    ara::crypto::IOIHandle& ioiHandle,
    ara::crypto::IOIVersion& ioiVersion,
    const ara::crypto::CryptoObjectType expectedObject,
    const std::uint64_t symmetricWrapperCtxId,
    ara::crypto::ReadOnlyMemRegion data,
    bool& isExportable,
    bool& isSession,
    ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept
{
    static_cast<void>(ioiHandle);
    static_cast<void>(ioiVersion);
    static_cast<void>(expectedObject);
    static_cast<void>(symmetricWrapperCtxId);
    static_cast<void>(data);
    static_cast<void>(isSession);
    static_cast<void>(isExportable);
    static_cast<void>(contentProps);
    LOG_INFO << "CryptoProviderImpl::ImportSecuredObject reached.";
    return Result<void>::FromError(CryptoErrc::kUnsupported);
}

Result<void>
CryptoProviderImpl::ExportSecuredObjectFromIOI(const IOIHandle ioiHandle,
                                               const IOIVersion ioiVersion,
                                               const std::uint64_t symmetricWrapperCtxId,
                                               std::uint8_t* out,
                                               std::size_t& outSize,
                                               Serializable::FormatId formatId) const noexcept
{
    static_cast<void>(ioiHandle);
    static_cast<void>(ioiVersion);
    static_cast<void>(symmetricWrapperCtxId);
    static_cast<void>(out);
    static_cast<void>(outSize);
    static_cast<void>(formatId);
    return Result<void>::FromError(CryptoErrc::kUnsupported);
}

Result<void>
CryptoProviderImpl::ExportSecuredObjectFromCO(const CryptoObjectHandle coHandle,
                                              const std::uint64_t symmetricWrapperCtxId,
                                              std::uint8_t* out,
                                              std::size_t& outSize,
                                              Serializable::FormatId formatId) const noexcept
{
    static_cast<void>(coHandle);
    static_cast<void>(symmetricWrapperCtxId);
    static_cast<void>(out);
    static_cast<void>(outSize);
    static_cast<void>(formatId);
    LOG_INFO << "CryptoProviderImpl::ExportSecuredObjectFromCO reached.";
    return Result<void>::FromError(CryptoErrc::kUnsupported);
}

Result<void> CryptoProviderImpl::ImportPublicObject(
    ksp::IOInterfaceHandleType& ioi,
    const ara::crypto::CryptoObjectType expectedObject,
    const ara::crypto::ReadOnlyMemRegion data,
    bool& isSession,
    bool& isExportable,
    ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept
{
    static_cast<void>(ioi);
    static_cast<void>(expectedObject);
    static_cast<void>(data);
    static_cast<void>(isSession);
    static_cast<void>(isExportable);
    static_cast<void>(contentProps);
    LOG_INFO << "CryptoProviderImpl::ImportPublicObject reached.";
    return Result<void>::FromError(CryptoErrc::kUnsupported);
}

Result<void> CryptoProviderImpl::ExportPublicObject(const ksp::IOInterfaceHandleType& ioiHandle,
                                                    const Serializable::FormatId formatId,
                                                    std::uint8_t* out,
                                                    std::size_t& outSize) const noexcept
{
    static_cast<void>(ioiHandle);
    static_cast<void>(formatId);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "CryptoProviderImpl::ExportPublicObject reached.";
    return Result<void>::FromError(CryptoErrc::kUnsupported);
}

Result<void> CryptoProviderImpl::SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
                                            ara::crypto::IOIVersion& ioiVersion,
                                            const std::uint64_t symmetricWrapperCtxId,
                                            bool& isExportable,
                                            bool& isSession,
                                            const ara::crypto::ReadOnlyMemRegion data,
                                            ara::crypto::keys::KeySlotContentProps& contentProps,
                                            std::uint8_t* out,
                                            std::size_t& outSize) const noexcept
{
    static_cast<void>(ioiHandle);
    static_cast<void>(ioiVersion);
    static_cast<void>(symmetricWrapperCtxId);
    static_cast<void>(isSession);
    static_cast<void>(isExportable);
    static_cast<void>(data);
    static_cast<void>(contentProps);
    static_cast<void>(out);
    static_cast<void>(outSize);
    LOG_INFO << "CryptoProviderImpl::SHELoadKey reached.";
    return Result<void>::FromError(CryptoErrc::kUnsupported);
}

Result<bool> CryptoProviderImpl::IsDefaultRngSupported() const noexcept
{
    LOG_INFO << "CryptoProviderImpl::IsDefaultRngSupported reached.";
    return true;
}

ara::core::Result<std::size_t>
CryptoProviderImpl::GetProviderId(ara::crypto::ReadOnlyMemRegion in,
                                  ara::crypto::ReadWriteMemRegion out) const noexcept
{
    static_cast<void>(in);
    static_cast<void>(out);

    return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<std::size_t>
CryptoProviderImpl::ExportPublicly(std::uint32_t objId,
                                   ara::crypto::Serializable::FormatId formatId,
                                   ara::crypto::ReadWriteMemRegion out) const noexcept
{
    static_cast<void>(objId);
    static_cast<void>(formatId);
    static_cast<void>(out);
    return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
