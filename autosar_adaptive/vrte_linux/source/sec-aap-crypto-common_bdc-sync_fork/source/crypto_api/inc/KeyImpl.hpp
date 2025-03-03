/*
 * KeyImpl.hpp
 *
 *  Created on: Nov 29, 2019
 *      Author: silvi
 */

#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_KEYIMPL_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_KEYIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "cryobj/private_key.h"
#include "cryobj/public_key.h"
#include "cryobj/symmetric_key.h"

#include "CryptoObjectHandler.hpp"
#include "ObjectHandles.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class KeyImpl : public SymmetricKey, public PrivateKey, public PublicKey
{
public:
    KeyImpl(CryptoPrimitiveId::AlgId iAlgId,
            Usage iUsage,
            CryptoProvider* cryptoProvider,
            core::StringView iName,
            ipc::Connection::Uptr&& conn) noexcept;

    ~KeyImpl() override;

    KeyImpl(const KeyImpl&) = delete;
    KeyImpl& operator=(const KeyImpl&) = delete;

    KeyImpl(KeyImpl&&) = delete;
    KeyImpl& operator=(KeyImpl&&) = delete;

    // INHERITED functions from PublicKey
    bool CheckKey(bool strongCheck = true) const noexcept override;

    core::Result<core::Vector<core::Byte>>
    HashPublicKey(HashFunctionCtx& hashFunc) const noexcept override;

    // INHERITED functions from PrivateKey
    core::Result<PublicKey::Uptrc> GetPublicKey() const noexcept override;

    // INHERITED functions from RestrictedUseObject
    Usage GetAllowedUsage() const noexcept override;

    // INHERITED functions from CryptoObject
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    bool IsSession() const noexcept override;
    bool IsExportable() const noexcept override;
    COIdentifier GetObjectId() const noexcept override;
    COIdentifier HasDependence() const noexcept override;
    std::size_t GetPayloadSize() const noexcept override;
    core::Result<void> Save(IOInterface& container) const noexcept override;

    // INHERITED functions from Serializable
    core::Result<core::Vector<core::Byte>>
    ExportPublicly(FormatId formatId = kFormatDefault) const noexcept override;

    // Own functions
    void setPublicKey(std::unique_ptr<KeyImpl>&& aPubKey);

    void setCOIdentifier(const CryptoObject ::COIdentifier& iValue)
    {
        m_COUid = iValue;
    }
    const CryptoObject ::COIdentifier& getCOIdentifier() const
    {
        return m_COUid;
    }

    void setActualKeySize(const std ::size_t iValue)
    {
        m_ActualKeySize = iValue;
    }

    void setExportable(const bool iValue)
    {
        m_Exportable = iValue;
    }

    void setSession(const bool iValue)
    {
        m_Session = iValue;
    }

private:
    CryptoPrimitiveId::AlgId m_AlgId;
    Usage m_Usage;
    std::unique_ptr<KeyImpl> m_PublicKey{};

    CryptoObject ::COIdentifier m_COUid;
    std ::size_t m_ActualKeySize;
    bool m_Exportable;
    bool m_Session;

    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId;
    CryptoProvider* m_Provider;
    CryptoObjectHandler m_handler;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* LIBS_SRC_CRYPTO_API_INCLUDE_KEYIMPL_HPP_ */
