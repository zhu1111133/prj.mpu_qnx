/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_RESTRICTEDUSEOBJECTIMPL_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_RESTRICTEDUSEOBJECTIMPL_HPP_

#include "CryptoObjectHandler.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "ObjectHandles.hpp"
#include "cryobj/restricted_use_object.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent RestrictedUseObject
class RestrictedUseObjectImpl : public RestrictedUseObject
{
public:
    /// Constructor
    RestrictedUseObjectImpl(CryptoPrimitiveId::AlgId iAlgId,
                   Usage iUsage,
                   ipc::Connection::Uptr&& conn) noexcept;

    /// Destructor
    ~RestrictedUseObjectImpl() override;

    /// Copy-constructor for creating new object from an existing RestrictedUseObjectImpl object.
    RestrictedUseObjectImpl(const RestrictedUseObjectImpl&) = delete;
    /// Copy-assign another KeyImpl to this instance.
    RestrictedUseObjectImpl& operator=(const RestrictedUseObjectImpl&) = delete;

    /// Move-constructor to move ownership of the resources from the source object to the
    /// object that is being constructed.
    RestrictedUseObjectImpl(RestrictedUseObjectImpl&&) = delete;
    /// Move-assign another KeyImpl to this instance.
    RestrictedUseObjectImpl& operator=(RestrictedUseObjectImpl&&) = delete;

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

    /// Set the crypto object identifier
    void setCOIdentifier(const CryptoObject ::COIdentifier& iValue)
    {
        m_COUid = iValue;
    }

    /// Get the crypto object identifier
    const CryptoObject ::COIdentifier& getCOIdentifier() const
    {
        return m_COUid;
    }

    /// Set the key size
    void setActualKeySize(const std ::size_t iValue)
    {
        m_ActualKeySize = iValue;
    }

    /// Set the exportability attribute of the crypto object.
    ///  An exportable object must have an assigned @a COUID (see @c GetObjectId()).
    void setExportable(const bool iValue)
    {
        m_Exportable = iValue;
    }

    /// Set the "session" (or "temporary") attribute of the object.
    /// A non-session object must have an assigned @a COUID (see @c GetObjectId()).
    /// Set true if the object is temporary (i.e. its life time is limited by the current
    /// session only)
    void setSession(const bool iValue)
    {
        m_Session = iValue;
    }

    /// handler of CryptoObject
    CryptoObjectHandler m_handler{nullptr};

private:

    /// key usage flags
    Usage m_Usage{};

    /// the object's COIdentifier, which includes the object's type and UID.
    /// An object should not have a @a COUID if it is session and non-exportable simultaneously
    CryptoObject::COIdentifier m_COUid{};

    /// the key size
    std ::size_t m_ActualKeySize{};

    /// the exportability attribute for the target key
    bool m_Exportable{};

    /// the "session" (or "temporary") attribute for the target key
    bool m_Session{};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* LIBS_SRC_CRYPTO_API_INCLUDE_RESTRICTEDUSEOBJECTIMPL_HPP_ */
