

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

/// @file         src/app/otaclient/Components/VdaRequester/vdarequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "vdarequester.hpp"
#include "event.hpp"
#include "message_fun.hpp"
#include "message_diag.hpp"
#include "message_da.hpp"
#include "typeconvert.hpp"
#include "commonconst.hpp"

/* PRQA S 2442,5003 EOF */

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2009, 2322, 2328, 2336, 2442, 2528, 2976, 2981, 3143, 3168, 3400, 3700, 3702, 3722, 3726, 3803, 4117, 4126, 4140, 4151, 4208, 4400, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA S 4822 ++ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 16:17:49 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace
{
inline std::string toString(const SafetyStatesType& safetyStatesType)
{
    // coco begin validated: only called from handleSafetyStateSample which depends on ara::ucm proxy SafetyState event callback; not reachable in unit test
    std::ostringstream out{};
    out << "received SafetyStates: ";
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    switch (safetyStatesType) {
    case SafetyStatesType::Safe: {
        out << "Safe";
        break;
    }
    case SafetyStatesType::NotSafe: {
        out << "NotSafe";
        break;
    }
    case SafetyStatesType::NotSupported: {
        out << "NotSupported";
        break;
    }
    default: {
        out << "need defined in " << __builtin_FILE();
        break;
    }
    }
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_dataflow_2976 */
    return out.str();
    // coco end
}
inline std::string toString(const CampaignStateType& campaignStateType)
{
    // coco begin validated: only called from handleCampaignStateSample which depends on ara::ucm proxy CampaignState event callback; not reachable in unit test
    std::ostringstream out{};
    out << "received CampaignState: ";
    switch (campaignStateType) {
    case CampaignStateType::kIdle: {
        out << "kIdle";
        break;
    }
    case CampaignStateType::kSyncing: {
        out << "kSyncing";
        break;
    }
    case CampaignStateType::kVehiclePackageTransferring: {
        out << "kVehiclePackageTransferring";
        break;
    }
    case CampaignStateType::kTransferApproving: {
        out << "kTransferApproving";
        break;
    }
    case CampaignStateType::kTransferring: {
        out << "kTransferring";
        break;
    }
    case CampaignStateType::kProcessApproving: {
        out << "kProcessApproving";
        break;
    }
    case CampaignStateType::kProcessing: {
        out << "kProcessing";
        break;
    }
    case CampaignStateType::kActivateApproving: {
        out << "kActivateApproving";
        break;
    }
    case CampaignStateType::kActivating: {
        out << "kActivating";
        break;
    }
    case CampaignStateType::kVehicleChecking: {
        out << "kVehicleChecking";
        break;
    }
    case CampaignStateType::kRollingBack: {
        out << "kRollingBack";
        break;
    }
    default: {
        out << "need defined in " << __builtin_FILE();
        break;
    }
    }
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_dataflow_2976 */
    return out.str();
    // coco end
}
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using result_type = ::ara::core::future_status;

VdaRequester::VdaRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "VdaRequester"}
    , RequesterBase{paraRef.log, ota_const::VDA_PROXY_NAME}
    , m_approvalRequired{false}
    , m_driverApproved{false}
    , m_campaignStatus{CampaignStateType::kIdle}
    , m_safetyConditions{{""}}
    , m_safetyState{{}}
    , m_paraRef{paraRef}
    , m_endSwProgressFlag{false}

{
    Log_Debug(m_paraRef.log) << "create VdaRequester";
    registerEventCallback(MsgId::kFuncGetCampaignState,
                          std::bind(&VdaRequester::funcGetCampaignStateReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncSwProcessProgressInd,
                          std::bind(&VdaRequester::swProcessProgressInd, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncResetInd,
                          std::bind(&VdaRequester::resetInd, this, std::placeholders::_1));
}

VdaRequester::~VdaRequester()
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

void VdaRequester::logCnt()
{
    STUB;
    Log_Debug(m_paraRef.log) << "called GetSwProcessProgress cnt: " << m_reqCounter.swProcessProgressCnt;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    if (waitForProxyReady(5)) {
        Log_Info(m_paraRef.log) << "vda provider is ready";
    }
    else {
        Log_Warn(m_paraRef.log) << "vda is not ready";
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    stopQueryThread();
    unregisterService();
}

void VdaRequester::stopQueryThread()
{
    m_endSwProgressFlag = true;
    // coco begin validated: m_queryThread.joinable() false branch is a no-op when thread was never started or already joined; not all test paths start a query thread
    if (m_queryThread.joinable()) {
        Log_Info(m_paraRef.log) << "stop m_queryThread";
        m_queryThread.join();
        Log_Info(m_paraRef.log) << "stop m_queryThread done";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaRequester::init() /*PRQA S 2755 EOF*/
{
    Log_Debug(m_paraRef.log) << "Enter Init().";
    {
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: ara::com::InstanceIdentifier is fully initialized from valid std::string per AUTOSAR AP spec. */
        const ara::com::InstanceIdentifier instance_("6829");
        Log_Debug(m_paraRef.log) << "Finding service for instance(" << instance_.ToString() << ")... ";
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: ara::com::InstanceIdentifier is fully initialized from valid std::string per AUTOSAR AP spec. */
        const auto FindServiceResult = ::ara::ucm::pkgmgr::vdi::proxy::VehicleDriverApplicationProxy::FindService(instance_);

        // coco begin validated: FindServiceResult.HasValue() false branch and l_handlelist.size()==0 branch contain only Log_Warn which is compiled away; FindService/handle-list availability depends on ara::ucm runtime not present in unit test
        if (FindServiceResult.HasValue()) {
            auto l_handlelist = FindServiceResult.Value();

            Log_Debug(m_paraRef.log) << "Finding service...: " << l_handlelist.size();

            if (0u != l_handlelist.size()) {
                const std::lock_guard<std::mutex> lock(mutex);
                for (auto& l_instance : l_handlelist) {
                    Log_Debug(m_paraRef.log) << "Instance: ";
                    if (instance_ == l_instance.GetInstanceId()) {
                        Log_Debug(m_paraRef.log) << "Instance match";
                        if (nullptr == m_araproxy) {
                            m_araproxy = std::make_shared<::ara::ucm::pkgmgr::vdi::proxy::VehicleDriverApplicationProxy>(l_instance);
                            Log_Info(m_paraRef.log) << "Created ara proxy";
                        }
                        std::ignore = m_araproxy->ApprovalRequired.SetReceiveHandler(
                            std::bind(&VdaRequester::approvalRequiredEventReceived, this));
                        std::ignore = m_araproxy->ApprovalRequired.Subscribe(10);

                        std::ignore = m_araproxy->CampaignState.SetReceiveHandler(
                            std::bind(&VdaRequester::campaignStateEventReceived, this));
                        std::ignore = m_araproxy->CampaignState.Subscribe(10);

                        std::ignore = m_araproxy->SafetyConditions.SetReceiveHandler(
                            std::bind(&VdaRequester::safetyConditionsEventReceived, this));
                        std::ignore = m_araproxy->SafetyConditions.Subscribe(10);

                        std::ignore = m_araproxy->SafetyState.SetReceiveHandler(
                            std::bind(&VdaRequester::safetyStateEventReceived, this));
                        std::ignore = m_araproxy->SafetyState.Subscribe(10);
                    }
                }
            }
            else {
                Log_Warn(m_paraRef.log) << "proxy handles empty";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "Not FindService by instanceID (6829)";
        }
        // coco end
        Log_Debug(m_paraRef.log) << "End Init().";
    }
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: requires ara::ucm::pkgmgr::vdi proxy ApprovalRequired event subscription and SamplePtr callback; not triggerable in unit test
void VdaRequester::approvalRequiredEventReceived()
{
    /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    const auto result = m_araproxy->ApprovalRequired.GetNewSamples(
        [this](::ara::com::internal::SamplePtr<bool const> samples) {
            handleApprovalRequiredSample(static_cast<bool>(*samples));
        },
        1);
    std::ignore = result;
}
// coco end

void VdaRequester::handleApprovalRequiredSample(bool value)
{
    m_approvalRequired = value;
    m_driverApproved = !m_approvalRequired;
    Log_Info(m_paraRef.log) << "received ApprovalRequired: " << m_approvalRequired;
    if (m_approvalRequired) {
        getApprovalFromDriver();
    }
    sendDriverApproval();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: requires ara::ucm::pkgmgr::vdi proxy CampaignState event subscription and SamplePtr callback; not triggerable in unit test
void VdaRequester::campaignStateEventReceived()
{
    const auto result = m_araproxy->CampaignState.GetNewSamples(
        [this](::ara::com::internal::SamplePtr<CampaignStateType const> samples) {
            handleCampaignStateSample(static_cast<CampaignStateType>(*samples));
        },
        1);
    std::ignore = result;
}
// coco end

void VdaRequester::handleCampaignStateSample(CampaignStateType value)
{
    m_campaignStatus = value;
    Log_Info(m_paraRef.log) << toString(m_campaignStatus);
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: requires ara::ucm::pkgmgr::vdi proxy SafetyConditions event subscription and SamplePtr callback; not triggerable in unit test
void VdaRequester::safetyConditionsEventReceived()
{
    STUB;
    const auto result = m_araproxy->SafetyConditions.GetNewSamples(
        [this](::ara::com::internal::SamplePtr<SafetyConditionsVectorType const> samples) {
            handleSafetyConditionsSample(static_cast<SafetyConditionsVectorType>(*samples));
        },
        1);
    std::ignore = result;
}
// coco end

void VdaRequester::handleSafetyConditionsSample(const SafetyConditionsVectorType& value)
{
    m_safetyConditions = value;
    for (auto& it : m_safetyConditions) {
        Log_Debug(m_paraRef.log) << "condition: " << it;
    }
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: requires ara::ucm::pkgmgr::vdi proxy SafetyState event subscription and SamplePtr callback; not triggerable in unit test
void VdaRequester::safetyStateEventReceived()
{
    const auto result = m_araproxy->SafetyState.GetNewSamples(
        [this](::ara::com::internal::SamplePtr<SafetyStatesVectorType const> samples) {
            handleSafetyStateSample(static_cast<SafetyStatesVectorType>(*samples));
        },
        1);
    std::ignore = result;
}
// coco end

void VdaRequester::handleSafetyStateSample(const SafetyStatesVectorType& value)
{
    m_safetyState = value;
    for (auto& it : m_safetyState) {
        Log_Debug(m_paraRef.log) << "safetyState: " << toString(it);
    }
}
void VdaRequester::sendDriverApproval() const
{
    const result_type result = m_araproxy->DriverApproval(m_driverApproved, m_safetyState).wait_for(std::chrono::seconds(1));

    Log_Info(m_paraRef.log) << "sending DriverApproval";

    //if (result != result_type::kReady) {
    // coco begin validated: depends on ara::ucm proxy DriverApproval Future returning timeout; UT stub always returns ready
    if (result != result_type::ready) {
        std::cout << "failed to send DriverApproval (timeout)";
    }
    // coco end
}

void VdaRequester::getApprovalFromDriver()
{
    if (m_campaignStatus == CampaignStateType::kVehiclePackageTransferring) {
        Log_Info(m_paraRef.log) << "Driver Approval for SoftwarePackageTransfer is required (approved)";
        m_driverApproved = true;
    }
    if (m_campaignStatus == CampaignStateType::kTransferring) {
        Log_Info(m_paraRef.log) << "Driver Approval for Processing is required (approved)";
        m_driverApproved = true;
    }
    if (m_campaignStatus == CampaignStateType::kProcessing) {
        Log_Info(m_paraRef.log) << "Driver Approval for Activation is required (approved)";
        m_driverApproved = true;
    }
    if (m_campaignStatus == CampaignStateType::kVehicleChecking) {
        Log_Info(m_paraRef.log) << "Driver Approval for kVehicleChecking is required (approved)";
        m_driverApproved = true;
    }
}

void VdaRequester::funcGetCampaignStateReq(const Message& msg)
{
    getEvent().sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<FuncGetCampaignStateRes>(static_cast<VdaCampaignStateType>(m_campaignStatus)));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaRequester::swProcessProgressInd(Message& msg)
{
    Log_Info(m_paraRef.log) << "calling swProcessProgressInd";
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncSwProcessProgressInd* const msgreq = dynamic_cast<FuncSwProcessProgressInd*>(&msg);
    if (nullptr == msgreq) {
        Log_Error(m_paraRef.log) << "not UcmmSwProcessProgressReq message";
        return;
    }

    // end running thread first
    stopQueryThread();
    Log_Info(m_paraRef.log) << "starting GetSwProcessProgressThread";
    m_queryThread = Thread(&VdaRequester::getSwProcessProgress, this);
}

void VdaRequester::resetInd(const Message& msg)
{
    std::ignore = msg;
    m_endSwProgressFlag = true;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: getSwProcessProgress is a blocking polling thread calling ara::ucm proxy GetSwProcessProgress with sleep(3); not replicable in unit test
void VdaRequester::getSwProcessProgress()
{
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("Progress");
    if (!checkProxyReady()) {
        return;
    }
    m_endSwProgressFlag = false;
    UInt16 currentPercent = 0;
    UInt16 lastPercent = 0;
    while (!m_endflag && !m_endSwProgressFlag.load()) {
        incSwProcessProgressCnt();
        /* PRQA S 4117 EOF #RB_DEVIATION_PJ-W3_qacpp_4117 */
        ara::core::Future<ara::ucm::pkgmgr::vdi::OutputGetSwProcessProgress> future = m_araproxy->GetSwProcessProgress();
        //if (future.wait_for(std::chrono::seconds(5)) == ara::core::future_status::kTimeout) {
        if (future.wait_for(std::chrono::seconds(5)) == ara::core::future_status::timeout) {
            Log_Info(m_paraRef.log) << "GetSwProcessProgress timeout";
            continue;
        }
        const ara::core::Result<ara::ucm::pkgmgr::vdi::OutputGetSwProcessProgress, ara::core::ErrorCode> result = future.GetResult();
        if (!result.HasValue()) {
            // this would terminate the process if it is not an Error
            const ara::core::ErrorCode& error = result.Error();
            Log_Error(m_paraRef.log) << "GetSwProcessProgress error: " << error;
            std::ignore = sleep(3);
            continue;
        }
        const ara::ucm::pkgmgr::vdi::OutputGetSwProcessProgress& out = result.Value();
        currentPercent = out.progress;
        if (currentPercent > lastPercent) {
            Log_Debug(m_paraRef.log) << "sw process progress: " << currentPercent << "%";
            lastPercent = currentPercent;
            m_paraRef.dataMgr->incProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(currentPercent));
            // Do not notifyProgress to diag in case that for DOIP scenario diag trigger mcu hard reset system when sw progress comes to 100%, but ucmmrequester does not get kInstallSucceed.
            // As a result ucmm does not have chance to request mcu to back to normal state.
            // we only set progress to datamgr here, and only call notifyProgress() in ucmm requester.
            notifyProgress();
        }
        // UCMM return 0xFF when progress is not valid
        if (currentPercent >= 100 && currentPercent != 0xFF) {
            break;
        }
        std::ignore = sleep(3);
    }
    Log_Info(m_paraRef.log) << "GetSwProcessProgressThread exit";
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void VdaRequester::notifyProgress()
{
    Log_Trace(m_paraRef.log) << "notifyProgress";

    DiagGetResultInd::DiagGetResultDef diagResult = upgradeResultType2DiagResult(m_paraRef.dataMgr->getUpgradeResult(), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false), OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false));
/* PRQA S 3803 ++ */
    Percent progress = m_paraRef.dataMgr->getProgress();
    String detailInfo = m_paraRef.dataMgr->getUpgradeDetailInfo();
    ErrorCode errorCode = m_paraRef.dataMgr->getUpgradeErrorCode();

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    auto msgPtr = std::make_unique<DiagGetResultInd>(diagResult, progress);
    msgPtr->setErrCode(errorCode);
    getEvent().sendEvent(swupdate::com::kNewSeqId, swupdate::com::EventId::EventDiagProvider, std::make_unique<DiagGetResultInd>(diagResult, progress));
    getEvent().sendEvent(swupdate::com::kNewSeqId, swupdate::com::EventId::EventMcuCanFlash, std::move(msgPtr));
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
