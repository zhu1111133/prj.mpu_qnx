/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTOAPI_SERVICE_AND_LIB_LIBS_SRC_CRYPTO_API_INCLUDE_DIGESTSERVICEIMPL_HPP_
#define CRYPTOAPI_SERVICE_AND_LIB_LIBS_SRC_CRYPTO_API_INCLUDE_DIGESTSERVICEIMPL_HPP_

#include "AdaptiveCryptoUtils.hpp"
#include "AlgIdFuncs.hpp"
#include "CryptoHandlerCommon.hpp"
#include "CryptoHandlerIf.hpp"
#include "ServiceData.hpp"
#include "digest_service.h"
#include <memory>

namespace ara
{
namespace crypto
{
namespace cryp
{
/// See parent DigestService
class DigestServiceImpl : public DigestService
{
public:
    // @brief Constructor
    explicit DigestServiceImpl(CryptoPrimitiveId::AlgId iAlgId,
                               const CryptoHandlerIf& handler) noexcept;

    /// See parent DigestService::GetDigestSize
    std::size_t GetDigestSize() const noexcept override;
    /// See parent DigestService::Compare
    core::Result<bool> Compare(ReadOnlyMemRegion expected,
                               std::size_t offset = 0U) const noexcept override;
    /// See parent DigestService::IsStarted
    bool IsStarted() const noexcept override;
    /// See parent DigestService::IsFinished
    bool IsFinished() const noexcept override;

    /// See parent BlockService::GetIvSize
    std::size_t GetIvSize() const noexcept override;
    /// See parent BlockService::GetBlockSize
    std::size_t GetBlockSize() const noexcept override;
    /// See parent BlockService::IsValidIvSize
    bool IsValidIvSize(std::size_t ivSize) const noexcept override;
    /// See parent BlockService::GetActualIvBitLength
    std::size_t GetActualIvBitLength(core::Optional<CryptoObjectUid> ivUid) const noexcept override;
    /// See parent ExtensionService::IsKeyBitLengthSupported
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

public:
    /// @brief variable used to verify if IV is needed for the algId used
    bool IsIVNeeded{false};

private:
    /// reference to CryptoHandlerIf
    const CryptoHandlerIf& m_handler; // TODO(aburdulescu): not thread safe

    /// @brief Initialize IsIVNeeded
    void init(CryptoAlgId algId);

    /// @brief variable used to get basic information from service
    mutable ServiceData m_ServiceData;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTOAPI_SERVICE_AND_LIB_LIBS_SRC_CRYPTO_API_INCLUDE_DIGESTSERVICEIMPL_HPP_ \
        */
