/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPRIMITIVEIDIMPL_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPRIMITIVEIDIMPL_HPP_

#include "cryobj/crypto_primitive_id.h"

namespace ara
{
namespace crypto
{
namespace cryp
{

/// See parent CryptoPrimitiveId
class CryptoPrimitiveIdImpl : public CryptoPrimitiveId
{
public:
    /// default ctor
    CryptoPrimitiveIdImpl() = default;

    /// Constructor
    explicit CryptoPrimitiveIdImpl(AlgId id) noexcept;

    /// See parent CryptoPrimitiveId::GetPrimitiveName()
    const ara::core::StringView GetPrimitiveName() const noexcept override;
    /// See parent CryptoPrimitiveId::GetPrimitiveId()
    AlgId GetPrimitiveId() const noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// the binary Crypto Primitive ID
    AlgId mId{};

    /// an unified name of the crypto primitive
    core::StringView mName{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOPRIMITIVEIDIMPL_HPP_ */
