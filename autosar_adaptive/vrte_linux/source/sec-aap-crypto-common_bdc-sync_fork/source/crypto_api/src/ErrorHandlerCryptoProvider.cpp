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
template<class T>
inline ara::core::Result<T> ValidateIdentifier(const bool isValid) noexcept
{
    DEF_FUN_LOG
    if (!isValid)
    {
        LOG_ERROR("Unknown identifier: kUnknownIdentifier");
        return ara::core::Result<T>::FromError(CryptoErrc::kUnknownIdentifier);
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
        CLOG_ERROR("object is not exportable");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kIncompatibleObject);
    }
    if (!ctx.IsInitialized())
    {
        CLOG_ERROR("key wrapper ctx is not initialized");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kIncompleteArgState);
    }
    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerCryptoProvider::ValidateExportSecuredObject(const std::size_t payloadSize,
                                                        const bool isValid,
                                                        const bool isInit) noexcept
{
    DEF_FUN_LOG
    if (payloadSize == 0U)
    {
        LOG_ERROR("Empty container: kEmptyContainer");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kEmptyContainer);
    }

    if (!isValid)
    {
        LOG_ERROR("Invalid object: kModifiedResource");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kModifiedResource);
    }

    if (!isInit)
    {
        LOG_ERROR("Object not initialized: kIncompleteArgState");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kIncompleteArgState);
    }
    return {{}};
}

core::Result<core::Optional<core::Vector<core::Byte>>>
ErrorHandlerCryptoProvider::ValidateImportSecuredObject(IOInterface& container,
                                                        ReadOnlyMemRegion serialized,
                                                        SymmetricKeyWrapperCtx& ctx,
                                                        bool isExportable,
                                                        CryptoObjectType expectedObject) noexcept
{
    static_cast<void>(serialized);     // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(isExportable);   // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(expectedObject); // static_cast added to avoid SCA warnings (unused_parameter)

    using RetType = core::Result<core::Optional<core::Vector<core::Byte>>>;
    if (!ctx.IsInitialized())
    {
        CLOG_ERROR("key wrapper ctx not initialized");
        return RetType::FromError(CryptoErrc::kIncompleteArgState);
    }
    if (!container.IsWritable())
    {
        CLOG_ERROR("container not opened writable");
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
        CLOG_ERROR("empty container");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kEmptyContainer);
    }
    if (!container.IsValid())
    {
        CLOG_ERROR("invalid container");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kModifiedResource);
    }
    if (container.GetCryptoObjectType() != CryptoObjectType::kSignature)
    {
        CLOG_ERROR("container has a RestrictedUseObject");
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUnexpectedValue);
    }
    return {{}};
}

core::Result<CryptoObject::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadObject(const IOInterface& container) noexcept
{
    if (container.GetPayloadSize() == 0U)
    {
        CLOG_ERROR("empty container");
        return core::Result<CryptoObject::Uptrc>::FromError(CryptoErrc::kEmptyContainer);
    }
    if (!container.IsValid())
    {
        CLOG_ERROR("invalid container");
        return core::Result<CryptoObject::Uptrc>::FromError(CryptoErrc::kModifiedResource);
    }
    return {{}};
}

core::Result<SymmetricKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadSymmetricKey(const IOInterface& container) noexcept
{
    auto res = ValidateLoadObject(container);
    if (!res)
    {
        return core::Result<SymmetricKey::Uptrc>::FromError(res.Error());
    }
    if (container.GetCryptoObjectType() != CryptoObjectType::kSymmetricKey)
    {
        CLOG_ERROR("incompatible object");
        return core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }
    // TODO: kIncompatibleObject , if the underlying resource belongs to another incompatible
    // CryptoProvider
    return {{}};
}

core::Result<PublicKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadPublicKey(const IOInterface& container) noexcept
{
    auto res = ValidateLoadObject(container);
    if (!res)
    {
        return core::Result<PublicKey::Uptrc>::FromError(res.Error());
    }
    if (container.GetCryptoObjectType() != CryptoObjectType::kPublicKey)
    {
        CLOG_ERROR("incompatible object");
        return core::Result<PublicKey::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }
    // TODO: kIncompatibleObject , if the underlying resource belongs to another incompatible
    // CryptoProvider
    return {{}};
}

core::Result<PrivateKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadPrivateKey(const IOInterface& container) noexcept
{
    auto res = ValidateLoadObject(container);
    if (!res)
    {
        return core::Result<PrivateKey::Uptrc>::FromError(res.Error());
    }
    if (container.GetCryptoObjectType() != CryptoObjectType::kPrivateKey)
    {
        CLOG_ERROR("incompatible object");
        return core::Result<PrivateKey::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }
    // TODO: kIncompatibleObject , if the underlying resource belongs to another incompatible
    // CryptoProvider
    return {{}};
}

core::Result<SecretSeed::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadSecretSeed(const IOInterface& container) noexcept
{
    auto res = ValidateLoadObject(container);
    if (!res)
    {
        return core::Result<SecretSeed::Uptrc>::FromError(res.Error());
    }
    if (container.GetCryptoObjectType() != CryptoObjectType::kSecretSeed)
    {
        CLOG_ERROR("incompatible object");
        return core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kIncompatibleObject);
    }
    // TODO: kIncompatibleObject , if the underlying resource belongs to another incompatible
    // CryptoProvider
    return {{}};
}

core::Result<Signature::Uptrc>
ErrorHandlerCryptoProvider::ValidateCreateHashDigest(const bool isValidAlgId,
                                                     const bool isHashAlgId,
                                                     const bool isValidInputSize,
                                                     const bool isValidConn) noexcept
{
    DEF_FUN_LOG
    if (!isValidAlgId)
    {
        LOG_ERROR("Unknown identifier: kUnkwnownIdentifier");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if (!isHashAlgId)
    {
        LOG_ERROR("Invalid hashAlgId: kInvalidArgument");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
    }
    if (!isValidInputSize)
    {
        LOG_ERROR("Invalid input size: kInvalidInputSize");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if (!isValidConn)
    {
        CLOG_ERROR("Invalid connection: kRuntimeFault");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }
    return {{}};
}

core::Result<Signature::Uptrc>
ErrorHandlerCryptoProvider::ValidateCreateSignature(CryptoAlgId signAlgId,
                                                    ReadOnlyMemRegion value,
                                                    const RestrictedUseObject& key,
                                                    CryptoAlgId hashAlgId,
                                                    const bool isValidConn) noexcept
{
    if (!IsValidAlgId(signAlgId))
    {
        CLOG_ERROR("unknown signAlgId");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if ((hashAlgId != kAlgIdNone) && !IsValidAlgId(hashAlgId))
    {
        CLOG_ERROR("unknown hashAlgId");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    if (!IsValidSignatureAlgId(signAlgId))
    {
        CLOG_ERROR("invalid signAlgId");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
    }
    if ((hashAlgId != kAlgIdNone) && !IsHashingCtxAlgId(hashAlgId))
    {
        CLOG_ERROR("invalid hashAlgId");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kInvalidArgument);
    }
    if (value.size() != SignatureSizeFromAlgId(signAlgId))
    {
        CLOG_ERROR("invalid value size for given signAlgId");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kInvalidInputSize);
    }
    if ((hashAlgId != kAlgIdNone) && !IsSignAlgIdCompatibleWithHashAlgId(signAlgId, hashAlgId))
    {
        CLOG_ERROR("incompatible signAlgId and hashAlgId");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kIncompatibleArguments);
    }
    const auto keyPrimitiveId = key.GetCryptoPrimitiveId();
    if (!IsKeyAlgIdCompatibleWithCtxAlgId(keyPrimitiveId->GetPrimitiveId(), signAlgId))
    {
        CLOG_ERROR("kIncompatibleObject: incompatible key(%lu) and ctx(%lu) alg ids",
                   keyPrimitiveId->GetPrimitiveId(),
                   signAlgId);
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kIncompatibleArguments);
    }
    if (!isValidConn)
    {
        CLOG_ERROR("Invalid connection: kRuntimeFault");
        return core::Result<Signature::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }
    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
