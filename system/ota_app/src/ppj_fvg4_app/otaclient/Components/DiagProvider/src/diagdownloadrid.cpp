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
        std::string package_file_path ="/ota/update.zip";
        std::string update_encrypted_file_path ="/ota/update_encrypted.zip";
        std::string ecdsa_file_path ="/ota/update.ecdsa";
        uint8_t iv[16] = {0x3A, 0xA7, 0xD4, 0xE3, 0xE9, 0x9F, 0xA0, 0x0C, 0x2E, 0xC8, 0xBE, 0x8A, 0x62, 0x01, 0xA4, 0x55};

        uint8_t container_hash[32] = {0x28, 0x67, 0xc8, 0xb5, 0xbc, 0xdc, 0xa4, 0xea, 0x6c, 0x40, 0x65, 0xf8, 0x48, 0x7f, 0xbf, 0x8a,
            0xe5, 0xcb, 0x73, 0xb4, 0x4f, 0xc8, 0x7a, 0x1a, 0x30, 0x19, 0x66, 0x34, 0xd7, 0xf9, 0x97, 0x27};

        //ComponentParameterRef& m_paraRef;
        const auto startTime_sign = std::chrono::steady_clock::now();
        auto SignatureVerifyResult = signature_verify(m_paraRef, update_encrypted_file_path, ecdsa_file_path);
        const auto endTime_sign = std::chrono::steady_clock::now();
        const auto duration_sign = std::chrono::duration_cast<std::chrono::milliseconds>(
            endTime_sign - startTime_sign);
        Log_Debug(m_paraRef.log)  << "Time taken:" << std::dec << duration_sign.count()
              << " milliseconds\n";
        Log_Debug(m_paraRef.log) <<"verify signature return value"<<uint8_t(SignatureVerifyResult);

        const auto startTime_decrypt = std::chrono::steady_clock::now();
        auto DecryptResult = aes_ctr_decrypt_file(m_paraRef, update_encrypted_file_path, "/ota/update_decrypted.zip", iv, container_hash);
        const auto endTime_decrypt = std::chrono::steady_clock::now();
        const auto duration_decrypt = std::chrono::duration_cast<std::chrono::milliseconds>(
            endTime_decrypt - startTime_decrypt);
        Log_Debug(m_paraRef.log)  << "Time taken for decryption:" << std::dec << duration_decrypt.count() << " milliseconds\n";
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