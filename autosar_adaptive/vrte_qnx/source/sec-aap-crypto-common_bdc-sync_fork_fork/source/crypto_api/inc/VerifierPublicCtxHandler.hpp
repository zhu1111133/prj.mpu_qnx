/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_VERIFIERPUBLICCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_VERIFIERPUBLICCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"
#include "ara/core/result.h"
#include "crypto_context.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for VerifierPublicCtx
class VerifierPublicCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    using CryptoHandlerCommon::CryptoHandlerCommon;

    /// @brief Send request to the back-end to verify the material
    /// @param value
    /// @param signature
    /// @param context
    core::Result<bool>
    Verify(ReadOnlyMemRegion value, ReadOnlyMemRegion signature, ReadOnlyMemRegion context) const;

    /// @brief Send request to the back-end to verify the material
    /// @param hashCtxId
    /// @param signatureId
    /// @param context
    core::Result<bool> VerifyPreHashedWithHashCtxAndSigObj(std::uint64_t hashCtxId,
                                                           std::uint32_t signatureId,
                                                           ReadOnlyMemRegion context) const;

    /// @brief Send request to the back-end to verify the material
    /// @param hashAlgId
    /// @param hashValue
    /// @param signatureId
    /// @param context
    core::Result<bool> VerifyPreHashedWithHashValAndSigObj(CryptoAlgId hashAlgId,
                                                           ReadOnlyMemRegion hashValue,
                                                           std::uint32_t signatureId) const;

    /// @brief Send request to the back-end to verify the material
    /// @param hashCtxId
    /// @param signature
    /// @param context
    core::Result<bool> VerifyPreHashedWithHashCtxAndSigVal(std::uint64_t hashCtxId,
                                                           ReadOnlyMemRegion signature,
                                                           ReadOnlyMemRegion context) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
