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
#include "otaclient_cmdline.hpp"

// PRQA S 2442, 5003, 4117, 2427, 4018 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 4117 # current unused variables will be updated later
// 2427 # False positive: Vector copy constructor used, no direct fundamental type access
// 4018 # Use switch for RIDs which need support SID 03 request result  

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
    Log_Debug(m_paraRef.log) << "DiagDownloadRid: ";
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagDownloadRid::Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    Log_Debug(m_paraRef.log) << "Start() rid is " << routineId;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::ignore = requestData;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    const Vector<UInt8> reqData{requestData.begin(), requestData.end()};
    //    std::vector<uint8_t> data(requestData.begin(), requestData.end());
    switch (routineId) {
    case RID_PROGRAM_DEPENDENCY_CHECK: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Programming Dependency check";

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

        auto secureboot_result = ota_is_secureboot();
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

        auto diagVersionInstallationAck = m_providerPtr->diagVersionInstallation(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{diagVersionInstallationAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());

       promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Software Install end";
        Log_Trace(m_paraRef.log) << toString(data);
        break;
 
    }
    case RID_C000: {
        Log_Info(m_paraRef.log) << "Start() for RID_C000";
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};

        auto m_diag_RID_C000_Start = m_providerPtr->diag_RID_C000_Start(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{m_diag_RID_C000_Start.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());

        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);
        Log_Info(m_paraRef.log) << "Start() for RID_C000 Done";
        break;
    }
    case RID_C001: {
        Log_Info(m_paraRef.log) << "Start() for RID_C001";
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        
        auto m_diag_RID_C001_Start = m_providerPtr->diag_RID_C001_Start(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{m_diag_RID_C001_Start.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());

        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);
        Log_Info(m_paraRef.log) << "Start() for RID_C001 Done";
        break;
    }
    case RID_C002: {
        Log_Info(m_paraRef.log) << "Start() for RID_C002";
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};

        auto m_diag_RID_C002_Start = m_providerPtr->diag_RID_C002_Start(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{m_diag_RID_C002_Start.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());

        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);
        Log_Info(m_paraRef.log) << "Start() for RID_C002 Done";
        break;
    }
    case RID_02A0_FOTA_STATUS: {
        Log_Info(m_paraRef.log) << "Start() for RID_02A0 write FOTA status";
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};

        auto l_diagRid02A0FotaStatusStart = m_providerPtr->diagRid02A0FotaStatusStart(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{l_diagRid02A0FotaStatusStart.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());

        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);
        Log_Info(m_paraRef.log) << "Start() for RID_02A0 write FOTA status done";
        break;
    }
    case RID_02A2_SWITCH_AB_BANK: {
        Log_Info(m_paraRef.log) << "Start() for RID_02A2 switch AB bank";
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};

        auto l_diagRid02A2SwitchAbBankStart = m_providerPtr->diagRid02A2SwitchAbBankStart(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{l_diagRid02A2SwitchAbBankStart.getPayload()};

        // If DiagProvider/NSM indicated failure, return NRC22
        if (!data.empty() && data[0] != static_cast<uint8_t>(RID_02A2_SwitchAbBank_StartAck::IndicatesType::Successful)) {
            Log_Error(m_paraRef.log) << "RID_02A2: switch AB bank failed (NSM rejected or ota_tool error), returning NRC22";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
            break;
        }

        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);
        Log_Info(m_paraRef.log) << "Start() for RID_02A2 switch AB bank done";
        break;
    }
    case RID_FF06_SELF_CHECK: {
        Log_Info(m_paraRef.log) << "Start() for RID_FF06 self check";
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};

        auto l_diagRidFF06SelfCheckStart = m_providerPtr->diagRidFF06SelfCheckStart(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{l_diagRidFF06SelfCheckStart.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());

        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);
        Log_Info(m_paraRef.log) << "Start() for RID_FF06 self check done";
        break;
    }
    case RID_02A4: {
        Log_Info(m_paraRef.log) << "Start() for RID_02A4";
        // Response data of positive response message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};

        auto l_diagRid02A4Start = m_providerPtr->diag_RID_02A4_Start(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{l_diagRid02A4Start.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());

        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);
        Log_Info(m_paraRef.log) << "Start() for RID_02A4 done";
        break;
    }
    default: {
        break;
    }
    }
    return promise.get_future();
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
DiagDownloadRid::RequestResults(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    Log_Debug(m_paraRef.log) << "RequestResults() rid is " << routineId;

    std::ignore = requestData;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

    switch (routineId) {
    case RID_C000: {
        Log_Info(m_paraRef.log) << "RequestResults() for RID_C000";
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        const auto C000Result = m_providerPtr->getRidC000LastResult();
        operationOutput.responseData.push_back(static_cast<UInt8>(C000Result));
        promise.set_value(operationOutput);
        Log_Info(m_paraRef.log) << "RequestResults() for RID_C000 Done, result=0x"
                                << std::hex << static_cast<UInt32>(C000Result);
        break;
    }
    case RID_C001: {
        Log_Info(m_paraRef.log) << "RequestResults() for RID_C001";
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        const auto C001Result = m_providerPtr->getRidC001LastResult();
        operationOutput.responseData.push_back(static_cast<UInt8>(C001Result));
        operationOutput.responseData.push_back(m_providerPtr->getInstallProgress());
        promise.set_value(operationOutput);
        Log_Info(m_paraRef.log) << "RequestResults() for RID_C001 Done, result=0x"
                                << std::hex << static_cast<UInt32>(C001Result);
        break;
    }
    case RID_C002: {
        Log_Info(m_paraRef.log) << "RequestResults() for RID_C002";
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        const auto C002Result = m_providerPtr->getRidC002LastResult();
        operationOutput.responseData.push_back(static_cast<UInt8>(C002Result));
        promise.set_value(operationOutput);
        Log_Info(m_paraRef.log) << "RequestResults() for RID_C002 Done, result=0x"
                                << std::hex << static_cast<UInt32>(C002Result);
        break;
    }
    case RID_02A0_FOTA_STATUS: {
        Log_Info(m_paraRef.log) << "RequestResults() for RID_02A0 write FOTA status";
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        const auto ind    = m_providerPtr->getRid02A0LastIndicates();
        const auto status = m_providerPtr->getRid02A0LastStatus();
        operationOutput.responseData.push_back(static_cast<UInt8>(ind));
        operationOutput.responseData.push_back(static_cast<UInt8>(status));
        promise.set_value(operationOutput);
        Log_Info(m_paraRef.log) << "RequestResults() for RID_02A0 write FOTA status Done";
        break;
    }
    case RID_02A2_SWITCH_AB_BANK: {
        Log_Info(m_paraRef.log) << "RequestResults() for RID_02A2 switch AB bank";
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        const auto ind  = m_providerPtr->getRid02A2LastIndicates();
        const auto bank = m_providerPtr->getRid02A2LastBank();
        operationOutput.responseData.push_back(static_cast<UInt8>(ind));
        operationOutput.responseData.push_back(static_cast<UInt8>(bank));
        promise.set_value(operationOutput);
        Log_Info(m_paraRef.log) << "RequestResults() for RID_02A2 switch AB bank Done";
        break;
    }
    default: {
        Log_Warn(m_paraRef.log) << "RequestResults() unsupported routineId: " << routineId;
        promise.SetError(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported);
        break;
    }
    }
    return promise.get_future();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
