/*
 * DigestServiceImpl.cpp
 *
 *  Created on: Jul 24, 2019
 *      Author: silvi
 */

#include "DigestServiceImpl.hpp"
#include "CryptoHandlerIf.hpp"
#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
DigestServiceImpl::DigestServiceImpl(CryptoPrimitiveId::AlgId iAlgId) noexcept:
    DigestService(),
    m_ServiceData()
{
    m_ServiceData.setAlgId(iAlgId);
    init(iAlgId);
}

std::size_t DigestServiceImpl::GetDigestSize() const noexcept
{
    return m_ServiceData.getDigestSize();
}

core::Result<bool> DigestServiceImpl::Compare(ReadOnlyMemRegion expected,
                                              std::size_t offset) const noexcept
{
    static_cast<void>(offset); // static_cast added to avoid SCA warnings (unused_parameter)

    if (!m_handler)
    {
        CLOG_ERROR("m_handler is not valid");
        return core::Result<bool>::FromError(CryptoErrc::kResourceFault);
    }

    ipc::ReqID aReq{ipc::ReqID::INVALID_REQ_ID};
    auto result = m_handler->digestCompare(aReq, expected);

    switch (m_ServiceData.getAlgId())
    {
    case CtxAlgId::GMAC_AES_128:
    case CtxAlgId::GMAC_AES_192:
    case CtxAlgId::GMAC_AES_256:
    {
        result = m_handler->digestCompare(ipc::ReqID::GmacCompare, expected);
        break;
    }
    case CtxAlgId::CMAC_AES_128:
    case CtxAlgId::CMAC_AES_192:
    case CtxAlgId::CMAC_AES_256:
    {
        result = m_handler->digestCompare(ipc::ReqID::CmacCompare, expected);
        break;
    }
    case CtxAlgId::GCM_AES_128:
    case CtxAlgId::GCM_AES_192:
    case CtxAlgId::GCM_AES_256:
    {
        result = m_handler->digestCompare(ipc::ReqID::Compare, expected);
        break;
    }
    case CtxAlgId::SHA_1:
    case CtxAlgId::SHA_224:
    case CtxAlgId::SHA_256:
    case CtxAlgId::SHA_384:
    case CtxAlgId::SHA_512:
    {
        result = m_handler->digestCompare(ipc::ReqID::HashCompare, expected);
        break;
    }
    default:
    {
        CLOG_ERROR("Unknown m_AlgId value = %lu", m_ServiceData.getAlgId());
        result = core::Result<bool>::FromError(CryptoErrc::kUnexpectedValue);
        break;
    }
    }
    return result;
}

bool DigestServiceImpl::IsStarted() const noexcept
{
    return m_ServiceData.isStarted();
}

bool DigestServiceImpl::IsFinished() const noexcept
{
    return m_ServiceData.isFinished();
}

std::size_t DigestServiceImpl::GetIvSize() const noexcept
{
    return m_ServiceData.getIvSize();
}

std::size_t DigestServiceImpl::GetBlockSize() const noexcept
{
    return m_ServiceData.getBlockSize();
}

bool DigestServiceImpl::IsValidIvSize(std::size_t ivSize) const noexcept
{
    return (m_ServiceData.getIvSize() == ivSize);
}

std::size_t
DigestServiceImpl::GetActualIvBitLength(core::Optional<CryptoObjectUid> ivUid) const noexcept
{
    static_cast<void>(ivUid); // static_cast added to avoid SCA warnings (unused_parameter)

    return m_ServiceData.getActualIvBitLength();
}

bool DigestServiceImpl::IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept
{
    return (m_ServiceData.getMinKeyBitLength() <= keyBitLength) &&
           (keyBitLength <= m_ServiceData.getMaxKeyBitLength());
}

std::size_t DigestServiceImpl::GetMinKeyBitLength() const noexcept
{
    return m_ServiceData.getMinKeyBitLength();
}

std::size_t DigestServiceImpl::GetMaxKeyBitLength() const noexcept
{
    return m_ServiceData.getMaxKeyBitLength();
}

std::size_t DigestServiceImpl::GetActualKeyBitLength() const noexcept
{
    return m_ServiceData.getKeyLength();
}

AllowedUsageFlags DigestServiceImpl::GetAllowedUsage() const noexcept
{
    return m_ServiceData.getAllowedFlags();
}

CryptoObjectUid DigestServiceImpl::GetActualKeyCOUID() const noexcept
{
    return m_ServiceData.getActualKeyCOUID();
}

bool DigestServiceImpl::IsKeyAvailable() const noexcept
{
    return m_ServiceData.isKeyAvailable();
}

void DigestServiceImpl::SetHandler(const std::shared_ptr<CryptoHandlerIf>& handler)
{
    m_handler = handler;
}

void DigestServiceImpl::init(CryptoAlgId algId)
{
    switch (algId)
    {
    case CtxAlgId::GMAC_AES_128:
    case CtxAlgId::GMAC_AES_192:
    case CtxAlgId::GMAC_AES_256:
        IsIVNeeded = true;
        break;
    case CtxAlgId::CMAC_AES_128:
    case CtxAlgId::CMAC_AES_192:
    case CtxAlgId::CMAC_AES_256:
        IsIVNeeded = false;
        break;
    default:
        break;
    }

    // TODO: Initialize required data for DigestService
    const auto digestSize = DigestSizeFromAlgId(algId);
    const auto ivSize = IvSizeFromAlgId(algId);

    CLOG_INFO("digestSize= %lu", digestSize);
    CLOG_INFO("ivSize= %lu", ivSize);
    m_ServiceData.setDigestSize(digestSize);
    m_ServiceData.setIvSize(ivSize);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
