

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/DaProvider/debugrequesthandler.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "debugrequesthandler.hpp"

#include "requesthandlerfactory.hpp"
#include "messageid.hpp"
#include "message_fun.hpp"
#include "message_stm.hpp"
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "eventinfo.hpp"
#include "jsonHelper.hpp"

using Poco::StreamCopier;
using Poco::Net::HTTPServerRequest;
using Poco::Net::HTTPServerResponse;

namespace
{
inline std::string toString(HTTPServerRequest& request)
{
    std::ostringstream out;
    out << request.getMethod() << " " << request.getURI();
    return out.str();
}

/* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
inline std::string toString(HTTPServerResponse& response)
{
    std::ostringstream out;

    out << "Code: " << static_cast<bosch::bsw::UInt32>(response.getStatus()) << " ";
    out << "Reason: " << response.getReason();
    return out.str();
}
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using Poco::StreamCopier;
using Poco::Dynamic::Var;
using Poco::JSON::Array;
using Poco::JSON::Object;
using Poco::JSON::ParseHandler;
using Poco::JSON::Parser;
using Poco::Net::HTTPRequest;

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

DebugRequestHandler::DebugRequestHandler(ComponentParameterRef& paraRef, DaProvider::Ptr providerPtr) /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
    : HTTPRequestHandler{}, m_providerPtr(providerPtr), m_paraRef(paraRef)
{
}
void DebugRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Object out;

    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<UpgradeResultType, String> resultMapStr =
        {
            {UpgradeResultType::kIdle, "kIdle"},
            {UpgradeResultType::kTransferring, "kTransferring"},
            {UpgradeResultType::kTransferSucceed, "kTransferSucceed"},
            {UpgradeResultType::kTransferFailed, "kTransferFailed"},
            {UpgradeResultType::kPreInstalling, "kPreInstalling"},
            {UpgradeResultType::kPreInstallSucceed, "kPreInstallSucceed"},
            {UpgradeResultType::kPreInstallFailed, "kPreInstallFailed"},
            {UpgradeResultType::kInstalling, "kInstalling"},
            {UpgradeResultType::kInstallSucceed, "kInstallSucceed"},
            {UpgradeResultType::kInstallFailed, "kInstallFailed"},
            {UpgradeResultType::kVerifying, "kVerifying"},  // verify the software after installed
            {UpgradeResultType::kVerifySucceed, "kVerifySucceed"},
            {UpgradeResultType::kVerifyFailed, "kVerifyFailed"},
            {UpgradeResultType::kActivating, "kActivating"},
            {UpgradeResultType::kActivateSucceed, "kActivateSucceed"},
            {UpgradeResultType::kActivateFailed, "kActivateFailed"},
            {UpgradeResultType::kCloning, "kCloning"},
            {UpgradeResultType::kCloneSucceed, "kCloneSucceed"},
            {UpgradeResultType::kCloneFailed, "kCloneFailed"},
            {UpgradeResultType::kReverting, "kReverting"},
            {UpgradeResultType::kRevertSucceed, "kRevertSucceed"},
            {UpgradeResultType::kRevertFailed, "kRevertFailed"},
            {UpgradeResultType::kRollbacking, "kRollbacking"},
            {UpgradeResultType::kRollbackSucceed, "kRollbackSucceed"},
            {UpgradeResultType::kRollbackFailed, "kRollbackFailed"},
            {UpgradeResultType::kOtherFailures, "kOtherFailures"},
            {UpgradeResultType::kInvalid, "kInvalid"},
        };

    response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);

    Log_Debug(m_paraRef.log) << toString(request);

    std::ostringstream jsonStr;
    std::ignore = StreamCopier::copyStream(request.stream(), jsonStr);
    Log_Info(m_paraRef.log) << "\n"
                            << jsonStr.str();
    Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(jsonStr.str()));
    if (!objectPtr.isNull()) {
        const std::string action = swupdate::util::json::get(objectPtr, "action");
        const std::string value = swupdate::util::json::get(objectPtr, "value");
        Log_Info(m_paraRef.log) << "action: " << action;

        if (action == "read") {
            if (value == "result") {
                if (m_providerPtr) {
                    std::stringstream ss;
                    if (resultMapStr.count(m_providerPtr->getDetailResultType()) != 0) {
                        ss << resultMapStr[m_providerPtr->getDetailResultType()];
                    }
                    else {
                        ss << static_cast<UInt32>(m_providerPtr->getDetailResultType());
                    }

                    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
                    std::ignore = out.set("step", ss.str());
                    std::ignore = out.set("percent", static_cast<UInt32>(m_providerPtr->getPercent()));
                }
            }
        }
    }
    else {
        Log_Info(m_paraRef.log) << "json format error";
    }

    std::stringstream os;
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
    out.stringify(os);
    response.setChunkedTransferEncoding(false);
    response.setContentType("application/json");
    response.sendBuffer(os.str().data(), os.str().length());
}

#if 0
void DebugRequestHandler::safeMapEmplace(SeqId seqId, DebugRequestHandler::DoPromiseType&& pr)
{
    Log_Trace(m_paraRef.log) << "safeMapEmplace:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto emplace_result = m_promiseMap.emplace(seqId, std::move(pr));
    std::ignore = emplace_result;  // AUTOSAR.0.1.2A
}
DebugRequestHandler::DoPromiseType&& DebugRequestHandler::safeMapAt(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapAt:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}
void DebugRequestHandler::safeMapErase(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapErase:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto erase_result = m_promiseMap.erase(seqId);
    std::ignore = erase_result;
}
#endif

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
