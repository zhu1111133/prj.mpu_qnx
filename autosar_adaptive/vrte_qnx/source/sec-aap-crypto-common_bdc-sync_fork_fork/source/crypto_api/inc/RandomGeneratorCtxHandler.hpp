/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_RANDOMGENERATORCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_RANDOMGENERATORCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

/// @brief ipc handler requests for RandomGeneratorCtx
class RandomGeneratorCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    using CryptoHandlerCommon::CryptoHandlerCommon;

    /// @brief Gets the seed (from OS) and key cipher for rng.
    core::Result<void> rngInit() const;

    /// @brief Should be called when RNG no longer needed in order to securely free rng.
    core::Result<void> rngFree() const;

    /// @brief Set entropy/seed for a random generator
    bool sendReadOnlyMemRegion(ipc::ReqID reqId, ReadOnlyMemRegion buffer) const;

    /// @brief Copies a sz bytes of pseudorandom data to output. Will reseed rng if needed.
    /// @param[in] count.
    core::Result<core::Vector<core::Byte>> rngGenerate(std::uint32_t count,
                                                       CryptoAlgId iAlgId) const;

    /// @brief Gets the seed (from OS) and key cipher for rng.
    bool isGlobalRngInit() const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
