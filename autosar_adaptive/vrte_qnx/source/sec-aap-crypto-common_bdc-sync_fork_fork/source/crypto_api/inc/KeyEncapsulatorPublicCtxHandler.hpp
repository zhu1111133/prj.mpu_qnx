/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYENCAPSULATORPUBLICCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYENCAPSULATORPUBLICCTXHANDLER_HPP_

#include "crypto_context.h"
#include "mem_region.h"

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for KeyDerivationFunctionCtx
class KeyEncapsulatorPublicCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    using CryptoHandlerCommon::CryptoHandlerCommon;

    /// @brief Encapsulate Key Encryption Key (KEK).
    /// @param[in] kdfId  a context of a key derivation function
    /// @param[in] kekAlgId  an algorithm ID of the target KEK
    /// @returns buffer with the encapsulated Key Encryption Key (KEK).
    core::Result<core::Vector<core::Byte>> encapsulate(std::uint64_t kdfId,
                                                       CryptoAlgId kekAlgId) const;

    /// @brief Add the content to be encapsulated (payload)
    /// @param[in] keyId  of the keyingData to be added
    /// @returns @c true if successful
    core::Result<void> addKeyingData(const std::uint32_t keyId) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
