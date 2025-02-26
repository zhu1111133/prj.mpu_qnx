/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef KEYSCOMMON_H_
#define KEYSCOMMON_H_

#include "Connection.hpp"
#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
#include "ara/core/result.h"
#include "io_interface.h"

#include <cstdint>

namespace ara
{
namespace crypto
{
using KSHandle = std::uint32_t;
using KSVersion = std::uint64_t;

using IOIHandle = std::uint32_t;
using IOIInstanceHandle = std::uint32_t;
using IOIVersion = std::uint64_t;

using CryptoObjectHandle = std::uint32_t;
using TransportCtxId = std::uint64_t;

/// @brief Base class for CryptoObjectHandler
class KeyHandlerCommon
{
public:
    /// @brief Constructor
    KeyHandlerCommon(ipc::Connection::Uptr&& comClient): m_comClient(std::move(comClient))
    {
    }

    /// @brief Copy-constructor for creating new object from an existing CryptoPrimitiveId object
    KeyHandlerCommon(const KeyHandlerCommon&) = delete;
    /// @brief Copy-assign another CryptoPrimitiveId to this instance.
    KeyHandlerCommon& operator=(const KeyHandlerCommon&) = delete;
    /// @brief Move-constructor to move ownership of the resources from the source object to the
    /// object that is being constructed.
    KeyHandlerCommon(KeyHandlerCommon&&) = delete;
    /// @brief Move-assign another CryptoPrimitiveId to this instance.
    KeyHandlerCommon& operator=(KeyHandlerCommon&&) = delete;

    /// @brief Destructor
    virtual ~KeyHandlerCommon() noexcept = default;

    /// @brief Get the ServiceProvider
    ipc::crypto_providers::CryptoProviderId ServiceProvider() const
    {
        return m_comClient->GetServiceProvider();
    }

protected:
    /// @brief Handles communication with the back-end
    /// @param req IPC request type
    bool send(const ipc::IPCRequest req) const
    {
        if (!m_comClient->Send(&req, sizeof(req)))
        {
            LOG_ERROR << "Send failed";
            return false;
        }

        ipc::IPCResponse rsp{};
        size_t rspSize{sizeof(rsp)};
        if (!m_comClient->Recv(&rsp, rspSize))
        {
            LOG_ERROR << "recv failed";
            return false;
        }

        if (rsp.returnCode != ipc::IPCReturnCode::NO_ERROR)
        {
            /* RULECHECKER_comment(4, 1, check_underlying_signedness_conversion, "False positive:
              same type, see PWI #39591 #43427", false); */
            /* RULECHECKER_comment(2, 1,check_underlying_cvalue_conversion, "False positive: same
              type, see PWI #39591 #43427", false);*/
            LOG_ERROR << "retcode nok: reqId= " << ReqID_toString(req.reqId)
                      << " returnCode= " << static_cast<uint16_t>(rsp.returnCode);
            return false;
        }

        return true;
    }
    /// @brief unique pointer to ipc::Connection
    ipc::Connection::Uptr m_comClient;
};

} // namespace crypto
} // namespace ara

#endif // KEYSCOMMON_H_
