/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_EXTENSIONSERVICEIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_EXTENSIONSERVICEIMPL_HPP_

#include "ServiceData.hpp"
#include "extension_service.h"

namespace ara
{
namespace crypto
{
namespace cryp
{

/// See parent ExtensionService
class ExtensionServiceImpl : public ExtensionService
{
public:
    /// ctor
    ExtensionServiceImpl() = default;

    /// @brief Constructor
    explicit ExtensionServiceImpl(CryptoPrimitiveId::AlgId iAlgId) noexcept;

    /// see parent ExtensionService::IsKeyBitLengthSupported
    bool IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept override;
    /// see parent ExtensionService::GetMinKeyBitLength
    std::size_t GetMinKeyBitLength() const noexcept override;
    /// see parent ExtensionService::GetMaxKeyBitLength
    std::size_t GetMaxKeyBitLength() const noexcept override;
    /// see parent ExtensionService::GetActualKeyBitLength
    std::size_t GetActualKeyBitLength() const noexcept override;
    /// see parent ExtensionService::GetAllowedUsage
    AllowedUsageFlags GetAllowedUsage() const noexcept override;
    /// see parent ExtensionService::GetActualKeyCOUID
    CryptoObjectUid GetActualKeyCOUID() const noexcept override;
    /// see parent ExtensionService::IsKeyAvailable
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
    mutable ServiceData m_ServiceData{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_EXTENSIONSERVICEIMPL_HPP_ */
