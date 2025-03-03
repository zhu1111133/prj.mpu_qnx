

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

/// @file         src/app/Recovery_Linux/Components/WebProvider/webprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <chrono>
#include "webprovider.hpp"
#include "requesthandlerfactory.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::EventId;

WebProvider::WebProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr))
    , m_paraRef{paraRef}
{
    UInt16 otaState{0};
    otaState = OtaPersistence::getOTAState(m_paraRef.persistence, otaState);
    Log_Info(m_paraRef.log) << "sync update state to --> " << static_cast<UInt32>(m_result);

    registerEventCallback(MsgId::kDaGetResultInd, std::bind(&WebProvider::daGetResultInd, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaGetResult, std::bind(&WebProvider::daGetResultRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaUpgradeStart, std::bind(&WebProvider::daUpgradeStartRes, this, std::placeholders::_1));
}

void WebProvider::start()
{
    EventService::start();
    startServer();
    Log_Debug(m_paraRef.log) << "start";
}

void WebProvider::startServer()
{
    String host_address{"0.0.0.0"};  // If get failed, use the default address
    host_address = OtaPersistence::getHost(m_paraRef.persistence, host_address);

    UInt16 port{10002};
    port = OtaPersistence::getPort(m_paraRef.persistence, port);

    IPAddress ipAddress{host_address.c_str()};
    SocketAddress address(ipAddress, port);
    ServerSocket server(address);

    m_httpServer = std::make_unique<HTTPServer>(
        new RequestHandlerFactory(m_paraRef, this->shared_from_this()),
        server,
        new HTTPServerParams);

    Log_Warn(m_paraRef.log) << "startServer ip:" << host_address.c_str() << " port:" << port;
    m_httpServer->start();
}

void WebProvider::stop()
{
    EventService::stop();
    m_httpServer->stop();
    m_httpServer.reset();
    Log_Debug(m_paraRef.log) << "stop";
}
Future<GetResultOutput> WebProvider::daGetResult()
{
    Promise<GetResultOutput> p;
    Future<GetResultOutput> f = p.get_future();
    auto msgPtr = std::make_unique<WebGetResultReq>();
    SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventWebProvider, std::move(msgPtr));
    f.wait();
    return f;
}
Future<UpgradeStartOutput> WebProvider::daUpgradeStart(const String& jsonStr)
{
    STUB;
    Promise<UpgradeStartOutput> p;
    Future<UpgradeStartOutput> f = p.get_future();
    auto msgPtr = std::make_unique<WebUpgradeStartReq>(jsonStr, false, false);
    SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (result_type::timeout == f.wait_for(std::chrono::seconds(5))) {
        UpgradeStartOutput out;
        out.data.set("error", "Timeout");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;

        auto pr = safeMapAt(id);
        Promise<UpgradeStartOutput> upgradeStartOutput = std::move(std::get<Promise<UpgradeStartOutput>>(pr));

        upgradeStartOutput.set_value(out);
        safeMapErase(id);

        Log_Warn(m_paraRef.log) << "Timeout";
    }
    return f;
}
void WebProvider::daGetResultRes(Message& msg)
{
    GetResultOutput out;
    out.data.set("current", static_cast<UInt32>(m_result));
    out.data.set("status", "process");

    if (m_result == WebGetResultInd::WebGetResultDef::kFailed) {
        out.data.set("status", "error");
        out.data.set("msg", "错误信息");
        out.data.set("description", m_detailInfo);
    }
    else if (m_result == WebGetResultInd::WebGetResultDef::kUpgrading) {
        out.data.set("status", "wait");
    }
    else if (m_result == WebGetResultInd::WebGetResultDef::kSucceed) {
        out.data.set("status", "finish");
    }

    // if not define case, set the status is error.
    else {
    }

    Log_Debug(m_paraRef.log) << "current: " << static_cast<UInt32>(m_result) << " " << m_detailInfo;

    out.status = Poco::Net::HTTPResponse::HTTP_OK;

    auto pr = safeMapAt(msg.getSeqId());
    Promise<UpgradeStartOutput> p = std::move(std::get<Promise<GetResultOutput>>(pr));
    p.set_value(out);
    safeMapErase(msg.getSeqId());
}
void WebProvider::daGetResultInd(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        WebGetResultInd& upgradeResult = static_cast<WebGetResultInd&>(msg);
        m_result = upgradeResult.getResult();
        m_errorCode = upgradeResult.getErrorCode();
        m_detailInfo = upgradeResult.getDetailInfo();
        Log_Info(m_paraRef.log) << "Detail:" << m_detailInfo;
    }
    else {
        Log_Warn(m_paraRef.log) << "message is null";
    }
}
void WebProvider::daUpgradeStartRes(Message& msg)
{
    STUB;
    UpgradeStartOutput out;

    if (!msg.isError()) {
        //        WebUpgradeStartRes& upgradeStartRes = static_cast<WebUpgradeStartRes&>(msg);
        out.status = Poco::Net::HTTPResponse::HTTP_OK;
    }
    else {
        out.data.set("error", "Operation Not Permitted ");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
    }

    auto pr = safeMapAt(msg.getSeqId());
    Promise<UpgradeStartOutput> p = std::move(std::get<Promise<UpgradeStartOutput>>(pr));
    p.set_value(out);
    safeMapErase(msg.getSeqId());
}
void WebProvider::safeMapEmplace(SeqId seqId, WebProvider::DoPromiseType&& pr)
{
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto emplace_result = m_promiseMap.emplace(seqId, std::move(pr));
    (void)emplace_result;  // AUTOSAR.0.1.2A
}
WebProvider::DoPromiseType&& WebProvider::safeMapAt(SeqId seqId)
{
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}
void WebProvider::safeMapErase(SeqId seqId)
{
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto erase_result = m_promiseMap.erase(seqId);
    (void)erase_result;
}
}  // namespace recovery
}  // namespace bsw
}  // namespace bosch