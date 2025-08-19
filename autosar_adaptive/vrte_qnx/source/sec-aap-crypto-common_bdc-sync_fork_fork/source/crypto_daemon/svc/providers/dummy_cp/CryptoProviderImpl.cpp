/// @copyright  2017-2023 Robert DENSO Corporation. All rights reserved.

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
CryptoProviderImpl::CryptoProviderImpl(ksp::IKeyStorageProvider& ksp): CryptoProvider(), mKsp{ksp}
{
}
// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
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

    // clang-format off
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
    // clang-format on
    const std::vector<std::uint8_t> keyMaterial{
        api::utils::bytes::fromHex(std::string("2b7e151628aed2a6abf7158809cf4f3c"))};

    ara::crypto::Guid genUid{473624536350710007UL, 1393605907785893UL};

    coid.mCouid.mGeneratorUid = genUid;
    coid.mCouid.mVersionStamp = 0UL;
    coid.mCOType = ara::crypto::CryptoObjectType::kSymmetricKey;

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = coid.mCouid;
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = keySize;
    contentProps.mContentAllowedUsage = allowedUsageFlags;
    contentProps.mObjectType = coid.mCOType;
    contentProps.mIsSession = false;
    contentProps.mIsExportable = false;
    contentProps.ContainerProps.TargetProvider = ara::crypto::ipc::crypto_providers::DUMMY_CP;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto id = mKsp.InsertCryptoObject(contentProps, keyMaterial.data(), keyMaterial.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    LOG_INFO << "outId:" << coid.mHandleId;

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(3, 10, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc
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
    static_cast<void>(keySize); // static_cast added to avoid SCA warnings (unused_parameter)

    // Hardcoding a private key to insert into ksp
    // Key data was taken from ed25519_verify.json
    std::vector<std::uint8_t> publicKeyMaterial{api::utils::bytes::fromHex(
        std::string("3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c"))};
    // Hardcoding a private key to insert into ksp
    // Key data was taken from ed25519_sign.json
    std::vector<std::uint8_t> privateKeyMaterial{api::utils::bytes::fromHex(std::string(
        "4ccd089b28ff96da9db6c346ec114e0f5b8a319f35aba624da8cf6ed4fb8a6fb3d4017c3e843895a92b70aa74d"
        "1b7ebc9c982ccf2ec4968cc0cd55f12af4660c"))};

    couid = {ara::crypto::Uuid{473624536350710007UL, 1393605907785893UL}, 1U};

    privKeySize = privateKeyMaterial.size() / 2U;
    pubKeySize = publicKeyMaterial.size() / 2U;

    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
        contentProps.mObjectUid = couid;
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = privKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.ContainerProps.TargetProvider = ara::crypto::ipc::crypto_providers::DUMMY_CP;

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto id = mKsp.InsertCryptoObject(contentProps, privateKeyMaterial.data(), privKeySize);
        if (!id)
        {
            LOG_ERROR << "private key insert failed:" << id.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        privKeyId = *id;
    }

    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
        contentProps.mObjectUid = couid;
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = pubKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.ContainerProps.TargetProvider = ara::crypto::ipc::crypto_providers::DUMMY_CP;

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto id = mKsp.InsertCryptoObject(contentProps, publicKeyMaterial.data(), pubKeySize);
        if (!id)
        {
            LOG_ERROR << "public key insert failed:" << id.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        pubKeyId = *id;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(3, 6, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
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

ara::crypto::CryptoErrc
CryptoProviderImpl::GenerateSignature(const ara::crypto::ReadOnlyMemRegion in,
                                      std::uint64_t iSignAlg,
                                      std::uint32_t& outId) noexcept
{
    static_cast<void>(in);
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

// clang-format off
// RULECHECKER_comment(3, 11, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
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

// clang-format off
// RULECHECKER_comment(2, 9, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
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

// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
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

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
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

// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::core::Result<void> CryptoProviderImpl::ImportPublicObject(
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

    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

// clang-format off
// RULECHECKER_comment(3, 4, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::core::Result<void>
CryptoProviderImpl::ExportPublicObject(const ksp::IOInterfaceHandleType& ioiHandle,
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

// clang-format off
// RULECHECKER_comment(3, 9, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::core::Result<void>
CryptoProviderImpl::SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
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
    static_cast<void>(isExportable);
    static_cast<void>(isSession);
    static_cast<void>(data);
    static_cast<void>(contentProps);
    static_cast<void>(out);
    static_cast<void>(outSize);

    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<bool> CryptoProviderImpl::IsDefaultRngSupported() const noexcept
{
    return false;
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
} // namespace dummy_cp
} // namespace providers
} // namespace crypto
} // namespace svc
