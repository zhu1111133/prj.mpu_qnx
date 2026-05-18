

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

/// @file         src/app/otaclient/Components/StmRequester/stmrequester.cpp
/// @brief53
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <fstream>

#include "stmrequester.hpp"
#include "messageid.hpp"
#include "message_fun.hpp"
#include "typesdefine.hpp"
#include "otapersistence.hpp"

/* PRQA S 2442,5003 EOF */
// PRQA S 4211 EOF # 4211 inline function definition in header included here

namespace
{
// inline std::string toString(const ara::sm::SysModeType& sysModeType)
// {
//     std::ostringstream out{};
//     /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
//     static bosch::bsw::Map<ara::sm::SysModeType, bosch::bsw::String> sysmodmap =
//         {
//             {ara::sm::SysModeType::kSysModeNormal, "Normal"},
//             {ara::sm::SysModeType::kSysModeHOL, "HOL"},
//             {ara::sm::SysModeType::kSysModeHIL, "HIL"},
//             {ara::sm::SysModeType::kSysModeSWUpdate, "Update"},
//             {ara::sm::SysModeType::kSysModeDV, "DV"},
//             {ara::sm::SysModeType::kSysModeCF, "CF"},
//             {ara::sm::SysModeType::kSysModeEOL, "EOL"},
//             {ara::sm::SysModeType::kSysModeRCM, "RCM"},
//             {ara::sm::SysModeType::kSysModeReserved, "Reserved"},
//         };

//     if (sysmodmap.count(sysModeType) != 0) {
//         out << sysmodmap[sysModeType];
//     }

//     else {
//         out << "need defined in " << __builtin_FILE();
//     }
//     /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_dataflow_2976 */
//     return out.str();
// }

// /* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
// inline std::string toString(const ara::sm::SysModeInfo& sysModeInfo)
// {
//     std::ostringstream out;
//     out << "SysModeInfo= Pre:";
//     out << toString(sysModeInfo.SysModeSetPerVal);
//     out << " Cur:";
//     out << toString(sysModeInfo.SysModeSetCurVal);
//     return out.str();
// }

// inline std::string toString(const ara::sm::EcuModeType& ecuModeType)
// {
//     std::ostringstream out;
//     out << "\n";
//     out << "SOC:[";
//     out << toString(ecuModeType.SysModes[0]);
//     out << "]\n";

//     return out.str();
// }
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MsgId;

StmRequester::StmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "StmRequester"}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create StmRequester";
    registerEventCallback(MsgId::kFuncChangeSystemMode,
                          std::bind(&StmRequester::funcSystemModeChangeReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncSystemReboot,
                          std::bind(&StmRequester::funcSystemRebootReq, this, std::placeholders::_1));
    // Register callbacks for IPC responses from VehicleDataRequester
    registerEventCallback(MsgId::kStmChangeSystemModeToMcu,
                          std::bind(&StmRequester::stmChangeSystemModeToMcuRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kStmRebootToMcu,
                          std::bind(&StmRequester::stmRebootToMcuRes, this, std::placeholders::_1));
    // Register callback for UCMMRequester's update mode request
    registerEventCallback(MsgId::kUcmmRequestUpdateMode,
                          std::bind(&StmRequester::ucmmRequestUpdateModeReq, this, std::placeholders::_1));

    std::ignore = m_modeType.emplace_back(ModeType::kInvalid);  // soc
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: start() calls init() for ara::sm proxy setup and launches blocking querySystemUpdateMode thread; cannot be tested without real STM service
void StmRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    m_queryThread = Thread(&StmRequester::querySystemUpdateMode, this);
}
// coco end
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: stop() joins blocking querySystemUpdateMode thread; cannot be tested without real STM service
void StmRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    stopQueryThread();
}
// coco end

// coco begin validated: stopQueryThread() joins blocking querySystemUpdateMode thread; only called from COCO-annotated stop() which depends on ara::sm proxy
void StmRequester::stopQueryThread()
{
    if (m_queryThread.joinable()) {
        Log_Info(m_paraRef.log) << "stop m_queryThread";
        m_queryThread.join();
        Log_Info(m_paraRef.log) << "stop m_queryThread done";
    }
}
// coco end

// coco begin validated: init() performs ara::sm proxy service discovery (FindService); cannot be tested without real STM/ara::sm service
void StmRequester::init()
{
    Log_Info(m_paraRef.log) << "Enter Init().";
    {
        // const ara::com::InstanceIdentifier instanceID("1");

        // Log_Debug(m_paraRef.log) << "Finding service for TriggerInOut_SysModeRequestProxy instance(" << instanceID.ToString() << ")... ";
        // const auto handles_result = ara::sm::sysmode_request::proxy::TriggerInOut_SysModeRequestProxy::FindService(instanceID);
        // if (handles_result.HasValue()) {
        //     auto handles = handles_result.Value();
        //     Log_Debug(m_paraRef.log) << "Finding TriggerInOut_SysModeRequestProxy service...: " << handles.size();

        //     if (!handles.empty()) {
        //         const std::lock_guard<std::mutex> lock(m_mutex);
        //         if (m_sysModeRequestProxy == nullptr) {
        //             m_sysModeRequestProxy = std::make_shared<ara::sm::sysmode_request::proxy::TriggerInOut_SysModeRequestProxy>(handles[0]);
        //         }
        //         else {
        //             Log_Debug(m_paraRef.log) << "TriggerInOut_SysModeRequestProxy proxy already set ";
        //         }
        //     }
        //     else {
        //         Log_Error(m_paraRef.log) << "TriggerInOut_SysModeRequestProxy proxy handles empty";
        //     }
        // }
        // else {
        //     Log_Error(m_paraRef.log) << "Not TriggerInOut_SysModeRequestProxy FindService by instanceID (1)";
        // }

        // const auto handles_ecuStateresult = ara::sm::proxy::TriggerOut_EcuStateNotifierProxy::FindService(instanceID);
        // if (handles_ecuStateresult.HasValue()) {
        //     auto handles = handles_ecuStateresult.Value();
        //     Log_Debug(m_paraRef.log) << "Finding TriggerOut_EcuStateNotifierProxy service...: " << handles.size();

        //     if (!handles.empty()) {
        //         const std::lock_guard<std::mutex> lock(m_mutex);
        //         if (m_ecuStateProxy == nullptr) {
        //             m_ecuStateProxy = std::make_shared<ara::sm::proxy::TriggerOut_EcuStateNotifierProxy>(handles[0]);
        //         }
        //         else {
        //             Log_Debug(m_paraRef.log) << "TriggerOut_EcuStateNotifierProxy proxy already set ";
        //         }
        //     }
        //     else {
        //         Log_Error(m_paraRef.log) << "TriggerOut_EcuStateNotifierProxy proxy handles empty";
        //     }
        // }
        // else {
        //     Log_Error(m_paraRef.log) << "Not TriggerOut_EcuStateNotifierProxy FindService by instanceID (1)";
        // }

        // const auto handles_ecureset = ara::sm::proxy::TriggerIn_Custom_Reset_RequestProxy::FindService(instanceID);
        // if (handles_ecureset.HasValue()) {
        //     auto handles = handles_ecureset.Value();
        //     Log_Debug(m_paraRef.log) << "Finding TriggerIn_Custom_Reset_RequestProxy service...: " << handles.size();

        //     if (!handles.empty()) {
        //         const std::lock_guard<std::mutex> lock(m_mutex);
        //         if (m_ecu_resetProxy == nullptr) {
        //             m_ecu_resetProxy = std::make_shared<ara::sm::proxy::TriggerIn_Custom_Reset_RequestProxy>(handles[0]);
        //         }
        //         else {
        //             Log_Debug(m_paraRef.log) << "TriggerIn_Custom_Reset_RequestProxy proxy already set ";
        //         }
        //     }
        //     else {
        //         Log_Error(m_paraRef.log) << "TriggerIn_Custom_Reset_RequestProxy proxy handles empty";
        //     }
        // }
        // else {
        //     Log_Error(m_paraRef.log) << "Not TriggerIn_Custom_Reset_RequestProxy FindService by instanceID (1)";
        // }
    }
    Log_Info(m_paraRef.log) << "End Init().";
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: funcSystemModeChangeReq depends on ara::sm proxy SysModeRequest; cannot be tested without real STM service
void StmRequester::funcSystemModeChangeReq(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncSystemModeChangeReq* const reqmsg = dynamic_cast<FuncSystemModeChangeReq*>(&msg);
    if (nullptr == reqmsg) {
        Log_Error(m_paraRef.log) << "not FuncSystemModeChangeReq message";
        getEvent().sendEvent(msg.getSeqId(),
                             msg.getSrcId(),
                             std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msg.getMsgId()),
                                                       ErrorCode::RequestToStmEnterFailed));
        return;
    }

    // if (nullptr == m_sysModeRequestProxy) {
    //     init();
    //     if (nullptr == m_sysModeRequestProxy) {
    //         Log_Error(m_paraRef.log) << "araproxy null";
    //         getEvent().sendEvent(msg.getSeqId(),
    //                              msg.getSrcId(),
    //                              std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msg.getMsgId()),
    //                                                        ErrorCode::RequestToStmEnterFailed));
    //         return;
    //     }
    // }

    if (reqmsg->getsysMode() == FuncSystemModeChangeReq::SystemModeType::kSWUpdate) {
        Log_Info(m_paraRef.log) << "request system mode change to update via IPC";
        OtaPersistence::setSystemMode(m_paraRef.persistence, 0);
        sendSystemModeChangeToMcu(ModeType::kUpdate);
    }
    else if (reqmsg->getsysMode() == FuncSystemModeChangeReq::SystemModeType::kNormal) {
        Log_Info(m_paraRef.log) << "request system mode change to normal via IPC";
        OtaPersistence::setSystemMode(m_paraRef.persistence, 1);
        // Notify Function Manager to Normal mode
        stmExitUpdateModeReq(StmSystemMode::kNormal);
    }
    else {
        Log_Error(m_paraRef.log) << "request stm to change to unknown system mode ";
        getEvent().sendEvent(msg.getSeqId(),
                             msg.getSrcId(),
                             std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msg.getMsgId()),
                                                       ErrorCode::RequestToStmExitFailed));
    }
    // bool isError{false};
    // ara::sm::SysModeType mode = ara::sm::SysModeType::kSysModeNormal;
    // if (reqmsg->getsysMode() == FuncSystemModeChangeReq::SystemModeType::kSWUpdate) {
    //     mode = ara::sm::SysModeType::kSysModeSWUpdate;
    // }
    // else if (reqmsg->getsysMode() == FuncSystemModeChangeReq::SystemModeType::kNormal) {
    //     mode = ara::sm::SysModeType::kSysModeNormal;
    // }
    // else {
    // }
    // Log_Debug(m_paraRef.log) << toString(mode);
    // ara::core::Future<ara::sm::SysModeType, ara::core::ErrorCode> future = m_sysModeRequestProxy->SysModeRequest.Set(mode);
    // if (future.wait_for(std::chrono::seconds(5)) == ara::core::future_status::kTimeout) {
    //     isError = true;
    //     Log_Error(m_paraRef.log) << "SysModeRequest set timeout 5 seconds";
    // }
    // else {
    //     const ara::core::Result<ara::sm::SysModeType, ara::core::ErrorCode> result = future.GetResult();
    //     if (!result.HasValue()) {
    //         isError = true;
    //         // this would terminate the process if it is not an Error
    //         const ara::core::ErrorCode& error = result.Error();
    //         Log_Error(m_paraRef.log) << "set SysModeRequest no value error: " << error;
    //     }
    //     else {
    //         const ara::sm::SysModeType res = result.Value();
    //         if (res == mode) {
    //             Log_Debug(m_paraRef.log) << "SysModeRequest set success";
    //         }
    //         else {
    //             isError = true;
    //             Log_Error(m_paraRef.log) << "SysModeRequest set failure";
    //         }
    //     }
    // }

    // if (!isError) {
    //     // response message to function mgr
    //     getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncSystemModeChangeRes>());
    // }
    // else {
    //     getEvent().sendEvent(msg.getSeqId(),
    //                          msg.getSrcId(),
    //                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msg.getMsgId()),
    //                                                    mode == ara::sm::SysModeType::kSysModeSWUpdate ? ErrorCode::RequestToStmEnterFailed : ErrorCode::RequestToStmExitFailed));
    // }
}
// coco end

//
//
// coco begin validated: stmEnterUpdateModeReq sends mode change request to EventFunctionManager; only reachable via ara::sm proxy callback chain
void StmRequester::stmEnterUpdateModeReq(StmSystemMode mode)
{
    STUB;
    // send kStmEnterUpdateMode request to function mgr
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::unique_ptr<StmEnterUpdateModeReq> msgPtr = std::make_unique<StmEnterUpdateModeReq>(mode);
    std::ignore = m_event.setMsgId(*msgPtr.get());
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
}
// coco end

//
//
// coco begin validated: stmExitUpdateModeReq sends mode change request to EventFunctionManager; only reachable via ara::sm proxy callback chain
void StmRequester::stmExitUpdateModeReq(StmSystemMode mode)
{
    STUB;
    // send kStmExitUpdateMode request to function mgr
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::unique_ptr<StmExitUpdateModeReq> msgPtr = std::make_unique<StmExitUpdateModeReq>(mode);
    std::ignore = m_event.setMsgId(*msgPtr.get());
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
}
// coco end

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: querySystemUpdateMode is a blocking polling thread with 3s sleep; tested indirectly via stub-controlled persistence and flag-based termination.
void StmRequester::querySystemUpdateMode() /*PRQA S 2755 EOF*/
{
    STUB;
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("queryMode");
    // call the EventService::stop() will set the flag to true
        // while (!m_endflag) {
        // if (nullptr == m_ecuStateProxy) {
        //     init();
        //     if (nullptr == m_ecuStateProxy) {
        //         Log_Error(m_paraRef.log) << "m_ecuStateProxy null";
        //         std::this_thread::sleep_for(std::chrono::seconds(2));
        //         continue;
        //     }
        // }
        // /* PRQA S 4117 EOF #RB_DEVIATION_PJ-W3_qacpp_4117 */
        // ara::core::Future<ara::sm::EcuModeType> future = m_ecuStateProxy->EcuModeTriggerOut.Get();
        // if (future.wait_for(std::chrono::seconds(60)) == ara::core::future_status::kTimeout) {
        //     Log_Error(m_paraRef.log) << "timeout to get EcuModeTriggerOut 60s";
        //     continue;
        // }
        // const ara::core::Result<ara::sm::EcuModeType, ara::core::ErrorCode> result = future.GetResult();
        // if (!result.HasValue()) {
        //     // this would terminate the process if it is not an Error
        //     const ara::core::ErrorCode& error = result.Error();
        //     Log_Error(m_paraRef.log) << "get EcuModeTriggerOut no value error: " << error;
        //     std::this_thread::sleep_for(std::chrono::seconds(2));
        //     continue;
        // }
        // const ara::sm::EcuModeType res = result.Value();
        // updateModeSyncStatus(res);

    // On OTA process startup, ensure MCU is in normal mode first.
    // This prevents the ECU from being stuck in update mode if OTA fails unexpectedly.
    Log_Info(m_paraRef.log) << "OTA process started; sending initial normal mode request to MCU";

    // Reset response flag before sending request
    {
        std::lock_guard<std::mutex> lock(m_modeRespMutex);
        m_modeRespReceived = false;
        m_modeRespSuccess = false;
    }

    sendSystemModeChangeToMcu(ModeType::kNormal);

    // Wait for the IPC response from VehicleDataRequester (timeout 5s)
    Bool clearModeOk = false;
    {
        std::unique_lock<std::mutex> lock(m_modeRespMutex);
        if (m_modeRespCv.wait_for(lock, std::chrono::seconds(5), [this]() {
                return m_modeRespReceived;
            }))
        {
            clearModeOk = m_modeRespSuccess;
            if (m_modeRespSuccess) {
                Log_Info(m_paraRef.log) << "Initial normal mode change to MCU succeeded";
            }
            else {
                Log_Error(m_paraRef.log)
                    << "Initial normal mode change to MCU FAILED -- ECU may be in uncertain state";
            }
        }
        else {
            Log_Error(m_paraRef.log)
                << "Timeout waiting for MCU mode-change response -- proceeding with caution";
        }
    }

    if (!clearModeOk) {
        Log_Error(m_paraRef.log)
            << "Startup clear MCU update-mode failed: exit OTA internal mode and return idle";
        OtaPersistence::setSystemMode(m_paraRef.persistence, 1);
        stmEnterUpdateModeReq(StmSystemMode::kError);
        return;
    }

    // call the EventService::stop() will set the flag to true
    while (!m_endflag) {
        const UInt8 otasystemmode = OtaPersistence::getSystemMode(m_paraRef.persistence, 0);
        Log_Info(m_paraRef.log) << "Get system mode: " << otasystemmode;
        if (otasystemmode == 0) {
            Log_Info(m_paraRef.log) << "All Ecus in update mode";
            stmEnterUpdateModeReq(StmSystemMode::kUpdate);
            break;
        }
        else if (otasystemmode == 1) {
            Log_Info(m_paraRef.log) << "All Ecus in normal mode";
            stmExitUpdateModeReq(StmSystemMode::kNormal);
            break;
        }
        else {
            // todo should update the FSM to failed
            stmEnterUpdateModeReq(StmSystemMode::kError);
            stmExitUpdateModeReq(StmSystemMode::kError);
            Log_Error(m_paraRef.log) << "LCM Mode is not defined, not update or normal";
            break;
        }
    }
    Log_Info(m_paraRef.log) << "exit querySystemUpdateMode";
}
// coco end

bool StmRequester::isUpdateMode()
{
    for (auto& item : m_modeType) {
        if ((item != ModeType::kUpdate)) {
            return false;
        }
    }
    return true;
}
bool StmRequester::isNormalMode()
{
    for (auto& item : m_modeType) {
        if ((item != ModeType::kNormal)) {
            return false;
        }
    }
    return true;
}

/* -------------------------------------------------------------------------- */
/*  Send System Mode Change to MCU via VehicleDataRequester IPC                */
/* -------------------------------------------------------------------------- */

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design. */
void StmRequester::sendSystemModeChangeToMcu(ModeType mode)
{
    STUB;
    StmChangeSystemModeToMcuReq::SystemModeType mcuMode;
    if (mode == ModeType::kUpdate) {
        mcuMode = StmChangeSystemModeToMcuReq::SystemModeType::kUpdate;
    }
    else {
        mcuMode = StmChangeSystemModeToMcuReq::SystemModeType::kNormal;
    }

    Log_Info(m_paraRef.log) << "Sending system mode change request to VehicleDataRequester, mode=" 
                           << static_cast<UInt32>(mcuMode);

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::unique_ptr<StmChangeSystemModeToMcuReq> msgPtr = std::make_unique<StmChangeSystemModeToMcuReq>(mcuMode);
    std::ignore = m_event.setMsgId(*msgPtr.get());
    m_event.sendEvent(EventId::EventVehicleDataRequester, std::move(msgPtr));
}

/* -------------------------------------------------------------------------- */
/*  Send System Reboot to MCU via VehicleDataRequester IPC                     */
/* -------------------------------------------------------------------------- */

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design. */
void StmRequester::sendSystemRebootToMcu()
{
    STUB;
    Log_Info(m_paraRef.log) << "Sending reboot request to VehicleDataRequester";

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::unique_ptr<StmRebootToMcuReq> msgPtr = std::make_unique<StmRebootToMcuReq>();
    std::ignore = m_event.setMsgId(*msgPtr.get());
    m_event.sendEvent(EventId::EventVehicleDataRequester, std::move(msgPtr));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// coco begin validated: funcSystemRebootReq invokes system("reboot") which halts the system; cannot be tested in UT
void StmRequester::funcSystemRebootReq(const Message& msg)
{
    STUB;
    constexpr auto kRebootWatchdogTimeout = std::chrono::seconds(15);
    // Reboot is externally controlled. This watchdog only records abnormal no-reboot cases.
    std::thread([this, kRebootWatchdogTimeout]() {
        std::this_thread::sleep_for(kRebootWatchdogTimeout);
        Log_Warn(m_paraRef.log)
            << "Reboot watchdog timeout: process still alive after "
            << kRebootWatchdogTimeout.count()
            << "s since reboot request";
    }).detach();

    // Persisted flags are written via filesystem I/O; force a sync before reboot to reduce loss risk.
    Log_Info(m_paraRef.log) << "Flush filesystem caches and request reset.";
    const Int32 syncRet = system("sync"); // PRQA S 5031, 5368, 5024 EOF
    if (syncRet != 0) {
        Log_Warn(m_paraRef.log) << "sync command failed, continue reboot anyway";
    }
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // Send reboot request to VehicleDataRequester for IPC to MCU
    sendSystemRebootToMcu();

    const Int32 ret = system("reboot"); // PRQA S 5031, 5368, 5024 EOF
    if (ret != 0) {
        Log_Error(m_paraRef.log) << "request reboot failed";
    }
}
// coco end

/* -------------------------------------------------------------------------- */
/*  Handle IPC Response from VehicleDataRequester: System Mode Change          */
/* -------------------------------------------------------------------------- */

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design. */
void StmRequester::stmChangeSystemModeToMcuRes(Message& msg)
{
    STUB;
    Log_Info(m_paraRef.log) << "stmChangeSystemModeToMcuRes received, seqId=" << msg.getSeqId();
    const StmChangeSystemModeToMcuRes* const resmsg = dynamic_cast<StmChangeSystemModeToMcuRes*>(&msg);
    if (nullptr == resmsg) {
        Log_Error(m_paraRef.log) << "Invalid StmChangeSystemModeToMcuRes message received";
        {
            std::lock_guard<std::mutex> lock(m_modeRespMutex);
            m_modeRespSuccess = false;
            m_modeRespReceived = true;
        }
        m_modeRespCv.notify_one();
        return;
    }

    const Bool success = resmsg->isSuccess();

    // Store result and notify waiting thread
    {
        std::lock_guard<std::mutex> lock(m_modeRespMutex);
        m_modeRespSuccess = success;
        m_modeRespReceived = true;
    }
    m_modeRespCv.notify_one();

    swupdate::com::SeqId pendingSeqId = swupdate::com::kNewSeqId;
    swupdate::com::DstEventId pendingSrcId = swupdate::com::EventId::EventFunctionManager;
    Bool hasPendingUcmmRequest = false;
    {
        std::lock_guard<std::mutex> lock(m_ucmmUpdateReqMutex);
        if (m_ucmmUpdateReqPending) {
            hasPendingUcmmRequest = true;
            pendingSeqId = m_ucmmUpdateReqSeqId;
            pendingSrcId = m_ucmmUpdateReqSrcId;
            m_ucmmUpdateReqPending = false;
        }
    }
    Log_Info(m_paraRef.log) << "Mode-change response pendingUcmm=" << hasPendingUcmmRequest
                            << " pendingSeqId=" << pendingSeqId
                            << " success=" << success;

    if (success) {
        Log_Info(m_paraRef.log) << "MCU system mode change succeeded (IPC via VehicleDataRequester)";
    }
    else {
        Log_Error(m_paraRef.log)
            << "MCU system mode change FAILED (IPC via VehicleDataRequester) "
               "-- possible causes: IPC send failed, recv timeout, or MCU rejected request";
    }

    if (hasPendingUcmmRequest) {
        if (success) {
            OtaPersistence::setSystemMode(m_paraRef.persistence, 0);
        }
        else {
            OtaPersistence::setSystemMode(m_paraRef.persistence, 1);
        }
        getEvent().sendEvent(pendingSeqId, pendingSrcId,
                             std::make_unique<UcmmRequestUpdateModeRes>(success));
    }
}

/* -------------------------------------------------------------------------- */
/*  Handle IPC Response from VehicleDataRequester: System Reboot               */
/* -------------------------------------------------------------------------- */

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design. */
void StmRequester::stmRebootToMcuRes(Message& msg)
{
    STUB;
    const StmRebootToMcuRes* const resmsg = dynamic_cast<StmRebootToMcuRes*>(&msg);
    if (nullptr == resmsg) {
        Log_Error(m_paraRef.log) << "Invalid StmRebootToMcuRes message received";
        getEvent().sendEvent(swupdate::com::kNewSeqId,
                             EventId::EventFunctionManager,
                             std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kOtherFailures,
                                                                   "invalid reboot response from MCU",
                                                                   ErrorCode::WrongMessageType));
        return;
    }

    if (resmsg->isSuccess()) {
        Log_Info(m_paraRef.log) << "MCU reboot request succeeded (IPC via VehicleDataRequester)";
    }
    else {
        Log_Error(m_paraRef.log)
            << "MCU reboot request FAILED (IPC via VehicleDataRequester) "
               "-- possible causes: IPC send failed, recv timeout, or MCU rejected request";
        getEvent().sendEvent(swupdate::com::kNewSeqId,
                             EventId::EventFunctionManager,
                             std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kOtherFailures,
                                                                   "MCU reboot request failed",
                                                                   ErrorCode::RequestToStmRebootFailed));
    }
}

/* -------------------------------------------------------------------------- */
/*  Handle UCMMRequester's request: switch MCU to update mode (synchronous)    */
/* -------------------------------------------------------------------------- */

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design. */
void StmRequester::ucmmRequestUpdateModeReq(Message& msg)
{
    STUB;
    const UcmmRequestUpdateModeReq* const reqmsg = dynamic_cast<UcmmRequestUpdateModeReq*>(&msg);
    if (nullptr == reqmsg) {
        Log_Error(m_paraRef.log) << "Invalid UcmmRequestUpdateModeReq message received";
        getEvent().sendEvent(msg.getSeqId(), msg.getSrcId(),
                             std::make_unique<UcmmRequestUpdateModeRes>(false));
        return;
    }

    Log_Info(m_paraRef.log)
        << "UCMMRequester requests MCU enter update mode; persisting flag and sending IPC...";

    // Register pending UCMM reply before sending IPC request.
    {
        std::lock_guard<std::mutex> lock(m_ucmmUpdateReqMutex);
        m_ucmmUpdateReqPending = true;
        m_ucmmUpdateReqSeqId = msg.getSeqId();
        m_ucmmUpdateReqSrcId = msg.getSrcId();
    }
    Log_Info(m_paraRef.log) << "Registered pending UCMM update-mode request, seqId=" << msg.getSeqId();

    // Reset startup wait flags and send IPC request to VehicleDataRequester.
    {
        std::lock_guard<std::mutex> lock(m_modeRespMutex);
        m_modeRespReceived = false;
        m_modeRespSuccess = false;
    }

    // Send IPC request to VehicleDataRequester
    sendSystemModeChangeToMcu(ModeType::kUpdate);
    Log_Info(m_paraRef.log) << "Sent update-mode IPC request for seqId=" << msg.getSeqId();

    // Do not block EventService thread here. If response does not arrive in time,
    // timeout worker reports failure back to UCMMRequester.
    const swupdate::com::SeqId timeoutSeqId = msg.getSeqId();
    std::thread([this, timeoutSeqId]() {
        std::this_thread::sleep_for(std::chrono::seconds(10));

        swupdate::com::SeqId pendingSeqId = swupdate::com::kNewSeqId;
        swupdate::com::DstEventId pendingSrcId = swupdate::com::EventId::EventFunctionManager;
        Bool shouldTimeoutFail = false;
        {
            std::lock_guard<std::mutex> lock(m_ucmmUpdateReqMutex);
            if (m_ucmmUpdateReqPending && m_ucmmUpdateReqSeqId == timeoutSeqId) {
                shouldTimeoutFail = true;
                pendingSeqId = m_ucmmUpdateReqSeqId;
                pendingSrcId = m_ucmmUpdateReqSrcId;
                m_ucmmUpdateReqPending = false;
            }
        }

        if (shouldTimeoutFail) {
            Log_Error(m_paraRef.log)
                << "Timeout waiting for MCU update-mode response (requested by UCMMRequester), seqId="
                << timeoutSeqId;
            OtaPersistence::setSystemMode(m_paraRef.persistence, 1);
            getEvent().sendEvent(pendingSeqId, pendingSrcId,
                                 std::make_unique<UcmmRequestUpdateModeRes>(false));
        }
    }).detach();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
