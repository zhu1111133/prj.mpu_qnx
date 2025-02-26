/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYDERIVATIONFUNCTIONCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYDERIVATIONFUNCTIONCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for KeyDerivationFunctionCtx
class KeyDerivationFunctionCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    using CryptoHandlerCommon ::CryptoHandlerCommon;

    /// @brief Sends init data to backend
    /// @param targetAlgId algorithm id
    /// @param targetKeySize target key size
    /// @param targetAllowedUsage target allowed usage flags
    /// @param ctxLabel context label
    core::Result<void> init(CryptoAlgId taregetAlgId,
                            std::size_t targetKeySize,
                            AllowedUsageFlags targetAllowedUsage,
                            ReadOnlyMemRegion ctxLabel) const;

    /// @brief Sends salt to backend
    /// @param salt buffer containing salt data
    core::Result<void> addSalt(ReadOnlyMemRegion salt) const;

    /// @brief Sends secret salt to backend
    /// @param saltGuid id of salt object
    core::Result<void> addSecretSalt(const std::uint32_t saltGuid) const;

    /// @brief Sends number of iterations to backend
    /// @param iterations number of iterations
    core::Result<void> configIterations(std::uint32_t iterations) const;

    /// @brief Sends source key material id to backend
    /// @param keyId source key material id
    core::Result<void> setSourceKeyMaterial(std::uint32_t keyId) const;

    /// @brief Sends data, waits for derivation to be performed and returns derivation results
    /// @param[out] coid derived key id
    /// @param coid crypto object identifier
    /// @param isSession is this a session key
    /// @param isExportable is this key exportable
    core::Result<void>
    derive(CryptoObject::COIdentifier& coid, bool isSession, bool isExportable) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
