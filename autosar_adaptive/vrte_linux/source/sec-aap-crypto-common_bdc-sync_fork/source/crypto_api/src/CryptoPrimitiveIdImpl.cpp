/*
 * CryptoPrimitiveIdImpl.cpp
 *
 *  Created on: Aug 6, 2019
 *      Author: silvi
 */

#include "CryptoPrimitiveIdImpl.hpp"

#include "AlgIdMapping.hpp"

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

} // namespace cryp
} // namespace crypto
} // namespace ara
