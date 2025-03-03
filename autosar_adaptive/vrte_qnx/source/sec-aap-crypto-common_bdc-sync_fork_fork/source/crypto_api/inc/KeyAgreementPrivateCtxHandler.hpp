/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYAGREEMENTPRIVATECTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYAGREEMENTPRIVATECTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for KeyAgreementPrivateCtx
class KeyAgreementPrivateCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    using CryptoHandlerCommon::CryptoHandlerCommon;

    /// @brief Send request to the back-end to get the shared secret
    /// @param algId
    /// @param publicKeyId
    /// @param seedAllowedUsage
    /// @param[out] seedId
    core::Result<void> AgreeSeed(CryptoAlgId algId,
                                 std::uint32_t publicKeyId,
                                 AllowedUsageFlags seedAllowedUsage,
                                 std::uint32_t& seedId) const;

    /// @brief Send request to the back-end to produce a common secret
    /// @param targetAlgId
    /// @param kdfAlgId
    /// @param allowedUsage
    /// @param salt
    /// @param otherKeyId
    /// @param kdfId
    /// @param[out] keyId
    /// @param[out] generator
    /// @param[out] version
    core::Result<void> AgreeKeyWithKdf(CryptoAlgId targetAlgId,
                                       CryptoAlgId kdfAlgId,
                                       AllowedUsageFlags allowedUsage,
                                       ReadOnlyMemRegion salt,
                                       std::uint32_t otherKeyId,
                                       std::uint64_t kdfId,
                                       CryptoObject::COIdentifier& coid) const;

    /// @brief Send request to the back-end to produce a common secret
    /// @param targetAlgId
    /// @param allowedUsage
    /// @param salt
    /// @param otherKeyId
    /// @param[out] keyId
    /// @param[out] generator
    /// @param[out] version
    core::Result<void> AgreeKey(CryptoAlgId targetAlgId,
                                AllowedUsageFlags allowedUsage,
                                ReadOnlyMemRegion salt,
                                std::uint32_t otherKeyId,
                                CryptoObject::COIdentifier& coid) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
