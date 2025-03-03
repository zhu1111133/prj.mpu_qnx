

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
#include "message_power.hpp"
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "eventinfo.hpp"
#include "jsonHelper.hpp"

using Poco::StreamCopier;
using Poco::Net::HTTPServerRequest;
using Poco::Net::HTTPServerResponse;

inline std::string toString(HTTPServerRequest& request)
{
    std::ostringstream out;
    out << request.getMethod() << " " << request.getURI();
    return out.str();
}

inline std::string toString(HTTPServerResponse& response)
{
    std::ostringstream out;
    out << "Code: " << static_cast<bosch::bsw::UInt32>(response.getStatus()) << " ";
    out << "Reason: " << response.getReason() << "\n";
    return out.str();
}

namespace bosch
{
namespace bsw
{
namespace recovery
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
using swupdate::com::kNewSeqId;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;
DebugRequestHandler::DebugRequestHandler(Logger::Ptr logger, WebProvider::Ptr providerPtr)
    : HTTPRequestHandler{}, m_providerPtr(providerPtr), m_logger(logger)
{
}

void DebugRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Object out;

    response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
    out.set("cmd", "set_updateflag/read_updateflag");

    //Log_Debug(m_logger) << request;

    std::ostringstream jsonStr;
    StreamCopier::copyStream(request.stream(), jsonStr);
    Log_Info(m_logger) << "\n"
                       << jsonStr.str();
    Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(jsonStr.str()));
    if (!objectPtr.isNull()) {
        std::string cmdname = swupdate::util::json::get(objectPtr, "cmd");
        std::string value = swupdate::util::json::get(objectPtr, "vaule");
        Log_Info(m_logger) << "cmd: " << cmdname;

        if (cmdname == "start") {
            Artifact socArtifact{ArtifactType::kMasterSoc, "/path/to/app1.zip"};
            std::unique_ptr<FuncStartUpdatingReq> msgPtr = std::make_unique<FuncStartUpdatingReq>(kNewSeqId, socArtifact);
            m_providerPtr->getEvent().setMsgId(*msgPtr.get());
            m_providerPtr->getEvent().sendEvent(EventId::EventDriveUpdaterProvider, std::move(msgPtr));
            out.set("cmd", "start");
            Log_Info(m_logger) << "success ";
        }
        else if (cmdname == "reboot") {
            m_providerPtr->getEvent().sendEvent(swupdate::com::kNewSeqId, EventId::EventPowerRequester, std::make_unique<PowerResetReq>());
            out.set("cmd", "reboot");
            Log_Info(m_logger) << "success ";
        }
    }
    else {
        Log_Info(m_logger) << "json format error";
    }

    std::stringstream os;
    out.stringify(os);
    response.setChunkedTransferEncoding(false);
    response.setContentType("application/json");
    response.sendBuffer(os.str().data(), os.str().length());
}
void DebugRequestHandler::safeMapEmplace(SeqId seqId, DebugRequestHandler::DoPromiseType&& pr)
{
    Log_Trace(m_logger) << "safeMapEmplace:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto emplace_result = m_promiseMap.emplace(seqId, std::move(pr));
    (void)emplace_result;  // AUTOSAR.0.1.2A
}
DebugRequestHandler::DoPromiseType&& DebugRequestHandler::safeMapAt(SeqId seqId)
{
    Log_Trace(m_logger) << "safeMapAt:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}
void DebugRequestHandler::safeMapErase(SeqId seqId)
{
    Log_Trace(m_logger) << "safeMapErase:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto erase_result = m_promiseMap.erase(seqId);
    (void)erase_result;
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
