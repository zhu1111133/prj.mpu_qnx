/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SIGNATURESERVICEIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SIGNATURESERVICEIMPL_HPP_

#include "ServiceData.hpp"
#include "signature_service.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent SignatureService
class SignatureServiceImpl : public SignatureService
{
public:
    /// @brief Constructor
    explicit SignatureServiceImpl(ara::crypto::cryp::CryptoPrimitiveId::AlgId iAlgId) noexcept;

    /// See parent ExtensionService::IsKeyBitLengthSupported(std::size_t keyBitLength)
    bool IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept override;
    /// See parent ExtensionService::GetMinKeyBitLength
    std::size_t GetMinKeyBitLength() const noexcept override;
    /// See parent ExtensionService::GetMaxKeyBitLength
    std::size_t GetMaxKeyBitLength() const noexcept override;
    /// See parent ExtensionService::GetActualKeyBitLength
    std::size_t GetActualKeyBitLength() const noexcept override;
    /// See parent ExtensionService::GetAllowedUsage
    AllowedUsageFlags GetAllowedUsage() const noexcept override;
    /// See parent ExtensionService::GetActualKeyCOUID
    CryptoObjectUid GetActualKeyCOUID() const noexcept override;
    /// See parent SignatureService::GetRequiredHashSize
    std::size_t GetRequiredHashSize() const noexcept override;
    /// See parent SignatureService::GetRequiredHashAlgId
    CryptoPrimitiveId::AlgId GetRequiredHashAlgId() const noexcept override;
    /// See parent SignatureService::GetSignatureSize
    std::size_t GetSignatureSize() const noexcept override;
    /// See parent ExtensionService::IsKeyAvailable
    bool IsKeyAvailable() const noexcept override;

    /// @brief Getter for ServiceData
    ServiceData& getServiceData()
    {
        return m_ServiceData;
    }

    /// @brief Custom new
    static void* operator new(std::size_t count) noexcept;
    /// @brief Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// @brief variable used to get basic information from service
    ServiceData m_ServiceData;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SIGNATURESERVICEIMPL_HPP_ */
