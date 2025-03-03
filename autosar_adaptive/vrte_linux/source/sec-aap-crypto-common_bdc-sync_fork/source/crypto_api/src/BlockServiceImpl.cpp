/*
 * BlockServiceImpl.cpp
 *
 *  Created on: Apr 25, 2019
 *      Author: silvi
 */

#include "BlockServiceImpl.hpp"
#include "AlgId.hpp"
#include "crypto_object_uid.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
BlockServiceImpl::BlockServiceImpl(CryptoPrimitiveId::AlgId iAlgId) noexcept:
    BlockService(),
    m_ServiceData()
{
    m_ServiceData.setAlgId(iAlgId);
    init(iAlgId);
}

std::size_t BlockServiceImpl::GetIvSize() const noexcept
{
    return m_ServiceData.getIvSize();
}

std::size_t BlockServiceImpl::GetBlockSize() const noexcept
{
    return m_ServiceData.getBlockSize();
}

bool BlockServiceImpl::IsValidIvSize(std::size_t ivSize) const noexcept
{
    return ivSize == GetIvSize();
}

std::size_t
BlockServiceImpl::GetActualIvBitLength(core::Optional<CryptoObjectUid> ivUid) const noexcept
{
    static_cast<void>(ivUid); // static_cast added to avoid SCA warnings (unused_parameter)

    return m_ServiceData.getActualIvBitLength();
}

bool BlockServiceImpl::IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept
{
    return (m_ServiceData.getMinKeyBitLength() <= keyBitLength) &&
           (keyBitLength <= m_ServiceData.getMaxKeyBitLength());
}

std::size_t BlockServiceImpl::GetMinKeyBitLength() const noexcept
{
    return m_ServiceData.getMinKeyBitLength();
}

std::size_t BlockServiceImpl::GetMaxKeyBitLength() const noexcept
{
    return m_ServiceData.getMaxKeyBitLength();
}

std::size_t BlockServiceImpl::GetActualKeyBitLength() const noexcept
{
    return m_ServiceData.getKeyLength();
}

AllowedUsageFlags BlockServiceImpl::GetAllowedUsage() const noexcept
{
    return m_ServiceData.getAllowedFlags();
}

CryptoObjectUid BlockServiceImpl::GetActualKeyCOUID() const noexcept
{
    return m_ServiceData.getActualKeyCOUID();
}

bool BlockServiceImpl::IsKeyAvailable() const noexcept
{
    return m_ServiceData.isKeyAvailable();
}

void BlockServiceImpl::init(CryptoAlgId algId)
{
    switch (algId)
    {
    case CtxAlgId::CTR_AES_128:
    case CtxAlgId::CTR_AES_192:
    case CtxAlgId::CTR_AES_256:
        m_ServiceData.setBlockSize(api::utils::AES_BLOCK_SIZE_16);
        m_ServiceData.setIvSize(api::utils::AES_BLOCK_SIZE_16);
        IsBytewiseMode = true;
        IsSeekableMode = true;
        IsIVNeeded = true;
        HasPadding = false;
        break;
    case CtxAlgId::CBC_AES_128_PKCS7:
    case CtxAlgId::CBC_AES_192_PKCS7:
    case CtxAlgId::CBC_AES_256_PKCS7:
        m_ServiceData.setBlockSize(api::utils::AES_BLOCK_SIZE_16);
        m_ServiceData.setIvSize(api::utils::AES_BLOCK_SIZE_16);
        IsBytewiseMode = true;
        IsSeekableMode = false;
        IsIVNeeded = true;
        HasPadding = true;
        break;
    default:
        break;
    }
}

} // namespace cryp
} // namespace crypto
} // namespace ara
