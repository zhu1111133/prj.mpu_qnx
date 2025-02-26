/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_PUBLICKEYIMPL_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_PUBLICKEYIMPL_HPP_

#include "CryptoObjectHandler.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "ObjectHandles.hpp"
#include "RestrictedUseObjectImpl.hpp"
#include "cryobj/public_key.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent PublicKey
class PublicKeyImpl : public PublicKey
{
public:
    /// Constructor
    PublicKeyImpl(CryptoPrimitiveId::AlgId iAlgId,
                  Usage iUsage,
                  ipc::Connection::Uptr&& conn) noexcept;

    /// Copy-constructor for creating new object from an existing PublicKeyImpl object.
    PublicKeyImpl(const PublicKeyImpl&) = delete;
    /// Copy-assign another KeyImpl to this instance.
    PublicKeyImpl& operator=(const PublicKeyImpl&) = delete;

    /// Move-constructor to move ownership of the resources from the source object to the
    /// object that is being constructed.
    PublicKeyImpl(PublicKeyImpl&&) = delete;
    /// Move-assign another KeyImpl to this instance.
    PublicKeyImpl& operator=(PublicKeyImpl&&) = delete;

    /// See parent PublicKey::CheckKey
    bool CheckKey(bool strongCheck = true) const noexcept override;

    /// See parent PublicKey::HashPublicKey
    core::Result<core::Vector<core::Byte>>
    HashPublicKey(HashFunctionCtx& hashFunc) const noexcept override;

    /// See parent RestrictedUseObject::GetAllowedUsage
    Usage GetAllowedUsage() const noexcept override;

    /// See parent CryptoObject::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    /// See parent CryptoObject::IsSession
    bool IsSession() const noexcept override;
    /// See parent CryptoObject::IsExportable
    bool IsExportable() const noexcept override;
    /// See parent CryptoObject::GetObjectId
    COIdentifier GetObjectId() const noexcept override;
    /// See parent CryptoObject::HasDependence
    COIdentifier HasDependence() const noexcept override;
    /// See parent CryptoObject::GetPayloadSize
    std::size_t GetPayloadSize() const noexcept override;
    /// See parent CryptoObject::Save
    core::Result<void> Save(IOInterface& container) const noexcept override;
    /// See parent CryptoObject::CryptoObject

    /// See parent Serializable::ExportPublicly
    core::Result<core::Vector<core::Byte>>
    ExportPublicly(FormatId formatId = kFormatDefault) const noexcept override;

    /// Set the crypto object identifier
    void setCOIdentifier(const CryptoObject ::COIdentifier& iValue)
    {
        m_RestrictedUseObject.setCOIdentifier(iValue);
    }

    /// Get the crypto object identifier
    const CryptoObject::COIdentifier& getCOIdentifier() const
    {
        return m_RestrictedUseObject.getCOIdentifier();
    }

    /// Set the key size
    void setActualKeySize(const std::size_t iValue)
    {
        m_RestrictedUseObject.setActualKeySize(iValue);
    }

    /// Set the exportability attribute of the crypto object.
    ///  An exportable object must have an assigned @a COUID (see @c GetObjectId()).
    void setExportable(const bool iValue)
    {
        m_RestrictedUseObject.setExportable(iValue);
    }

    /// Set the "session" (or "temporary") attribute of the object.
    /// A non-session object must have an assigned @a COUID (see @c GetObjectId()).
    /// Set true if the object is temporary (i.e. its life time is limited by the current
    /// session only)
    void setSession(const bool iValue)
    {
        m_RestrictedUseObject.setSession(iValue);
    }

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    // Helper class which inherits RestrictedUseObject
    RestrictedUseObjectImpl m_RestrictedUseObject;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* LIBS_SRC_CRYPTO_API_INCLUDE_PUBLICKEYIMPL_HPP_ */
