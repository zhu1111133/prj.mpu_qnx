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
#include "ota_verify.hpp"
#include "ota_decrypt.hpp"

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
       // Temporary solution, since we don't have verify function        
       //Log_Info(m_paraRef.log) << "Start() Security signature verify begin";
       //auto diagSecuritySignatureVerifyAck = m_providerPtr->diagSecuritySignatureVerify(reqData).get(); /*PRQA S 0469 ++ */
       // Vector<UInt8> data{diagSecuritySignatureVerifyAck.getPayload()};
       //operationOutput.responseData.assign(data.begin(), data.end());
       // promise.set_value(operationOutput); 
      
        RID_DD02_SecuritySignatureVerifyStartAck riddd02SigVerify{RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::Successful};
        Vector<UInt8> data{riddd02SigVerify.getPayload()};

        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Warn(m_paraRef.log) << "Start() Security signature verify end";
        Log_Trace(m_paraRef.log) << toString(data);
              //SignatureVerifyResult signature_verify(int hash_alg, std::string package_file_path, std::string ecdsa_file_path);
        int hash_alg =1;
        std::string package_file_path ="/ota/update.zip";
        std::string update_encrypted_file_path ="/ota/update_encrypted.bin";
        std::string ecdsa_file_path ="/ota/update.ecdsa";

        //ComponentParameterRef& m_paraRef;
        // const auto startTime = std::chrono::steady_clock::now();
        auto SignatureVerifyResult = signature_verify(m_paraRef,hash_alg,package_file_path,ecdsa_file_path);
        // const auto endTime = std::chrono::steady_clock::now();
        // const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        //     endTime - startTime);
        // Log_Debug(m_paraRef.log)  << "Time taken:" << std::dec << duration.count()
        //       << " milliseconds\n";
        Log_Debug(m_paraRef.log) <<"verify signature return value"<<uint8_t(SignatureVerifyResult);

        const auto startTime = std::chrono::steady_clock::now();
        auto DecryptResult = aes_ctr_decrypt_file(m_paraRef, update_encrypted_file_path, "/ota/update_decrypted.bin");
        const auto endTime = std::chrono::steady_clock::now();
        const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
            endTime - startTime);
        Log_Debug(m_paraRef.log)  << "Time taken for decryption:" << std::dec << duration.count() << " milliseconds\n";
        Log_Debug(m_paraRef.log) <<"decrypt file return value"<<uint8_t(DecryptResult);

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
    
    default: {
        break;
    }
    }
    return promise.get_future();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch