/*
 * SignatureImpl.hpp
 *
 *  Created on: Oct 8, 2019
 *      Author: silvi
 */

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
class SignatureImpl : public Signature
{
public:
    explicit SignatureImpl(CryptoPrimitiveId::AlgId iAlgId,
                           CryptoProvider* cryptoProvider,
                           ipc::Connection::Uptr&& conn,
                           CryptoPrimitiveId::AlgId iHashAlgId = 0UL) noexcept;

    ~SignatureImpl() override;

    SignatureImpl(const SignatureImpl&) = delete;
    SignatureImpl& operator=(const SignatureImpl&) = delete;
    SignatureImpl(SignatureImpl&&) = delete;
    SignatureImpl& operator=(SignatureImpl&&) = delete;

    //----------Inherited member functions
    CryptoPrimitiveId::AlgId GetHashAlgId() const noexcept override;
    std::size_t GetRequiredHashSize() const noexcept override;

    core::Result<core::Vector<core::Byte>>
    ExportPublicly(FormatId formatId = kFormatDefault) const noexcept override;

    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    bool IsSession() const noexcept override;
    bool IsExportable() const noexcept override;
    COIdentifier GetObjectId() const noexcept override;
    COIdentifier HasDependence() const noexcept override;
    std::size_t GetPayloadSize() const noexcept override;
    core::Result<void> Save(IOInterface& container) const noexcept override;

    void setHashAlg(const CryptoPrimitiveId ::AlgId iValue)
    {
        m_HashAlgId = iValue;
    }

    void setCryptoObjectId(const CryptoObject ::COIdentifier& iValue)
    {
        m_Coid = iValue;
    }

    void setActualKeySize(const std ::size_t iValue)
    {
        m_ActualKeySize = iValue;
    }

    void setDependenceCoid(const CryptoObject ::COIdentifier& iValue)
    {
        m_DependenceCoid = iValue;
    }

private:
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId;

    CryptoPrimitiveId ::AlgId m_HashAlgId;
    CryptoObject ::COIdentifier m_Coid;
    std ::size_t m_ActualKeySize;
    CryptoObject ::COIdentifier m_DependenceCoid;

    std::unique_ptr<CryptoObjectHandler> m_handler;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* LIBS_SRC_CRYPTO_API_INCLUDE_SIGNATUREIMPL_HPP_ */
