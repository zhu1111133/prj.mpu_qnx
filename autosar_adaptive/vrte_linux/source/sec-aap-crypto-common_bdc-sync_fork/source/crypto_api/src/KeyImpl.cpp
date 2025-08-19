/*
 * KeyImpl.cpp
 *
 *  Created on: Nov 29, 2019
 *      Author: silvi
 */

#include "KeyImpl.hpp"

#include "IOInterfaceImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcConnectionHelper.hpp"
#include "io_interface.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
KeyImpl::KeyImpl(CryptoPrimitiveId::AlgId iAlgId,
                 Usage iUsage,
                 CryptoProvider* cryptoProvider,
                 core::StringView iName,
                 ipc::Connection::Uptr&& conn) noexcept:
    SymmetricKey(),
    PrivateKey(),
    PublicKey(),
    m_AlgId(iAlgId),
    m_Usage(iUsage),
    m_COUid(),
    m_ActualKeySize(0),
    m_Exportable(false),
    m_Session(false),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_Provider{cryptoProvider},
    m_handler(std::move(conn))
{
    static_cast<void>(iName); // static_cast added to avoid SCA warnings (unused_parameter)
}

KeyImpl::~KeyImpl()
{
    static_cast<void>(m_handler.DecrementRefCount(m_COUid.mHandleId));
}

// INHERITED functions from PublicKey
bool KeyImpl::CheckKey(bool strongCheck) const noexcept
{
    static_cast<void>(strongCheck); // static_cast added to avoid SCA warnings (unused_parameter)
    return true;
}

core::Result<core::Vector<core::Byte>>
KeyImpl::HashPublicKey(HashFunctionCtx& hashFunc) const noexcept
{
    static_cast<void>(hashFunc); // static_cast added to avoid SCA warnings (unused_parameter)
    
    return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrorDomain::Errc::kUnsupported);
}

// INHERITED functions from PrivateKey
core::Result<PublicKey::Uptrc> KeyImpl::GetPublicKey() const noexcept
{
    if (!m_PublicKey)
    {
        CLOG_ERROR("private key doesn't have a associated prublic key");
        return core::Result<PublicKey::Uptrc>::FromError(CryptoErrc::kUnsupported);
    }

    auto conn =
        NewIpcConnection(ipc::CtxID::CryptoObject, m_PublicKey->m_handler.ServiceProvider());
    if (!conn)
    {
        return core::Result<PublicKey::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    auto pubKey =
        std::make_unique<KeyImpl>(m_AlgId, m_Usage, m_Provider, "PublicKey", std::move(conn));

    COIdentifier pubId = m_PublicKey->GetObjectId();

    auto incrementRefRes = m_handler.IncrementRefCount(pubId.mHandleId);
    if (!incrementRefRes.HasValue())
    {
        CLOG_ERROR("IncrementRefCount failed");
        return core::Result<PublicKey::Uptrc>::FromError(incrementRefRes.Error());
    }

    pubKey->setCOIdentifier(pubId);
    pubKey->setActualKeySize(m_PublicKey->GetPayloadSize());
    pubKey->setExportable(m_PublicKey->IsExportable());

    return PublicKey::Uptrc(std::move(pubKey));
}

// INHERITED functions from RestrictedUseObject
RestrictedUseObject::Usage KeyImpl::GetAllowedUsage() const noexcept
{
    return m_Usage;
}

// INHERITED functions from CryptoObject
CryptoPrimitiveId::Uptr KeyImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

bool KeyImpl::IsSession() const noexcept
{
    return m_Session;
}

bool KeyImpl::IsExportable() const noexcept
{
    return m_Exportable;
}

CryptoObject::COIdentifier KeyImpl::GetObjectId() const noexcept
{
    return m_COUid;
}

CryptoObject::COIdentifier KeyImpl::HasDependence() const noexcept
{
    return COIdentifier{CryptoObjectType::kUndefined, CryptoObjectUid{}, 0U};
}

std::size_t KeyImpl::GetPayloadSize() const noexcept
{
    return m_ActualKeySize;
}

core::Result<void> KeyImpl::Save(IOInterface& container) const noexcept
{
    return m_handler.Save(container, m_COUid);
}

core::Result<core::Vector<core::Byte>> KeyImpl::ExportPublicly(FormatId formatId) const noexcept
{
    static_cast<void>(formatId); // static_cast added to avoid SCA warnings (unused_parameter)
    
    return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrorDomain::Errc::kUnsupported);
}

void KeyImpl::setPublicKey(std::unique_ptr<KeyImpl>&& aPubKey)
{
    m_PublicKey.reset(aPubKey.release());
}

} // namespace cryp
} // namespace crypto
} // namespace ara
