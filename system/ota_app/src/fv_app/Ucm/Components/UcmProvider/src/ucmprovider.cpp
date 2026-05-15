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

/// @file         src/app/pkg_manager_test/Components/UcmProvider/ucmprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "ucmprovider.hpp"

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "message_ucm.hpp"
#include "message_fun.hpp"
#include "uuidv4.hpp"

#include "impl_type_applicationerrortype.h"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::com::kNewSeqId;

UCMProvider::UCMProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const com::InstanceIdentifier& instance, const String& name, ara::com::MethodCallProcessingMode mode)
    : EventService{std::move(eventPtr), "UCMProvider"}
    , ara::ucm::pkgmgr::skeleton::PackageManagementSkeleton{instance, mode}
    , m_paraRef{paraRef}
    , m_name{name}
    , m_id{instance}
{
    Log_Debug(m_paraRef.log) << "create UCMProvider";
    registerEventCallback(MsgId::kPmTransferStart,
                          std::bind(&UCMProvider::transferStartRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmTransferData,
                          std::bind(&UCMProvider::transferDataRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmTransferExit,
                          std::bind(&UCMProvider::transferExitRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmProcessSwPackage,
                          std::bind(&UCMProvider::processSwPackageRes, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kPmGetUpgradeResult,
    //     std::bind(&UCMProvider::getUpgradeResultRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmCurrentStatus,
                          std::bind(&UCMProvider::notifyUpgradeResult, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kPmIndSwProcessProgress,
    //                       std::bind(&UCMProvider::indSwProcessProgress, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmActivate,
                          std::bind(&UCMProvider::activateRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmFinish,
                          std::bind(&UCMProvider::finishRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmRevertProcessedSwPackages,
                          std::bind(&UCMProvider::revertProcessedSwPackagesRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmRollback,
                          std::bind(&UCMProvider::rollbackRes, this, std::placeholders::_1));
    Log_Info(m_paraRef.log) << "m_id: " << m_id.ToString();
}

UCMProvider::~UCMProvider()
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

void UCMProvider::logCnt()
{
    STUB;
    Log_Debug(m_paraRef.log) << "called TransferData cnt: " << m_reqCounter.transferDataCnt;
    Log_Debug(m_paraRef.log) << "called GetSwProcessProgress cnt: " << m_reqCounter.swProcessProgressCnt;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    std::ignore = CurrentStatus.Update(PackageManagerStatusType::kIdle);
    Log_Info(m_paraRef.log) << "OfferService";
    std::ignore = OfferService();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop EventService";
    StopOfferService();
    Log_Debug(m_paraRef.log) << "stop OfferService";
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputGetId> UCMProvider::GetId(void)
{
    Log_Info(m_paraRef.log) << "GetId() " << m_name;
    ara::core::Promise<OutputGetId> promise;
    const OutputGetId id{m_name.c_str()};
    promise.set_value(id);
    return promise.get_future();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputCancel> UCMProvider::Cancel(const TransferIdType input0) /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
{
    STUB;
    std::ignore = input0;
    return Future<OutputCancel>();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputRollback> UCMProvider::Rollback(void)
{
    STUB;
    Promise<OutputRollback> p;
    Future<OutputRollback> f = p.get_future();
    auto msgPtr = std::make_unique<UcmRollbackReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputActivate> UCMProvider::Activate(void)
{
    STUB;
    Promise<OutputActivate> p;
    Future<OutputActivate> f = p.get_future();
    auto msgPtr = std::make_unique<UcmActivateReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputFinish> UCMProvider::Finish(void)
{
    STUB;
    Promise<OutputFinish> p;
    Future<OutputFinish> f = p.get_future();
    auto msgPtr = std::make_unique<UcmFinishReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputTransferStart> UCMProvider::TransferStart(const uint64_t input0)
{
    STUB;
    Log_Info(m_paraRef.log) << "input0: " << input0;

    Promise<OutputTransferStart> p;
    Future<OutputTransferStart> f = p.get_future();
    auto msgPtr = std::make_unique<UcmTransferStartReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();

    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputTransferData> UCMProvider::TransferData(const TransferIdType input0, const ByteVectorType input1, const uint64_t input2)
{
    //STUB;
    incTransferDataCnt();
    std::ignore = input0;
    // Log_Info(m_paraRef.log) << "input0: " << input0;

    Promise<OutputTransferData> p;
    Future<OutputTransferData> f = p.get_future();
    std::vector<uint8_t> vec(input1);
    auto msgPtr = std::make_unique<UcmTransferDataReq>(vec, input2);
    //Log_Trace(m_paraRef.log) << "setMsgId for TransferData";
    const SeqId sid = m_event.setMsgId(*msgPtr.get());
    //Log_Trace(m_paraRef.log) << "safeMapEmplace for TransferData" << sid;
    safeMapEmplace(sid, std::move(p));
    //Log_Trace(m_paraRef.log) << "sendEvent for TransferData";
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    //Log_Trace(m_paraRef.log) << "future wait for TransferData";
    f.wait();
    // Log_Trace(m_paraRef.log) << "return future for TransferData";
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputTransferExit> UCMProvider::TransferExit(const TransferIdType input0)
{
    STUB;
    std::ignore = input0;
    Log_Info(m_paraRef.log) << "input0: " << static_cast<Int32>(input0[0]);

    Promise<OutputTransferExit> p;
    Future<OutputTransferExit> f = p.get_future();
    auto msgPtr = std::make_unique<UcmTransferExitReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();

    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputProcessSwPackage> UCMProvider::ProcessSwPackage(const TransferIdType input0)
{
    STUB;
    std::ignore = input0;

    Promise<OutputProcessSwPackage> p;
    Future<OutputProcessSwPackage> f = p.get_future();
    auto msgPtr = std::make_unique<UcmProcessSwPackageReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();

    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputGetSwProcessProgress> UCMProvider::GetSwProcessProgress(const TransferIdType input0)
{
    std::ignore = input0;
    incSwProcessProgressCnt();
    Promise<OutputGetSwProcessProgress> promise;

    OutputGetSwProcessProgress progress{};
    progress.progress = static_cast<UInt8>(m_progress);
    Log_Trace(m_paraRef.log) << "Progress:" << static_cast<UInt32>(progress.progress);
    promise.set_value(progress);
    return promise.get_future();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputGetSwClusterChangeInfo> UCMProvider::GetSwClusterChangeInfo(void)
{
    STUB;
    return Future<OutputGetSwClusterChangeInfo>();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputDeleteTransfer> UCMProvider::DeleteTransfer(const TransferIdType input0)
{
    STUB;
    std::ignore = input0;
    return Future<OutputDeleteTransfer>();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputGetSwClusterInfo> UCMProvider::GetSwClusterInfo(void)
{
    STUB;
    return Future<OutputGetSwClusterInfo>();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputGetSwPackages> UCMProvider::GetSwPackages(void)
{
    STUB;
    return Future<OutputGetSwPackages>();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputRevertProcessedSwPackages> UCMProvider::RevertProcessedSwPackages(void)
{
    STUB;
    Promise<OutputRevertProcessedSwPackages> p;
    Future<OutputRevertProcessedSwPackages> f = p.get_future();
    auto msgPtr = std::make_unique<UcmRevertProcessedSwPackagesReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputGetSwClusterDescription> UCMProvider::GetSwClusterDescription(void)
{
    STUB;
    return Future<OutputGetSwClusterDescription>();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<OutputGetHistory> UCMProvider::GetHistory(const uint64_t input0, const uint64_t input1)
{
    Log_Info(m_paraRef.log) << "calling GetHistory";
    std::ignore = input0;
    std::ignore = input1;
    ara::core::Promise<OutputGetHistory> p;
    GetHistoryType history{};
    Log_Info(m_paraRef.log) << "history error code: " << m_errorCode;
    history.FailureError = static_cast<UInt16>(m_errorCode);
    OutputGetHistory historyOut{};
    historyOut.history.push_back(history);
    p.set_value(historyOut);
    return p.get_future();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::transferStartRes(Message& msg)
{
    STUB;

    bool result = false;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const UcmTransferStartRes* const ucmTransferStartRes = dynamic_cast<UcmTransferStartRes*>(&msg);
        if (ucmTransferStartRes != nullptr) {
            result = ucmTransferStartRes->getResult();
        }
        else {
            Log_Warn(m_paraRef.log) << "not UcmTransferStartRes msg";
        }
    }
    else {
    }
    auto pr = safeMapAt(msg.getSeqId());
    //Promise<OutputTransferStart>* const p = pr.get<Promise<OutputTransferStart>>();
    
    auto* const p = &ara::core::get<ara::core::Promise<OutputTransferStart, ara::core::ErrorCode>>(pr);       

    // coco begin validated: ara::core::get returns reference; &ref is never nullptr.
    if (nullptr != p) {
        if (result) {
            OutputTransferStart out{};
            swupdate::utl::UUIDv4 uuid;
            out.transfer_id = std::move(uuid.getId());
            // workaround for duplicated transferid issue in UCM1, UCM2, UCM3
            out.transfer_id[0] = 0x55;  // 'U'
            out.transfer_id[1] = 0x43;  // 'C'
            out.transfer_id[2] = 0x4D;  // 'M'
#if defined(VRTE_VER2306)
            out.transfer_id[3] = static_cast<UInt8>(std::stoi(m_id));
#elif defined(VRTE_VER2408)
            out.transfer_id[3] = static_cast<UInt8>(static_cast<UInt32>(m_id.getInstanceId()) & 0xFFu);
#endif
            p->set_value(out);
        }
        else {
            p->SetError(swupdate::com::ErrorCode::TransferFailed);
        }
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::transferDataRes(Message& msg)
{
    // STUB;
    bool result = false;
    OutputTransferData out{ApplicationErrorsType::Ok};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const UcmTransferDataRes* const ucmTransferDataRes = dynamic_cast<UcmTransferDataRes*>(&msg);
        if (ucmTransferDataRes != nullptr) {
            result = ucmTransferDataRes->getResult();
            if (!result) {
                Log_Error(m_paraRef.log) << "transferDataRes error: " << msg.getErrCode();
                /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
                out.error_code = static_cast<ApplicationErrorsType>(msg.getErrCode());
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not UcmTransferDataRes msg";
        }
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the Output, ucmm checks the Value is ApplicationErrorsType::Ok or not
        //p->SetError(msg.getErrCode());
        Log_Error(m_paraRef.log) << "transferDataRes error: " << msg.getErrCode();
        out.error_code = static_cast<ApplicationErrorsType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    //Promise<OutputTransferData>* const p = pr.get<Promise<OutputTransferData>>();
    auto* const p = &ara::core::get<ara::core::Promise<OutputTransferData, ara::core::ErrorCode>>(pr);       
    // coco begin validated: ara::core::get returns reference; &ref is never nullptr.
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::transferExitRes(const Message& msg)
{
    STUB;
    OutputTransferExit out{ApplicationErrorsType::Ok};
    if (!msg.isError()) {
        // UcmTransferExitRes& ucmTransferExitRes = static_cast<UcmTransferExitRes&>(msg);
        // std::ignore = ucmTransferExitRes;
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the Output, ucmm checks the Value is ApplicationErrorsType::Ok or not
        //p->SetError(msg.getErrCode());
        Log_Error(m_paraRef.log) << "transferExitRes error: " << msg.getErrCode();
        out.error_code = static_cast<ApplicationErrorsType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    //Promise<OutputTransferExit>* const p = pr.get<Promise<OutputTransferExit>>();
    auto* const p = &ara::core::get<ara::core::Promise<OutputTransferExit, ara::core::ErrorCode>>(pr);   
    // coco begin validated: ara::core::get returns reference; &ref is never nullptr.
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::processSwPackageRes(Message& msg)
{
    STUB;

    bool result = false;
    OutputProcessSwPackage out{ApplicationErrorsType::Ok};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const UcmProcessSwPackageRes* const ucmProcessSwPackageRes = dynamic_cast<UcmProcessSwPackageRes*>(&msg);
        if (ucmProcessSwPackageRes != nullptr) {
            result = ucmProcessSwPackageRes->getResult();
            Log_Info(m_paraRef.log) << "process package result: " << std::boolalpha << result;
            if (!result) {
                Log_Error(m_paraRef.log) << "processSwPackageRes process package error";
                out.error_code = static_cast<ApplicationErrorsType>(swupdate::com::ErrorCode::ProcessedSoftwarePackageInconsistent);
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not UcmProcessSwPackageRes msg";
        }
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the Output, ucmm checks the Value is ApplicationErrorsType::Ok or not
        //p->SetError(msg.getErrCode());
        Log_Error(m_paraRef.log) << "processSwPackageRes error: " << msg.getErrCode();
        out.error_code = static_cast<ApplicationErrorsType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    Log_Info(m_paraRef.log) << "msg seqid: " << msg.getSeqId();
    //Promise<OutputProcessSwPackage>* const p = pr.get<Promise<OutputProcessSwPackage>>();
    auto* const p = &ara::core::get<ara::core::Promise<OutputProcessSwPackage, ara::core::ErrorCode>>(pr);   
    // coco begin validated: ara::core::get returns reference; &ref is never nullptr.
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::notifyUpgradeResult(Message& msg)
{
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const UcmUpgradeResultNotify* const rmsg = dynamic_cast<UcmUpgradeResultNotify*>(&msg);
        if (nullptr != rmsg) {
            /**
             * @brief FIXME
             * PackageManagerStatusType is AP enum,we reuse the is filed to meet wave3 requirement.
             * UpgradeResultType this value should same value with the define in the UCM.
             */
            // we define swupdate::com::UpgradeResultType the same as ucmm_types.hadl(CM_UpgradeResultType), it is ok to cast it directly
            // XXX looks like the field event is not stable, ucmm might miss this event especially from slave ucm
            std::ignore = CurrentStatus.Update(static_cast<PackageManagerStatusType>(static_cast<CM_UpgradeResultType>(rmsg->getResult())));
            m_progress = rmsg->getProgress();
            m_errorCode = rmsg->getCode();
            Log_Trace(m_paraRef.log) << "provider progress:" << static_cast<UInt32>(m_progress) << " result:" << static_cast<UInt32>(rmsg->getResult()) << " code: " << static_cast<UInt32>(m_errorCode);
        }
    }
    else {
        Log_Error(m_paraRef.log) << "message error";
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::activateRes(Message& msg)
{
    STUB;
    OutputActivate out{ApplicationErrorsType::Ok};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const UcmActivateRes* const rmsg = dynamic_cast<UcmActivateRes*>(&msg);
        if (rmsg != nullptr) {
            Log_Info(m_paraRef.log) << "activate result: " << std::boolalpha << rmsg->getResult();
            if (!rmsg->getResult()) {
                out.error_code = static_cast<ApplicationErrorsType>(swupdate::com::ErrorCode::ActivationFailed);
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not UcmActivateRes msg";
        }
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the OutputActivate, ucmm checks the Value is ApplicationErrorsType::Ok or not
        //p->SetError(msg.getErrCode());
        out.error_code = static_cast<ApplicationErrorsType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    //ara::core::Promise<OutputActivate>* const p = pr.get<Promise<OutputActivate>>();
    auto* const p = &ara::core::get<ara::core::Promise<OutputActivate, ara::core::ErrorCode>>(pr);   
    // coco begin validated: ara::core::get returns reference; &ref is never nullptr.
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response, [ UCM ] activateRes : NULL value";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::finishRes(Message& msg)
{
    STUB;
    OutputFinish out{ApplicationErrorsType::Ok};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const UcmFinishRes* const rmsg = dynamic_cast<UcmFinishRes*>(&msg);
        if (rmsg != nullptr) {
            Log_Info(m_paraRef.log) << "finish result: " << std::boolalpha << rmsg->getResult();
            if (!rmsg->getResult()) {
                out.error_code = static_cast<ApplicationErrorsType>(swupdate::com::ErrorCode::CloneFailed);
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not UcmFinishRes msg";
        }
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the OutputFinish, ucmm checks the Value is ApplicationErrorsType::Ok or not
        //p->SetError(msg.getErrCode());
        out.error_code = static_cast<ApplicationErrorsType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    //ara::core::Promise<OutputFinish>* const p = pr.get<Promise<OutputFinish>>();
    auto* const p = &ara::core::get<ara::core::Promise<OutputFinish, ara::core::ErrorCode>>(pr);   
    // coco begin validated: ara::core::get returns reference; &ref is never nullptr.
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response, [ UCM ] finishRes : NULL value";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::revertProcessedSwPackagesRes(Message& msg)
{
    STUB;
    OutputRevertProcessedSwPackages out{ApplicationErrorsType::Ok};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const UcmRevertProcessedSwPackagesRes* const rmsg = dynamic_cast<UcmRevertProcessedSwPackagesRes*>(&msg);
        if (rmsg != nullptr) {
            Log_Info(m_paraRef.log) << "revert result: " << std::boolalpha << rmsg->getResult();
            if (!rmsg->getResult()) {
                out.error_code = ApplicationErrorsType::NotAbleToRevertPackages;
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not UcmRevertProcessedSwPackagesRes msg";
        }
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the OutputRevertProcessedSwPackages, ucmm checks the Value is ApplicationErrorsType::Ok or not
        //p->SetError(msg.getErrCode());
        out.error_code = static_cast<ApplicationErrorsType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    //ara::core::Promise<OutputRevertProcessedSwPackages>* const p = pr.get<Promise<OutputRevertProcessedSwPackages>>();
    auto* const p = &ara::core::get<ara::core::Promise<OutputRevertProcessedSwPackages, ara::core::ErrorCode>>(pr);  
    // coco begin validated: ara::core::get returns reference; &ref is never nullptr.
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response, [ UCM ] revertProcessedSwPackagesRes : NULL value";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMProvider::rollbackRes(Message& msg)
{
    STUB;
    OutputRollback out{ApplicationErrorsType::Ok};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const UcmRollbackRes* const rmsg = dynamic_cast<UcmRollbackRes*>(&msg);
        if (rmsg != nullptr) {
            Log_Info(m_paraRef.log) << "rollback result: " << std::boolalpha << rmsg->getResult();
            if (!rmsg->getResult()) {
                out.error_code = ApplicationErrorsType::NotAbleToRollback;
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not UcmRollbackRes msg";
        }
    }
    else {
        //XXX fixed me, p->SetError() would set com error, swupdate::com::ErrorCode does not match with ara::core::ErrorCode
        // workaround: set error code to the OutputRollback, ucmm checks the Value is ApplicationErrorsType::Ok or not
        //p->SetError(msg.getErrCode());
        out.error_code = static_cast<ApplicationErrorsType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    //ara::core::Promise<OutputRollback>* const p = pr.get<Promise<OutputRollback>>();
    auto* const p = &ara::core::get<ara::core::Promise<OutputRollback, ara::core::ErrorCode>>(pr);  
    // coco begin validated: ara::core::get returns reference; &ref is never nullptr.
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response, [ UCM ] rollbackRes : NULL value";
    }
    // coco end
}

void UCMProvider::safeMapEmplace(SeqId seqId, UCMProvider::DoPromiseType&& pr)
{
    // Log_Trace(m_paraRef.log) << "safeMapEmplace:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_promiseMap.emplace(seqId, std::move(pr));
}
UCMProvider::DoPromiseType&& UCMProvider::safeMapAt(SeqId seqId)
{
    // Log_Trace(m_paraRef.log) << "safeMapAt:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}
void UCMProvider::safeMapErase(SeqId seqId)
{
    // Log_Trace(m_paraRef.log) << "safeMapErase:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    std::ignore = m_promiseMap.erase(seqId);
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
