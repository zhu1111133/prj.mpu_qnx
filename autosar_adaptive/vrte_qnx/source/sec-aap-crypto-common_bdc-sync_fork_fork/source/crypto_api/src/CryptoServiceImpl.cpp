/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "CryptoServiceImpl.hpp"
#include "ObjectAllocator.hpp"
namespace ara
{
namespace crypto
{
namespace cryp
{
CryptoServiceImpl::CryptoServiceImpl(ara::crypto::cryp::CryptoPrimitiveId::AlgId iAlgId):
    CryptoService(),
    m_ServiceData()
{
    m_ServiceData.setAlgId(iAlgId);
}

std::size_t CryptoServiceImpl::GetMaxInputSize(bool suppressPadding) const noexcept
{
    static_cast<void>(
        suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter_virtual)
    return m_ServiceData.getMaxInputSize();
}

std::size_t CryptoServiceImpl::GetMaxOutputSize(bool suppressPadding) const noexcept
{
    static_cast<void>(
        suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter_virtual)
    return m_ServiceData.getMaxOutputSize();
}

std::size_t CryptoServiceImpl::GetBlockSize() const noexcept
{
    return m_ServiceData.getBlockSize();
}

bool CryptoServiceImpl::IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept
{
    return (m_ServiceData.getMinKeyBitLength() <= keyBitLength) &&
           (keyBitLength <= m_ServiceData.getMaxKeyBitLength());
}

std::size_t CryptoServiceImpl::GetMinKeyBitLength() const noexcept
{
    return m_ServiceData.getMinKeyBitLength();
}

std::size_t CryptoServiceImpl::GetMaxKeyBitLength() const noexcept
{
    return m_ServiceData.getMaxKeyBitLength();
}

std::size_t CryptoServiceImpl::GetActualKeyBitLength() const noexcept
{
    return m_ServiceData.getKeyLength();
}

AllowedUsageFlags CryptoServiceImpl::GetAllowedUsage() const noexcept
{
    return m_ServiceData.getAllowedFlags();
}

CryptoObjectUid CryptoServiceImpl::GetActualKeyCOUID() const noexcept
{
    return m_ServiceData.getActualKeyCOUID();
}

bool CryptoServiceImpl::IsKeyAvailable() const noexcept
{
    return m_ServiceData.isKeyAvailable();
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* CryptoServiceImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoService(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void CryptoServiceImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoService(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
