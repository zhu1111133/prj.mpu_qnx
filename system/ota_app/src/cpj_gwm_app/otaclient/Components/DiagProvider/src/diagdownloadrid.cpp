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
#include <memory>
#include <ostream>
#include "serviceconditiontypes.hpp"
#include <algorithm> // for find_if

// PRQA S 2442, 5003, 4117, 2427 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 4117 # current unused variables will be updated later
// 2427 # False positive: Vector copy constructor used, no direct fundamental type access

namespace
{
inline std::string toString(const bosch::bsw::Vector<bosch::bsw::UInt8>& payload)
{
    std::ostringstream out{};
    //std::ios::fmtflags ostFlag(out.flags());
    for (auto& byte : payload) {
        out << std::hex << std::setfill('0') << std::setw(2) << static_cast<bosch::bsw::UInt32>(byte) << " ";
    }
    //std::ignore = out.flags(ostFlag);
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_dataflow_2976 */
    return out.str();
}

inline std::string bytesToHex(const bosch::bsw::Vector<bosch::bsw::UInt8>& data)
{
    std::ostringstream out{};
    out << std::hex << std::setfill('0');
    for (const auto byte : data) {
        out << std::setw(2) << static_cast<unsigned int>(byte);
    }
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
            uint8_t currentSession = 2; // TODO: m_providerPtr->GetCurrentSession();
            uint8_t currentSecLevel = 0x02; // TODO: m_providerPtr->GetCurrentSecurityLevel();
            uint32_t progStateMask = 0xFFFFFFFFu; // TODO: Get real state
            
            // suppress bit, need check with VRTE
            bool isSuppressPosResp = (!requestData.empty()) && ((requestData[0] & 0x80u) != 0);
            bool isFunctionalRequest = false; // TODO: Check metaInfo?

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

            if (nrc != checker::kNoError) {
                Log_Warn(m_paraRef.log) << "Policy Check Failed for RID 0x" << std::hex << routineId 
                                        << " (Parsed SubID: 0x" << ctx.identifiedSubId 
                                        << "). NRC: 0x" << static_cast<int>(nrc);
                
                promise.SetError(MakeNrcError(nrc));
                return future; 
            }
            
            Log_Debug(m_paraRef.log) << "Policy Check Passed for RID 0x" << std::hex << routineId;
        } else {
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
    case RID_PROGRAM_DEPENDENCY_CHECK_gwm: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Programming Dependency check";

        RID_FF01_ProgramDepedenceCheckStartAck crccheckack{RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::Successful};
        Vector<UInt8> data{crccheckack.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

        // auto diagProgramDepedenceCheckAck = m_providerPtr->diagProgramDepedenceCheck(reqData).get(); /*PRQA S 0469 ++*/
        // Vector<UInt8> data{diagProgramDepedenceCheckAck.getPayload()};
        // operationOutput.responseData.assign(data.begin(), data.end());

        // promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Programming Dependency check end";
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case RID_SECURITY_SIGNATURE_VERIFY_gwm: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
              
        Log_Info(m_paraRef.log) << "Start() Security signature verify begin";
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

        const UInt8 SecureBootMode = OtaPersistence::getSecureBootMode(m_paraRef.persistence, 0U);
        if(SecureBootMode == 0U)
        {
            Log_Warn(m_paraRef.log) << "Device is in non-secure boot mode, skip signature verify and return success.";
            RID_DD02_SecuritySignatureVerifyStartAck riddd02SigVerify{RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::Successful};
            Vector<UInt8> data{riddd02SigVerify.getPayload()};
            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);
            Log_Warn(m_paraRef.log) << "Start() Security signature verify end";
            Log_Trace(m_paraRef.log) << toString(data);
            break;
        } else {
            Log_Info(m_paraRef.log) << "Device is in secure boot mode, start signature verify.";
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
    case RID_VERSION_INSTALLATION_gwm: {
        // Response data of positive respone message
        // reset flag
        if (OtaPersistence::getInstallFirst97(m_paraRef.persistence, false)) {
            OtaPersistence::setInstallFirst97(m_paraRef.persistence, false);
        }
        if (OtaPersistence::getInstallProgressRebootedFlag(m_paraRef.persistence, false)) {
            OtaPersistence::setInstallProgressRebootedFlag(m_paraRef.persistence, false);
        }
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Install";
        const UInt8 SecureBootMode = OtaPersistence::getSecureBootMode(m_paraRef.persistence, 0U);
        if(SecureBootMode == 0U)
        {
            Log_Warn(m_paraRef.log) << "Device is in non-secure boot mode, skip signature verify.";
            auto diagVersionInstallationAck = m_providerPtr->diagVersionInstallation(reqData).get(); /*PRQA S 0469 ++*/
            Vector<UInt8> data{diagVersionInstallationAck.getPayload()};
            operationOutput.responseData.assign(data.begin(), data.end());
            Log_Trace(m_paraRef.log) << toString(data);
        } else {
            Log_Warn(m_paraRef.log) << "Device is in secure boot mode, start security verify.";
            auto diagSecurityVerifyAck = m_providerPtr->diagSecurityVerify().get(); /*PRQA S 0469 ++ */
            if (diagSecurityVerifyAck.getIndicates() == static_cast<UInt8>(SecurityVerifyStartAck::IndicatesType::Successful)) {
    
                Log_Warn(m_paraRef.log) << "Security verify passed, start installation.";
                auto diagVersionInstallationAck = m_providerPtr->diagVersionInstallation(reqData).get(); /*PRQA S 0469 ++*/
                Vector<UInt8> data{diagVersionInstallationAck.getPayload()};
                operationOutput.responseData.assign(data.begin(), data.end());
                Log_Trace(m_paraRef.log) << toString(data);
            }   
            else {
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
    case RID_MD5_CKECK:
    {
        String savedMd5Data{""};
        String sendMd5Data{""};
        RID_0210_Md5CheckAck::IndicatesType ret = RID_0210_Md5CheckAck::IndicatesType::Failure;
        //2btye logic addr + 1byte file type +2byte install type +16byte MD5
        if (reqData.size() >= 21) {
            if(reqData[2] == 0x0)
            {
                //NRC 22
                Log_Error(m_paraRef.log) << "file type =0x00, return 0x22";
                promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
            }
            else if(reqData[2] >= 0x1 && reqData[2] <= 0x3)
            {   //judge MD5
            //if md5 unsame need delete old files

                // Vector<UInt8> sendMd5Binary;
                // sendMd5Binary.assign(reqData.begin() + 5, reqData.begin() + 21);
                // sendMd5Data = bytesToHex(sendMd5Binary);
                // savedMd5Data = OtaPersistence::getUpdateMD5Data(m_paraRef.persistence, savedMd5Data);
                // if(sendMd5Data.empty())
                // {
                //     Log_Info(m_paraRef.log) << "[DiagDownloadrid] sendMd5Data empty, return 1";
                // }
                // else if(savedMd5Data.empty())
                // {
                //     OtaPersistence::setUpdateMD5Data(m_paraRef.persistence, sendMd5Data);
                //     Log_Info(m_paraRef.log) << "[DiagDownloadrid] savedMd5Data empty, update to: " << sendMd5Data;
                // }
                // else
                // {
                //     Log_Info(m_paraRef.log) << "[DiagDownloadrid] savedMd5Data: " << savedMd5Data;
                //     if (savedMd5Data != sendMd5Data) {
                //         OtaPersistence::setUpdateMD5Data(m_paraRef.persistence, sendMd5Data);
                //         Log_Info(m_paraRef.log) << "[DiagDownloadrid] MD5 mismatch, update to: " << sendMd5Data;
                //     }
                //     else
                //     {
                //         Log_Info(m_paraRef.log) << "[DiagDownloadrid] MD5 is same return 0";
                //         ret = RID_0210_Md5CheckAck::IndicatesType::Successful;
                //     }
                // }
                ara::diag::GenericRoutine::OperationOutput operationOutput{};
                RID_0210_Md5CheckAck md5checkack{ret};
                Vector<UInt8> data{md5checkack.getPayload()};
                operationOutput.responseData.assign(data.begin(), data.end());
                promise.set_value(operationOutput);
            }
            else if(reqData[2] >= 0x4 && reqData[2] <= 0x5)
            {
                Log_Info(m_paraRef.log) << "[DiagDownloadrid] File Type 0x4-0x5 return same0";
                ret = RID_0210_Md5CheckAck::IndicatesType::Successful;
                ara::diag::GenericRoutine::OperationOutput operationOutput{};
                RID_0210_Md5CheckAck md5checkack{ret};
                Vector<UInt8> data{md5checkack.getPayload()};
                operationOutput.responseData.assign(data.begin(), data.end());
                promise.set_value(operationOutput);
            }
            else
            {
                //NRC 22
                Log_Error(m_paraRef.log) << "file type not in 0x00~0x05, return 0x22";
                promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
            }

        }
        else
        {
            Log_Error(m_paraRef.log) << "0x210 length err return 0x22";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        // ara::diag::GenericRoutine::OperationOutput operationOutput{};
        // RID_0210_Md5CheckAck md5checkack{ret};
        // Vector<UInt8> data{md5checkack.getPayload()};
        // operationOutput.responseData.assign(data.begin(), data.end());
        // promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() md5 check end";
        // Log_Trace(m_paraRef.log) << toString(data);        
        break;
    }
    case RID_CRC_CKECK:
    {
        //response failed
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        RID_0211_CRCCheckAck crccheckack{RID_0211_CRCCheckAck::IndicatesType::Successful};
        Vector<UInt8> data{crccheckack.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() crc check end";
        Log_Trace(m_paraRef.log) << toString(data); 
        break;
    }
    case RID_OTASts_CKECK:
    {
        //response failed
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        RID_0213_CheckOTAStsAck otastscheckack{RID_0213_CheckOTAStsAck::IndicatesType::Successful};
        Vector<UInt8> data{otastscheckack.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() ota sts 213 check end";
        Log_Trace(m_paraRef.log) << toString(data); 
        break;
    }
    case RID_OTASts1_CKECK:
    {
        //response failed
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        RID_0214_CheckOTAStsAck otastscheckack{RID_0214_CheckOTAStsAck::IndicatesType::Successful};
        Vector<UInt8> data{otastscheckack.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() ota sts 214 check end";
        Log_Trace(m_paraRef.log) << toString(data); 
        break;
    }
    
    default: {
        // should not reach here, but give print and NRC
        Log_Error(m_paraRef.log) << "Unhandled RID 0x" << std::hex << routineId;
        promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kServiceNotSupported));
        break;
    }
    }

    return future;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
