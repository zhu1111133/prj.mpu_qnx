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
class KeyEncapsulatorPublicCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    KeyEncapsulatorPublicCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Encapsulate Key Encryption Key (KEK).
    /// @param[in] keySize The size of the key
    /// @param[in] kdfId  a context of a key derivation function
    /// @param[in] kekAlgId  an algorithm ID of the target KEK
    /// @param[in] salt  an optional salt value
    /// @param[in] ctxLabel  an optional application specific "context label"
    /// @returns buffer with the encapsulated Key Encryption Key (KEK).
    core::Result<core::Vector<core::Byte>>
    encapsulate(std::size_t keySize, std::uint64_t kdfId, std::uint64_t kekAlgId) const;

    /// @brief Add the content to be encapsulated (payload)
    /// @param[in] keyId  of the keyingData to be added
    /// @returns @c true if successful
    core::Result<void> addKeyingData(const std::uint32_t keyId) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
