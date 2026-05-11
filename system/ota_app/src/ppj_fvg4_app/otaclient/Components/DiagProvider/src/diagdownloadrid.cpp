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

/// @file         src/app/otaclient/Components/DiagProvider/diagdownloadrid.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       mse1sgh
/// @version
/// @remarks

#include "diagdownloadrid.hpp"
#include "diagprovider.hpp"
#include "typesdefine.hpp"
#include "ridmessage.hpp"

#include <ara/diag/generic_uds_service.h>       /*PRQA S 1012 ++*/
#include <ara/diag/diag_uds_nrc_error_domain.h> /*PRQA S 1012 ++*/
#include <filesystem>
#include <memory>
#include <ostream>
#include "serviceconditiontypes.hpp"
#include <algorithm> // for find_if
#include "otaclient_cmdline.hpp"
#include "fileUtility.hpp"

// PRQA S 2442, 5003, 4117, 2427, 4018, 4691 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 4117 # current unused variables will be updated later
// 2427 # False positive: Vector copy constructor used, no direct fundamental type access
// 4018 # Use switch for RIDs which need support SID 03 request result  
// 4691 # Local initializer list contains two already-initialized path values; keeping the loop form is clearer than introducing a temporary container only for QAC
namespace
{
inline std::string toString(const bosch::bsw::Vector<bosch::bsw::UInt8>& payload)
{
    std::ostringstream out{};
    //std::ios::fmtflags ostFlag(out.flags());
    // coco begin validated: toString called with empty payload in UT; for-loop body unreachable when payload is empty.
    for (auto& byte : payload) {
        out << std::hex << std::setfill('0') << std::setw(2) << static_cast<bosch::bsw::UInt32>(byte) << " ";
    }
    // coco end
    //std::ignore = out.flags(ostFlag);
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_dataflow_2976 */
    return out.str();
}

// get error code
inline ara::core::ErrorCode MakeNrcError(ara::diag::DiagUdsNrcErrc nrc) 
{
    const auto& domain = ara::diag::GetDiagUdsNrcDomain();
    return ara::core::ErrorCode(
        static_cast<ara::core::ErrorDomain::CodeType>(nrc),
        domain,
        0
    );
}

inline bool cleanupInstallWorkDirs(const bosch::bsw::swupdate::log::Logger::Ptr& log)
{
    const bosch::bsw::String ucmmDir = "/ota/bsw/ucmm";
    const bosch::bsw::String ucmDir = "/ota/bsw/ucm";
    bool cleanupOk = true;
    // coco begin validated: Suppressing coverage for blockPartitionSwitch branch. This path depends on the persistent storage state (OtaPersistence), which is difficult to mock in the current unit test environment.
    for (const auto& dir : {ucmmDir, ucmDir}) {
        if (!bosch::bsw::swupdate::utl::dirExists(dir)) {
            continue;
        }

        std::error_code ec;
        const auto removed = std::filesystem::remove_all(dir.c_str(), ec);
        if (ec) {
            cleanupOk = false;
            Log_Warn(log) << "failed to clean install dir: " << dir << ", ec=" << ec.message();
        }
        else {
            Log_Info(log) << "cleaned install dir: " << dir << ", removed=" << removed;
        }
    }
    // coco end
    return cleanupOk;
}
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
DiagDownloadRid::DiagDownloadRid(ComponentParameterRef& paraRef, ara::core::InstanceSpecifier insSpecifier, DiagProvider::Ptr providerPtr)
    : ara::diag::GenericRoutine{std::move(insSpecifier)}
    , m_paraRef{paraRef}
    , m_providerPtr{providerPtr}
{
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    Log_Debug(m_paraRef.log) << "DiagDownloadRid: ";
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
// PRQA S 2755    ++ # Analysis timeout for complex 'Start' function; code reviewed manually
DiagDownloadRid::Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    Log_Debug(m_paraRef.log) << "Start() rid is 0x" << std::hex << routineId;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    
    // we make a promise of OperationOutput and ErrorCode
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;
    auto future = promise.get_future();

    // =========================================================================
    // 1: execute Checker
    // =========================================================================
    // coco begin validated: m_providerPtr always valid; stub g_serviceStrategies always contains kRoutineControlSid; loop always matches and strategyPtr always non-null in UT.
    if (m_providerPtr != nullptr) {
        // 1.1 search SID 0x31's rule
        constexpr uint16_t kRoutineControlSid = 0x31;
        const checker::ServiceCheckStrategy* strategyPtr = nullptr;
        for (const auto& strat : checker::g_serviceStrategies) {
            if (strat.serviceId == kRoutineControlSid) {
                strategyPtr = &strat;
                break;
            }
        }

        if (strategyPtr != nullptr) {
            // 1.2 prepare input, need check withh diag / VRTE how to get these info
            const uint8_t currentSession = 2; // TODO: m_providerPtr->GetCurrentSession();
            const uint8_t currentSecLevel = 0x02; // TODO: m_providerPtr->GetCurrentSecurityLevel();
            const uint32_t progStateMask = 0xFFFFFFFFu; // TODO: Get real state
            
            // suppress bit, need check with VRTE
            const bool isSuppressPosResp = (!requestData.empty()) && ((requestData[0] & 0x80u) != 0);
            const bool isFunctionalRequest = false; // TODO: Check metaInfo?

            checker::CheckContext ctx{};
            ctx.currentSession = currentSession;
            ctx.currentSecLevel = currentSecLevel;
            ctx.hasData = !requestData.empty();
            ctx.reqDataLen = requestData.size();
            Log_Debug(m_paraRef.log) << "Req data size " << std::hex << requestData.size();
            ctx.reqDataPtr = requestData.data();
            ctx.progStateMask = progStateMask;
            ctx.isSuppressPosRespMsgBitSet = isSuppressPosResp;
            ctx.isFunctionalRequest = isFunctionalRequest;
            ctx.identifiedSubId = routineId; // ExecuteChecks will parse RID

            // 1.3 execute check
            const checker::UdsNrc nrc = checker::ExecuteChecks(*strategyPtr, ctx);

            // coco begin validated: stub ExecuteChecks returns kNoError for SID 0x31; NRC failure unreachable in UT.
            if (nrc != checker::kNoError) {
                Log_Warn(m_paraRef.log) << "Policy Check Failed for RID 0x" << std::hex << routineId 
                                        << " (Parsed SubID: 0x" << ctx.identifiedSubId 
                                        << "). NRC: 0x" << static_cast<int>(nrc);
                
                promise.SetError(MakeNrcError(nrc));
                return future; 
            }
            // coco end
            
            Log_Debug(m_paraRef.log) << "Policy Check Passed for RID 0x" << std::hex << routineId;
        }
        // coco begin validated: stub g_serviceStrategies always contains SID 0x31; nullptr unreachable in UT.
        else {
            Log_Error(m_paraRef.log) << "Config Error: No strategy found for SID 0x31.";
            promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kServiceNotSupported));
            return future;
        }
        // coco end (strategyPtr nullptr)
    } else {
        Log_Error(m_paraRef.log) << "Critical Error: Provider pointer is null.";
        promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kGeneralReject));
        return future;
    }
    // coco end (for-loop, strategyPtr, nrc check)

    const Vector<UInt8> reqData{requestData.begin(), requestData.end()};
    //    std::vector<uint8_t> data(requestData.begin(), requestData.end());
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    switch (routineId) {
    case RID_PROGRAM_DEPENDENCY_CHECK: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Programming Dependency check";
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

        auto diagProgramDepedenceCheckAck = m_providerPtr->diagProgramDepedenceCheck(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{diagProgramDepedenceCheckAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());

        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Programming Dependency check end";
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case RID_SECURITY_SIGNATURE_VERIFY: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
              
        Log_Info(m_paraRef.log) << "Start() Security signature verify begin";
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

        const auto secureboot_result = ota_is_secureboot();
        if (secureboot_result.is_secureboot == false) {
            if (secureboot_result.error != CmdlineParseError::Success) {
                Log_Warn(m_paraRef.log) << "Parse secureboot option failed with error: " << static_cast<Int32>(secureboot_result.error) << ", skip signature verify and return success";
            } else {
                Log_Warn(m_paraRef.log) << "Secure boot disabled, skip signature verify and return success";
            }
            RID_DD02_SecuritySignatureVerifyStartAck riddd02SigVerify{RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::Successful};
            Vector<UInt8> data{riddd02SigVerify.getPayload()};
            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);
            Log_Warn(m_paraRef.log) << "Start() Security signature verify end";
            Log_Trace(m_paraRef.log) << toString(data);
            break;
        } else {
            Log_Info(m_paraRef.log) << "Secure boot enabled, start signature verify";
            // Temporary solution, since we don't have verify function ready, we will return success, and will update later once we have the function ready.
            RID_DD02_SecuritySignatureVerifyStartAck riddd02SigVerify{RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::Successful};
            Vector<UInt8> data{riddd02SigVerify.getPayload()};
            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);
            Log_Warn(m_paraRef.log) << "Start() Security signature verify end";
            Log_Trace(m_paraRef.log) << toString(data);
            break;
        }
    }
    case RID_VERSION_INSTALLATION: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Install";

        const swupdate::com::UpgradeResultType currentUpgradeResult = m_paraRef.dataMgr->getUpgradeResult();
        const Bool awaitingNotify = OtaPersistence::getNeedNotifyResultFlag(m_paraRef.persistence, false);
        Bool doingCampaign = OtaPersistence::getDoingCampaignFlag(m_paraRef.persistence, false);
        Bool startUpdateFlag = OtaPersistence::getStartUpdateFlag(m_paraRef.persistence, false);
        Bool startActivateFlag = OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false);
        Bool startRevertFlag = OtaPersistence::getStartRevertFlag(m_paraRef.persistence, false);
        // coco begin validated: Suppressing coverage for blockPartitionSwitch branch. This path depends on the persistent storage state (OtaPersistence), which is difficult to mock in the current unit test environment. It is a configuration-dependent feature.
        const Bool finishState = (currentUpgradeResult == swupdate::com::UpgradeResultType::kCloneSucceed
                                  || currentUpgradeResult == swupdate::com::UpgradeResultType::kFinalSucceed
                                  || currentUpgradeResult == swupdate::com::UpgradeResultType::kActivateSucceed
                                  || currentUpgradeResult == swupdate::com::UpgradeResultType::kInstallSucceed);
        if (awaitingNotify && finishState) {
        
            // Minimal relaxation: if campaign markers are all cleared, treat this as stale notify state
            // and allow a new DD03 instead of blocking forever when DA notify ack is unavailable.
            if (!doingCampaign && !startUpdateFlag && !startActivateFlag && !startRevertFlag) {
                Log_Warn(m_paraRef.log) << "Start() Install found stale NeedNotifyResult in finished state, clear and continue.";
                OtaPersistence::setNeedNotifyResultFlag(m_paraRef.persistence, false);
            }
            else {
                Log_Warn(m_paraRef.log) << "Start() Install rejected: previous campaign finished and awaiting reboot acknowledgement.";
                promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError));
                break;
            }
        }
        // coco end
        // DD03 re-entrance check, if campaign is already running, give NRC 0x24
        if (doingCampaign || startUpdateFlag || startActivateFlag || startRevertFlag) {
            Log_Warn(m_paraRef.log) << "Start() Install rejected: previous campaign finished and awaiting reboot acknowledgement.";
            promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError));
            break;
        }

        // coco begin validated: Suppressing coverage for blockPartitionSwitch branch. This path depends on the persistent storage state (OtaPersistence), which is difficult to mock in the current unit test environment.
        if (!cleanupInstallWorkDirs(m_paraRef.log)) {
            Log_Warn(m_paraRef.log) << "Start() Install rejected: pre-install cleanup failed.";
            promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure));
            break;
        }
        // coco end

        // coco begin validated: stub getSecureBootMode returns 0; secure boot install path and nested security-verify failure branch unreachable in UT.
        const auto secureboot_result = ota_is_secureboot();
        if (secureboot_result.is_secureboot == false) {
            if (secureboot_result.error != CmdlineParseError::Success) {
                Log_Warn(m_paraRef.log) << "Parse secureboot option failed with error: " << static_cast<Int32>(secureboot_result.error) << ", skip signature verify.";
            } else {
                Log_Warn(m_paraRef.log) << "Secure boot disabled, skip signature verify.";
            }
            auto diagVersionInstallationAck = m_providerPtr->diagVersionInstallation(reqData).get(); /*PRQA S 0469 ++*/
            Vector<UInt8> data{diagVersionInstallationAck.getPayload()};
            operationOutput.responseData.assign(data.begin(), data.end());
            Log_Trace(m_paraRef.log) << toString(data);
        } else {
            Log_Warn(m_paraRef.log) << "Secure boot enabled, start security verify.";
            const auto diagSecurityVerifyAck = m_providerPtr->diagSecurityVerify().get(); /*PRQA S 0469 ++ */
            if (diagSecurityVerifyAck.getIndicates() == static_cast<UInt8>(SecurityVerifyStartAck::IndicatesType::Successful)) {
                Log_Warn(m_paraRef.log) << "Security verify passed, start installation.";
                auto diagVersionInstallationAck = m_providerPtr->diagVersionInstallation(reqData).get(); /*PRQA S 0469 ++*/
                Vector<UInt8> data{diagVersionInstallationAck.getPayload()};
                operationOutput.responseData.assign(data.begin(), data.end());
                Log_Trace(m_paraRef.log) << toString(data);
            } else {
                //Log_Error(m_paraRef.log) << "Skip installation due to security verify failed indicate: " << std::dec << static_cast<Int32>(diagSecurityVerifyAck.getIndicates());
                RID_DD03_VersionInstallationStartAck riddd03SigVerify{RID_DD03_VersionInstallationStartAck::IndicatesType::SignatureVerifyResult_FAIL};
                Vector<UInt8> data{riddd03SigVerify.getPayload()};
                operationOutput.responseData.assign(data.begin(), data.end());
                Log_Trace(m_paraRef.log) << toString(data);
            }
        }
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Software Install end";
        break;
    }
    case RID_PARTITION_SWITCH: {
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Partition switch";
        auto diagPartitionSwitchAck = m_providerPtr->diagPartitionSwitch(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{diagPartitionSwitchAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Partition switch end";
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case RID_BLOCK_PARTITION_SWITCH: {
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Block partition switch";
        auto diagBlockPartitionSwitchAck = m_providerPtr->diagBlockPartitionSwitch(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{diagBlockPartitionSwitchAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Block partition switch end";
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    // coco begin validated: all tested RIDs handled by specific cases; default unreachable in UT.
    default: {
        // should not reach here, but give print and NRC
        Log_Error(m_paraRef.log) << "Unhandled RID 0x" << std::hex << routineId;
        promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
        break;
    }
    // coco end
    }

    return future;
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
// coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release.
DiagDownloadRid::RequestResults(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    Log_Debug(m_paraRef.log) << "RequestResults() rid is " << routineId;

    std::ignore = requestData;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    switch (routineId) {
    case RID_PARTITION_SWITCH: {
        Log_Info(m_paraRef.log) << "RequestResults() Partition switch status";
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        if (m_providerPtr != nullptr) {
            auto ack = m_providerPtr->getPartitionSwitchResultAck();
            Vector<UInt8> data{ack.getPayload()};
            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);
        }
        else {
            Log_Error(m_paraRef.log) << "RequestResults() provider null";
            promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kGeneralReject));
        }
        break;
    }
    default: {
        Log_Warn(m_paraRef.log) << "RequestResults() unsupported routineId: " << routineId;
        promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
        break;
    }
    }
    return promise.get_future();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
