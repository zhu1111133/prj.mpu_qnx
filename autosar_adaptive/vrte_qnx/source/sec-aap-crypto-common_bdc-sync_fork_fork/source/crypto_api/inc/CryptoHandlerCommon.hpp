/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOHANDLERCOMMON_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_CRYPTOHANDLERCOMMON_HPP_

#include <memory>

#include "Connection.hpp"
#include "CryptoHandlerIf.hpp"
#include "ara/core/result.h"
#include "crypto_error_domain.h"
#include "guid.hpp"
#include "mem_region.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief Common handler used in crypto API for the basic ipc requests
class CryptoHandlerCommon : public CryptoHandlerIf
{
public:
    /// default ctor
    CryptoHandlerCommon() = default;

    /// @brief Constructor.
    CryptoHandlerCommon(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Send setKey request to the back-end
    /// @param[in] reqId
    /// @param[in] keyId
    ara::core::Result<void> setKey(ipc::ReqID reqId, std::uint32_t keyId) const;

    /// @brief Send setKey request to the back-end
    /// @param[in] reqId
    /// @param[in] keyId
    /// @param[in] transform
    ara::core::Result<void>
    setKey(ipc::ReqID reqId, std::uint32_t keyId, CryptoTransform transform) const;

    /// @brief Send setSeed request to the back-end
    /// @param[in] reqId
    /// @param[in] seedId
    ara::core::Result<void> setSeed(ipc::ReqID reqId, std::uint32_t seedId) const;

    /// @brief Sends an expected result to be compared agains a digest.
    /// @param[in] iReqID
    /// @param[in] expected
    core::Result<bool> digestCompare(const ipc::ReqID iReqID,
                                     ReadOnlyMemRegion expected,
                                     std::size_t offset) const override;

    ipc::crypto_providers::CryptoProviderId ServiceProvider() const
    {
        return m_ComClient->GetServiceProvider();
    }

    /// @brief Get the connection ID
    uint64_t ConnectionID() const
    {
        return m_ComClient->GetConnectionID();
    }

protected:
    /// @brief method used to verify if the ipc requests are sent successfully and the ipc response
    /// is received with success also.
    ara::core::ErrorCode send(const ipc::IPCRequest req) const;

    /// @brief unique pointer to ipc::Connection
    ipc::Connection::Uptr m_ComClient{nullptr};

    /// @brief pointer used to work with different crypto data types
    ipc::CryptoDataType* mObj{nullptr};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
