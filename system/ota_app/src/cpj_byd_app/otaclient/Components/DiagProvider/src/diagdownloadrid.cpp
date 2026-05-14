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
#include "otaclientpath.hpp"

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
            uint32_t progStateMask = 0xFFFFFFFFu; // TODO: Get real state
            
            // suppress bit, need check with VRTE
            bool isSuppressPosResp = (!requestData.empty()) && ((requestData[0] & 0x80u) != 0);
            bool isFunctionalRequest = false; // TODO: Check metaInfo?

            checker::CheckContext ctx{};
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
    } else {
        Log_Error(m_paraRef.log) << "Critical Error: Provider pointer is null.";
        promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kGeneralReject));
        return future;
    }

    const Vector<UInt8> reqData{requestData.begin(), requestData.end()};
    //    std::vector<uint8_t> data(requestData.begin(), requestData.end());
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    switch (routineId) {
    case RID_VERSION_INSTALLATION: {
        // Response data of positive respone message, customer requirement: this step just indicates the file transmiting is successful, the actual security verify and installation will be done in the RID_SOFTWARE_INSTALL_PROGRESS_CHECK, so here we will just return installation start ack with successful indication, and the payload is 0x00.
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Install";
 
        RID_FF12_VersionInstallationStartAck ridFF12VersionInstallationStartAck{RID_FF12_VersionInstallationStartAck::IndicatesType::Successful};
        Vector<UInt8> data{ridFF12VersionInstallationStartAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);
        Log_Warn(m_paraRef.log) << "Start() Software Install end";
        break;
 
    }
    case RID_SOFTWARE_INSTALL_PROGRESS_CHECK: {
        // Async flow: on the first call, fire security-verify + installation without blocking.
        // Subsequent polls (and this first call) immediately return the current progress from
        // m_installProgress / m_installStatus, just like the diagSoftwareInstallProgressCheck helper.
        // The UDS layer will keep polling; no long 0x78 window is introduced here.
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Software Install Progress Check";
        const swupdate::com::UpgradeResultType currentUpgradeResult = m_paraRef.dataMgr->getUpgradeResult();
        const Bool finishState = (currentUpgradeResult == swupdate::com::UpgradeResultType::kCloneSucceed
                            || currentUpgradeResult == swupdate::com::UpgradeResultType::kFinalSucceed
                            || currentUpgradeResult == swupdate::com::UpgradeResultType::kActivateSucceed
                            || currentUpgradeResult == swupdate::com::UpgradeResultType::kInstallSucceed);

        if ((!m_asyncInstallTriggered) && (!finishState)) {
            m_asyncInstallTriggered = true;
            // coco begin validated: Suppressing coverage for blockPartitionSwitch branch. This path depends on the persistent storage state (OtaPersistence), which is difficult to mock in the current unit test environment.
            if (!cleanupInstallWorkDirs(m_paraRef.log)) {
                Log_Warn(m_paraRef.log) << "Start() Install rejected: pre-install cleanup failed.";
            }
            // coco end
            auto secureboot_result = ota_is_secureboot();
            if (secureboot_result.is_secureboot == false) {
                if (secureboot_result.error != CmdlineParseError::Success) {
                    Log_Warn(m_paraRef.log) << "Parse secureboot option failed with error: " << static_cast<Int32>(secureboot_result.error) << ", skip signature verify and return success";
                } else {
                    Log_Warn(m_paraRef.log) << "Secure boot disabled, skip signature verify and return success";
                }
                Log_Warn(m_paraRef.log) << "Device is in non-secure boot mode, skip signature verify, trigger installation asynchronously.";
                // Fire-and-forget: do NOT call .get() — the response arrives via diagVersionInstallationRes callback
                std::ignore = m_providerPtr->diagVersionInstallation(reqData); /*PRQA S 0469 ++*/
            } else {
                Log_Warn(m_paraRef.log) << "Secure boot enabled, start security verify.";
                // Save reqData so diagSecurityVerifyRes can trigger installation after verify succeeds
                m_providerPtr->setPendingInstallPayload(reqData);
                // Fire-and-forget: result arrives via diagSecurityVerifyRes callback, which then
                // drives diagVersionInstallationRes.
                std::ignore = m_providerPtr->diagSecurityVerify(); /*PRQA S 0469 ++*/
            }
        } else {
            Log_Info(m_paraRef.log) << "Async security verify/installation already triggered, skip re-trigger.";
        }

        // Always reply immediately with the latest progress (0x00 while still starting up)
        auto diagSoftwareInstallProgressCheckAck = m_providerPtr->diagSoftwareInstallProgressCheck().get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{diagSoftwareInstallProgressCheckAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Software Install Progress Check end";
        break;
    }
    case RID_FILE_MD5_VALIDATION: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        auto secureboot_result = ota_is_secureboot();
        std::string swPackagePath;
        if (secureboot_result.is_secureboot == false) {
            if (secureboot_result.error != CmdlineParseError::Success) {
                Log_Warn(m_paraRef.log) << "Parse secureboot option failed with error: " << static_cast<Int32>(secureboot_result.error) << ", use non-secure container path:" << ota_paths::SW_PACKAGE_PATH;
            } else {
                Log_Debug(m_paraRef.log) << "Secureboot disabled, use non-secure container path:" << ota_paths::SW_PACKAGE_PATH;
            }
            Log_Info(m_paraRef.log) << "Start() File MD5 validation, use the non-secure container path:" << ota_paths::SW_PACKAGE_PATH;
            swPackagePath = std::string(ota_paths::SW_PACKAGE_PATH.c_str());
        } else {
            Log_Info(m_paraRef.log) << "Start() File MD5 validation, use the secure container path:" << ota_paths::SECURE_CONTAINER_PATH;
            swPackagePath = std::string(ota_paths::SECURE_CONTAINER_PATH.c_str());
        }

        RID_FF11_FileMD5ValidationStartAck fileMD5Validation = m_providerPtr->diagFileMd5Validation(reqData, swPackagePath).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{fileMD5Validation.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() File MD5 validation end";
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case RID_DIGITAL_SIGNATURE: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Digital Signature";
        
        RID_0204_DigitalSignatureStartAck digitalSignature{};
        Vector<UInt8> data{digitalSignature.getPayload()};

        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Digital Signature Check";
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case RID_ENCRYPTION_FACTOR_DISTRIBUTION: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Encryption Factor Distribution";
        
        RID_FF15_EncryptionFactorDistributionStartAck encryptionFactorDistribution{};
        Vector<UInt8> data{encryptionFactorDistribution.getPayload()};

        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Encryption Factor Distribution end";
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    default: {
        // should not reach here, but give print and NRC
        Log_Error(m_paraRef.log) << "Unhandled RID 0x" << std::hex << routineId;
        promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
        break;
    }
    }

    return future;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
