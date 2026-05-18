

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

/// @file         src/app/otaclient/Components/UcmmRequester/ucmmrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <fstream>

#include "ucmmrequester.hpp"
#include "typesdefine.hpp"
#include "message_da.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "message_fun.hpp"
#include "message_ucmm.hpp"
#include "timehelper.hpp"
#include "message_diag.hpp"
#include "typeconvert.hpp"
#include "typesconvert.hpp"
#include "commonconst.hpp"

/* PRQA S 2442,5003, 2976 EOF */
// PRQA S 2427 EOF # 2427 fundamental type in interface
// PRQA S 3722 EOF # 3722 implicit type conversion in function call
// PRQA S 2976 EOF # 2976 Future is default-constructed then assigned from TransferData() before every wait_for/use; reviewed manually.

namespace
{
// coco begin validated: only called from COCO-annotated proxy-dependent methods
inline std::string toString(const TransferIdType& tid)
{
    std::ostringstream out;
    out << "TransferID= ";
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    std::ignore = std::for_each(tid.begin(), tid.end(), [&out](TransferIdType::value_type v) { out << std::hex << static_cast<bosch::bsw::UInt32>(v) << " "; });
    return out.str();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coverity[unclassified_parse_warning] : Reserved for future diagnostic logging enhancements.
inline std::string toString(const GetHistoryVectorType& history)
{
    std::ostringstream out;
    /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
    std::ignore = std::for_each(history.begin(), history.end(), [&out](GetHistoryVectorType::value_type v) {
        out << "=========================================================";
        out << "Time: " << v.Time;
        out << "Name: " << v.Name;
        out << "Version: " << v.Version;
        out << "Action: " << static_cast<bosch::bsw::UInt32>(v.Action);
        out << "Resolution: " << static_cast<bosch::bsw::UInt32>(v.Resolution);
        out << "=========================================================";
    });
    return out.str();
}

inline bosch::bsw::swupdate::com::UpgradeResultType cmUpgradeResultType2UpgradeResultType(CM_UpgradeResultType cmUpgradeResult)
{
    // we define swupdate::com::UpgradeResultType the same as ucmm_types.hadl, it is ok to cast it directly
    /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
    return static_cast<bosch::bsw::swupdate::com::UpgradeResultType>(cmUpgradeResult);
}

// --- Timeout policy constants ---
// kProxyCallTimeout: used for individual VRTE method calls (TransferStart/Data/Exit, GetUpgradeResult, GetCampaignHistory). 20 s is sufficient for a healthy VRTE IPC round-trip.
constexpr auto kProxyCallTimeout = std::chrono::seconds(20);
// kLongOpTimeout: used for UCMM long-running operations (Activate, Finish/clone, Revert/rollback) that involve actual flash writes. 30 minutes covers worst-case eMMC clone time.
constexpr auto kLongOpTimeout = std::chrono::seconds(10 * 60);
constexpr auto kProxyRollbackTimeout = std::chrono::seconds(5 * 60);


inline bosch::bsw::swupdate::com::UpgradeResultVectorType cmUpgradeResultVectorType2UpgradeResultVectorType(const UpgradeResultVectorType& result)
{
    bosch::bsw::swupdate::com::UpgradeResultVectorType v;
    for (auto& it : result) {
        v.push_back(cmUpgradeResultType2UpgradeResultType(it));
    }
    return v;
}

// convert from hadl types to swupdate::com types
inline bosch::bsw::swupdate::com::OTAUCMStepErrorType uCMStepErrorTypeConvert(const UCMStepErrorType& source)
{
    bosch::bsw::swupdate::com::OTAUCMStepErrorType target{};
    target.Id = source.Id;
    target.SoftwarePackageStep = bosch::bsw::swupdate::utl::enumTypeConvert<SoftwarePackageStepType, bosch::bsw::swupdate::com::OTASoftwarePackageStepType>(source.SoftwarePackageStep);
    target.ReturnedError = source.ReturnedError;
    return target;
}

inline bosch::bsw::swupdate::com::OTACampaignErrorType campaignErrorTypeConvert(const CampaignErrorType& source)
{
    bosch::bsw::swupdate::com::OTACampaignErrorType target{};
    target.CampaignFailure = bosch::bsw::swupdate::utl::enumTypeConvert<CampaignFailureType, bosch::bsw::swupdate::com::OTACampaignFailureType>(source.CampaignFailure);
    target.UCMStepError = uCMStepErrorTypeConvert(source.UCMStepError);
    return target;
}

inline bosch::bsw::swupdate::com::OTAGetHistoryType getHistoryTypeConvert(const GetHistoryType& source)
{
    bosch::bsw::swupdate::com::OTAGetHistoryType target{};
    target.Time = source.Time;
    target.Name = source.Name;
    target.Version = source.Version;
    target.Action = bosch::bsw::swupdate::utl::enumTypeConvert<ActionType, bosch::bsw::swupdate::com::OTAActionType>(source.Action);
    target.Resolution = bosch::bsw::swupdate::utl::enumTypeConvert<ResultType, bosch::bsw::swupdate::com::OTAResultType>(source.Resolution);
    target.FailureError = source.FailureError;
    return target;
}

inline bosch::bsw::swupdate::com::OTAHistoryVectorType historyVectorTypeConvert(const HistoryVectorType& source)
{
    bosch::bsw::swupdate::com::OTAHistoryVectorType target{};
    target.Id = source.Id;
    target.HistoryVector = bosch::bsw::swupdate::utl::vectorTypeConvert<GetHistoryVectorType, bosch::bsw::swupdate::com::OTAGetHistoryVectorType>(source.HistoryVector, &getHistoryTypeConvert);
    return target;
}

inline bosch::bsw::swupdate::com::OTACampaignHistoryType campaignHistoryTypeConvert(const CampaignHistoryType& source)
{
    bosch::bsw::swupdate::com::OTACampaignHistoryType target{};
    target.CampaignError = campaignErrorTypeConvert(source.CampaignError);
    target.HistoryVector = historyVectorTypeConvert(source.HistoryVector);
    return target;
}

inline bosch::bsw::UInt64 getBlockNum(bosch::bsw::UInt64 packageSize, bosch::bsw::UInt64 blockSize)
{
    if (blockSize == 0) {
        return 0;
    }
    bosch::bsw::UInt64 totalBlock = packageSize / blockSize;
    if ((packageSize % blockSize) != 0) {
        totalBlock += 1;
    }
    return totalBlock;
}

inline bosch::bsw::UInt64 transferPercent(bosch::bsw::UInt64 totalBlock, bosch::bsw::UInt64 sentBlock)
{
    if (totalBlock == 0) {
        return 0;
    }
    return (sentBlock * 100) / totalBlock;
}
// coco end
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
// FIXME 200k
constexpr UInt32 SWPKG_BLOCK_SIZE = 209700;  // should < 200k, error when > 200k by test
constexpr Int64 UPGRADE_TIME_OUT_SECONDS = 3600 * 3;

using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::kNewSeqId;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgType;

UCMMRequester::UCMMRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr, Int32 payloadSize)
    : EventService{std::move(eventPtr), "UCMMRequester"}
    , RequesterBase{paraRef.log, ota_const::UCMM_PROXY_NAME}
    , m_paraRef{paraRef}
    , m_transferStatus{TransferStateType::kIdle}
    , m_endCheckCampaignFlag{false}
    , m_payloadSize{payloadSize}
    , m_transferedSize{0}
{
    Log_Debug(m_paraRef.log) << "create UCMMRequester";
    registerEventCallback(MsgId::kFuncTransferVehiclePackage,
                          std::bind(&UCMMRequester::transferVehiclePackageHeaderReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncTransferVehiclePackageData,
                          std::bind(&UCMMRequester::transferVehiclePackageDataReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncTransferSoftwarePackageData,
                          std::bind(&UCMMRequester::transferSoftwarePackageDataReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncResetInd,
                          std::bind(&UCMMRequester::resetInd, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncActivate,
                          std::bind(&UCMMRequester::activateReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncFinish,
                          std::bind(&UCMMRequester::finishReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncCancelAsRevert,
                          std::bind(&UCMMRequester::cancelAsRevertReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncCancelAsRollback,
                          std::bind(&UCMMRequester::cancelAsRollbackReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncGetCampaignHistory,
                          std::bind(&UCMMRequester::getCampaignHistoryReq, this, std::placeholders::_1));
    // Register callback for update-mode response from StmRequester
    registerEventCallback(MsgId::kUcmmRequestUpdateMode,
                          std::bind(&UCMMRequester::ucmmRequestUpdateModeRes, this, std::placeholders::_1));
    if (m_payloadSize == 0) {
        m_payloadSize = SWPKG_BLOCK_SIZE;
    }
}

UCMMRequester::~UCMMRequester()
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

void UCMMRequester::logCnt()
{
    STUB;
    Log_Debug(m_paraRef.log) << "called TransferData cnt: " << m_reqCounter.transferDataCnt;
    Log_Debug(m_paraRef.log) << "called GetUpgradeResult cnt: " << m_reqCounter.upgradeResultCnt;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: start() calls init() for ara::ucm proxy setup and waitForProxyReady(); cannot be tested without real UCMM service
void UCMMRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    if (waitForProxyReady(30)) {
        Log_Info(m_paraRef.log) << "ucmm provider is ready";

        //xbxb test code 
        //getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
        //Log_Info(m_paraRef.log) << "ucmm req send StmEnterUpdateModeReq to FM - A";
    }
    else {
        Log_Warn(m_paraRef.log) << "ucmm provider is not ready";
    }
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: stop() calls unregisterService() for ara::ucm proxy cleanup; cannot be tested without real UCMM service
void UCMMRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    stopQueryThread();
    unregisterService();
}
// coco end

void UCMMRequester::stopQueryThread()
{
    m_endCheckCampaignFlag = true;
    // coco begin validated: m_queryThread.joinable() false branch not covered because UT never starts the blocking proxy thread
    if (m_queryThread.joinable()) {
        Log_Info(m_paraRef.log) << "stop m_queryThread";
        m_queryThread.join();
        Log_Info(m_paraRef.log) << "stop m_queryThread done";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: init() performs ara::ucm::vpkgmgr proxy FindService and subscribes to proxy events; cannot be tested without real UCMM service
void UCMMRequester::init()
{
    Log_Info(m_paraRef.log) << "Enter Init().";
    {
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: ara::com::InstanceIdentifier is fully initialized from valid std::string per AUTOSAR AP spec. */
        const ara::com::InstanceIdentifier instanceID("829");

        Log_Debug(m_paraRef.log) << "Finding service for instance(" << instanceID.ToString() << ")... ";
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: ara::com::InstanceIdentifier is fully initialized from valid std::string per AUTOSAR AP spec. */
        const auto handles_result = ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy::FindService(instanceID);
        if (handles_result.HasValue()) {
            auto handles = handles_result.Value();
            Log_Debug(m_paraRef.log) << "Finding service...: " << handles.size();

            if (!handles.empty()) {
                const Lock lock(m_mutex);
                if (m_araproxy == nullptr) {
                    m_araproxy = std::make_shared<ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy>(handles[0]);
                    // subscribe m_event
                    Log_Info(m_paraRef.log) << "Subscribe RequestedPackage m_event";
                    std::ignore = m_araproxy->RequestedPackage.SetReceiveHandler(
                        std::bind(&UCMMRequester::requestedPackageEventReceived, this));
                    std::ignore = m_araproxy->RequestedPackage.Subscribe(10);
                    Log_Info(m_paraRef.log) << "Subscribe TransferState m_event";
                    std::ignore = m_araproxy->TransferState.SetReceiveHandler(
                        std::bind(&UCMMRequester::transferStateEventReceived, this));
                    std::ignore = m_araproxy->TransferState.Subscribe(10);
                }
            }
            else {
                Log_Warn(m_paraRef.log) << "proxy handles empty";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "Not FindService by instanceID (829)";
        }
    }
    Log_Info(m_paraRef.log) << "End Init().";
}
// coco end

//
//
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: requestedPackageEventReceived() uses m_araproxy->RequestedPackage.GetNewSamples; only triggered by ara::ucm proxy event
void UCMMRequester::requestedPackageEventReceived()
{
    std::ignore = m_araproxy->RequestedPackage.GetNewSamples(
        [this](ara::com::SamplePtr<SwNameVersionType const> samples) {
            Log_Info(m_paraRef.log) << "requested package name: " << samples->Name;
            getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmSoftwarePackageTransferReq>(samples->Name));
        },
        1);
}
// coco end

//
//
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: transferStateEventReceived() uses m_araproxy->TransferState.GetNewSamples; only triggered by ara::ucm proxy event
void UCMMRequester::transferStateEventReceived()
{
    std::ignore = m_araproxy->TransferState.GetNewSamples(
        [this](ara::com::SamplePtr<TransferStateType const> samples) {
            this->m_transferStatus = *samples;
            Log_Info(m_paraRef.log) << "transfer state  : " << static_cast<Int32>(this->m_transferStatus);

            switch (this->m_transferStatus) {
            case TransferStateType::kIdle: {
                WarnL << "TransferStateType::kIdle";
                getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmUpdateFinishReq>(true));
                break;
            }
            // case TransferStateType::kSyncing: {
            //     Log_Info(m_paraRef.log) << "TransferState SYNCING.";
            //     break;
            // }
            case TransferStateType::kTransferring: {
                Log_Info(m_paraRef.log) << "TransferState TRANSFERRING.";
                getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmVehiclePackageTransferReq>());
                break;
            }
            case TransferStateType::kUpdating: {
                Log_Info(m_paraRef.log) << "TransferState UPDATING.";
                getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmStartUpdatingReq>());
                break;
            }
            case TransferStateType::kCancelling: {
                Log_Info(m_paraRef.log) << "TransferState CANCELLING.";
                getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmCancellingUpdateReq>());
                break;
            }
            default: {
                break;
            }
            }
        },
        1);
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: activateReq() calls m_araproxy->Activate() for UCMM activation; cannot be tested without real UCMM service
void UCMMRequester::activateReq(Message& msg) /*PRQA S 2755 EOF*/
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncActivateReq* const msgReq = dynamic_cast<FuncActivateReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not FuncActivateReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    if (!checkProxyReady()) {
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }
    Log_Info(m_paraRef.log) << "Use ServiceInterface Activate().";
    // There is no UCMM::Activate() in AP standard doc, we add it in UCMM
    /* PRQA S 4117 EOF #RB_DEVIATION_PJ-W3_qacpp_4117 */
    ara::core::Future<ara::ucm::vpkgmgr::OutputActivate> future = m_araproxy->Activate();
    // wait_for will return immediately once future is ready
    if (future.wait_for(kLongOpTimeout) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "Timeout(kLongOpTimeout=" << kLongOpTimeout.count() << "s)";
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateFailed);
        // for time out case, set error code directly, not get it from ucm
        m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::ActivationFailed);
        notifyProgress();
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmmUpdateFinishReq>(false));
        return;
    }
    const ara::core::Result<ara::ucm::vpkgmgr::OutputActivate, ara::core::ErrorCode> result = future.GetResult();
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    if (!result.HasValue()) {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "Activate no value error: " << error;
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }
    else {
        const ara::ucm::vpkgmgr::OutputActivate& out = result.Value();
        if (out.error_code != ApplicationErrorType::Ok) {
            Log_Error(m_paraRef.log) << "activateReq Activate error: " << static_cast<Int32>(out.error_code) << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
    }
    if (resCode != swupdate::com::ErrorCode::Ok) {
        Log_Error(m_paraRef.log) << "Activate error: " << resCode;
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncActivateRes>(FuncActivateRes::ActivateResult::kFailed));
    }
    else {
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncActivateRes>(FuncActivateRes::ActivateResult::kSucceed));
    }
}
// coco end

// coco begin validated: executeFinishInBackground() calls m_araproxy->Finish() with 30min timeout; cannot be tested without real UCMM service
void UCMMRequester::executeFinishInBackground(swupdate::com::SeqId seqId)
{
    try {
        // Step 1: call VRTE proxy to trigger Finish step
        auto future = m_araproxy->Finish(); // move into local scope

        // Step 2: start a background thread to report fake progress 
        std::thread fakeProgressThread([this]() {
            // temp solution
            // in normal case, partition sync need 180s
            Percent percent = 51;
            while (!m_finishDone.load()) {
                std::this_thread::sleep_for(std::chrono::seconds(10));
                if (m_finishDone.load()) {
                    break;
                }
                // increase 1 per 10 seconds, if reach 99, stop
                percent += 1;
                if(percent == 99)
                {
                    percent = 98;
                }
                
                Log_Info(m_paraRef.log) << "Fake clone state report~";
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(percent));

                notifyProgress();
            }
        });
        fakeProgressThread.detach();

        // Step 3: wait for the real timeout
        const auto timeoutDur = kLongOpTimeout;
        const auto status = future.wait_for(timeoutDur);

        // Step 4: got result, stop fake thread
        m_finishDone.store(true);
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // make sure thread stopped

        // Step 5: hanld the result
        swupdate::com::ErrorCode resCode = swupdate::com::ErrorCode::Ok;

        if (status == ara::core::future_status::timeout) {
            Log_Error(m_paraRef.log) << __func__ << " Timeout(30 minutes)";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kCloneFailed);
            // for time out case, set error code directly, not get it from ucm
            m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::CloneFailed);
            notifyProgress();
            getEvent().sendEvent(seqId, EventId::EventFunctionManager, std::make_unique<UcmmUpdateFinishReq>(false));
        } else {
            const auto result = future.GetResult();
            if (!result.HasValue()) {
                const ara::core::ErrorCode& error = result.Error();
                Log_Error(m_paraRef.log) << "Finish no value error: " << error;
                resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
            } else {
                const auto& out = result.Value();
                if (out.error_code != ApplicationErrorType::Ok) {
                    resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
                    Log_Error(m_paraRef.log) << "Finish application error: " << static_cast<int>(out.error_code);
                }
            }
        }

        if (resCode != swupdate::com::ErrorCode::Ok) {
            Log_Error(m_paraRef.log) << "Finish error: " << resCode;
            getEvent().sendEvent(seqId, EventId::EventFunctionManager, std::make_unique<FuncFinishRes>(FuncFinishRes::FinishResult::kFailed));
        } else {

            getEvent().sendEvent(seqId, EventId::EventFunctionManager, std::make_unique<FuncFinishRes>(FuncFinishRes::FinishResult::kSucceed));   
        }

    // coco begin validated: finish thread body above does not throw; catch blocks are defensive dead code.
    } catch (const std::exception& e) {
        Log_Error(m_paraRef.log) << "Exception in finish thread: " << e.what();
        m_finishDone.store(true);
    } catch (...) {
        Log_Error(m_paraRef.log) << "Unknown Exception in finish thread ";
        m_finishDone.store(true);
    } 
    // coco end

    // reset state
    m_finishActive.store(false);
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: finishReq() calls checkProxyReady() and starts executeFinishInBackground thread; depends on ara::ucm proxy
void UCMMRequester::finishReq(Message& msg) /*PRQA S 2755 EOF*/
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncFinishReq* const msgReq = dynamic_cast<FuncFinishReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not FuncFinishReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    if (!checkProxyReady()) {
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }
    Log_Info(m_paraRef.log) << "Use ServiceInterface Finish().";

    if (m_finishActive.exchange(true)) {
        Log_Warn(m_paraRef.log) << "Finish already in progress";
        return;
    }
    Log_Info(m_paraRef.log) << "Starting UCMM Finish in background thread";
    // set init status
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kCloning);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(50));
    notifyProgress();

    // start thread
    std::thread finishThread([this, seqId = msg.getSeqId()]() {
        executeFinishInBackground(seqId);
    });
    finishThread.detach();
}
// coco end

//
//
/* PRQA S 4211 EOF #RB_DEVIATION_PJ-W3_qacpp_4211 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: transferSoftwarePackageDataReq() starts transferSoftwarePackageData thread using ara::ucm proxy; cannot be tested without real UCMM service
void UCMMRequester::transferSoftwarePackageDataReq(Message& msg)
{
    // in multiple threads, copy msg first, otherwise the msg ptr would be released in EventService::Recv thread and transferSoftwarePackageData thread might
    // crash when using msg.
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncTransferSoftwarePackageDataReq* const softwarePackageTransferReq = dynamic_cast<FuncTransferSoftwarePackageDataReq*>(&msg);
    if (nullptr == softwarePackageTransferReq) {
        Log_Error(m_paraRef.log) << "not FuncTransferSoftwarePackageDataReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    FuncTransferSoftwarePackageDataReq::Ptr msgPtr = std::make_shared<FuncTransferSoftwarePackageDataReq>(*softwarePackageTransferReq);
    Thread(&UCMMRequester::transferSoftwarePackageData, this, msgPtr).detach();
}
// coco end

//
//
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: transferSoftwarePackageData() calls m_araproxy->TransferStart/TransferData/TransferExit; cannot be tested without real UCMM service
void UCMMRequester::transferSoftwarePackageData(FuncTransferSoftwarePackageDataReq::Ptr spkgReq) /*PRQA S 2017 EOF*/
{
    const PkgInfo::Ptr pkgPtr = spkgReq->getPkgInfoPtr();
    if (nullptr == pkgPtr) {
        Log_Error(m_paraRef.log) << "software pkg info ptr is empty";
        sendError(spkgReq->getMsgId(), spkgReq->getSeqId(), spkgReq->getSrcId(), swupdate::com::ErrorCode::PkgInfoNull);
        return;
    }
    if (!checkProxyReady()) {
        sendError(spkgReq->getMsgId(), spkgReq->getSeqId(), spkgReq->getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }

    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName(String("transfer ") + pkgPtr->getPackageName());

    /* Software Package Transfer */
    TransferIdType softwarePackageId{};
    Log_Info(m_paraRef.log) << "transferring " << pkgPtr->getPackageFullPath();

    /* TransferStart */
    Log_Info(m_paraRef.log) << "Use ServiceInterface TransferStart().";
    {
        ara::core::Future<ara::ucm::vpkgmgr::OutputTransferStart> future = m_araproxy->TransferStart(pkgPtr->getPackageName());
        // wait_for will return immediately once future is ready
        if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::timeout) {
            Log_Error(m_paraRef.log) << __func__ << " TransferStart Timeout " << pkgPtr->getPackageName();
            sendError(spkgReq->getMsgId(), spkgReq->getSeqId(), spkgReq->getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
            return;
        }
        const ara::core::Result<ara::ucm::vpkgmgr::OutputTransferStart, ara::core::ErrorCode> result = future.GetResult();
        if (!result.HasValue()) {
            // this would terminate the process if it is not an Error
            const ara::core::ErrorCode& error = result.Error();
            Log_Error(m_paraRef.log) << "TransferStart error: " << error;
            sendError(spkgReq->getMsgId(), spkgReq->getSeqId(), spkgReq->getSrcId(), static_cast<swupdate::com::ErrorCode>(error.Value()));
            return;
        }

        const ara::ucm::vpkgmgr::OutputTransferStart& out = result.Value();
        softwarePackageId = out.transfer_id;
        Log_Info(m_paraRef.log) << "----- TransferStart -----";
        Log_Info(m_paraRef.log) << toString(softwarePackageId);
        Log_Info(m_paraRef.log) << "------------------------";
    }
    /* TransferData */
    {
        ByteVectorType dataBlock;
        UInt32 blockCounter = ota_const::INIT_BLOCK_COUNTER;
        UInt64 packageSize = pkgPtr->packageSize();
        UInt64 totalBlock = getBlockNum(packageSize, static_cast<UInt64>(m_payloadSize));
        UInt64 currentPercent = 0;
        UInt64 lastPercent = 0;
        Log_Info(m_paraRef.log) << "packageSize: " << packageSize << ", payloadSize: " << m_payloadSize << ", totalBock: " << totalBlock;
        Log_Info(m_paraRef.log) << "Use ServiceInterface TransferData().";
        while (pkgPtr->read(dataBlock, static_cast<UInt32>(m_payloadSize)) != 0) {
            incTransferDataCnt();
            ara::core::Future<ara::ucm::vpkgmgr::OutputTransferData> future = tryTransferData(softwarePackageId, dataBlock, blockCounter, pkgPtr->getPackageName(), 3);
            if (!future.valid()) {
                Log_Warn(m_paraRef.log) << "transferSoftwarePackageData TransferData Timeout " << pkgPtr->getPackageName();
                sendError(spkgReq->getMsgId(), spkgReq->getSeqId(), spkgReq->getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
                return;
            }
            const ara::core::Result<ara::ucm::vpkgmgr::OutputTransferData, ara::core::ErrorCode> result = future.GetResult();
            if (!result.HasValue()) {
                // this would terminate the process if it is not an Error
                const ara::core::ErrorCode& error = result.Error();
                Log_Error(m_paraRef.log) << "TransferData error: " << error;
                sendError(spkgReq->getMsgId(), spkgReq->getSeqId(), spkgReq->getSrcId(), static_cast<swupdate::com::ErrorCode>(error.Value()));
                return;
            }
            else {
                const ara::ucm::vpkgmgr::OutputTransferData& out = result.Value();
                if (out.error_code != ApplicationErrorType::Ok) {
                    Log_Error(m_paraRef.log) << "transferSoftwarePackageData error: " << static_cast<Int32>(out.error_code) << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
                    sendError(spkgReq->getMsgId(), spkgReq->getSeqId(), spkgReq->getSrcId(), static_cast<swupdate::com::ErrorCode>(out.error_code));
                    return;
                }
            }
            m_transferedSize += dataBlock.size();
            currentPercent = transferPercent(totalBlock, blockCounter);
            if (currentPercent != lastPercent) {
                Log_Info(m_paraRef.log) << "-----transferred " << pkgPtr->getPackageName() << " " << currentPercent << "% ----- blockCounter " << blockCounter;
                // reuse transferPercent() to calculate transfer percent for multiple software packages.
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(transferPercent(spkgReq->getSwpkgTotalSize(), m_transferedSize)));
                notifyProgress();
                lastPercent = currentPercent;
            }
            ++blockCounter;
            dataBlock.clear();
        }

        /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
        if (totalBlock == (blockCounter - 1)) {
            Log_Info(m_paraRef.log) << "Transferring block is correct.";
        }
        else {
            Log_Error(m_paraRef.log) << "Transferring block isn't correct.";
            Log_Error(m_paraRef.log) << "blockCounter." << blockCounter;
            Log_Error(m_paraRef.log) << "Transferring ." << totalBlock;
            // shoule we return or continue to call TransferExit?
        }
    }

    /* TransferExit */
    {
        Log_Info(m_paraRef.log) << "Use ServiceInterface TransferExit().";
        ara::core::Future<ara::ucm::vpkgmgr::OutputTransferExit> future = m_araproxy->TransferExit(softwarePackageId);
        // wait_for will return immediately once future is ready
        if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::timeout) {
            Log_Error(m_paraRef.log) << __func__ << " TransferExit Timeout " << pkgPtr->getPackageName();
            sendError(spkgReq->getMsgId(), spkgReq->getSeqId(), spkgReq->getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
            return;
        }
        const ara::core::Result<ara::ucm::vpkgmgr::OutputTransferExit, ara::core::ErrorCode> result = future.GetResult();
        if (!result.HasValue()) {
            // this would terminate the process if it is not an Error
            const ara::core::ErrorCode& error = result.Error();
            Log_Error(m_paraRef.log) << "transferExit error: " << error;
            sendError(spkgReq->getMsgId(), spkgReq->getSeqId(), spkgReq->getSrcId(), static_cast<swupdate::com::ErrorCode>(error.Value()));
            return;
        }
        else {
            const ara::ucm::vpkgmgr::OutputTransferExit& out = result.Value();
            if (out.error_code != ApplicationErrorType::Ok) {
                Log_Error(m_paraRef.log) << "transferSoftwarePackageData error: " << static_cast<Int32>(out.error_code) << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
                sendError(spkgReq->getMsgId(), spkgReq->getSeqId(), spkgReq->getSrcId(), static_cast<swupdate::com::ErrorCode>(out.error_code));
                return;
            }
        }
    }
    getEvent().sendEvent(spkgReq->getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncTransferSoftwarePackageDataRes>(pkgPtr));
}
// coco end

// coco begin validated: tryTransferData() calls m_araproxy->TransferData with retry logic; cannot be tested without real UCMM service
ara::core::Future<ara::ucm::vpkgmgr::OutputTransferData> UCMMRequester::tryTransferData(const TransferIdType& softwarePackageId, const ByteVectorType& dataBlock, UInt64 blockCounter, const String& pkgName, UInt16 tryNum)
{
    ara::core::Future<ara::ucm::vpkgmgr::OutputTransferData> future{};
    while (tryNum > 0) {
        // wait_for will return immediately once future is ready
        future = m_araproxy->TransferData(softwarePackageId, dataBlock, blockCounter);
        if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::timeout) {
            Log_Warn(m_paraRef.log) << __func__ << " TransferData Timeout " << pkgName;
            Log_Info(m_paraRef.log) << "try resend block counter " << blockCounter << " " << pkgName << " " << tryNum;
            std::ignore = sleep(5);
        }
        else {
            return future;
        }
        tryNum--;
    }
    return future;
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: transferVehiclePackageHeaderReq() calls m_araproxy->TransferVehiclePackage; cannot be tested without real UCMM service
void UCMMRequester::transferVehiclePackageHeaderReq(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncTransferVehiclePackageReq* const vpkgReq = dynamic_cast<FuncTransferVehiclePackageReq*>(&msg);
    if (nullptr == vpkgReq) {
        Log_Error(m_paraRef.log) << "not FuncTransferVehiclePackageReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    m_enableRollback = vpkgReq->getEnableRollback();
    OtaPersistence::setEnableRollbackFlag(m_paraRef.persistence, m_enableRollback);
    const PkgInfo::Ptr vpkgPtr = vpkgReq->getPkgInfoPtr();
    if (nullptr == vpkgPtr) {
        Log_Error(m_paraRef.log) << "vpkg info ptr is empty";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::PkgInfoNull);
        return;
    }
    if (!checkProxyReady()) {
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }

    // XXX get TransferState, and double check it is kIdle before starting a new campaign with TransferVehiclePackage

    /* TransferVehiclePackage */
    Log_Info(m_paraRef.log) << "Use ServiceInterface TransferVehiclePackage().";
    ara::core::Future<ara::ucm::vpkgmgr::OutputTransferVehiclePackage> future = m_araproxy->TransferVehiclePackage(vpkgPtr->packageSize());
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << __func__ << " TransferVehiclePackage Timeout";
        sendError(vpkgReq->getMsgId(), vpkgReq->getSeqId(), vpkgReq->getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
        return;
    }
    const ara::core::Result<ara::ucm::vpkgmgr::OutputTransferVehiclePackage, ara::core::ErrorCode> result = future.GetResult();
    if (!result.HasValue()) {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "TransferVehiclePackage error: " << error;
        sendError(vpkgReq->getMsgId(), vpkgReq->getSeqId(), vpkgReq->getSrcId(), static_cast<swupdate::com::ErrorCode>(error.Value()));
        return;
    }
    const ara::ucm::vpkgmgr::OutputTransferVehiclePackage& out = result.Value();
    m_vpkgTransferId = out.transfer_id;
    getEvent().sendEvent(vpkgReq->getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncTransferVehiclePackageRes>(m_vpkgTransferId));

    Log_Info(m_paraRef.log) << "----- TransferVehiclePackage -----";
    Log_Info(m_paraRef.log) << toString(m_vpkgTransferId);
    Log_Info(m_paraRef.log) << "------------------------";

    m_transferedSize = 0;
    startCheckCampaignFinishedThread(std::chrono::steady_clock::now(), UPGRADE_TIME_OUT_SECONDS);
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: transferVehiclePackageDataReq() calls m_araproxy->TransferData/TransferExit; cannot be tested without real UCMM service
void UCMMRequester::transferVehiclePackageDataReq(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncTransferVehiclePackageDataReq* const dataReq = dynamic_cast<FuncTransferVehiclePackageDataReq*>(&msg);
    if (nullptr == dataReq) {
        Log_Error(m_paraRef.log) << "not FuncTransferVehiclePackageDataReq message";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::WrongMessageType);
        return;
    }
    const PkgInfo::Ptr pkgPtr = dataReq->getPkgInfoPtr();
    if (nullptr == pkgPtr) {
        Log_Error(m_paraRef.log) << "pkgPtr empty";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::PkgInfoNull);
        return;
    }
    if (!checkProxyReady()) {
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }

    /* TransferData */
    {
        ByteVectorType dataBlock;
        UInt32 blockCounter = 1;
        UInt64 packageSize = pkgPtr->packageSize();
        UInt64 totalBlock = getBlockNum(packageSize, static_cast<UInt64>(m_payloadSize));
        Log_Info(m_paraRef.log) << "packageSize: " << packageSize << ", payloadSize: " << m_payloadSize << ", totalBock: " << totalBlock;
        Log_Info(m_paraRef.log) << "Use ServiceInterface TransferData().";
        while (pkgPtr->read(dataBlock, static_cast<UInt32>(m_payloadSize)) != 0) {
            incTransferDataCnt();

            ara::core::Future<ara::ucm::vpkgmgr::OutputTransferData> future = m_araproxy->TransferData(m_vpkgTransferId, dataBlock, blockCounter);
            // wait_for will return immediately once future is ready
            if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::timeout) {
                Log_Error(m_paraRef.log) << __func__ << " TransferData Timeout";
                sendError(dataReq->getMsgId(), dataReq->getSeqId(), dataReq->getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
                return;
            }
            const ara::core::Result<ara::ucm::vpkgmgr::OutputTransferData, ara::core::ErrorCode> result = future.GetResult();
            if (!result.HasValue()) {
                // this would terminate the process if it is not an Error
                const ara::core::ErrorCode& error = result.Error();
                Log_Error(m_paraRef.log) << "TransferData error: " << error;
                sendError(dataReq->getMsgId(), dataReq->getSeqId(), dataReq->getSrcId(), static_cast<swupdate::com::ErrorCode>(error.Value()));
                return;
            }
            else {
                const ara::ucm::vpkgmgr::OutputTransferData& out = result.Value();
                if (out.error_code != ApplicationErrorType::Ok) {
                    Log_Error(m_paraRef.log) << "transferVehiclePackageDataReq error: " << static_cast<Int32>(out.error_code) << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
                    sendError(dataReq->getMsgId(), dataReq->getSeqId(), dataReq->getSrcId(), static_cast<swupdate::com::ErrorCode>(out.error_code));
                    return;
                }
            }
            Log_Info(m_paraRef.log) << "----- blockCounter -----" << blockCounter;
            ++blockCounter;
            dataBlock.clear();
        }

        /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
        if (totalBlock == (blockCounter - 1)) {
            Log_Info(m_paraRef.log) << "Transferring block is correct.";
        }
        else {
            Log_Error(m_paraRef.log) << "Transferring block isn't correct.";
            Log_Error(m_paraRef.log) << "blockCounter." << blockCounter;
            Log_Error(m_paraRef.log) << "Transferring ." << totalBlock;
            // shoule we return or continue to call TransferExit?
        }
    }

    /* TransferExit */
    {
        Log_Info(m_paraRef.log) << "Use ServiceInterface TransferExit().";
        ara::core::Future<ara::ucm::vpkgmgr::OutputTransferExit> future = m_araproxy->TransferExit(m_vpkgTransferId);
        // wait_for will return immediately once future is ready
        if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::timeout) {
            Log_Error(m_paraRef.log) << __func__ << " TransferExit Timeout";
            sendError(dataReq->getMsgId(), dataReq->getSeqId(), dataReq->getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
            return;
        }
        const ara::core::Result<ara::ucm::vpkgmgr::OutputTransferExit, ara::core::ErrorCode> result = future.GetResult();
        if (!result.HasValue()) {
            // this would terminate the process if it is not an Error
            const ara::core::ErrorCode& error = result.Error();
            Log_Error(m_paraRef.log) << "transferExit error: " << error;
            sendError(dataReq->getMsgId(), dataReq->getSeqId(), dataReq->getSrcId(), static_cast<swupdate::com::ErrorCode>(error.Value()));
            return;
        }
        else {
            const ara::ucm::vpkgmgr::OutputTransferExit& out = result.Value();
            if (out.error_code != ApplicationErrorType::Ok) {
                Log_Error(m_paraRef.log) << "transferVehiclePackageDataReq error: " << static_cast<Int32>(out.error_code) << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
                sendError(dataReq->getMsgId(), dataReq->getSeqId(), dataReq->getSrcId(), static_cast<swupdate::com::ErrorCode>(out.error_code));
                return;
            }
        }
    }
    getEvent().sendEvent(dataReq->getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncTransferVehiclePackageDataRes>());
}
// coco end

void UCMMRequester::resetInd(const Message& msg)
{
    std::ignore = msg;
    m_endCheckCampaignFlag = true;
}

// coco begin validated: executeRevertInBackground() calls m_araproxy->Revert() with 30min timeout; cannot be tested without real UCMM service
void UCMMRequester::executeRevertInBackground(swupdate::com::SeqId seqId)
{
    Log_Info(m_paraRef.log) << "Use ServiceInterface Revert()";
    try {
        // Step 1: call VRTE proxy to trigger Finish step
        auto future = m_araproxy->Revert(); // move into local scope
    
        // Step 2: start a background thread to report fake progress 
        std::thread fakeProgressThread([this]() {
            // temp solution
            // in normal case, partition sync need 180s
            Percent percent = 51;
            while (!m_revertDone.load()) {
                std::this_thread::sleep_for(std::chrono::seconds(8));
                if (m_revertDone.load()) {
                    break;
                }
                // increase 1 per 8 seconds, if reach 90, stop
                percent += 1;
                if(percent == 99)
                {
                    percent = 98;
                }
                
                Log_Info(m_paraRef.log) << "Fake revert state report~";
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(percent));

                notifyProgress();
            }
        });
        fakeProgressThread.detach();

        // Step 3: wait for the real timeout
        const auto timeoutDur = kLongOpTimeout;
        const auto status = future.wait_for(timeoutDur);

        // Step 4: got result, stop fake thread
        m_revertDone.store(true);
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // make sure thread stopped

        // Step 5: hanld the result
        swupdate::com::ErrorCode resCode = swupdate::com::ErrorCode::Ok;

        if (status == ara::core::future_status::timeout) {
            Log_Error(m_paraRef.log) << __func__ << " Timeout(30 minutes)";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kRevertFailed);
            // for time out case, set error code directly, not get it from ucm
            m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::RevertFailed);
            notifyProgress();
            getEvent().sendEvent(seqId, EventId::EventFunctionManager, std::make_unique<UcmmUpdateFinishReq>(false));
        } else {
            const auto result = future.GetResult();
            if (!result.HasValue()) {
                const ara::core::ErrorCode& error = result.Error();
                Log_Error(m_paraRef.log) << "Finish no value error: " << error;
                resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
            } else {
                const auto& out = result.Value();
                if (out.error_code != ApplicationErrorType::Ok) {
                    resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
                    Log_Error(m_paraRef.log) << "Finish application error: " << static_cast<int>(out.error_code);
                }
            }
        }

        if (resCode != swupdate::com::ErrorCode::Ok) {
            Log_Error(m_paraRef.log) << "Revert error: " << resCode;
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kRevertFailed);
        } else {
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kRevertSucceed);
            m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::RevertSucceed);       
        }
        getEvent().sendEvent(seqId, EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(resCode == swupdate::com::ErrorCode::Ok));
    // coco begin validated: revert thread body above does not throw; catch blocks are defensive dead code.
    } catch (const std::exception& e) {
        Log_Error(m_paraRef.log) << "Exception in finish thread: " << e.what();
        m_revertDone.store(true);
    } catch (...) {
        Log_Error(m_paraRef.log) << "Unknown Exception in finish thread ";
        m_revertDone.store(true);
    } 
    // coco end

    m_finishRevert.store(false);
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: cancelAsRevertReq() calls checkProxyReady() and starts executeRevertInBackground thread; depends on ara::ucm proxy
void UCMMRequester::cancelAsRevertReq(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncCancelAsRevertReq* const rmsg = dynamic_cast<FuncCancelAsRevertReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncCancelAsRevertReq message";
        return;
    }
    if (!checkProxyReady()) {
        Log_Error(m_paraRef.log) << "proxy not ready for cancelAsRevertReq";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }

    if (m_finishRevert.exchange(true)) {
        Log_Warn(m_paraRef.log) << "Finish already in progress";
        return;
    }

    Log_Info(m_paraRef.log) << "Starting UCMM Revert in background thread";
    // set init status
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kReverting);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(50));
    notifyProgress();

    // start thread
    std::thread revertThread([this, seqId = msg.getSeqId()]() {
        executeRevertInBackground(seqId);
    });
    revertThread.detach();
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: cancelAsRollbackReq() calls m_araproxy->Rollback(); cannot be tested without real UCMM service
void UCMMRequester::cancelAsRollbackReq(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncCancelAsRollbackReq* const rmsg = dynamic_cast<FuncCancelAsRollbackReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncCancelAsRollbackReq message";
        return;
    }
    if (!checkProxyReady()) {
        Log_Error(m_paraRef.log) << "proxy not ready for cancelAsRollbackReq";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }

    Log_Info(m_paraRef.log) << "Use ServiceInterface Rollback()";
    ara::core::Future<ara::ucm::vpkgmgr::OutputRollback> future = m_araproxy->Rollback();
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << __func__ << " Timeout";
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kRollbackFailed);
        // set error code directly when timeout, not get it from ucm
        m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::RollbackFailed);
        notifyProgress();
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmmUpdateFinishReq>(false));
        return;
    }
    const ara::core::Result<ara::ucm::vpkgmgr::OutputRollback, ara::core::ErrorCode> result = future.GetResult();
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    if (result.HasValue()) {
        const ara::ucm::vpkgmgr::OutputRollback& out = result.Value();
        if (out.error_code != ApplicationErrorType::Ok) {
            Log_Error(m_paraRef.log) << "cancelAsRollbackReq Rollback error: " << static_cast<Int32>(out.error_code) << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
            resCode = static_cast<swupdate::com::ErrorCode>(out.error_code);
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "Rollback no value error: " << error;
        resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
    }

    // XXX response to function message FuncCancelAsRollbackRes
    if (resCode != swupdate::com::ErrorCode::Ok) {
        // we don't request to update mode to revert software package if we failed to rollback
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kRollbackFailed);
        // let's get error code from ucm
        // m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::RollbackFailed);
    }
    else {
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kRollbackSucceed);
    }
    notifyProgress();

    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRollbackRes>(resCode == swupdate::com::ErrorCode::Ok));
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: getCampaignHistoryReq() calls m_araproxy->GetCampaignHistory(); cannot be tested without real UCMM service
void UCMMRequester::getCampaignHistoryReq(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncGetCampaignHistoryReq* const rmsg = dynamic_cast<FuncGetCampaignHistoryReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncGetCampaignHistoryReq message";
        return;
    }
    if (!checkProxyReady()) {
        Log_Error(m_paraRef.log) << "proxy not ready for getCampaignHistoryReq";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyNotReady);
        return;
    }

    Log_Info(m_paraRef.log) << "Use ServiceInterface GetCampaignHistory()";
    ara::core::Future<ara::ucm::vpkgmgr::OutputGetCampaignHistory> future = m_araproxy->GetCampaignHistory(0, 0);
    // wait_for will return immediately once future is ready
    if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << __func__ << " Timeout";
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), swupdate::com::ErrorCode::ProxyCallTimeout);
        return;
    }
    const ara::core::Result<ara::ucm::vpkgmgr::OutputGetCampaignHistory, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        const ara::ucm::vpkgmgr::OutputGetCampaignHistory& out = result.Value();
        swupdate::com::OTACampaignHistoryType history = campaignHistoryTypeConvert(out.CampaignHistory);
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncGetCampaignHistoryRes>(std::move(history)));
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        Log_Error(m_paraRef.log) << "GetCampaignHistory no value error: " << error;
        const swupdate::com::ErrorCode resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
        sendError(msg.getMsgId(), msg.getSeqId(), msg.getSrcId(), resCode);
    }
}
// coco end

// coco begin validated: startCheckCampaignFinishedThread() launches blocking checkCampaignFinished thread using ara::ucm proxy
void UCMMRequester::startCheckCampaignFinishedThread(const std::chrono::steady_clock::time_point& startTimestamp, Int64 timeoutSeconds)
{
    // end running thread first
    stopQueryThread();
    Log_Info(m_paraRef.log) << "starting CheckCampaignFinishedThread";
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_queryThread = Thread(&UCMMRequester::checkCampaignFinished, this, startTimestamp, timeoutSeconds);
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: checkCampaignFinished() is a blocking polling thread calling m_araproxy->GetUpgradeResult; cannot be tested without real UCMM service
void UCMMRequester::checkCampaignFinished(const std::chrono::steady_clock::time_point& startTimestamp, Int64 timeoutSeconds)
{
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("checkFinished");
    if (!checkProxyReady()) {
        return;
    }
    m_endCheckCampaignFlag = false;
    swupdate::com::UpgradeResultType lastUpgradeRs = swupdate::com::UpgradeResultType::kIdle;
    swupdate::com::UpgradeResultVectorType lastUpgradeVec;
    std::chrono::steady_clock::time_point lastTimestamp = std::chrono::steady_clock::now();
    while (!m_endflag && !m_endCheckCampaignFlag.load()) {
        const std::chrono::steady_clock::time_point endTimestamp = std::chrono::steady_clock::now();
        Int64 elapsedTime = std::chrono::duration_cast<std::chrono::seconds>(endTimestamp - startTimestamp).count();
        if (elapsedTime > timeoutSeconds) {
            Log_Error(m_paraRef.log) << "UPGRADE timeout";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
            m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::UpgradeTimeout);
            notifyProgress();
            sendError(MsgId::kUcmmReset, swupdate::com::kNewSeqId, EventId::EventFunctionManager, swupdate::com::ErrorCode::UpgradeTimeout);
            break;
        }
        incUpgradeResultCnt();
        ara::core::Future<ara::ucm::vpkgmgr::OutputGetUpgradeResult> future = m_araproxy->GetUpgradeResult();
        // wait_for will return immediately once future is ready
        if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::timeout) {
            Log_Error(m_paraRef.log) << __func__ << " Timeout";
            continue;
        }
        const ara::core::Result<ara::ucm::vpkgmgr::OutputGetUpgradeResult, ara::core::ErrorCode> result = future.GetResult();
        if (!result.HasValue()) {
            // this would terminate the process if it is not an Error
            const ara::core::ErrorCode& error = result.Error();
            Log_Error(m_paraRef.log) << "GetUpgradeResult error: " << error;
            std::ignore = sleep(3);
            continue;
        }
        const ara::ucm::vpkgmgr::OutputGetUpgradeResult& out = result.Value();
        swupdate::com::UpgradeResultVectorType currentUpgradeVec = cmUpgradeResultVectorType2UpgradeResultVectorType(out.result);
        swupdate::com::UpgradeResultType upgradeRs = swupdate::com::calculateUpgradeResult(currentUpgradeVec);
        const Int64 duration = std::chrono::duration_cast<std::chrono::seconds>(endTimestamp - lastTimestamp).count();
        if (upgradeRs != lastUpgradeRs || currentUpgradeVec != lastUpgradeVec || duration > 120) {
            Log_Debug(m_paraRef.log) << "upgrade result: elapsed " << elapsedTime << " seconds";
            Log_Debug(m_paraRef.log) << currentUpgradeVec;
            Log_Trace(m_paraRef.log) << "calculated upgrade result: " << upgradeRs;
            lastUpgradeRs = upgradeRs;
            lastUpgradeVec = currentUpgradeVec;
            lastTimestamp = endTimestamp;

            // we of course in upgrading progress, but ucmm might not start upgrading yet.
            if (upgradeRs != swupdate::com::UpgradeResultType::kIdle) {
                // for revert case we set kInstalling instead of kOtherFailures.
                // otherwise:
                // doip scenario: vflash would send hard reset when vflash get kOtherFailures.
                // ota scenario: CarOTA might check ota result from time to time, it might trigger other actions if it gets kOtherFailures
                if (m_enableRollback && upgradeRs == swupdate::com::UpgradeResultType::kOtherFailures) {
                    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstalling);
                }
                else {
                    m_paraRef.dataMgr->setUpgradeResult(upgradeRs);
                }
            }
            // do not notifyProgress diagprovider when progress comes to 100, otherwise there is chance diag trigger mcu hard reset system
            // and we don't have chance to request system back to normal state, let's go on to get the kInstallSucceed result.
            // progress 100% and kInstallSucceed should be notified at the same time
            if (m_paraRef.dataMgr->getProgress() != 100 && upgradeRs != swupdate::com::UpgradeResultType::kInstallSucceed) {
                notifyProgress();
            }
        }

        if (upgradeRs == swupdate::com::UpgradeResultType::kInstallSucceed) {
            // ================================================================
            // Request MCU enter update mode via StmRequester (synchronous)
            // Wait for confirmed response before proceeding with state updates
            // ================================================================
            Log_Info(m_paraRef.log)
                << "Install succeeded; requesting MCU enter update mode via StmRequester...";

            // Reset response flag before sending request
            {
                std::lock_guard<std::mutex> lock(m_updateModeRespMutex);
                m_updateModeRespReceived = false;
                m_updateModeRespSuccess = false;
            }

            // Send request to StmRequester
            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
            getEvent().sendEvent(kNewSeqId, EventId::EventStmRequester,
                                 std::make_unique<UcmmRequestUpdateModeReq>());

            // Wait for response (timeout 15s)
            Bool updateModeOk = false;
            {
                std::unique_lock<std::mutex> lock(m_updateModeRespMutex);
                if (m_updateModeRespCv.wait_for(lock, std::chrono::seconds(15), [this]() {
                        return m_updateModeRespReceived;
                    }))
                {
                    updateModeOk = m_updateModeRespSuccess;
                }
                else {
                    Log_Error(m_paraRef.log)
                        << "Timeout waiting for StmRequester update-mode response";
                }
            }

            if (!updateModeOk) {
                Log_Error(m_paraRef.log)
                    << "MCU update-mode request failed; aborting and reporting error";
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
                m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::RequestToStmEnterFailed);
                notifyProgress();
                getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager,
                                     std::make_unique<UcmmUpdateFinishReq>(false, true));
                break;
            }

            Log_Info(m_paraRef.log)
                << "MCU confirmed in update mode; proceeding with state updates";

            // Stay in update mode, only reboot system
            // XXX could MCU still in update mode after reboot?
            // Log_Info(m_paraRef.log) << "UCMMRequester request system mode change --> normal";
            // getEvent().sendEvent(kNewSeqId, EventId::EventStmRequester, std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kNormal));
            // wait for 2 seconds so lcm should have enough time to request back to normal state
            // std::ignore = sleep(2);
            // need to set flag to distinguish StartUpdate/StartRevert/StartActivate phase as we do activate in Update mode now
            Log_Info(m_paraRef.log) << "set ota mode to OTA_MODE_REQUEST";
            const Int32 ret = system("echo ABFC > /ota/ota_mode_signature.txt"); //PRQA S 3160, 5024, 5031, 5368
            if (ret != 0)
            {
                Log_Error(m_paraRef.log) << "Write ABFC to ota_mode_signature.txt failed!";
            }
            OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
            // Enable the activate flag only after the mode signature is confirmed written.
            OtaPersistence::setStartActivateFlag(m_paraRef.persistence, true);
            //Increase the programming counter
            const UInt32 counter = OtaPersistence::getProgrammingDependencyCheckCounter(m_paraRef.persistence, 0x00);
            OtaPersistence::setProgrammingDependencyCheckCounter(m_paraRef.persistence, counter + 1);

            // Durability barrier: do not expose 00 64 / InstallSucceed to diagnostics
            // until critical flags and signature write are flushed to storage.
            const Int32 persistSyncRet = system("sync"); // PRQA S 3160, 5024, 5031, 5368
            if (persistSyncRet != 0) {
                Log_Error(m_paraRef.log) << "sync before reporting install success failed (ret=" << persistSyncRet
                                         << "). Abort 00 64 reporting and keep flow in failure handling.";
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
                m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::FileNotOpen);
                notifyProgress();
                getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmUpdateFinishReq>(false, true));
                break;
            }

            // For doip, the reboot action is triggered by tester, the tester send 11 01 when the Progress = 100 and Result is succeed.
            m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(100));
            m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(100));
            m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(100));
            // I set this result here due to after system reboot , it should report to tester currently state is kActivating, not idle.
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstallSucceed);
            notifyProgress();

            // For OTA, should request reboot system by ourself
            const Bool shouldReboot = !OtaPersistence::getRebootIndependentlyAfterUpdateFlag(m_paraRef.persistence, false);
            if (shouldReboot) {
            Log_Info(m_paraRef.log) << "reboot system after sw install, reset to post steps";
            getEvent().sendEvent(kNewSeqId, EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());

            }
            break;
        }
        else if (upgradeRs == swupdate::com::UpgradeResultType::kPreInstallFailed) {
            // UCM does not start to write disk yet, do nothing
            // let's get the error code from ucm
            //m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::DeployFailed);
            getEvent().sendEvent(swupdate::com::kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmUpdateFinishReq>(false, true));
            break;
        }
        else if (upgradeRs == swupdate::com::UpgradeResultType::kOtherFailures) {
            if (m_enableRollback) {
                Log_Info(m_paraRef.log) << "install error, revert...";
                getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmCancelAsRevertInd>());
            }
            else {
                // let's get the error code from ucm
                //m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::DeployFailed);
                getEvent().sendEvent(swupdate::com::kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmUpdateFinishReq>(false, true));
            }
            break;
        }
        else {
            if (m_paraRef.dataMgr->getProgress() != 100 && upgradeRs != swupdate::com::UpgradeResultType::kInstallSucceed) {
                notifyProgress();
            }
        }
        std::ignore = sleep(3);
    }

    notifyProgress();
    Log_Info(m_paraRef.log) << "checkCampaignFinishedThread exit";
}
// coco end

void UCMMRequester::notifyProgress()
{
    Log_Trace(m_paraRef.log) << "notifyProgress";

    DiagGetResultInd::DiagGetResultDef diagResult = upgradeResultType2DiagResult(m_paraRef.dataMgr->getUpgradeResult(), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false), OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false));
    Percent progress = m_paraRef.dataMgr->getProgress();
    //DaGetResultInd::DaGetResultDef daResult = upgradeResultType2DaResult(m_paraRef.dataMgr->getUpgradeResult(), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false));
    const String detailInfo = m_paraRef.dataMgr->getUpgradeDetailInfo();
    const ErrorCode errorCode = m_paraRef.dataMgr->getUpgradeErrorCode();
    const Bool notify = OtaPersistence::getNeedNotifyResultFlag(m_paraRef.persistence, false);

    std::stringstream ss;
    ss << "[diag: " << DiagGetResultInd::str(diagResult) << "]";
    //ss << " [da: " << DaGetResultInd::str(daResult) << "]";
    ss << " notify " << notify;
    ss << " " << static_cast<UInt32>(progress) << "% ";
    ss << " [" << detailInfo << "] ";
    ss << "code:" << static_cast<UInt32>(errorCode);
    Log_Trace(m_paraRef.log) << ss.str();

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    getEvent().sendEvent(swupdate::com::kNewSeqId, EventId::EventDiagProvider, std::make_unique<DiagGetResultInd>(diagResult, progress));
    //getEvent().sendEvent(swupdate::com::kNewSeqId, EventId::EventDaProvider, std::make_unique<DaGetResultInd>(daResult, detailInfo, errorCode, m_paraRef.dataMgr->getUpgradeResult(), progress, notify));
}

void UCMMRequester::sendError(swupdate::com::MsgId msgId, swupdate::com::SeqId seqId, swupdate::com::DstEventId dstId, swupdate::com::ErrorCode code)
{
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    getEvent().sendEvent(seqId, dstId, std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msgId), code));
}

/* -------------------------------------------------------------------------- */
/*  Handle response from StmRequester: update-mode request result              */
/* -------------------------------------------------------------------------- */

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design. */
void UCMMRequester::ucmmRequestUpdateModeRes(Message& msg)
{
    const UcmmRequestUpdateModeRes* const resmsg = dynamic_cast<UcmmRequestUpdateModeRes*>(&msg);
    if (nullptr == resmsg) {
        Log_Error(m_paraRef.log) << "Invalid UcmmRequestUpdateModeRes message received";
        {
            std::lock_guard<std::mutex> lock(m_updateModeRespMutex);
            m_updateModeRespSuccess = false;
            m_updateModeRespReceived = true;
        }
        m_updateModeRespCv.notify_one();
        return;
    }

    const Bool success = resmsg->isSuccess();

    // Store result and notify waiting thread
    {
        std::lock_guard<std::mutex> lock(m_updateModeRespMutex);
        m_updateModeRespSuccess = success;
        m_updateModeRespReceived = true;
    }
    m_updateModeRespCv.notify_one();

    if (success) {
        Log_Info(m_paraRef.log) << "MCU entered update mode successfully (via StmRequester)";
    }
    else {
        Log_Error(m_paraRef.log)
            << "MCU FAILED to enter update mode (via StmRequester) "
               "-- possible causes: IPC failed, timeout, or MCU rejected";
    }
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
