#include "CryptoProviderImpl.hpp"

#include <cstring>

#include "AlgId.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "datastore/DataStore.hpp"
#include "guid.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "util/ksp/CryptoObjectCleanup.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace dummy_cp
{
CryptoProviderImpl::CryptoProviderImpl(keystore::IKeyStorageProvider& ksp):
    CryptoProvider(),
    mKsp{ksp}
{
}

ara::crypto::CryptoErrc CryptoProviderImpl::GenerateSymmetricKey(
    size_t keySize,
    ara::crypto::CryptoAlgId algId,
    ara::crypto::AllowedUsageFlags allowedUsageFlags,
    bool isSession,
    bool isExportable,
    ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    static_cast<void>(isSession);    // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(isExportable); // static_cast added to avoid SCA warnings (unused_parameter)

    // Hardcoding a symmetric key to insert into ksp
    // Key data was taken from cmac_aes_128.json

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
    std::vector<std::uint8_t> keyMaterial =
        api::utils::bytes::fromHex(std::string("2b7e151628aed2a6abf7158809cf4f3c"));

    ara::crypto::Guid genUid{473624536350710007UL, 1393605907785893UL};

    coid.mCouid.mGeneratorUid = genUid;
    coid.mCouid.mVersionStamp = 0UL;
    coid.mCOType = ara::crypto::CryptoObjectType::kSymmetricKey;

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = coid.mCouid;
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = keySize;
    contentProps.mContentAllowedUsage = allowedUsageFlags;
    contentProps.mObjectType = coid.mCOType;
    contentProps.mIsSession = false;
    contentProps.mIsExportable = false;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::DUMMY_CP;

    auto id = mKsp.InsertCryptoObject(contentProps, keyMaterial.data(), keySize);
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    CLOG_INFO("outId=%u", coid.mHandleId);

    return ara::crypto::CryptoErrc::kNoError;
}
ara::crypto::CryptoErrc
CryptoProviderImpl::GeneratePrivateKey(size_t keySize,
                                       ara::crypto::CryptoAlgId iAlgId,
                                       ara::crypto::AllowedUsageFlags iAllowedUsageFlags,
                                       bool isSession,
                                       bool isExportable,
                                       std::uint32_t& outIdPriv,
                                       std::uint32_t& outIdPub,
                                       ara::crypto::Uuid& outGeneratorId,
                                       std::size_t& oKeyActualSz1,
                                       std::size_t& oKeyActualSz2,
                                       std::uint64_t& outVersion) noexcept
{
    static_cast<void>(keySize); // static_cast added to avoid SCA warnings (unused_parameter)

    // Hardcoding a private key to insert into ksp
    // Key data was taken from ed25519_verify.json
    std::vector<std::uint8_t> publicKeyMaterial = api::utils::bytes::fromHex(std::string(
        "3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c"));
    // Hardcoding a private key to insert into ksp
    // Key data was taken from ed25519_sign.json
    std::vector<std::uint8_t> privateKeyMaterial = api::utils::bytes::fromHex(std::string(
        "4ccd089b28ff96da9db6c346ec114e0f5b8a319f35aba624da8cf6ed4fb8a6fb3d4017c3e843895a92b70aa74d"
        "1b7ebc9c982ccf2ec4968cc0cd55f12af4660c"));

    ara::crypto::Guid genUid{473624536350710007UL, 1393605907785893UL};
    oKeyActualSz1 = privateKeyMaterial.size() / 2U;
    oKeyActualSz2 = publicKeyMaterial.size() / 2U;

    {
        keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        contentProps.mObjectUid = {genUid, 0U};
        contentProps.mAlgId = iAlgId;
        contentProps.mObjectSize = oKeyActualSz1;
        contentProps.mContentAllowedUsage = iAllowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.mProvider = ara::crypto::ipc::crypto_providers::DUMMY_CP;

        auto id = mKsp.InsertCryptoObject(contentProps, privateKeyMaterial.data(), oKeyActualSz1);
        if (!id)
        {
            CLOG_ERROR("private key insert failed: %s", id.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        outIdPriv = *id;
    }

    {
        keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        contentProps.mObjectUid = {outGeneratorId, outVersion};
        contentProps.mAlgId = iAlgId;
        contentProps.mObjectSize = oKeyActualSz2;
        contentProps.mContentAllowedUsage = iAllowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.mProvider = ara::crypto::ipc::crypto_providers::DUMMY_CP;

        auto id = mKsp.InsertCryptoObject(contentProps, publicKeyMaterial.data(), oKeyActualSz2);
        if (!id)
        {
            CLOG_ERROR("public key insert failed: %s", id.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        outIdPub = *id;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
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
    static_cast<void>(isSession);
    static_cast<void>(isExportable);
    static_cast<void>(coid);

    return ara::crypto::CryptoErrc::kUnsupported;
}

ara::crypto::CryptoErrc CryptoProviderImpl::GenerateSignature(const std::uint8_t* in,
                                                              const size_t inSize,
                                                              std::uint64_t iSignAlg,
                                                              std::uint32_t& outId) noexcept
{
    static_cast<void>(in);
    static_cast<void>(inSize);
    static_cast<void>(iSignAlg);
    static_cast<void>(outId);

    return ara::crypto::CryptoErrc::kUnsupported;
}

ara::crypto::CryptoErrc
CryptoProviderImpl::CreateHashDigest(const std::uint64_t algId,
                                     ara::crypto::ReadOnlyMemRegion value,
                                     ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    static_cast<void>(algId);
    static_cast<void>(value);
    static_cast<void>(coid);

    return ara::crypto::CryptoErrc::kUnsupported;
}
ara::core::Result<void>
CryptoProviderImpl::AllocVolatileContainer(const std::size_t capacity,
                                           ara::crypto::IOIHandle& handle,
                                           ara::crypto::IOIVersion& version) const noexcept
{
    static_cast<void>(capacity);
    static_cast<void>(handle);
    static_cast<void>(version);

    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}
ara::core::Result<void>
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
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<void> CryptoProviderImpl::ImportSecuredObject(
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
    static_cast<void>(isExportable);
    static_cast<void>(isSession);
    static_cast<void>(contentProps);

    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<void> CryptoProviderImpl::ExportSecuredObjectFromIOI(
    const ara::crypto::IOIHandle ioiHandle,
    const ara::crypto::IOIVersion ioiVersion,
    const std::uint64_t symmetricWrapperCtxId,
    std::uint8_t* out,
    std::size_t& outSize,
    ara::crypto::Serializable::FormatId formatId) const noexcept
{
    static_cast<void>(ioiHandle);
    static_cast<void>(ioiVersion);
    static_cast<void>(symmetricWrapperCtxId);
    static_cast<void>(out);
    static_cast<void>(outSize);
    static_cast<void>(formatId);
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<void> CryptoProviderImpl::ExportSecuredObjectFromCO(
    const ara::crypto::CryptoObjectHandle coHandle,
    const std::uint64_t symmetricWrapperCtxId,
    std::uint8_t* out,
    std::size_t& outSize,
    ara::crypto::Serializable::FormatId formatId) const noexcept
{
    static_cast<void>(coHandle);
    static_cast<void>(symmetricWrapperCtxId);
    static_cast<void>(out);
    static_cast<void>(outSize);
    static_cast<void>(formatId);

    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<void> CryptoProviderImpl::ImportPublicObject(
    keystore::IOInterfaceHandleType& ioi,
    const ara::crypto::CryptoObjectType expectedObject,
    const std::uint8_t* data,
    const std::size_t dataSize,
    bool& isSession,
    bool& isExportable,
    ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept
{
    static_cast<void>(ioi);
    static_cast<void>(expectedObject);
    static_cast<void>(data);
    static_cast<void>(dataSize);
    static_cast<void>(isSession);
    static_cast<void>(isExportable);
    static_cast<void>(contentProps);

    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<void>
CryptoProviderImpl::ExportPublicObject(const keystore::IOInterfaceHandleType& ioiHandle,
                                       const ara::crypto::Serializable::FormatId formatId,
                                       std::uint8_t* out,
                                       std::size_t& outSize) const noexcept
{
    static_cast<void>(ioiHandle);
    static_cast<void>(formatId);
    static_cast<void>(out);
    static_cast<void>(outSize);

    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<void>
CryptoProviderImpl::SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
                               ara::crypto::IOIVersion& ioiVersion,
                               const ara::crypto::CryptoObjectType expectedObject,
                               const std::uint64_t symmetricWrapperCtxId,
                               bool& isExportable,
                               bool& isSession,
                               const std::uint8_t* data,
                               const std::size_t dataSize,
                               ara::crypto::keys::KeySlotContentProps& contentProps,
                               std::uint8_t* out,
                               std::size_t& outSize) const noexcept
{
    static_cast<void>(ioiHandle);
    static_cast<void>(ioiVersion);
    static_cast<void>(expectedObject);
    static_cast<void>(symmetricWrapperCtxId);
    static_cast<void>(isExportable);
    static_cast<void>(isSession);
    static_cast<void>(data);
    static_cast<void>(dataSize);
    static_cast<void>(contentProps);
    static_cast<void>(out);
    static_cast<void>(outSize);

    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

} // namespace dummy_cp
} // namespace providers
} // namespace crypto
} // namespace svc
