/* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287*/
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678*/

#include "DiagLogClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include "ara/core/future.h"

namespace diag {
namespace rbcommon {
namespace proxy {

using com::bosch::wave3::logserver::OutputclearLog;
using com::bosch::wave3::logserver::OutputgetClearLogResult;
using com::bosch::wave3::logserver::OutputgatherLog;
using com::bosch::wave3::logserver::OutputgetGatherLogResult;

std::unique_ptr<com::bosch::wave3::logserver::proxy::LogServerInterfaceProxy> DiagLogClient::m_LogServerInterface_Proxy = nullptr;

DiagLogClient::DiagLogClient()
    : DiagBaseClient{}
{
}

DiagLogClient::~DiagLogClient()
{
    if(m_LogServerInterface_Proxy != nullptr)
    {
        m_LogServerInterface_Proxy = nullptr;
    }
}

bool DiagLogClient::findAndSubscribeToLogServerInterface(void) //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    DIAG_LOG_I << "[DiagLogClient] enter findAndSubscribeToLogServerInterface";
    bool ret{false};

    if (m_LogServerInterface_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("2");
        const auto serviceHandlesResult =
            com::bosch::wave3::logserver::proxy::LogServerInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "[DiagLogClient] findAndSubscribeToLogServerInterface(): Get proxy";
                m_LogServerInterface_Proxy = std::make_unique<com::bosch::wave3::logserver::proxy::LogServerInterfaceProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "[DiagLogClient] findAndSubscribeToLogServerInterface(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "[DiagLogClient] findAndSubscribeToLogServerInterface(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "[DiagLogClient] findAndSubscribeToLogServerInterface(): server has found, not need to find";
    }
    DIAG_LOG_I << "[DiagLogClient] exit findAndSubscribeToLogServerInterface";
    return ret;
}

bool DiagLogClient::clearLog(operationResult& result, uint32_t waitDuration) /*PRQA S 4287*/
{
    bool isSuccess = false;
    if (!findAndSubscribeToLogServerInterface())
    {
        DIAG_LOG_E << "[DiagLogClient] Start() could not find LogServerInterface";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagLogClient]  Start() clear soc log";
    auto logServerFuture = m_LogServerInterface_Proxy->clearLog();
    OutputclearLog output{};
    if (getFutureResult(output, std::move(logServerFuture), waitDuration)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        isSuccess = true;
        DIAG_LOG_D << "[DiagLogClient] Start() clearLog ret is " << static_cast<uint8_t>(result);
    }
    else
    {
        DIAG_LOG_E << "[DiagLogClient] Start() clearLog failed";
    }
    return isSuccess;
}

bool DiagLogClient::getClearLogResult(operationResult& result, uint32_t waitDuration)
{
    bool isSuccess = false;
    if (!findAndSubscribeToLogServerInterface())
    {
        DIAG_LOG_E << "[DiagLogClient] Start() could not find LogServerInterface";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagLogClient] RequestResults() get master log clear result";
    auto logServerFuture = m_LogServerInterface_Proxy->getClearLogResult();
    OutputgetClearLogResult output{};
    if (getFutureResult(output, std::move(logServerFuture), waitDuration)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        isSuccess = true;
        DIAG_LOG_D << "[DiagLogClient] RequestResults() getClearLogResult ret is " << static_cast<uint8_t>(result);
    }
    else
    {
        DIAG_LOG_E << "[DiagLogClient] RequestResults() getClearLogResult timeout";
    }
    return isSuccess;
}

bool DiagLogClient::gatherLog(bool isMaster, operationResult& result, uint32_t waitDuration)
{
    bool isSuccess = false;
    if (!findAndSubscribeToLogServerInterface())
    {
        DIAG_LOG_E << "[DiagLogClient] Start() could not find LogServerInterface";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagLogClient] Start() gather log from " << (isMaster ? "Master" : "Slave");
    auto logServerFuture = m_LogServerInterface_Proxy->gatherLog(isMaster ? orinInfo::E_MASTER : orinInfo::E_SLAVE);
    OutputgatherLog output{};
    if (getFutureResult(output, std::move(logServerFuture), waitDuration)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        isSuccess = true;
        DIAG_LOG_D << "[DiagLogClient] Start() gather ret is " << static_cast<uint8_t>(result);
    }
    else
    {
        DIAG_LOG_E << "[DiagLogClient] Start() gather failed";
    }
    return isSuccess;
}

bool DiagLogClient::getGatherLogResult(gatherLogRes& result, uint32_t waitDuration)
{
    bool isSuccess = false;
    if (!findAndSubscribeToLogServerInterface())
    {
        DIAG_LOG_E << "[DiagLogClient] Start() could not find LogServerInterface";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagLogClient] RequestResults() gather log from soc";
    auto logServerFuture = m_LogServerInterface_Proxy->getGatherLogResult();
    OutputgetGatherLogResult output{};
    if (getFutureResult(output, std::move(logServerFuture), waitDuration)) /*PRQA S 3228 ++*/
    {
        result = output.res;
        isSuccess = true;
        // string path = static_cast<string>(result.path);
        DIAG_LOG_D << "[DiagLogClient] RequestResults() gather ret is " << static_cast<uint8_t>(result.result);
    }
    else
    {
        DIAG_LOG_E << "[DiagLogClient] RequestResults() gather timeout";
    }

    return isSuccess;
}

} // namespace proxy
} // namespace rbcommon
} // namespace diag
