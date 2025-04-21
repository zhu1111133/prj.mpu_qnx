

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/DaProvider/backendprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "daprovider.hpp"
#include "requesthandlerfactory.hpp"
#include "message_da.hpp"
#include "typeconvert.hpp"
#include "commonconst.hpp"
#include "otaclient_const.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using Poco::Net::HTTPRequestHandlerFactory;
using Poco::Net::HTTPServer;
using Poco::Net::IPAddress;
using Poco::Net::ServerSocket;
using Poco::Net::SocketAddress;

using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;

DaProvider::DaProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "DaProvider"}
    , std::enable_shared_from_this<DaProvider>{}
    , m_httpServer{nullptr}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create DaProvider";
    // When system reboot, and fsm not ready, tester will ask the status, we will feedback the update
    UInt16 otaState{0};
    UInt16 otaErrorCode{0};
    otaState = OtaPersistence::getOTAState(m_paraRef.persistence, 0);
    otaErrorCode = OtaPersistence::getOTAErrorCode(m_paraRef.persistence, 0);
    m_needNotifyResult = OtaPersistence::getNeedNotifyResultFlag(m_paraRef.persistence, false);
    /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
    m_errorCode = static_cast<ErrorCode>(otaErrorCode);
    m_result = upgradeResultType2DaResult(static_cast<swupdate::com::UpgradeResultType>(otaState), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false));
    Log_Info(m_paraRef.log) << "sync update state to --> " << static_cast<UInt32>(m_result) << ", sync error code to --> " << static_cast<UInt32>(m_errorCode);

    registerEventCallback(MsgId::kDaGetResultInd, std::bind(&DaProvider::daGetResultInd, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaGetResult, std::bind(&DaProvider::daGetResultRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaGetProgress, std::bind(&DaProvider::daGetProgressRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaGetReady, std::bind(&DaProvider::daGetReadyRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaGetInfo, std::bind(&DaProvider::daGetInfoRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaUpgradeStart, std::bind(&DaProvider::daUpgradeStartRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaNotifyFininsh, std::bind(&DaProvider::daNotifyFinishRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaGetActiveBootChain, std::bind(&DaProvider::daGetActiveBootChainRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaChangeBootChain, std::bind(&DaProvider::daChangeBootChainRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaFinishAndReboot, std::bind(&DaProvider::daFinishAndRebootRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDaNotifyResult, std::bind(&DaProvider::notifyResultRes, this, std::placeholders::_1));
}

void DaProvider::start()
{
    EventService::start();
    startServer();
    Log_Debug(m_paraRef.log) << "start";
}
void DaProvider::stop()
{
    EventService::stop();
    m_httpServer->stop();
    // This would cause 'double free' crash on Linux, while it is OK on QNX
    //m_httpServer.reset();
    Log_Debug(m_paraRef.log) << "stop";
}

void DaProvider::startServer()
{
    try {
        String host_address{"127.0.0.1"};  // If get failed, use the default address
        host_address = OtaPersistence::getHost(m_paraRef.persistence, host_address);

        UInt16 port{20003};
        port = OtaPersistence::getPort(m_paraRef.persistence, port);
        Log_Info(m_paraRef.log) << "startServer ip:" << host_address.c_str() << " port:" << port;
        const IPAddress ipAddress{host_address.c_str()};
        const SocketAddress address(ipAddress, port);
        ServerSocket server(address);
        HTTPServerParams* pParams = new HTTPServerParams;
        pParams->setThreadIdleTime(1000000);

        m_httpServer = std::make_unique<HTTPServer>(
            new RequestHandlerFactory(m_paraRef, this->shared_from_this()),
            server,
            pParams);

        Log_Warn(m_paraRef.log) << "startServer ip:" << host_address.c_str() << " port:" << port;
        m_httpServer->start();
    }
    catch (const std::exception& ex) {
        Log_Error(m_paraRef.log) << "start server exception: " << ex.what();
    }
}

Future<GetReadyOutput> DaProvider::daGetReady()
{
    STUB;
    Promise<GetReadyOutput> p;
    Future<GetReadyOutput> f = p.get_future();
    std::unique_ptr<DaGetReadyReq> msgPtr = std::make_unique<DaGetReadyReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    // send to myself
    m_event.sendEvent(EventId::EventDaProvider, std::move(msgPtr));
    f.wait();
    return f;
}

Future<DidReadOutput> DaProvider::daDidRead(UInt16 didKey)
{
    STUB;
    Promise<DidReadOutput> p;
    Future<DidReadOutput> f = p.get_future();
    std::unique_ptr<DaGetInfoReq> msgPtr = std::make_unique<DaGetInfoReq>(didKey);
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}
Future<GetResultOutput> DaProvider::daGetResult()
{
    STUB;
    Promise<GetResultOutput> p;
    Future<GetResultOutput> f = p.get_future();
    std::unique_ptr<DaGetResultReq> msgPtr = std::make_unique<DaGetResultReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    // send to myself
    m_event.sendEvent(EventId::EventDaProvider, std::move(msgPtr));
    f.wait();
    return f;
}

Future<UpgradeStartOutput> DaProvider::daUpgradeStart(const String& jsonStr)
{
    STUB;
    Promise<UpgradeStartOutput> p;
    Future<UpgradeStartOutput> f = p.get_future();
    std::unique_ptr<DaUpgradeStartReq> msgPtr = std::make_unique<DaUpgradeStartReq>(jsonStr, false, false, false, false, false);
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (result_type::kTimeout == f.wait_for(std::chrono::seconds(5))) {
        UpgradeStartOutput out;
        std::ignore = out.data.set("error", "Timeout");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;

        auto pr = safeMapAt(id);
        Promise<UpgradeStartOutput>* const upgradeStartOutputPtr = pr.get<Promise<UpgradeStartOutput>>();
        if (nullptr != upgradeStartOutputPtr) {
            /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
            upgradeStartOutputPtr->set_value(out);
            safeMapErase(id);
        }
        else {
            Log_Error(m_paraRef.log) << "This error will block the Response";
        }

        Log_Warn(m_paraRef.log) << "Timeout";
    }
    return f;
}

Future<NotifyFinishOutput> DaProvider::daNotifyFinish(ActionVectorType actionList) /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
{
    STUB;
    Promise<NotifyFinishOutput> p;
    Future<NotifyFinishOutput> f = p.get_future();
    std::unique_ptr<DaNotifyFinishReq> msgPtr = std::make_unique<DaNotifyFinishReq>(actionList);
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (result_type::kTimeout == f.wait_for(std::chrono::seconds(5))) {
        NotifyFinishOutput out;
        std::ignore = out.data.set("error", "Timeout");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;

        auto pr = safeMapAt(id);
        Promise<NotifyFinishOutput>* const notifyFinishOutputPtr = pr.get<Promise<NotifyFinishOutput>>();
        if (nullptr != notifyFinishOutputPtr) {
            /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
            notifyFinishOutputPtr->set_value(out);
            safeMapErase(id);
        }
        else {
            Log_Error(m_paraRef.log) << "This error will block the Response";
        }
        Log_Warn(m_paraRef.log) << "Timeout";
    }
    return f;
}

Future<GetActiveBootChainOutput> DaProvider::daGetActiveBootChain()
{
    STUB;
    Promise<GetActiveBootChainOutput> p;
    Future<GetActiveBootChainOutput> f = p.get_future();
    std::unique_ptr<DaGetActiveBootChainReq> msgPtr = std::make_unique<DaGetActiveBootChainReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventBootChainProvider, std::move(msgPtr));
    if (result_type::kTimeout == f.wait_for(std::chrono::seconds(5))) {
        GetActiveBootChainOutput out;
        std::ignore = out.data.set("error", "Timeout");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;

        auto pr = safeMapAt(id);
        Promise<GetActiveBootChainOutput>* const outputPtr = pr.get<Promise<GetActiveBootChainOutput>>();
        if (nullptr != outputPtr) {
            /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
            outputPtr->set_value(out);
            safeMapErase(id);
        }
        else {
            Log_Error(m_paraRef.log) << "This error will block the Response";
        }
        Log_Warn(m_paraRef.log) << "Timeout";
    }
    return f;
}

Future<ChangeBootChainOutput> DaProvider::daChangeBootChain()
{
    STUB;
    Promise<ChangeBootChainOutput> p;
    Future<ChangeBootChainOutput> f = p.get_future();
    std::unique_ptr<DaChangeBootChainReq> msgPtr = std::make_unique<DaChangeBootChainReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (result_type::kTimeout == f.wait_for(std::chrono::seconds(5))) {
        ChangeBootChainOutput out;
        std::ignore = out.data.set("error", "Timeout");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;

        auto pr = safeMapAt(id);
        Promise<ChangeBootChainOutput>* const outputPtr = pr.get<Promise<ChangeBootChainOutput>>();
        if (nullptr != outputPtr) {
            /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
            outputPtr->set_value(out);
            safeMapErase(id);
        }
        else {
            Log_Error(m_paraRef.log) << "This error will block the Response";
        }
        Log_Warn(m_paraRef.log) << "Timeout";
    }
    return f;
}

Future<FinishAndRebootOutput> DaProvider::daFinishAndReboot()
{
    STUB;
    Promise<FinishAndRebootOutput> p;
    Future<FinishAndRebootOutput> f = p.get_future();
    std::unique_ptr<DaFinishAndRebootReq> msgPtr = std::make_unique<DaFinishAndRebootReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (result_type::kTimeout == f.wait_for(std::chrono::seconds(300))) {
        FinishAndRebootOutput out;
        std::ignore = out.data.set("error", "Timeout");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;

        auto pr = safeMapAt(id);
        Promise<FinishAndRebootOutput>* const outputPtr = pr.get<Promise<FinishAndRebootOutput>>();
        if (nullptr != outputPtr) {
            /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
            outputPtr->set_value(out);
            safeMapErase(id);
        }
        else {
            Log_Error(m_paraRef.log) << "This error will block the Response";
        }
        Log_Warn(m_paraRef.log) << "Timeout";
    }
    return f;
}

Future<GetProgressOutput> DaProvider::daGetProgress()
{
    STUB;
    Promise<GetProgressOutput> p;
    Future<GetProgressOutput> f = p.get_future();
    std::unique_ptr<DaGetProgressReq> msgPtr = std::make_unique<DaGetProgressReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    // send to myself
    m_event.sendEvent(EventId::EventDaProvider, std::move(msgPtr));
    f.wait();
    return f;
}

Future<NotifyResultOutput> DaProvider::daNotifyResult(Int16 result)
{
    STUB;

    Promise<NotifyResultOutput> p;
    Future<NotifyResultOutput> f = p.get_future();
    /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
    std::unique_ptr<DaNotifyResultReq> msgPtr = std::make_unique<DaNotifyResultReq>(static_cast<DaGetResultInd::DaInstallErrorCode>(result));
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

void DaProvider::daGetReadyRes(const Message& msg)
{
    STUB;
    GetReadyOutput out;
    if (m_paraRef.dataMgr->getReady()) {
        out.status = Poco::Net::HTTPResponse::HTTP_OK;
    }
    else {
        std::ignore = out.data.set("error", "Operation Not Permitted ");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
    }
    auto pr = safeMapAt(msg.getSeqId());
    Promise<GetReadyOutput>* const p = pr.get<Promise<GetReadyOutput>>();
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DaProvider::daGetResultRes(const Message& msg)
{
    STUB;
    static DaGetResultInd::DaGetResultDef preOTAResult{DaGetResultInd::DaGetResultDef::kInit};
    static swupdate::com::ErrorCode preOTAErrCode{swupdate::com::ErrorCode::Ok};
    static DaGetResultInd::DaInstallErrorCode preLionResult{DaGetResultInd::DaInstallErrorCode::kSucceed};
    static Bool preNotify{false};
    GetResultOutput out;

    const DaGetResultInd::DaInstallErrorCode result = daResult2InstallErrorCode(m_result, m_errorCode);
    std::ignore = out.data.set("result", static_cast<Int32>(result));
    // std::ignore = out.data.set("err", static_cast<Int32>(m_errorCode));
    std::ignore = out.data.set("notify", m_needNotifyResult ? 1 : 0);
    // XXX need hardcode correctly value for following fields
    std::ignore = out.data.set("request_id", ota_const::REQUEST_ID);
    std::ignore = out.data.set("response_id", ota_const::RESPONSE_ID);
    std::ignore = out.data.set("function_id", ota_const::FUNCTION_ID);
    std::ignore = out.data.set("sw_did", ota_const::SW_DID);

    if (preOTAResult != m_result || preOTAErrCode != m_errorCode || preLionResult != result || preNotify != m_needNotifyResult) {
        Log_Debug(m_paraRef.log) << "OTA result: " << static_cast<UInt32>(m_result)
                                 << "(" << DaGetResultInd::str(m_result)
                                 << "), Lion code: " << static_cast<Int32>(result)
                                 << "(" << DaGetResultInd::str(result)
                                 << "), notify: " << (m_needNotifyResult ? 1 : 0)
                                 << ", OTA errorCode: " << static_cast<UInt32>(m_errorCode)
                                 << ": " << m_errorCode
                                 << " " << m_detailInfo;
        preOTAResult = m_result;
        preOTAErrCode = m_errorCode;
        preLionResult = result;
        preNotify = m_needNotifyResult;
    }

    out.status = Poco::Net::HTTPResponse::HTTP_OK;

    auto pr = safeMapAt(msg.getSeqId());
    Promise<GetResultOutput>* const p = pr.get<Promise<GetResultOutput>>();
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DaProvider::daGetProgressRes(const Message& msg)
{
    static Percent installProgress{0};

    if (installProgress != m_percent) {
        Log_Debug(m_paraRef.log) << "daGetProgress " << static_cast<UInt32>(m_percent) << "% ";
        installProgress = m_percent;
    }

    GetProgressOutput out;
    out.status = Poco::Net::HTTPResponse::HTTP_OK;
    std::ignore = out.data.set("progress", m_percent);
    // XXX need hardcode correctly value for following fields
    std::ignore = out.data.set("request_id", ota_const::REQUEST_ID);
    std::ignore = out.data.set("response_id", ota_const::RESPONSE_ID);
    std::ignore = out.data.set("function_id", ota_const::FUNCTION_ID);
    std::ignore = out.data.set("sw_did", ota_const::SW_DID);

    auto pr = safeMapAt(msg.getSeqId());
    Promise<GetProgressOutput>* const p = pr.get<Promise<GetProgressOutput>>();
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DaProvider::daGetInfoRes(Message& msg)
{
    STUB;
    DidReadOutput out;

    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DaGetInfoRes* const rmsg = dynamic_cast<DaGetInfoRes*>(&msg);
        if (rmsg != nullptr) {
            Bool supportedDid{true};
            String didValue;
            switch (rmsg->getDidKey()) {
            case DID_BOOT_SOFTWARE_IDENTIFIER: {
                didValue = rmsg->getBootSoftwareIdentification();
                break;
            }
            case DID_SPARE_PART_NUMBER: {
                didValue = rmsg->getSparePartNumber();
                break;
            }
            case DID_ECU_SOFTWARE_VERION_NUMBER: {
                didValue = rmsg->getSoftwareVersionNumber();
                break;
            }
            case DID_ECU_HARDWARE_VERSION_NUMBER: {
                didValue = rmsg->getHardwareNumber();
                break;
            }
            case DID_LOGISTIC_SOFTWARE_PART_NUMBER: {
                didValue = rmsg->getLogisticSoftwarePartNumber();
                break;
            }
            case DID_SUPPLIER_IDENTIFIER: {
                didValue = rmsg->getSupplierIdentifier();
                break;
            }
            case DID_SERIAL_NUMBER: {
                didValue = rmsg->getSerialNumber();
                break;
            }
            case DID_VIN_DATA_IDENTIFIER: {
                didValue = rmsg->getVinDataIdentifier();
                break;
            }
            case DID_HASH_VALUE: {
                didValue = rmsg->getPackageHash();
                break;
            }
            default: {
                supportedDid = false;
                Log_Error(m_paraRef.log) << "not supported did key";
                break;
            }
            }
            if (supportedDid) {
                std::ignore = out.data.set("did_value", didValue.c_str());
                out.status = Poco::Net::HTTPResponse::HTTP_OK;
            }
            else {
                std::ignore = out.data.set("error", "Operation Not Permitted ");
                out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DaGetInfoRes msg";
            std::ignore = out.data.set("error", "Operation Not Permitted ");
            out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
        }
    }
    else {
        std::ignore = out.data.set("error", "Operation Not Permitted ");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
    }

    auto pr = safeMapAt(msg.getSeqId());
    Promise<DidReadOutput>* const p = pr.get<Promise<DidReadOutput>>();
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DaProvider::daGetResultInd(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DaGetResultInd* const upgradeResult = dynamic_cast<DaGetResultInd*>(&msg);
        if (upgradeResult != nullptr) {
            m_result = upgradeResult->getResult();
            m_errorCode = upgradeResult->getErrorCode();
            m_detailInfo = upgradeResult->getDetailInfo();
            m_detailResultType = upgradeResult->getDetailResultType();
            m_percent = upgradeResult->getPercent();
            m_needNotifyResult = upgradeResult->getNeedNotifyResult();
        }
        else {
            Log_Warn(m_paraRef.log) << "not DaGetResultInd msg";
        }
    }
    else {
        Log_Warn(m_paraRef.log) << "message is error";
    }
}

void DaProvider::daUpgradeStartRes(const Message& msg)
{
    STUB;
    UpgradeStartOutput out;

    if (!msg.isError()) {
        //        DaUpgradeStartRes& upgradeStartRes = static_cast<DaUpgradeStartRes&>(msg);
        out.status = Poco::Net::HTTPResponse::HTTP_OK;
    }
    else {
        std::ignore = out.data.set("error", "Operation Not Permitted ");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
    }

    auto pr = safeMapAt(msg.getSeqId());
    Promise<UpgradeStartOutput>* const p = pr.get<Promise<UpgradeStartOutput>>();
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}
void DaProvider::daNotifyFinishRes(const Message& msg)
{
    STUB;
    NotifyFinishOutput out;

    if (!msg.isError()) {
        //        DaNotifyFinishRes& notifyFinishRes = static_cast<DaNotifyFinishRes&>(msg);
        out.status = Poco::Net::HTTPResponse::HTTP_OK;
    }
    auto pr = safeMapAt(msg.getSeqId());
    Promise<NotifyFinishOutput>* const p = pr.get<Promise<NotifyFinishOutput>>();
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DaProvider::daGetActiveBootChainRes(Message& msg)
{
    STUB;
    GetActiveBootChainOutput out;

    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DaGetActiveBootChainRes* const rmsg = dynamic_cast<DaGetActiveBootChainRes*>(&msg);
        if (rmsg != nullptr) {
            std::ignore = out.data.set("current_slot", rmsg->getActiveBootChain().c_str());
            out.status = Poco::Net::HTTPResponse::HTTP_OK;
        }
        else {
            Log_Warn(m_paraRef.log) << "not DaGetActiveBootChainRes msg";
            std::ignore = out.data.set("error", "Operation Not Permitted ");
            out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
        }
    }
    else {
        std::ignore = out.data.set("error", "Operation Not Permitted ");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
    }

    auto pr = safeMapAt(msg.getSeqId());
    Promise<GetActiveBootChainOutput>* const p = pr.get<Promise<GetActiveBootChainOutput>>();
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DaProvider::daChangeBootChainRes(const Message& msg)
{
    STUB;
    ChangeBootChainOutput out;

    if (!msg.isError()) {
        out.status = Poco::Net::HTTPResponse::HTTP_OK;
    }
    else {
        std::ignore = out.data.set("error", "Operation Not Permitted ");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
    }
    auto pr = safeMapAt(msg.getSeqId());
    Promise<ChangeBootChainOutput>* const p = pr.get<Promise<ChangeBootChainOutput>>();
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DaProvider::daFinishAndRebootRes(const Message& msg)
{
    STUB;
    FinishAndRebootOutput out;

    if (!msg.isError()) {
        out.status = Poco::Net::HTTPResponse::HTTP_OK;
    }
    else {
        std::ignore = out.data.set("error", "Operation Not Permitted ");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
    }
    auto pr = safeMapAt(msg.getSeqId());
    Promise<FinishAndRebootOutput>* const p = pr.get<Promise<FinishAndRebootOutput>>();
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DaProvider::notifyResultRes(const Message& msg)
{
    STUB;
    NotifyResultOutput out;

    if (!msg.isError()) {
        out.status = Poco::Net::HTTPResponse::HTTP_OK;
    }
    else {
        std::ignore = out.data.set("error", "Operation Not Permitted ");
        out.status = Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR;
    }
    auto pr = safeMapAt(msg.getSeqId());
    Promise<NotifyResultOutput>* const p = pr.get<Promise<NotifyResultOutput>>();
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DaProvider::safeMapEmplace(SeqId seqId, DaProvider::DoPromiseType&& pr)
{
    Log_Trace(m_paraRef.log) << "safeMapEmplace:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_promiseMap.emplace(seqId, std::move(pr));
}
DaProvider::DoPromiseType&& DaProvider::safeMapAt(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapAt:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}

void DaProvider::safeMapErase(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapErase:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    std::ignore = m_promiseMap.erase(seqId);
}
UpgradeResultType DaProvider::getDetailResultType() const
{
    return m_detailResultType;
}
Percent DaProvider::getPercent() const
{
    return m_percent;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
