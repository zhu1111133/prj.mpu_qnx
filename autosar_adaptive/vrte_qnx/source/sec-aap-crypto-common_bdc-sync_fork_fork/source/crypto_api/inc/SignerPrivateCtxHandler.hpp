/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SIGNERPRIVATECTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SIGNERPRIVATECTXHANDLER_HPP_

#include "crypto_context.h"

#include "CryptoHandlerCommon.hpp"
#include "ara/core/result.h"
#include "ara/crypto/cryp/cryobj/crypto_object.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for SignerPrivateCtx
class SignerPrivateCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    using CryptoHandlerCommon:: CryptoHandlerCommon;

    /// @brief Send request to the backend to create signature
    /// @param hashFuncId
    /// @param[out] coid
    /// @param[out] signatureSize
    core::Result<void> SignPreHashedWithHashCtx(std::uint64_t hashFuncId,
                                                CryptoObject::COIdentifier& coid,
                                                std::size_t& signatureSize) const;

    /// @param reqId Send request to the backend to create signature
    /// @param value
    /// @param[out] coid
    /// @param[out] signatureSize
    core::Result<void> SignPreHashedWithHashValue(ReadOnlyMemRegion value,
                                                  CryptoObject::COIdentifier& coid,
                                                  std::size_t& signatureSize) const;

    /// @brief Send request to the back-end to sign the material
    /// @param value
    core::Result<core::Vector<core::Byte>> Sign(ReadOnlyMemRegion value) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
