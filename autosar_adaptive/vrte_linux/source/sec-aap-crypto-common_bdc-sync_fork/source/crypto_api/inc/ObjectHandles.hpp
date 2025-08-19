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

class KeyHandlerCommon
{
public:
    /// @brief Constructor
    KeyHandlerCommon(ipc::Connection::Uptr&& comClient): m_comClient(std::move(comClient))
    {
    }

    KeyHandlerCommon(const KeyHandlerCommon&) = delete;
    KeyHandlerCommon& operator=(const KeyHandlerCommon&) = delete;
    KeyHandlerCommon(KeyHandlerCommon&&) = delete;
    KeyHandlerCommon& operator=(KeyHandlerCommon&&) = delete;

    /// @brief Destructor
    virtual ~KeyHandlerCommon()
    {
    }

    ipc::crypto_providers::CryptoProviderId ServiceProvider() const
    {
        return m_comClient->GetServiceProvider();
    }

protected:
    /// @brief Handles communication with the back-end
    /// @param req IPC request type
    bool send(const ipc::IPCRequest req) const
    {
        DEF_FUN_LOG

        if (!m_comClient->Send(&req, sizeof(req)))
        {
            LOG_ERROR("Send failed");
            return false;
        }

        ipc::IPCResponse rsp;
        size_t rspSize = sizeof(rsp);
        if (!m_comClient->Recv(&rsp, rspSize))
        {
            LOG_ERROR("recv failed");
            return false;
        }

        if (rsp.returnCode != ipc::IPCReturnCode::NO_ERROR)
        {
            // RULECHECKER_comment(2, 3, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
            // RULECHECKER_comment(1, 3, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
            CLOG_ERROR("retcode nok: reqId=%s, returnCode=%d",
                       ReqID_toString(req.reqId),
                       static_cast<uint16_t>(rsp.returnCode));
            return false;
        }

        return true;
    }
    ipc::Connection::Uptr m_comClient;
};

} // namespace crypto
} // namespace ara

#endif // KEYSCOMMON_H_
