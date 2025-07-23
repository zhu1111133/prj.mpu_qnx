/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "CryptoPrimitiveIdImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

CryptoPrimitiveIdImpl::CryptoPrimitiveIdImpl(AlgId id) noexcept: CryptoPrimitiveId(), mId(id)
{
}

const ara::core::StringView CryptoPrimitiveIdImpl::GetPrimitiveName() const noexcept
{
    return mName;
}

CryptoPrimitiveId::AlgId CryptoPrimitiveIdImpl::GetPrimitiveId() const noexcept
{
    return mId;
}

void* CryptoPrimitiveIdImpl::operator new(std::size_t count) noexcept
{
    return malloc(count);
}

void CryptoPrimitiveIdImpl::operator delete(void* ptr) noexcept
{
    free(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
