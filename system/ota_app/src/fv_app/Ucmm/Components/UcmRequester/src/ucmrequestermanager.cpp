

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

/// @file         src/app/Ucmm/Components/UcmRequester/src/ucmrequestermanager.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "ucmrequestermanager.hpp"
#include "message_ucm.hpp"
#include "event.hpp"
#include "impl_type_applicationerrortype.h"
#include "upgradehistory.hpp"
#include "aratypesconvert_vpkg.hpp"

// PRQA S 2442, 5003, 2755 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 2755 # Complex proxy/result iteration causes analysis timeout; reviewed manually
namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;

UCMRequesterMgr::UCMRequesterMgr(ComponentParameterRef& paraRef, Event::Ptr eventPtr, UInt32 num)
    : EventService{std::move(eventPtr), "UCMReqMgr"}
    , ProxyManager{paraRef}
    , m_paraRef{paraRef}
    , m_ucmNum{num}
{
    Log_Debug(m_paraRef.log) << "create UCMRequesterMgr";
    registerEventCallback(MsgId::kPmGetSwClusterInfo,
                          std::bind(&UCMRequesterMgr::reqGetSwClusterInfo, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmGetSwClusterChangeInfo,
                          std::bind(&UCMRequesterMgr::reqGetSwClusterChangeInfo, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kPmGetSwClusterDescription,
    //     std::bind(&UCMRequesterMgr::reqGetSwClusterDescription, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmGetSwPackages,
                          std::bind(&UCMRequesterMgr::reqGetSwPackages, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmTransferStart,
                          std::bind(&UCMRequesterMgr::reqTransferStart, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmTransferData,
                          std::bind(&UCMRequesterMgr::reqTransferData, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmTransferExit,
                          std::bind(&UCMRequesterMgr::reqTransferExit, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmDeleteTransfer,
                          std::bind(&UCMRequesterMgr::reqDeleteTransfer, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmProcessSwPackage,
                          std::bind(&UCMRequesterMgr::reqProcessSwPackage, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmRevertProcessedSwPackages,
                          std::bind(&UCMRequesterMgr::reqRevertProcessedSwPackages, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmGetSwProcessProgress,
                          std::bind(&UCMRequesterMgr::reqGetSwProcessProgress, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmCancel,
                          std::bind(&UCMRequesterMgr::reqCancel, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmRollback,
                          std::bind(&UCMRequesterMgr::reqRollback, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmActivate,
                          std::bind(&UCMRequesterMgr::reqActivate, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmFinish,
                          std::bind(&UCMRequesterMgr::reqFinish, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kPmSetLogLevel,
    //     std::bind(&UCMRequesterMgr::ReqSetLogLevel, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kPmGetLog,
    //     std::bind(&UCMRequesterMgr::ReqGetLog, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kAllUcmStatusIdle,
    //     std::bind(&UCMRequesterMgr::ReqAllUcmStatusIdle, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmGetHistory,
                          std::bind(&UCMRequesterMgr::reqGetHistory, this, std::placeholders::_1));
    registerEventCallback(MsgId::kPmGetUpgradeResult,
                          std::bind(&UCMRequesterMgr::reqGetUpgradeResult, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kPmGetId,
    //     std::bind(&UCMRequesterMgr::ReqGetId, this, std::placeholders::_1));

    m_ucmAvailableEventIds.push_back(EventId::EventUcmRequester1);
    m_ucmAvailableEventIds.push_back(EventId::EventUcmRequester2);
    m_ucmAvailableEventIds.push_back(EventId::EventUcmRequester3);
}

UCMRequesterMgr::~UCMRequesterMgr()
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

void UCMRequesterMgr::logCnt()
{
    STUB;
    Log_Debug(m_paraRef.log) << "called TransferData cnt: " << m_reqCounter.transferDataCnt;
    Log_Debug(m_paraRef.log) << "called UpgradeResult cnt: " << m_reqCounter.upgradeResultCnt;
    Log_Debug(m_paraRef.log) << "called GetSwProcessProgress cnt: " << m_reqCounter.swProcessProgressCnt;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    startFindService(m_ucmNum);
    init();
    startUcmRequesters();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::stop()
{
    ProxyManager::stopFindService();
    EventService::stop();
    stopUcmRequesters();
    Log_Debug(m_paraRef.log) << "stop";
}

void UCMRequesterMgr::startUcmRequesters()
{
    for (auto& it : m_ucmPtrMap) {
        it.second->start();
    }
}

void UCMRequesterMgr::stopUcmRequesters()
{
    for (auto& it : m_ucmPtrMap) {
        it.second->stop();
    }
}

void UCMRequesterMgr::init() const
{
    Log_Info(m_paraRef.log) << "End Init().";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::startFindService(UInt32 num)
{
    Log_Info(m_paraRef.log) << " StartFindService(). num=" << num;
    ProxyManager::startFindService(num);
}

/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
bool UCMRequesterMgr::available(InstanceId sid, std::shared_ptr<Proxy> proxy)  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
{
    Log_Info(m_paraRef.log) << "The Service instance(" << sid << ") is available.";
    ara::core::Future<ara::ucm::pkgmgr::OutputGetId> future = proxy->GetId();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::available, could not get ucmid for instance " << sid;
        return false;
    }

    const ara::core::Result<ara::ucm::pkgmgr::OutputGetId, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        UCMIdentifierType id = result.Value().get_id;
        std::ignore = m_ucmStsMap.emplace(id, PackageManagerStatusType::kIdle);
        currentStatusSubscription(id, proxy);
        return addUcm(id, sid, proxy);
    }
    else {
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "GetId() error: " << error;
        return false;
    }
}

/* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
bool UCMRequesterMgr::unavailable(InstanceId sid)
{
    Log_Info(m_paraRef.log) << "The Service instance(" << sid << ") is unavailable.";
    bool result(false);

    for (const auto& elm : m_ucmIdMap) {
        if (elm.second == sid) {
            result = deleteUcm(elm.first);
            break;
        }
    }
    return result;
}

/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
bool UCMRequesterMgr::addUcm(const UcmId& uid, InstanceId sid, std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy)
{
    Log_Info(m_paraRef.log) << "adding ucm " << uid << " " << sid;
    const std::lock_guard<std::mutex> lock(m_ucmMutex);
    if (ProxyManager::available(sid, proxy)) {
        if (!m_ucmAvailableEventIds.empty()) {
            EventId eventId = m_ucmAvailableEventIds[m_ucmAvailableEventIds.size() - 1];
            Log_Info(m_paraRef.log) << "ucm " << uid << " event id " << eventId;
            m_ucmAvailableEventIds.pop_back();
            std::ignore = m_ucmEventMap.emplace(uid, eventId);
            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
            std::ignore = m_ucmPtrMap.emplace(uid, std::move(std::make_unique<UCMRequester>(m_paraRef, std::make_unique<Event>(eventId), uid, sid, proxy)));
        }
        return m_ucmIdMap.emplace(uid, sid).second;
    }
    else {
        Log_Warn(m_paraRef.log) << "ucm " << sid << " proxy not available";
        return false;
    }
}

bool UCMRequesterMgr::deleteUcm(const UcmId& uid)
{
    const std::lock_guard<std::mutex> lock(m_ucmMutex);
    const InstanceId sid = m_ucmIdMap[uid];
    // coco begin validated: operator[] above inserts key if missing; erase() always returns nonzero after insertion, else branch unreachable.
    if (m_ucmIdMap.erase(uid) != 0UL) {
        m_ucmAvailableEventIds.push_back(m_ucmPtrMap[uid]->getEvent().getSrcId());
        std::ignore = m_ucmPtrMap.erase(uid);
        return ProxyManager::unavailable(sid);
    }
    else {
        return false;
    }
    // coco end
}

void UCMRequesterMgr::currentStatusSubscription(const UcmId& uid, std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy)
{
    if (proxy->CurrentStatus.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed) {
        // Register event receive callback
        std::ignore = proxy->CurrentStatus.SetReceiveHandler([this, uid]() { UCMRequesterMgr::CurrentStatusReceived(uid); });  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
        // subscribe to event
        std::ignore = proxy->CurrentStatus.Subscribe(1UL);
        Log_Info(m_paraRef.log) << "CurrentStatus is subscrived.";
    }
}

void UCMRequesterMgr::CurrentStatusReceived(const UcmId& uid)
{
    STUB;
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(uid);
    if (proxy != nullptr) {
        std::ignore = proxy->CurrentStatus.GetNewSamples(
            /* RULECHECKER_comment(1,1, check_expensive_to_copy_in_parameter, "unique pointer is passed by value", true_no_defect); */
            [this, uid](ara::com::SamplePtr<PackageManagerStatusType const> samples) { m_ucmStsMap[uid] = (*samples); },  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
            1UL);
        const PackageManagerStatusType status = m_ucmStsMap[uid];
        /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
        Log_Info(m_paraRef.log) << "receiving " << uid << " " << static_cast<swupdate::com::UpgradeResultType>(status);
        getEvent().sendEvent(static_cast<std::uint16_t>(0), EventId::EventFunctionManager, std::make_unique<UcmCurrentStatusInd>(uid, static_cast<ARATypes::PackageManagerStatusType>(status)));
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqGetSwClusterInfo(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kPmGetSwClusterInfo) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmGetSwClusterInfoReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmGetSwClusterInfoReq* const ucmreq = static_cast<UcmGetSwClusterInfoReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmGetSwClusterInfoReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    SwClusterInfoVectorType swcinfo;
    const std::unique_ptr<UcmIdList> ucm_list = getUcmIdList();
    for (const auto& id : *ucm_list) {
        const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(id);
        if (proxy != nullptr) {
            STUB;
            auto future = proxy->GetSwClusterInfo();
            // wait_for will return immediately once future is ready
            if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
                Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqGetSwClusterInfo";
                sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
                return;
            }

            const ara::core::Result<ara::ucm::pkgmgr::OutputGetSwClusterInfo, ara::core::ErrorCode> result = future.GetResult();
            if (result.HasValue()) {
                const SwClusterInfoVectorType ucmswinfo = result.Value().swcluster_info;
                std::ignore = swcinfo.insert(swcinfo.cend(), ucmswinfo.cbegin(), ucmswinfo.cend());
            }
        }
    }
    getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmGetSwClusterInfoRes>(UcmId(), swupdate::utl::vectorTypeConvert<SwClusterInfoVectorType, ARATypes::SwClusterInfoVectorType>(swcinfo, &swClusterInfoTypeConvert)));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqGetSwClusterChangeInfo(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kPmGetSwClusterChangeInfo) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmGetSwClusterChangeInfoReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmGetSwClusterChangeInfoReq* const ucmreq = static_cast<UcmGetSwClusterChangeInfoReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmGetSwClusterChangeInfoReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    auto future = proxy->GetSwClusterChangeInfo();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqGetSwClusterChangeInfo";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputGetSwClusterChangeInfo, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        ARATypes::SwClusterInfoVectorType clusterinfo = swupdate::utl::vectorTypeConvert<SwClusterInfoVectorType, ARATypes::SwClusterInfoVectorType>(result.Value().swcluster_info, &swClusterInfoTypeConvert);
        getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmGetSwClusterChangeInfoRes>(ucmreq->getUcmId(), std::move(clusterinfo)));
        return;
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "GetSwClusterChangeInfo no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }

    std::unique_ptr<UcmGetSwClusterChangeInfoRes> resMsg = std::make_unique<UcmGetSwClusterChangeInfoRes>(ucmreq->getUcmId());
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
}

/*void UCMRequesterMgr::reqGetSwClusterDescription(Message& msg)
{
     const  PmGetSwClusterDescriptionReq*   const ucmreq = dynamic_cast<PmGetSwClusterDescriptionReq*>(&msg);
    if (!ucmreq) {
        Log_Error(m_paraRef.log) << "not PmGetSwClusterDescriptionReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (!proxy) {
        // Error Root
        //LOG_ERROR_INTERNAL(ara::ucm::master::utl::InternalErrorEnum::kUcmSubIsNotAvailable);
        getEvent().sendEvent(ucmreq->getSeqId(),
                             EventId::EventFunctionManager,
                             std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kPmGetSwClusterDescription), swupdate::com::ErrorCode::InvalidTransferId));
        return;
    }
    //LOG_PKGM_METHOD_ENTR("UCMRequesterMgr::reqProcessSwPackage");
    auto future = proxy->GetSwClusterDescription();
    auto start = std::chrono::system_clock::now();
    while (true) {
        if (future.wait_for(std::chrono::microseconds(1)) == ara::core::future_status::kReady) {
            break;
        }
        auto end = std::chrono::system_clock::now();
        auto microSeconds = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        if (bSigtermFlg) {
            LOG_ERROR() << "SigTerm at UCMRequesterMgr::waitUcmResult";
            return;
        }
        else if (microSeconds > comApiTimeoutMicroSec) {
            LOG_ERROR() << "Timeout at UCMRequesterMgr::waitUcmResult";
            return;
        }
        else {
            // Do nothing! SCA alarm: AUTOSAR.6.4.2M
        }
    }
    auto result = future.GetResult();
    if (result) {
        //LOG_PKGM_METHOD_VALUE_EXIT("UCMRequesterMgr::reqProcessSwPackage", result);
        SwDescVectorType swcl_desc = result.Value().swclusterdesc_info;
        getEvent().sendEvent(ucmreq->getSeqId(),
                             EventId::EventFunctionManager,
                             static_cast<std::unique_ptr<Message>>(std::make_unique<PmGetSwClusterDescriptionRes>(ucmreq->getUcmId(), std::move(swcl_desc))));
        return;
    }

    // Error Root
    //LOG_PKGM_METHOD_ERROR_EXIT("UCMRequesterMgr::reqProcessSwPackage", result);
    ErrorCode errCode = result.Error();
    getEvent().sendEvent(
        ucmreq->getSeqId(), EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<PmGetSwClusterDescriptionRes>(ucmreq->getUcmId(), std::move(errCode))));
    return;
}*/

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqGetSwPackages(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kPmGetSwPackages) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmGetSwPackagesReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmGetSwPackagesReq* const ucmreq = static_cast<UcmGetSwPackagesReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmGetSwPackagesReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    auto future = proxy->GetSwPackages();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqTransferStart";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputGetSwPackages, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        ARATypes::SwPackageInfoVectorType packages = swupdate::utl::vectorTypeConvert<SwPackageInfoVectorType, ARATypes::SwPackageInfoVectorType>(result.Value().swpackage_info, &swPackageInfoTypeConvert);
        getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmGetSwPackagesRes>(ucmreq->getUcmId(), std::move(packages)));
        return;
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "GetSwPackages no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }
    std::unique_ptr<UcmGetSwPackagesRes> resMsg = std::make_unique<UcmGetSwPackagesRes>(ucmreq->getUcmId());
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqTransferStart(Message& msg)
{
    STUB;
    if (m_parallel) {
        reqTransferStartParallel(msg);
    }
    else {
        reqTransferStartSerial(msg);
    }
}

void UCMRequesterMgr::reqTransferStartSerial(Message& msg)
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
    Log_Debug(m_paraRef.log) << "TransferStart, ucm id: " << ucmreq->getUcmId() << ", size: " << ucmreq->getSize();
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    auto future = proxy->TransferStart(ucmreq->getSize());
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqTransferData";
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

void UCMRequesterMgr::reqTransferStartParallel(Message& msg)
{
    STUB;
    // forward this message to ucmrequester for parallel handling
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
    const EventId eventId = getUcmEvent(ucmreq->getUcmId());
    if (eventId != EventId::EventError) {
        getEvent().sendEvent(ucmreq->getSeqId(), eventId, std::make_unique<UcmTransferStartReq>(ucmreq->getUcmId(), std::move(ucmreq->getSize())));
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqTransferData(Message& msg)
{
    if (m_parallel) {
        reqTransferDataParallel(msg);
    }
    else {
        reqTransferDataSerial(msg);
    }
}

void UCMRequesterMgr::reqTransferDataSerial(Message& msg)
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
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        Log_Error(m_paraRef.log) << "no proxy for ucm id " << ucmreq->getUcmId();
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    incTransferDataCnt();
    auto future = proxy->TransferData(ucmreq->getId(), ucmreq->getData(), ucmreq->getBlockCounter());
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqTransferExit";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }

    const ara::core::Result<ara::ucm::pkgmgr::OutputTransferData, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputTransferData& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequesterMgr::reqTransferData TransferData error: " << static_cast<Int32>(out.error_code)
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

void UCMRequesterMgr::reqTransferDataParallel(Message& msg)
{
    // forward this message to ucmrequester for parallel handling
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
    const EventId eventId = getUcmEvent(ucmreq->getUcmId());
    if (eventId != EventId::EventError) {
        getEvent().sendEvent(ucmreq->getSeqId(), eventId, std::make_unique<UcmTransferDataReq>(ucmreq->getUcmId(), std::move(ucmreq->getId()), std::move(ucmreq->getData()), std::move(ucmreq->getBlockCounter())));
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqTransferExit(Message& msg)
{
    STUB;
    if (m_parallel) {
        reqTransferExitParallel(msg);
    }
    else {
        reqTransferExitSerial(msg);
    }
}

void UCMRequesterMgr::reqTransferExitSerial(Message& msg)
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
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    auto future = proxy->TransferExit(ucmreq->getId());
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqTransferExit";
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
            Log_Error(m_paraRef.log) << "UCMRequesterMgr::reqTransferExit TransferExit error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequesterMgr::reqTransferExit ok";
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

void UCMRequesterMgr::reqTransferExitParallel(Message& msg)
{
    // forward this message to ucmrequester for parallel handling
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
    const EventId eventId = getUcmEvent(ucmreq->getUcmId());
    if (eventId != EventId::EventError) {
        getEvent().sendEvent(ucmreq->getSeqId(), eventId, std::make_unique<UcmTransferExitReq>(ucmreq->getUcmId(), std::move(ucmreq->getId())));
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqDeleteTransfer(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kPmDeleteTransfer) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmDeleteTransferReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmDeleteTransferReq* const ucmreq = static_cast<UcmDeleteTransferReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmDeleteTransferReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    //ApplicationErrorsType retval;
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    std::unique_ptr<UcmDeleteTransferRes> resMsg = std::make_unique<UcmDeleteTransferRes>(ucmreq->getUcmId());
    resMsg->setSeqId(ucmreq->getSeqId());
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    auto future = proxy->DeleteTransfer(ucmreq->getId());
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqDeleteTransfer";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    // retval = static_cast<decltype(retval)>(future.get().error_code); /*PRQA S 0469 ++*/
    // if (retval == ApplicationErrorsType::Ok) {
    //     getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmDeleteTransferRes>(ucmreq->getUcmId()));
    //     return;
    // }
    const ara::core::Result<ara::ucm::pkgmgr::OutputDeleteTransfer, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputDeleteTransfer& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequesterMgr::reqDeleteTransfer DeleteTransfer error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "DeleteTransfer no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }

    resMsg->setErrCode(resCode);
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqProcessSwPackage(Message& msg)
{
    STUB;
    if (m_parallel) {
        reqProcessSwPackageParallel(msg);
    }
    else {
        reqProcessSwPackageSerial(msg);
    }
}

void UCMRequesterMgr::reqProcessSwPackageSerial(Message& msg)
{
    STUB;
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
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    auto future = proxy->ProcessSwPackage(ucmreq->getId());
    // wait_for will return immediately once future is ready
    // Workaround: There is bug in ara::com communication between master and slave: if the method call needs more than 10 minutes, requester
    // never receives the response from provider. We wait less time than otaclient(30 minutes) here, then we won't block revert reqRevertProcessedSwPackages()
    if (future.wait_for(std::chrono::seconds(20 * 60)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at(20 minutes) UCMRequesterMgr::reqProcessSwPackage";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputProcessSwPackage, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputProcessSwPackage& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequesterMgr::reqProcessSwPackage ProcessSwPackage error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequesterMgr::reqProcessSwPackage ok";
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
    getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
}

void UCMRequesterMgr::reqProcessSwPackageParallel(Message& msg)
{
    STUB;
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
    const EventId eventId = getUcmEvent(ucmreq->getUcmId());
    if (eventId != EventId::EventError) {
        getEvent().sendEvent(ucmreq->getSeqId(), eventId, std::make_unique<UcmProcessSwPackageReq>(ucmreq->getUcmId(), std::move(ucmreq->getId())));
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqRevertProcessedSwPackages(Message& msg)
{
    STUB;
    if (m_parallel) {
        reqRevertProcessedSwPackagesParallel(msg);
    }
    else {
        reqRevertProcessedSwPackagesSerial(msg);
    }
}

void UCMRequesterMgr::reqRevertProcessedSwPackagesSerial(Message& msg)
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
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    Log_Info(m_paraRef.log) << ucmreq->getUcmId() << " reverting";
    auto future = proxy->RevertProcessedSwPackages();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::seconds(30 * 60)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at(30 minutes) UCMRequesterMgr::reqRevertProcessedSwPackages";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }

    const ara::core::Result<ara::ucm::pkgmgr::OutputRevertProcessedSwPackages, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputRevertProcessedSwPackages& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequesterMgr::reqRevertProcessedSwPackages RevertProcessedSwPackages error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequesterMgr::reqRevertProcessedSwPackages ok";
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

void UCMRequesterMgr::reqRevertProcessedSwPackagesParallel(Message& msg)
{
    STUB;
    // forward this message to ucmrequester for parallel handling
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
    const EventId eventId = getUcmEvent(ucmreq->getUcmId());
    if (eventId != EventId::EventError) {
        getEvent().sendEvent(ucmreq->getSeqId(), eventId, std::make_unique<UcmRevertProcessedSwPackagesReq>(ucmreq->getUcmId()));
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqGetSwProcessProgress(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kPmGetSwProcessProgress) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmGetSwProcessProgressReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmGetSwProcessProgressReq* const ucmreq = static_cast<UcmGetSwProcessProgressReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmGetSwProcessProgressReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    incSwProcessProgressCnt();
    auto future = proxy->GetSwProcessProgress(ucmreq->getId());
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqCancel";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputGetSwProcessProgress, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        std::uint8_t progress = result.Value().progress;
        getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmGetSwProcessProgressRes>(ucmreq->getUcmId(), progress));
        return;
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "GetSwProcessProgress no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }
    std::unique_ptr<UcmGetSwProcessProgressRes> resMsg = std::make_unique<UcmGetSwProcessProgressRes>(ucmreq->getUcmId());
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqCancel(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kPmCancel) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmCancelReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmCancelReq* const ucmreq = static_cast<UcmCancelReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmCancelReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    // ApplicationErrorsType retval;
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    std::unique_ptr<UcmCancelRes> resMsg = std::make_unique<UcmCancelRes>(ucmreq->getUcmId());
    resMsg->setSeqId(ucmreq->getSeqId());
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        Log_Error(m_paraRef.log) << "ucm proxy for " << ucmreq->getUcmId() << " not ready";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    auto future = proxy->Cancel(ucmreq->getId());
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqRollback";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    // retval = static_cast<decltype(retval)>(future.get().error_code); /*PRQA S 0469 ++*/
    // if (retval == ApplicationErrorsType::Ok) {
    //     getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmCancelRes>(ucmreq->getUcmId()));
    //     return;
    // }
    const ara::core::Result<ara::ucm::pkgmgr::OutputCancel, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputCancel& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequesterMgr::reqCancel OutputCancel error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(resCode);
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "Cancel no value error: " << error;
        // XXX fixme, looks like com changes the error code
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqRollback(Message& msg)
{
    STUB;
    if (m_parallel) {
        reqRollbackParallel(msg);
    }
    else {
        reqRollbackSerial(msg);
    }
}

void UCMRequesterMgr::reqRollbackSerial(Message& msg)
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
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    Log_Info(m_paraRef.log) << ucmreq->getUcmId() << " rollbacking";
    auto future = proxy->Rollback();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqRollback";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputRollback, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputRollback& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequesterMgr::reqRollback OutputRollback error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequesterMgr::reqRollback ok";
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

void UCMRequesterMgr::reqRollbackParallel(Message& msg)
{
    STUB;
    // forward this message to ucmrequester for parallel handling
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
    const EventId eventId = getUcmEvent(ucmreq->getUcmId());
    if (eventId != EventId::EventError) {
        getEvent().sendEvent(ucmreq->getSeqId(), eventId, std::make_unique<UcmRollbackReq>(ucmreq->getUcmId()));
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqActivate(Message& msg)
{
    STUB;
    if (m_parallel) {
        reqActivateParallel(msg);
    }
    else {
        reqActivateSerial(msg);
    }
}

void UCMRequesterMgr::reqActivateSerial(Message& msg)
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
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    Log_Info(m_paraRef.log) << ucmreq->getUcmId() << " activating";
    auto future = proxy->Activate();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqActivate";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputActivate, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputActivate& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequesterMgr::reqActivate OutputActivate error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequesterMgr::reqActivate ok";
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

void UCMRequesterMgr::reqActivateParallel(Message& msg)
{
    STUB;
    // forward this message to ucmrequester for parallel handling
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
    const EventId eventId = getUcmEvent(ucmreq->getUcmId());
    if (eventId != EventId::EventError) {
        getEvent().sendEvent(ucmreq->getSeqId(), eventId, std::make_unique<UcmActivateReq>(ucmreq->getUcmId()));
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqFinish(Message& msg)
{
    STUB;
    if (m_parallel) {
        reqFinishParallel(msg);
    }
    else {
        reqFinishSerial(msg);
    }
}

void UCMRequesterMgr::reqFinishSerial(Message& msg)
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
    const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(ucmreq->getUcmId());
    if (nullptr == proxy) {
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyNotReady);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }

    Log_Info(m_paraRef.log) << ucmreq->getUcmId() << " finishing";

    auto future = proxy->Finish();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::seconds(30 * 60)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout at(30 minutes) UCMRequesterMgr::reqFinish";
        resMsg->setErrCode(swupdate::com::ErrorCode::ProxyCallTimeout);
        getEvent().sendEvent(EventId::EventFunctionManager, std::move(resMsg));
        return;
    }
    const ara::core::Result<ara::ucm::pkgmgr::OutputFinish, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::pkgmgr::OutputFinish& out = result.Value();
        if (out.error_code != ApplicationErrorsType::Ok) {
            Log_Error(m_paraRef.log) << "UCMRequesterMgr::reqFinish OutputFinish error: " << static_cast<Int32>(out.error_code)
                                     << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
        else {
            Log_Info(m_paraRef.log) << "UCMRequesterMgr::reqFinish ok";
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

void UCMRequesterMgr::reqFinishParallel(Message& msg)
{
    STUB;
    // forward this message to ucmrequester for parallel handling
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
    const EventId eventId = getUcmEvent(ucmreq->getUcmId());
    if (eventId != EventId::EventError) {
        getEvent().sendEvent(ucmreq->getSeqId(), eventId, std::make_unique<UcmFinishReq>(ucmreq->getUcmId()));
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqGetHistory(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kPmGetHistory) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmGetHistoryReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmGetHistoryReq* const ucmreq = static_cast<UcmGetHistoryReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmGetHistoryReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    CampaignHistoryType campaignHistory{};
    //auto ucm_list = getUcmIdList();
    // only request the upgrade history for the ucms we are upgrading
    UcmIdList ucmList = ucmreq->getUcmIds();
    if (ucmList.empty()) {
        Log_Info(m_paraRef.log) << "UcmGetHistoryReq ucm id list empty, query all ucms";
        ucmList = *getUcmIdList();
    }
    for (const auto& id : ucmList) {
        Log_Info(m_paraRef.log) << "get history for " << id;
        const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(id);
        if (proxy != nullptr) {
            auto future = proxy->GetHistory(ucmreq->getTimestampGE(), ucmreq->getTimestampLT());
            if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
                Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqGetHistory";
                sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
                return;
            }
            const ara::core::Result<ara::ucm::pkgmgr::OutputGetHistory, ara::core::ErrorCode> result = future.GetResult();
            if (result.HasValue()) {
                const GetHistoryVectorType ucmHistory = result.Value().history;
                std::ignore = campaignHistory.HistoryVector.HistoryVector.insert(campaignHistory.HistoryVector.HistoryVector.cend(), ucmHistory.cbegin(), ucmHistory.cend());
            }
            else {
                // this would terminate the process if it is not an Error
                const ara::core::ErrorCode& error = result.Error();
                Log_Error(m_paraRef.log) << "GetHistory no value error: " << error;
                sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), static_cast<swupdate::com::ErrorCode>(error.Value()));
                return;
            }
        }
    }
    getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmGetHistoryRes>(campaignHistoryTypeConvert(campaignHistory)));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void UCMRequesterMgr::reqGetUpgradeResult(Message& msg)
{
    //STUB;
    if ((msg.getMsgId() != MsgId::kPmGetUpgradeResult) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not UcmGetUpgradeResultReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const UcmGetUpgradeResultReq* const ucmreq = static_cast<UcmGetUpgradeResultReq*>(&msg);
    if (nullptr == ucmreq) {
        Log_Error(m_paraRef.log) << "not UcmGetUpgradeResultReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    UpgradeResultVectorType results;
    //auto ucm_list = getUcmIdList();
    // only request the upgrade result for the ucms we are upgrading
    UcmIdList ucmList = ucmreq->getUcmIds();
    if (ucmList.empty()) {
        Log_Info(m_paraRef.log) << "reqGetUpgradeResult ucm id list empty, query all ucms";
        ucmList = *getUcmIdList();
    }
    for (const auto& id : ucmList) {
        const std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy = getUcm(id);
        if (proxy != nullptr) {
            incUpgradeResultCnt();
            auto future = proxy->CurrentStatus.Get();
            // wait_for will return immediately once future is ready
            if (future.wait_for(std::chrono::microseconds(comApiTimeoutMicroSec)) == ara::core::future_status::timeout) {
                Log_Error(m_paraRef.log) << "Timeout at UCMRequesterMgr::reqGetHistory";
                results.push_back(CM_UpgradeResultType::kInvalid);
                continue;
            }
            const ara::core::Result<PackageManagerStatusType, ara::core::ErrorCode> result = future.GetResult();
            //PackageManagerStatusType status = future.get(); /*PRQA S 0469 ++*/
            if (result.HasValue()) {
                //  @brief FIXME
                //  PackageManagerStatusType is AP enum,we reuse the is field to meet wave3 requirement.
                //  UcmUpgradeResultType this value should same value with the define in the UCM.
                const CM_UpgradeResultType& out = static_cast<CM_UpgradeResultType>(result.Value());
                results.push_back(out);
            }
            else {
                Log_Error(m_paraRef.log) << " CurrentStatus no value " << id;
                results.push_back(CM_UpgradeResultType::kInvalid);
            }
        }
        else {
            Log_Error(m_paraRef.log) << "ucm proxy id " << id << " null";
            results.push_back(CM_UpgradeResultType::kInvalid);
        }
    }
    //Log_Trace(m_paraRef.log) << "upgrade result size" << results.size();
    getEvent().sendEvent(ucmreq->getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmGetUpgradeResultRes>(swupdate::utl::vectorTypeConvert<UpgradeResultVectorType, ARATypes::UpgradeResultVectorType>(results)));
}

std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> UCMRequesterMgr::getUcm(const UcmId& uid)
{
    const std::lock_guard<std::mutex> lock(m_ucmMutex);
    if (m_ucmIdMap.count(uid) != 0UL) {
        const InstanceId sid = m_ucmIdMap[uid];
        return ProxyManager::getInstance(sid);
    }
    else {
        return nullptr;
    }
}

std::unique_ptr<UcmIdList> UCMRequesterMgr::getUcmIdList()
{
    const std::lock_guard<std::mutex> lock(m_ucmMutex);
    std::unique_ptr<UcmIdList> list = std::make_unique<UcmIdList>();
    UcmIdList* const p = list.get();
    std::ignore = std::for_each(m_ucmIdMap.begin(), m_ucmIdMap.end(), [p](const UcmIdMap::value_type& elm) { p->push_back(elm.first); });  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724                                                                                                           // AUTOSAR.0.1.2A
    return list;
}

EventId UCMRequesterMgr::getUcmEvent(const UcmId& uid)
{
    const std::lock_guard<std::mutex> lock(m_ucmMutex);
    const auto it = m_ucmEventMap.find(uid);
    if (it != m_ucmEventMap.end()) {
        return it->second;
    }
    Log_Error(m_paraRef.log) << "can not find event id for " << uid;
    return EventId::EventError;
}

void UCMRequesterMgr::sendError(swupdate::com::MsgId msgId, swupdate::com::SeqId seqId, swupdate::com::DstEventId dstId, swupdate::com::ErrorCode code)
{
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    getEvent().sendEvent(seqId, dstId, std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msgId), code));
}
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
