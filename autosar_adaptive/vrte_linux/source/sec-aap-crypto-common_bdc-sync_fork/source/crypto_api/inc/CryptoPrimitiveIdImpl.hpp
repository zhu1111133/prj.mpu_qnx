/*
 * CryptoPrimitiveIdImpl.hpp
 *
 *  Created on: Aug 6, 2019
 *      Author: silvi
 */

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPRIMITIVEIDIMPL_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPRIMITIVEIDIMPL_HPP_

#include "cryobj/crypto_primitive_id.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class CryptoPrimitiveIdImpl : public CryptoPrimitiveId
{
public:
    explicit CryptoPrimitiveIdImpl(AlgId id) noexcept;

    const ara::core::StringView GetPrimitiveName() const noexcept override;
    AlgId GetPrimitiveId() const noexcept override;

private:
    AlgId mId;
    core::StringView mName{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPRIMITIVEIDIMPL_HPP_ */
