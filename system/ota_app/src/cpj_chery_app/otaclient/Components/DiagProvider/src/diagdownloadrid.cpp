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
#include <cstdint>
// PRQA S 5003, 2442 EOF 
// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # STUB and ErrorL macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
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

bosch::bsw::UInt8 getSecureBootStatus()
{
    const char* const path = "/sys/class/boardinfo/cmdline";
    std::ifstream file(path);

    if (!file.is_open()) {
        return 2;
    }

    std::string cmdline;
    std::getline(file, cmdline);
    file.close();

    const std::string key = "hobotboot.secureboot=";
    const size_t pos = cmdline.find(key);
    if (pos == std::string::npos) {
        return 3;
    }

    const size_t val_pos = pos + key.length();
    if (val_pos >= cmdline.size()) {
        return 4;
    }

    const char c = cmdline[val_pos];
    if (c == '0') {
        return 0;
    }
    else
    {
        return 1;
    }

    return 5;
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
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
        const UInt8 SecureBootMode = getSecureBootStatus();
        Log_Info(m_paraRef.log) << "Start() Security signature get SecureBootMode"<< static_cast<int>(SecureBootMode);
        if(SecureBootMode != 1U)
        {
            Log_Info(m_paraRef.log) << "Start() non-secure boot mode";
            RID_DD02_SecuritySignatureVerifyStartAck riddd02SigVerify{RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::Successful};
            Vector<UInt8> data{riddd02SigVerify.getPayload()};

            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);
        } else {
            Log_Info(m_paraRef.log) << "Start() secure boot mode";
            auto diagSecuritySignatureVerifyAck = m_providerPtr->diagSecuritySignatureVerify(reqData).get(); /*PRQA S 0469 ++ */
            Vector<UInt8> data{diagSecuritySignatureVerifyAck.getPayload()};
            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput); 
        }
        Log_Warn(m_paraRef.log) << "Start() Security signature verify end";
        break;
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
    case RID_PREVENT_PARTITION_SWITCH: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Prevent partition switch";

        auto diagPreventPartitionSwitchAck = m_providerPtr->diagPreventPartitionSwitch(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{diagPreventPartitionSwitchAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());

        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Prevent partition switch end";
        Log_Trace(m_paraRef.log) << toString(data);
        break;
 
    }
    case RID_VERSION_SWITCHOVER: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Version switchover";

        auto diagVersionSwitchoverAck = m_providerPtr->diagVersionSwitchover(reqData).get(); /*PRQA S 0469 ++*/
        Vector<UInt8> data{diagVersionSwitchoverAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());

        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Version switchover end";
        Log_Trace(m_paraRef.log) << toString(data);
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
    case RID_VERSION_SWITCHOVER: {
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
            promise.SetError(ara::diag::DiagUdsNrcErrc::kGeneralReject);
        }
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
