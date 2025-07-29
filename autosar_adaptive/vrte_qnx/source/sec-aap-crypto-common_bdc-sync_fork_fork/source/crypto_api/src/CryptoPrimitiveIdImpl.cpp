/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "CryptoPrimitiveIdImpl.hpp"
#include "AlgIdMapping.hpp"
#include "ObjectAllocator.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
CryptoPrimitiveIdImpl::CryptoPrimitiveIdImpl(AlgId id) noexcept: CryptoPrimitiveId(), mId(id)
{
    mName = AlgNameFromId(mId);
}

const ara::core::StringView CryptoPrimitiveIdImpl::GetPrimitiveName() const noexcept
{
    return mName;
}

CryptoPrimitiveId::AlgId CryptoPrimitiveIdImpl::GetPrimitiveId() const noexcept
{
    return mId;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* CryptoPrimitiveIdImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoPrimitiveId(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void CryptoPrimitiveIdImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoPrimitiveId(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
