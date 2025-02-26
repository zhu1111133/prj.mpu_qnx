/*
 * SignatureServiceImpl.cpp
 *
 *  Created on: Aug 2, 2019
 *      Author: silvi
 */

#include "SignatureServiceImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
SignatureServiceImpl::SignatureServiceImpl(
    ara::crypto::cryp::CryptoPrimitiveId::AlgId iAlgId) noexcept: SignatureService(), m_ServiceData()
{
    m_ServiceData.setAlgId(iAlgId);
}

bool SignatureServiceImpl::IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept
{
    return (m_ServiceData.getMinKeyBitLength() <= keyBitLength) &&
           (keyBitLength <= m_ServiceData.getMaxKeyBitLength());
}

std::size_t SignatureServiceImpl::GetMinKeyBitLength() const noexcept
{
    return m_ServiceData.getMinKeyBitLength();
}

std::size_t SignatureServiceImpl::GetMaxKeyBitLength() const noexcept
{
    return m_ServiceData.getMaxKeyBitLength();
}

std::size_t SignatureServiceImpl::GetActualKeyBitLength() const noexcept
{
    return m_ServiceData.getKeyLength();
}

AllowedUsageFlags SignatureServiceImpl::GetAllowedUsage() const noexcept
{
    return m_ServiceData.getAllowedFlags();
}

CryptoObjectUid SignatureServiceImpl::GetActualKeyCOUID() const noexcept
{
    return m_ServiceData.getActualKeyCOUID();
}

std::size_t SignatureServiceImpl::GetRequiredHashSize() const noexcept
{
    return m_ServiceData.getRequiredHashSize();
}

CryptoPrimitiveId::AlgId SignatureServiceImpl::GetRequiredHashAlgId() const noexcept
{
    return m_ServiceData.getRequiredHashAlgId();
}
std::size_t SignatureServiceImpl::GetSignatureSize() const noexcept
{
    return m_ServiceData.getSignatureSize();
}

bool SignatureServiceImpl::IsKeyAvailable() const noexcept
{
    return m_ServiceData.isKeyAvailable();
}

} // namespace cryp
} // namespace crypto
} // namespace ara
