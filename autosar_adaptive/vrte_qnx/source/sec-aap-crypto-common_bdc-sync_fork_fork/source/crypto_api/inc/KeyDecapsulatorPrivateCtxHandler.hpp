/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYDECAPSULATORPRIVATECTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYDECAPSULATORPRIVATECTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for KeyDecapsulatorPrivateCtx
class KeyDecapsulatorPrivateCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor.
    using CryptoHandlerCommon ::CryptoHandlerCommon;

    /// @brief Decapsulates the encapsulated Seed
    /// @param[in] iData The input buffer containing the encapsulated seed
    /// @param[in] outKeyID The output seed ID
    /// @param[in] newOutSize The output buffer new size
    /// @param[in] generator A Guid for the decapsulated seed
    /// @param[in] version A version for the decapsulated seed
    /// @returns @c true if the decapsulation was successful
    core::Result<void> decapsulateSeed(ReadOnlyMemRegion iData,
                                       std::size_t& newOutSize,
                                       CryptoObject ::COIdentifier& coid) const;

    /// @brief Decapsulate Key Encryption Key (KEK).
    /// @param[in] input The input buffer containing the encapsulated seed
    /// @param[in] kdfId A context of a key derivation function, which should be used for the target
    /// KEK production
    /// @param[in] kekAlgId  an algorithm ID of the target KEK
    /// @param[in] salt  an optional salt value (if used, it should be unique for each instance of
    /// the target key)
    /// @param[in] keyId The output keyId
    /// @param[in] keyGeneratorId The output Guid
    /// @param[in] keyVersion The output keyVersion
    /// @param[in] keySize The output key size
    /// @returns @c true if the decapsulation was successful
    core::Result<void> decapsulateKey(ReadOnlyMemRegion input,
                                      std::uint64_t kdfId,
                                      std::uint64_t kekAlgId,
                                      CryptoAlgId keyingDataAlgId,
                                      AllowedUsageFlags allowedUsage,
                                      CryptoObject ::COIdentifier& coid,
                                      std::size_t& keySize) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
