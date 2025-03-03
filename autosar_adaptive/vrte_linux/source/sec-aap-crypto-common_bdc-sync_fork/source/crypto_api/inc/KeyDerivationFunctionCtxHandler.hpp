#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYDERIVATIONFUNCTIONCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_KEYDERIVATIONFUNCTIONCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class KeyDerivationFunctionCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    KeyDerivationFunctionCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Sends init data to backend
    /// @param algId algorithm id
    /// @param keySize taget key size
    core::Result<void> init(CryptoAlgId algId, std::size_t keySize) const;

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
    /// @param[out] keyId derived key id
    /// @param[out] generator derived key generator id
    /// @param[out] version derived key version stamp
    core::Result<void>
    derive(std::uint32_t& keyId, ara::crypto::Guid& generator, std::uint64_t& version) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
