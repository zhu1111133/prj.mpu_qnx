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

ErrorHandlerCryptoProvider::ErrorHandlerCryptoProvider(): ErrorHandlerCommon(0)
{
}

ara::core::Result<ara::core::String>
ErrorHandlerCryptoProvider::ValidateConvertToAlgName(const bool found) noexcept
{
    return {{}};
}

ara::core::Result<SymmetricKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateGenerateSymmetricKey(CryptoAlgId algId) noexcept
{
    return {{}};
}

ara::core::Result<PrivateKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateGeneratePrivateKey(CryptoAlgId algId) noexcept
{
    return {{}};
}

ara::core::Result<SecretSeed::Uptrc>
ErrorHandlerCryptoProvider::ValidateGenerateSeed(CryptoAlgId algId) noexcept
{
    return {{}};
}

ara::core::Result<std::size_t>
ErrorHandlerCryptoProvider::ValidateGetSerializedSize(const bool isValidAlgId) noexcept
{
    return {};
}

core::Result<std::size_t>
ErrorHandlerCryptoProvider::ValidateGetPayloadStorageSize(CryptoObjectType cryptoObjectType,
                                                          CryptoAlgId algId) noexcept
{
    return {};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerCryptoProvider::ValidateExportSecuredObject(const CryptoObject& object,
                                                        SymmetricKeyWrapperCtx& ctx) noexcept
{
    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerCryptoProvider::ValidateExportSecuredObject(const std::size_t payloadSize,
                                                        const bool isValid,
                                                        const bool isInit) noexcept
{
    return {{}};
}

core::Result<core::Optional<core::Vector<core::Byte>>>
ErrorHandlerCryptoProvider::ValidateImportSecuredObject(IOInterface& container,
                                                        SymmetricKeyWrapperCtx& ctx) noexcept
{
    return {{}};
}

core::Result<core::Vector<core::Byte>>
ErrorHandlerCryptoProvider::ValidateExportPublicObject(const IOInterface& container,
                                                       Serializable::FormatId formatId) noexcept
{
    return {{}};
}

core::Result<CryptoObject::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadObject(const IOInterface& container) noexcept
{
    return {{}};
}

core::Result<SymmetricKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadSymmetricKey(const IOInterface& container) noexcept
{
    return {{}};
}

core::Result<PublicKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadPublicKey(const IOInterface& container) noexcept
{
    return {{}};
}

core::Result<PrivateKey::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadPrivateKey(const IOInterface& container) noexcept
{
    return {{}};
}

core::Result<SecretSeed::Uptrc>
ErrorHandlerCryptoProvider::ValidateLoadSecretSeed(const IOInterface& container) noexcept
{
    return {{}};
}

core::Result<Signature::Uptrc> ErrorHandlerCryptoProvider::ValidateCreateHashDigest(
    CryptoAlgId hashAlgId,
    ReadOnlyMemRegion value,
    const core::Result<ipc::Connection::Uptr>& conn) noexcept
{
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
    return {{}};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
