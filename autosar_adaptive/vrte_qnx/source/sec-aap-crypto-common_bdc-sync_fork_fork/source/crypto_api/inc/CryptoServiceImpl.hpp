/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SERVICE_IMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SERVICE_IMPL_HPP_

#include "ServiceData.hpp"
#include "crypto_service.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent CryptoService
class CryptoServiceImpl : public CryptoService
{
public:
    /// @brief Constructor explicit
    explicit CryptoServiceImpl(ara::crypto::cryp::CryptoPrimitiveId::AlgId iAlgId);

    /// See parent CryptoService::GetMaxInputSize
    std::size_t GetMaxInputSize(bool suppressPadding = false) const noexcept override;
    /// See parent CryptoService::GetMaxOutputSize
    std::size_t GetMaxOutputSize(bool suppressPadding = false) const noexcept override;
    /// See parent CryptoService::GetBlockSize
    std::size_t GetBlockSize() const noexcept override;
    /// See parent ExtensionService::IsKeyBitLengthSupported
    bool IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept override;
    /// See parent ExtensionService::GetMinKeyBitLength
    std::size_t GetMinKeyBitLength() const noexcept override;
    /// See parent ExtensionService::GetMinKeyBitLength
    std::size_t GetMaxKeyBitLength() const noexcept override;
    /// See parent ExtensionService::GetActualKeyBitLength
    std::size_t GetActualKeyBitLength() const noexcept override;
    /// See parent ExtensionService::GetAllowedUsage
    AllowedUsageFlags GetAllowedUsage() const noexcept override;
    /// See parent ExtensionService::GetActualKeyCOUID
    CryptoObjectUid GetActualKeyCOUID() const noexcept override;
    /// See parent ExtensionService::IsKeyAvailable
    bool IsKeyAvailable() const noexcept override;

    /// @brief Getter for ServiceData
    ServiceData& getServiceData() const
    {
        return m_ServiceData;
    }

    /// @brief Custom new
    static void* operator new(std::size_t count) noexcept;
    /// @brief Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// @brief variable used to get basic information from service
    mutable ServiceData m_ServiceData;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SERVICE_IMPL_HPP_ */
