/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ErrorHandlerCryptoProvider.hpp"

#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "ara/core/optional.h"
#include "ara/core/utility.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "cryobj/private_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace
{
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] -> False positive - ValidateIdentifier is used only here - PWI #63937
template<class T> inline core::Result<T> ValidateIdentifier(const bool isValid) noexcept
{
    if (!isValid)
    {
        LOG_ERROR << "Unknown identifier: kUnknownIdentifier";
        return core::Result<T>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    return {T{}};
}

} // namespace

ErrorHandlerCryptoProvider::ErrorHandlerCryptoProvider(): ErrorHandlerCommon(0)
{
}

ara::core::Result<ara::core::String>
ErrorHandlerCryptoProvider::ValidateConvertToAlgName(const bool found) noexcept
{
    return ValidateIdentifier<ara::core::String>(found);
}

ara::core::Result<SymmetricKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateGenerateSymmetricKey(CryptoAlgId algId) noexcept
{
    if (!IsValidAlgId(algId))
    {
        return ara::core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if (!IsSymmetricKeyAlgId(algId))
    {
        return ara::core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
    }
    return {{}};
}

ara::core::Result<PrivateKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateGeneratePrivateKey(CryptoAlgId algId) noexcept
{
    if (!IsValidAlgId(algId))
    {
        return ara::core::Result<PrivateKey::Uptrc>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if (!IsPrivateKeyAlgId(algId))
    {
        return ara::core::Result<PrivateKey::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
    }
    return {{}};
}

ara::core::Result<SecretSeed::Uptrc>
ErrorHandlerCryptoProvider::ValidateGenerateSeed(CryptoAlgId algId) noexcept
{
    if (!IsValidAlgId(algId))
    {
        return ara::core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if (!IsValidKeyAlgId(algId))
    {
        return ara::core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
    }
    return {{}};
}

ara::core::Result<std::size_t>
ErrorHandlerCryptoProvider::ValidateGetSerializedSize(const bool isValidAlgId) noexcept
{
    return ValidateIdentifier<std::size_t>(isValidAlgId);
}

core::Result<std::size_t>
ErrorHandlerCryptoProvider::ValidateGetPayloadStorageSize(CryptoObjectType cryptoObjectType,
                                                          CryptoAlgId algId) noexcept
{
    if (!IsValidAlgId(algId) || (algId == kAlgIdUndefined))
    {
        return core::Result<std::size_t>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if (CryptoObjectTypeFromKeyAlgId(algId) != cryptoObjectType)
    {
        return core::Result<std::size_t>::FromError(CryptoErrc::kIncompatibleArguments);
    }
    return 0;
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerCryptoProvider::ValidateExportSecuredObject(const CryptoObject& object,
                                                        SymmetricKeyWrapperCtx& ctx) noexcept
{
    if (!object.IsExportable())
    {
        LOG_ERROR << "object is not exportable";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kIncompatibleObject);
    }
    if (!ctx.IsInitialized())
    {
        LOG_ERROR << "key wrapper ctx is not initialized";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kIncompleteArgState);
    }
    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerCryptoProvider::ValidateExportSecuredObject(const std::size_t payloadSize,
                                                        const bool isValid,
                                                        const bool isInit) noexcept
{
    if (payloadSize == 0U)
    {
        LOG_ERROR << "Empty container: kEmptyContainer";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kEmptyContainer);
    }

    if (!isValid)
    {
        LOG_ERROR << "Invalid object: kModifiedResource";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kModifiedResource);
    }

    if (!isInit)
    {
        LOG_ERROR << "Object not initialized: kIncompleteArgState";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kIncompleteArgState);
    }
    return {{}};
}

core::Result<core::Optional<core::Vector<core::Byte>>>
ErrorHandlerCryptoProvider::ValidateImportSecuredObject(IOInterface& container,
                                                        SymmetricKeyWrapperCtx& ctx) noexcept
{
    using RetType = core::Result<core::Optional<core::Vector<core::Byte>>>;
    if (!ctx.IsInitialized())
    {
        LOG_ERROR << "key wrapper ctx not initialized";
        return RetType::FromError(CryptoErrc::kIncompleteArgState);
    }
    if (!container.IsWritable())
    {
        LOG_ERROR << "container not opened writable";
        return RetType::FromError(CryptoErrc::kUnreservedResource);
    }
    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerCryptoProvider::ValidateExportPublicObject(const IOInterface& container,
                                                       Serializable::FormatId formatId) noexcept
{
    static_cast<void>(formatId); // static_cast added to avoid SCA warnings (unused_parameter)

    if (container.GetPayloadSize() == 0U)
    {
        LOG_ERROR << "empty container";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kEmptyContainer);
    }
    if (!container.IsValid())
    {
        LOG_ERROR << "invalid container";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kModifiedResource);
    }
    if (container.GetCryptoObjectType() != CryptoObjectType::kSignature)
    {
        LOG_ERROR << "container has a RestrictedUseObject";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUnexpectedValue);
    }
    return {{}};
}

core::Result<CryptoObject::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadObject(const IOInterface& container) noexcept
{
    if (container.GetPayloadSize() == 0U)
    {
        LOG_ERROR << "empty container";
        return core::Result<CryptoObject::Uptrc>::FromError(CryptoErrc::kEmptyContainer);
    }
    if (!container.IsValid())
    {
        LOG_ERROR << "invalid container";
        return core::Result<CryptoObject::Uptrc>::FromError(CryptoErrc::kModifiedResource);
    }
    return {{}};
}

core::Result<SymmetricKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadSymmetricKey(const IOInterface& container) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = ValidateLoadObject(container);
    if (!res)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(res.Error());
    }
    if (container.GetCryptoObjectType() != CryptoObjectType::kSymmetricKey)
    {
        LOG_ERROR << "incompatible object";
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }
    // TODO: kIncompatibleObject , if the underlying resource belongs to another incompatible
    // CryptoProvider
    return {{}};
}

core::Result<PublicKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadPublicKey(const IOInterface& container) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = ValidateLoadObject(container);
    if (!res)
    {
        return core::Result<PublicKey::Uptrc>::FromError(res.Error());
    }
    if (container.GetCryptoObjectType() != CryptoObjectType::kPublicKey)
    {
        LOG_ERROR << "incompatible object";
        return core::Result<PublicKey::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }
    // TODO: kIncompatibleObject , if the underlying resource belongs to another incompatible
    // CryptoProvider
    return {{}};
}

core::Result<PrivateKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadPrivateKey(const IOInterface& container) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = ValidateLoadObject(container);
    if (!res)
    {
        return core::Result<PrivateKey::Uptrc>::FromError(res.Error());
    }
    if (container.GetCryptoObjectType() != CryptoObjectType::kPrivateKey)
    {
        LOG_ERROR << "incompatible object";
        return core::Result<PrivateKey::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }
    // TODO: kIncompatibleObject , if the underlying resource belongs to another incompatible
    // CryptoProvider
    return {{}};
}

core::Result<SecretSeed::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadSecretSeed(const IOInterface& container) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = ValidateLoadObject(container);
    if (!res)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(res.Error());
    }
    if (container.GetCryptoObjectType() != CryptoObjectType::kSecretSeed)
    {
        LOG_ERROR << "incompatible object";
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }
    // TODO: kIncompatibleObject , if the underlying resource belongs to another incompatible
    // CryptoProvider
    return {{}};
}

core::Result<Signature::Uptrc> ErrorHandlerCryptoProvider::ValidateCreateHashDigest(
    CryptoAlgId hashAlgId,
    ReadOnlyMemRegion value,
    const core::Result<ipc::Connection::Uptr>& conn) noexcept
{
    if (!IsValidAlgId(hashAlgId))
    {
        LOG_ERROR << "Unknown identifier: kUnkwnownIdentifier";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if (!IsHashingCtxAlgId(hashAlgId))
    {
        LOG_ERROR << "Invalid hashAlgId: kInvalidArgument";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
    }
    if (!(value.size() == DigestSizeFromAlgId(hashAlgId)))
    {
        LOG_ERROR << "Invalid input size: kInvalidInputSize";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if (!conn)
    {
        LOG_ERROR << "Invalid connection:" << conn.Error().Message();
        return core::Result<Signature::Uptrc>::FromError(conn.Error());
    }
    return {{}};
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "the method has similar signature as CryptoProvider::CreateSignature, cannot reduce the number any further", true)
// clang-format on
core::Result<Signature::Uptrc> ErrorHandlerCryptoProvider::ValidateCreateSignature(
    CryptoAlgId signAlgId,
    ReadOnlyMemRegion value,
    const RestrictedUseObject& key,
    CryptoAlgId hashAlgId,
    const core::Result<ipc::Connection::Uptr>& conn) noexcept
{
    if (!IsValidAlgId(signAlgId))
    {
        LOG_ERROR << "unknown signAlgId";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if ((hashAlgId != kAlgIdNone) && !IsValidAlgId(hashAlgId))
    {
        LOG_ERROR << "unknown hashAlgId";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if (!IsValidSignatureAlgId(signAlgId))
    {
        LOG_ERROR << "invalid signAlgId";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
    }
    if ((hashAlgId != kAlgIdNone) && !IsHashingCtxAlgId(hashAlgId))
    {
        LOG_ERROR << "invalid hashAlgId";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
    }
    if (value.size() != SignatureSizeFromAlgId(signAlgId))
    {
        LOG_ERROR << "invalid value size for given signAlgId";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if ((hashAlgId != kAlgIdNone) && !IsSignAlgIdCompatibleWithHashAlgId(signAlgId, hashAlgId))
    {
        LOG_ERROR << "incompatible signAlgId and hashAlgId";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kIncompatibleArguments);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto keyPrimitiveId = key.GetCryptoPrimitiveId();
    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), signAlgId))
    {
        LOG_ERROR << "kIncompatibleObject: incompatible key(" << keyPrimitiveId->GetPrimitiveId()
                  << ") and ctx(" << signAlgId << ") alg ids";
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kIncompatibleArguments);
    }
    if (!conn)
    {
        LOG_ERROR << "Invalid connection:" << conn.Error().Message();
        return core::Result<Signature::Uptrc>::FromError(conn.Error());
    }
    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
