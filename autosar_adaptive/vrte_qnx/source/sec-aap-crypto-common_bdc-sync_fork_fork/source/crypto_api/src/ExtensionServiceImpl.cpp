/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "ExtensionServiceImpl.hpp"
#include "ObjectAllocator.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
ExtensionServiceImpl::ExtensionServiceImpl(CryptoPrimitiveId::AlgId iAlgId) noexcept:
    ExtensionService(),
    m_ServiceData()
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

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* ExtensionServiceImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoService(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void ExtensionServiceImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoService(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
