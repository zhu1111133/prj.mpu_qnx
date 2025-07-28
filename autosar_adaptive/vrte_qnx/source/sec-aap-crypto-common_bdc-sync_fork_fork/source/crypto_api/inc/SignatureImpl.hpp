/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_SIGNATUREIMPL_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_SIGNATUREIMPL_HPP_

#include "CryptoObjectHandler.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "cryobj/signature.h"
#include "util/AdaptiveCryptoUtils.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent Signature
class SignatureImpl : public Signature
{
public:
    /// Constructor
    explicit SignatureImpl(CryptoPrimitiveId::AlgId iAlgId,
                           CryptoProvider* cryptoProvider,
                           ipc::Connection::Uptr&& conn,
                           CryptoPrimitiveId::AlgId iHashAlgId = 0UL) noexcept;

    /// Destructor
    ~SignatureImpl() override;

    /// See parent CryptoObject
    SignatureImpl(const SignatureImpl&) = delete;
    /// See parent CryptoObject
    SignatureImpl& operator=(const SignatureImpl&) = delete;
    /// See parent CryptoObject
    SignatureImpl(SignatureImpl&&) = delete;
    /// See parent CryptoObject
    SignatureImpl& operator=(SignatureImpl&&) = delete;

    //----------Inherited member functions
    /// See parent SignatureImpl::GetHashAlgId
    CryptoPrimitiveId::AlgId GetHashAlgId() const noexcept override;
    /// See parent SignatureImpl::GetRequiredHashSize
    std::size_t GetRequiredHashSize() const noexcept override;

    /// See parent Serializable::ExportPublicly
    core::Result<core::Vector<core::Byte>>
    ExportPublicly(FormatId formatId = kFormatDefault) const noexcept override;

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
    /// See parent CryptoObject::Save(IOInterface& container)
    core::Result<void> Save(IOInterface& container) const noexcept override;

    /// Set the ID of hash algorithm used for this signature object production.
    void setHashAlg(const CryptoPrimitiveId ::AlgId iValue)
    {
        m_HashAlgId = iValue;
    }

    /// Set the object's COIdentifier, which includes the object's type and UID.
    void setCryptoObjectId(const CryptoObject ::COIdentifier& iValue)
    {
        m_Coid = iValue;
    }

    /// Set the key size
    void setActualKeySize(const std ::size_t iValue)
    {
        m_ActualKeySize = iValue;
    }

    /// Set the COIdentifier of the CryptoObject that this CryptoObject depends on
    void setDependenceCoid(const CryptoObject ::COIdentifier& iValue)
    {
        m_DependenceCoid = iValue;
    }

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// the hash crypto algorithm identifier
    CryptoPrimitiveId ::AlgId m_HashAlgId{};

    /// object identifier
    CryptoObject::COIdentifier m_Coid{};

    /// the key size
    std::size_t m_ActualKeySize{};

    /// the COIdentifier of the CryptoObject that this CryptoObject depends on
    CryptoObject::COIdentifier m_DependenceCoid{};

    /// CryptoObjectHandler
    CryptoObjectHandler m_handler{nullptr};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* LIBS_SRC_CRYPTO_API_INCLUDE_SIGNATUREIMPL_HPP_ */
