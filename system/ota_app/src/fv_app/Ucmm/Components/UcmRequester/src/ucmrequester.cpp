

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

/// @file         src/app/Ucmm/Components/UcmRequester/src/ucmrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "ucmrequester.hpp"
#include "message_ucm.hpp"
#include "event.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
}

/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
UCMRequester::UCMRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const UcmId& uid, InstanceId sid, std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy)
    : EventService{std::move(eventPtr), String("UCMReq_") + uid}
    , m_araproxy{std::move(proxy)}
    , m_paraRef{paraRef}
    , m_ucmId{uid}
    , m_instanceId{sid}
{
    Log_Debug(m_paraRef.log) << "creating UCMRequester " << m_ucmId << ", id " << sid;

    registerEventCallback(MsgId::kPmTransferStart,
                          std::bind(&UCMRequester::reqTransferStart, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmTransferData,
                          std::bind(&UCMRequester::reqTransferData, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmTransferExit,
                          std::bind(&UCMRequester::reqTransferExit, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmProcessSwPackage,
                          std::bind(&UCMRequester::reqProcessSwPackage, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmRevertProcessedSwPackages,
                          std::bind(&UCMRequester::reqRevertProcessedSwPackages, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmRollback,
                          std::bind(&UCMRequester::reqRollback, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmActivate,
                          std::bind(&UCMRequester::reqActivate, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmFinish,
                          std::bind(&UCMRequester::reqFinish, this, std::placeholders::_1));
}

UCMRequester::~UCMRequester()
{
    try {
        logCnt();
    }
    // coco begin validated: logCnt() calls Log_Debug which never throws; both catch blocks are defensive dead code.
    // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
    // coco end
}

void UCMRequester::logCnt()
{
    STUB;
    Log_Debug(m_paraRef.log) << "called TransferData cnt: " << m_reqCounter.transferDataCnt;
}

void UCMRequester::init() const
{
    Log_Info(m_paraRef.log) << "Enter Init().";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequester::reqTransferStart(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kPmTransferStart) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmTransferStartReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmTransferStartReq* const ucmreq = static_cast<UcmTransferStartReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmTransferStartReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    Log_Debug(m_paraRef.log) << "TransferStart, ucm id: " << m_ucmId << ", size: " << ucmreq->getSize();
    if (nullptr == m_araproxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    auto future = m_araproxy->TransferStart(ucmreq->getSize());
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequester::reqTransferStart";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputTransferStart, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        Log_Info(m_paraRef.log) << "reqTransferStart ok";
        TransferIdType tid = result.Value().transfer_id;
        getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferStartRes>(ucmreq->getUcmId(), std::move(tid)));
        return;
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "TransferStart no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }

    std::unique_ptr<UcmTransferStartRes> resMsg = std::make_unique<UcmTransferStartRes>(ucmreq->getUcmId());
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequester::reqTransferData(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kPmTransferData) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmTransferDataReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    UcmTransferDataReq* const ucmreq = static_cast<UcmTransferDataReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmTransferDataReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    //ApplicationErrorsType retval;
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    std::unique_ptr<UcmTransferDataRes> resMsg = std::make_unique<UcmTransferDataRes>(ucmreq->getUcmId());
    resMsg->setSeqId(ucmreq->getSeqId());
    if (nullptr == m_araproxy) {
        Log_Error(m_paraRef.log) << "no proxy for ucm id " << ucmreq->getUcmId();
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    //Log_Trace(m_paraRef.log) << "TransferData " << ucmreq->getSeqId();
    incTransferDataCnt();
    auto future = m_araproxy->TransferData(ucmreq->getId(), ucmreq->getData(), ucmreq->getBlockCounter());
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequester::reqTransferData";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }

    const ara::core::Result<ara::ucm::pkgmgr::OutputTransferData, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputTransferData& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
            Log_Error(m_paraRef.log) << "UCMRequester::reqTransferData TransferData error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "TransferData no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequester::reqTransferExit(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kPmTransferExit) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmTransferExitReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmTransferExitReq* const ucmreq = static_cast<UcmTransferExitReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmTransferExitReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    //ApplicationErrorsType retval;
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    std::unique_ptr<UcmTransferExitRes> resMsg = std::make_unique<UcmTransferExitRes>(ucmreq->getUcmId());
    resMsg->setSeqId(ucmreq->getSeqId());
    if (nullptr == m_araproxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    auto future = m_araproxy->TransferExit(ucmreq->getId());
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequester::reqTransferExit";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    //retval = static_cast<decltype(retval)>(future.get().error_code); /*PRQA S 0469 ++*/
    // if (retval == ApplicationErrorsType::Ok) {
    //     getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferExitRes>(ucmreq->getUcmId()));
    //     return;
    // }
    const ara::core::Result<ara::ucm::pkgmgr::OutputTransferExit, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputTransferExit& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequester::reqTransferExit TransferExit error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequester::reqTransferExit ok";
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "TransferExit no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }

    resMsg->setErrCode(resCode);
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequester::reqProcessSwPackage(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kPmProcessSwPackage) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmProcessSwPackageReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmProcessSwPackageReq* const ucmreq = static_cast<UcmProcessSwPackageReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmProcessSwPackageReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    Log_Info(m_paraRef.log) << ucmreq->getUcmId() << " processing sw package";
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    std::unique_ptr<UcmProcessSwPackageRes> resMsg = std::make_unique<UcmProcessSwPackageRes>(ucmreq->getUcmId());
    resMsg->setSeqId(ucmreq->getSeqId());
    if (nullptr == m_araproxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    auto future = m_araproxy->ProcessSwPackage(ucmreq->getId());
    // wait_for will return immediately once future is ready
    // Workaround: There is bug in ara::com communication between master and slave: if the method call needs more than 10 minutes, requester
    // never receives the response from provider. We wait less time than otaclient(30 minutes) here, then we won't block revert reqRevertProcessedSwPackages()
    if (future.wait_for(std::chrono::seconds(20 * 60)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at(20 minutes) UCMRequester::reqProcessSwPackage";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputProcessSwPackage, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputProcessSwPackage& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
            Log_Error(m_paraRef.log) << "UCMRequester::reqProcessSwPackage ProcessSwPackage error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequester::reqProcessSwPackage ok";
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "ProcessSwPackage no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequester::reqRevertProcessedSwPackages(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kPmRevertProcessedSwPackages) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmRevertProcessedSwPackagesReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmRevertProcessedSwPackagesReq* const ucmreq = static_cast<UcmRevertProcessedSwPackagesReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmRevertProcessedSwPackagesReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    std::unique_ptr<UcmRevertProcessedSwPackagesRes> resMsg = std::make_unique<UcmRevertProcessedSwPackagesRes>(ucmreq->getUcmId());
    resMsg->setSeqId(ucmreq->getSeqId());
    if (nullptr == m_araproxy) {
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    Log_Info(m_paraRef.log) << m_ucmId << " reverting";
    auto future = m_araproxy->RevertProcessedSwPackages();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::seconds(30 * 60)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at(30 minutes) UCMRequester::reqRevertProcessedSwPackages";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
        return;
    }

    const ara::core::Result<ara::ucm::pkgmgr::OutputRevertProcessedSwPackages, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputRevertProcessedSwPackages& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequester::reqRevertProcessedSwPackages RevertProcessedSwPackages error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequester::reqRevertProcessedSwPackages ok";
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "RevertProcessedSwPackages no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequester::reqRollback(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kPmRollback) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmRollbackReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmRollbackReq* const ucmreq = static_cast<UcmRollbackReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmRollbackReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }

    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    std::unique_ptr<UcmRollbackRes> resMsg = std::make_unique<UcmRollbackRes>(ucmreq->getUcmId());
    resMsg->setSeqId(ucmreq->getSeqId());
    if (nullptr == m_araproxy) {
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    Log_Info(m_paraRef.log) << m_ucmId << " rollbacking";
    auto future = m_araproxy->Rollback();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequester::reqRollback";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputRollback, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputRollback& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequester::reqRollback OutputRollback error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequester::reqRollback ok";
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "Rollback no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequester::reqActivate(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kPmActivate) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmActivateReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmActivateReq* const ucmreq = static_cast<UcmActivateReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmActivateReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    std::unique_ptr<UcmActivateRes> resMsg = std::make_unique<UcmActivateRes>(ucmreq->getUcmId());
    resMsg->setSeqId(ucmreq->getSeqId());
    if (nullptr == m_araproxy) {
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    Log_Info(m_paraRef.log) << m_ucmId << " activating";
    auto future = m_araproxy->Activate();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequester::reqActivate";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputActivate, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputActivate& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequester::reqActivate OutputActivate error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequester::reqActivate ok";
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "Activate no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequester::reqFinish(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kPmFinish) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmFinishReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmFinishReq* const ucmreq = static_cast<UcmFinishReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmFinishReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    std::unique_ptr<UcmFinishRes> resMsg = std::make_unique<UcmFinishRes>(ucmreq->getUcmId());
    resMsg->setSeqId(ucmreq->getSeqId());
    if (nullptr == m_araproxy) {
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }

    Log_Info(m_paraRef.log) << m_ucmId << " finishing";

    auto future = m_araproxy->Finish();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::seconds(30 * 60)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at(30 minutes) UCMRequester::reqFinish";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputFinish, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputFinish& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequester::reqFinish OutputFinish error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequester::reqFinish ok";
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "Finish no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
}

void UCMRequester::sendError(swupdate::com::MsgId msgId, swupdate::com::SeqId seqId, swupdate::com::DstEventId dstId, swupdate::com::ErrorCode code)
{
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    getEvent().sendEvent(seqId, dstId, std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msgId), code));
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
