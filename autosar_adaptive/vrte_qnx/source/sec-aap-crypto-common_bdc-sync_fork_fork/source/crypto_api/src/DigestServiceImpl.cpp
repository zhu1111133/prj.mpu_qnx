/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "DigestServiceImpl.hpp"
#include "AlgId.hpp"
#include "CryptoHandlerIf.hpp"
#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
#include "ObjectAllocator.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
DigestServiceImpl::DigestServiceImpl(CryptoPrimitiveId::AlgId iAlgId,
                                     const CryptoHandlerIf& handler) noexcept:
    DigestService(),
    m_handler{handler},
    m_ServiceData{}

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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = core::Result<bool>::FromError(CryptoErrc::kUnexpectedValue);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto algId = m_ServiceData.getAlgId();

    if (

        algId == CtxAlgId::GCM_AES_128 || algId == CtxAlgId::GCM_AES_192 ||
        algId == CtxAlgId::GCM_AES_256 ||

        algId == CtxAlgId::GMAC_AES_128 || algId == CtxAlgId::GMAC_AES_192 ||
        algId == CtxAlgId::GMAC_AES_256 ||

        algId == CtxAlgId::CMAC_AES_128 || algId == CtxAlgId::CMAC_AES_192 ||
        algId == CtxAlgId::CMAC_AES_256 ||

        algId == CtxAlgId::HMAC_SHA_1 || algId == CtxAlgId::HMAC_SHA_256 ||
        algId == CtxAlgId::HMAC_SHA_384 || algId == CtxAlgId::HMAC_SHA_512 ||

        algId == CtxAlgId::SHA_1 || algId == CtxAlgId::SHA_224 || algId == CtxAlgId::SHA_256 ||
        algId == CtxAlgId::SHA_384 || algId == CtxAlgId::SHA_512

    )
    {
        result = m_handler.digestCompare(ipc::ReqID::Compare, expected, offset);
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
    case CtxAlgId::HMAC_SHA_1:
    case CtxAlgId::HMAC_SHA_256:
    case CtxAlgId::HMAC_SHA_384:
    case CtxAlgId::HMAC_SHA_512:
        IsIVNeeded = false;
        break;
    default:
        break;
    }

    // TODO: Initialize required data for DigestService
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto digestSize = DigestSizeFromAlgId(algId);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto ivSize = IvSizeFromAlgId(algId);

    LOG_DEBUG << "digestSize:" << digestSize << ", ivSize:" << ivSize;

    m_ServiceData.setDigestSize(digestSize);
    m_ServiceData.setIvSize(ivSize);
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* DigestServiceImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoService(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void DigestServiceImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoService(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
