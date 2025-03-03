/*
 * ExtensionServiceImplImpl.cpp
 *
 *  Created on: Aug 2, 2019
 *      Author: silvi
 */

#include "ExtensionServiceImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
ExtensionServiceImpl::ExtensionServiceImpl(CryptoPrimitiveId::AlgId iAlgId) noexcept: ExtensionService(), m_ServiceData()
{
    m_ServiceData.setAlgId(iAlgId);
}

bool ExtensionServiceImpl::IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept
{
    return (m_ServiceData.getMinKeyBitLength() <= keyBitLength) &&
           (keyBitLength <= m_ServiceData.getMaxKeyBitLength());
}

std::size_t ExtensionServiceImpl::GetMinKeyBitLength() const noexcept
{
    return m_ServiceData.getMinKeyBitLength();
}

std::size_t ExtensionServiceImpl::GetMaxKeyBitLength() const noexcept
{
    return m_ServiceData.getMaxKeyBitLength();
}

std::size_t ExtensionServiceImpl::GetActualKeyBitLength() const noexcept
{
    return m_ServiceData.getKeyLength();
}
AllowedUsageFlags ExtensionServiceImpl::GetAllowedUsage() const noexcept
{
    return m_ServiceData.getAllowedFlags();
}

CryptoObjectUid ExtensionServiceImpl::GetActualKeyCOUID() const noexcept
{
    return m_ServiceData.getActualKeyCOUID();
}

bool ExtensionServiceImpl::IsKeyAvailable() const noexcept
{
    return m_ServiceData.isKeyAvailable();
}

} // namespace cryp
} // namespace crypto
} // namespace ara
