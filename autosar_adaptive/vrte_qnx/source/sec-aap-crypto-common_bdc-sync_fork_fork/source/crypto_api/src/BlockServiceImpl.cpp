/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "BlockServiceImpl.hpp"
#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
#include "ObjectAllocator.hpp"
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
        IsBytewiseMode = false;
        IsSeekableMode = false;
        IsIVNeeded = true;
        HasPadding = true;
        break;
    default:
        break;
    }
}

core::Result<void> BlockServiceImpl::CheckSeekOffsetBoundary(std::int64_t offset,
                                                             bool fromBegin) const noexcept
{
    if (fromBegin)
    {
        if (offset < 0)
        {
            LOG_ERROR << "kBelowBoundary: incorrect offset value";
            return core::Result<void>::FromError(CryptoErrc::kBelowBoundary);
        }
    }
    else
    {
        if (offset < 0 && std::abs(offset) > CurrentSeekOffset())
        {
            LOG_ERROR << "kBelowBoundary: incorrect offset value";
            return core::Result<void>::FromError(CryptoErrc::kBelowBoundary);
        }

        // check if overflow will happen when current offset will be updated
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] -> The above if statement ensures that offset is < than CurrentSeekOffset in order to prevent data loss - PWI #63944
        if (offset > (std::numeric_limits<int64_t>::max() - CurrentSeekOffset()))
        {
            LOG_ERROR << "kAboveBoundary: incorrect offset value";
            return core::Result<void>::FromError(CryptoErrc::kAboveBoundary);
        }
        //clang format on
    }
    return {};
}


// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* BlockServiceImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoService(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void BlockServiceImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoService(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
