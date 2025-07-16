/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICKEYWRAPPERCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICKEYWRAPPERCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for SymmetricKeyWrapperCtx
class SymmetricKeyWrapperCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Inherited Constructors
    using CryptoHandlerCommon::CryptoHandlerCommon;

    /// @brief Send request to the back-end to wrap the key material
    /// @param[in] keyId
    /// @returns Wrapped key/seed material
    ara::core::Result<core::Vector<core::Byte>> Wrap(const std::uint32_t keyId) const;

    /// @brief Send request to the back-end to unwrap the seed
    /// @param[in] reqID Req id to the back-end
    /// @param[in] data seed material to be unwrapped
    /// @param[in] algId Algorithm id used
    /// @param[in] allowedUsageFlags Allowed usage
    /// @param[out] seedCoid COIdentifier of the seed
    /// @param[out] seedSize Unwrapped material size
    ara::core::Result<void> UnwrapSeed(const ReadOnlyMemRegion data,
                                       const std::uint64_t algId,
                                       const std::uint32_t allowedUsageFlags,
                                       CryptoObject::COIdentifier& seedCoid,
                                       std::size_t& seedSize) const;

    /// @brief Send request to the back-end to unwrap the key material
    /// @param[in] data Key material to be unwrapped
    /// @param[in] algId Algorithm id used
    /// @param[in] allowedUsageFlags Allowed usage
    /// @param[out] keyCoid COIdentifier of the key
    /// @param[out] keySize Unwrapped material size
    /// @param[out] pubKeyId handle ID of the public key(if found)
    /// @param[out] pubKeySize size of the public key
    ara::core::Result<void> UnwrapKey(const ReadOnlyMemRegion data,
                                      const std::uint64_t algId,
                                      const std::uint32_t allowedUsageFlags,
                                      CryptoObject::COIdentifier& keyCoid,
                                      std::size_t& keySize) const;

private:
    /// @brief Send request to the back-end to unwrap the key material
    /// @param[in] reqID Req id to the back-end
    /// @param[in] data Key material to be unwrapped
    /// @param[in] algId Algorithm id used
    /// @param[in] allowedUsageFlags Allowed usage
    /// @param[out] keyCoid COIdentifier of the key
    /// @param[out] keySize Unwrapped material size
    /// @param[out] pubKeyId handle ID of the public key(if found)
    /// @param[out] pubKeySize size of the public key
    ara::core::Result<void> unwrap(const ipc::ReqID reqID,
                                   const ReadOnlyMemRegion data,
                                   const std::uint64_t algId,
                                   const std::uint32_t allowedUsageFlags,
                                   CryptoObject::COIdentifier& keyCoid,
                                   std::size_t& keySize) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
