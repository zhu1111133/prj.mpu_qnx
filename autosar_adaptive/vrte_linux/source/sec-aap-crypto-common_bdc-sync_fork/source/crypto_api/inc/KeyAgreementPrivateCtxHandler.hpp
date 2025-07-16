#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYAGREEMENTPRIVATECTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYAGREEMENTPRIVATECTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class KeyAgreementPrivateCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    KeyAgreementPrivateCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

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
    /// @param algId
    /// @param targetAlgId
    /// @param kdfAlgId
    /// @param allowedUsage
    /// @param salt
    /// @param otherKeyId
    /// @param kdfId
    /// @param[out] keyId
    /// @param[out] generator
    /// @param[out] version
    core::Result<void> AgreeKeyWithKdf(std::uint64_t algId,
                                       std::uint64_t targetAlgId,
                                       std::uint64_t kdfAlgId,
                                       AllowedUsageFlags allowedUsage,
                                       ReadOnlyMemRegion salt,
                                       std::uint32_t otherKeyId,
                                       std::uint64_t kdfId,
                                       std::uint32_t& keyId,
                                       ara::crypto::Guid& generator,
                                       std::uint64_t& version) const;

    /// @brief Send request to the back-end to produce a common secret
    /// @param algId
    /// @param targetAlgId
    /// @param allowedUsage
    /// @param salt
    /// @param otherKeyId
    /// @param[out] keyId
    /// @param[out] generator
    /// @param[out] version
    core::Result<void> AgreeKey(std::uint64_t algId,
                                std::uint64_t targetAlgId,
                                AllowedUsageFlags allowedUsage,
                                ReadOnlyMemRegion salt,
                                std::uint32_t otherKeyId,
                                std::uint32_t& keyId,
                                ara::crypto::Guid& generator,
                                std::uint64_t& version) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
