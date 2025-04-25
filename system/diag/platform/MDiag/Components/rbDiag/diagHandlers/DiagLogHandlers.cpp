#include "DiagLogHandlers.h"
#include "DiagLog.h"
#include "DiagLogClient.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"

namespace Diag {
namespace MDiag {
namespace Log {

using diag::rbcommon::proxy::DiagLogClient;

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StartClearLog)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagLogHandler] StartClearLog --";
    operationResult result = operationResult::E_SUCCESS;
    const auto isSuccess = DiagLogClient::getInstance().clearLog(result);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagLogHandler] StartClearLog failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    vendor_response.clear();
    // vendor_response.push_back(static_cast<uint8_t>(result));
    DIAG_LOG_I << "[DiagLogHandler] StartClearLog successfully ";
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(RequestClearLogResult)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagLogHandler] RequestClearLogResult --";
    operationResult result = operationResult::E_SUCCESS;
    const auto isSuccess = DiagLogClient::getInstance().getClearLogResult(result);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagLogHandler] RequestClearLogResult failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    vendor_response.clear();
    vendor_response.push_back(static_cast<uint8_t>(result));
    DIAG_LOG_I << "[DiagLogHandler] RequestClearLogResult successfully ";
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StartGatherLog)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    constexpr bool isMaster = true;
    DIAG_LOG_V << "----[DiagLogHandler] StartGatherLog master--";
    operationResult result = operationResult::E_SUCCESS;
    const auto isSuccess = DiagLogClient::getInstance().gatherLog(isMaster, result);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagLogHandler] StartGatherLog master failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    vendor_response.clear();
    vendor_response.push_back(static_cast<uint8_t>(result));
    DIAG_LOG_I << "[DiagLogHandler] StartGatherLog successfully ";
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(RequestGatherLogResult)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_I << "RequestResults() gather log from master";
    gatherLogRes result{};
    const auto isSuccess = DiagLogClient::getInstance().getGatherLogResult(result);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagLogHandler] RequestGatherLogResult master failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    vendor_response.clear();
    vendor_response.push_back(static_cast<uint8_t>(result.result));
    if (operationResult::E_SUCCESS == result.result)
    {
        const string path = static_cast<string>(result.path);
        vendor_response.insert(vendor_response.cend(), path.cbegin(), path.cend()); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
    }
    DIAG_LOG_I << "[DiagLogHandler] RequestGatherLogResult successfully ";
    return retCode;
}

} // namespace Log
} // namespace MDiag
} // namespace Diag
