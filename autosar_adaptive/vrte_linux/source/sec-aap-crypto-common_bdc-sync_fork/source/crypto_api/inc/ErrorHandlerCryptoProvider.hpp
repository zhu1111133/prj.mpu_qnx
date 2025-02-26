#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERCRYPTOPROVIDER
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERCRYPTOPROVIDER

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "ErrorHandlerCommon.hpp"
#include "ara/core/optional.h"
#include "ara/core/string.h"
#include "ara/core/utility.h"
#include "ara/crypto/cryp/cryobj/private_key.h"
#include "ara/crypto/cryp/cryobj/secret_seed.h"
#include "ara/crypto/cryp/cryobj/symmetric_key.h"
#include "ara/crypto/cryp/symmetric_key_wrapper_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class ErrorHandlerCryptoProvider : public ErrorHandlerCommon
{
public:
    /// @brief Constructor.
    ErrorHandlerCryptoProvider();

    /// @brief Validates CryptoProviderImpl::ConvertToAlgName
    /// @error CryptoErrorDomain::Errc::kUnknownIdentifier
    static ara::core::Result<ara::core::String> ValidateConvertToAlgName(const bool found) noexcept;

    /// @brief Validates CryptoProviderImpl::GenerateSymmetricKey
    /// @error CryptoErrorDomain::Errc::kUnknownIdentifier
    ara::core::Result<SymmetricKey::Uptrc> static ValidateGenerateSymmetricKey(
        CryptoAlgId algId) noexcept;

    /// @brief Validates CryptoProviderImpl::GeneratePrivateKey
    /// @error CryptoErrorDomain::Errc::kUnknownIdentifier
    ara::core::Result<PrivateKey::Uptrc> static ValidateGeneratePrivateKey(
        CryptoAlgId algId) noexcept;

    /// @brief Validates CryptoProviderImpl::GenerateSeed
    /// @error CryptoErrorDomain::Errc::kUnknownIdentifier
    static ara::core::Result<SecretSeed::Uptrc> ValidateGenerateSeed(CryptoAlgId algId) noexcept;

    /// @brief Validates CryptoProviderImpl::GetSerializedSize
    /// @error CryptoErrorDomain::Errc::kUnknownIdentifier
    ara::core::Result<std::size_t> static ValidateGetSerializedSize(
        const bool isValidAlgId) noexcept;

    /// @brief Validates CryptoProviderImpl::GetPayloadStorageSize
    /// @error CryptoErrorDomain::Errc::kUnknownIdentifier
    /// @error CryptoErrorDomain::Errc::kIncompatibleArguments
    static core::Result<std::size_t>
    ValidateGetPayloadStorageSize(CryptoObjectType cryptoObjectType, CryptoAlgId algId) noexcept;

    /// @brief Validates CryptoProviderImpl::ExportSecuredObject
    /// @error CryptoErrorDomain::Errc::kIncompatibleObject
    /// @error CryptoErrorDomain::Errc::kIncompleteArgState
    core::Result<core::Vector<core::Byte>> static ValidateExportSecuredObject(
        const CryptoObject& object,
        SymmetricKeyWrapperCtx& ctx) noexcept;

    /// @brief Validates CryptoProviderImpl::ExportSecuredObject
    /// @error CryptoErrorDomain::Errc::kEmptyContainer
    /// @error CryptoErrorDomain::Errc::kModifiedResource
    /// @error CryptoErrorDomain::Errc::kIncompleteArgState
    core::Result<core::Vector<core::Byte>> static ValidateExportSecuredObject(
        const std::size_t payloadSize,
        const bool isValid,
        const bool isInit) noexcept;

    /// @brief Validates CryptoProviderImpl::ImportSecuredObject
    /// @error CryptoErrorDomain::Errc::kInsufficientCapacity
    /// @error CryptoErrorDomain::Errc::kUnreservedResource
    /// @error CryptoErrorDomain::Errc::kModifiedResource
    /// @error CryptoErrorDomain::Errc::kIncompleteArgState
    core::Result<core::Optional<core::Vector<core::Byte>>> static ValidateImportSecuredObject(
        IOInterface& container,
        ReadOnlyMemRegion serialized,
        SymmetricKeyWrapperCtx& ctx,
        bool isExportable,
        CryptoObjectType expectedObject) noexcept;

    /// @brief Validates CryptoProviderImpl::ExportPublicObject
    /// @error CryptoErrorDomain::Errc::kEmptyContainer
    /// @error CryptoErrorDomain::Errc::kModifiedResource
    core::Result<core::Vector<core::Byte>> static ValidateExportPublicObject(
        const IOInterface& container,
        Serializable::FormatId formatId) noexcept;

    /// @brief Validates CryptoProviderImpl::LoadObject
    /// @error CryptoErrorDomain::Errc::kEmptyContainer
    core::Result<CryptoObject::Uptrc> static ValidateLoadObject(
        const IOInterface& container) noexcept;

    /// @brief Validates CryptoProviderImpl::LoadSymmetricKey
    /// @error CryptoErrorDomain::Errc::kEmptyContainer
    core::Result<SymmetricKey::Uptrc> static ValidateLoadSymmetricKey(
        const IOInterface& container) noexcept;

    /// @brief Validates CryptoProviderImpl::LoadPublicKey
    /// @error CryptoErrorDomain::Errc::kEmptyContainer
    core::Result<PublicKey::Uptrc> static ValidateLoadPublicKey(
        const IOInterface& container) noexcept;

    /// @brief Validates CryptoProviderImpl::LoadPrivateKey
    /// @error CryptoErrorDomain::Errc::kEmptyContainer
    core::Result<PrivateKey::Uptrc> static ValidateLoadPrivateKey(
        const IOInterface& container) noexcept;

    /// @brief Validates CryptoProviderImpl::LoadSecretSeed
    /// @error CryptoErrorDomain::Errc::kEmptyContainer
    /// @error CryptoErrorDomain::Errc::kModifiedResource
    core::Result<SecretSeed::Uptrc> static ValidateLoadSecretSeed(
        const IOInterface& container) noexcept;

    /// @brief Validates the context creation methods
    /// @error CryptoErrorDomain::Errc::kUnknownIdentifier
    /// @error CryptoErrorDomain::Errc::kInvalidArgument
    /// @error CryptoErrorDomain::Errc::kInvalidInputSize
    template<class T>
    static core::Result<T> ValidateCreateCtx(const bool isValidAlgId,
                                             const bool isValidCtxId,
                                             const bool isValidConn) noexcept;

    /// @brief Validates CryptoProviderImpl::CreateHashDigest
    /// @error CryptoErrorDomain::Errc::kUnknownIdentifier
    /// @error CryptoErrorDomain::Errc::kInvalidArgument
    /// @error CryptoErrorDomain::Errc::kInvalidInputSize
    /// @error CryptoErrorDomain::Errc::kRuntimeFault
    static core::Result<Signature::Uptrc> ValidateCreateHashDigest(const bool isValidAlgId,
                                                                   const bool isHashAlgId,
                                                                   const bool isValidInputSize,
                                                                   const bool isValidConn) noexcept;
    /// @brief Validates CryptoProviderImpl::CreateSignature
    /// @error CryptoErrorDomain::Errc::kUnknownIdentifier
    /// @error CryptoErrorDomain::Errc::kInvalidArgument
    /// @error CryptoErrorDomain::Errc::kInvalidInputSize
    /// @error CryptoErrorDomain::Errc::kIncompatibleArguments
    /// @error CryptoErrorDomain::Errc::kRuntimeFault
    static core::Result<Signature::Uptrc> ValidateCreateSignature(CryptoAlgId signAlgId,
                                                                  ReadOnlyMemRegion value,
                                                                  const RestrictedUseObject& key,
                                                                  CryptoAlgId hashAlgId,
                                                                  const bool isValidConn) noexcept;
};

/// @brif template to validate the context creation
template<class T>
core::Result<T> ErrorHandlerCryptoProvider::ValidateCreateCtx(const bool isValidAlgId,
                                                              const bool isValidCtxId,
                                                              const bool isValidConn) noexcept
{
    DEF_FUN_LOG
    if (!isValidAlgId)
    {
        LOG_ERROR("Invalid algId: kUnknownIdentifier");
        return core::Result<T>::FromError(CryptoErrorDomain::Errc::kUnknownIdentifier);
    }
    if (!isValidCtxId)
    {
        LOG_ERROR("Invalid ctxId: kInvalidArgument");
        return core::Result<T>::FromError(CryptoErrorDomain::Errc::kInvalidArgument);
    }
    if (!isValidConn)
    {
        LOG_ERROR("Invalid connection: kRuntimeFault");
        return core::Result<T>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    return {T{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ERRORHANDLERCRYPTOPROVIDER
