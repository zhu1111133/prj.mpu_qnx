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
class CryptoHandlerCommon : public CryptoHandlerIf
{
public:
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
    core::Result<bool> digestCompare(const ipc::ReqID iReqID, ReadOnlyMemRegion expected) override;

    ipc::crypto_providers::CryptoProviderId ServiceProvider() const
    {
        return m_ComClient->GetServiceProvider();
    }

    uint64_t ConnectionID() const
    {
        return m_ComClient->GetConnectionID();
    }

protected:
    ara::core::ErrorCode send(const ipc::IPCRequest req) const;

    ipc::Connection::Uptr m_ComClient;
    ipc::CryptoDataType* mObj{nullptr};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
