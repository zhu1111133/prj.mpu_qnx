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
#include "diagdownloadhandler.hpp"
#include "diagprovider.hpp"
#include "typesdefine.hpp"
#include "ridmessage.hpp"

#include <ara/diag/generic_uds_service.h>       /*PRQA S 1012 ++*/
#include <ara/diag/diag_uds_nrc_error_domain.h> /*PRQA S 1012 ++*/
#include <memory>
#include <ostream>
#include <cstdint>

// static std::string s_sendMd5Data;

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

inline std::string bytesToHex(const bosch::bsw::Vector<bosch::bsw::UInt8>& data)
{
    std::ostringstream out{};
    out << std::hex << std::setfill('0');
    for (const auto byte : data) {
        out << std::setw(2) << static_cast<unsigned int>(byte);
    }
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
    case RID_PROGRAM_DEPENDENCY_CHECK:
    case RID_PROGRAM_DEPENDENCY_CHECK_gwm: {
        // Response data of positive respone message
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        Log_Info(m_paraRef.log) << "Start() Programming Dependency check";

        RID_FF01_ProgramDepedenceCheckStartAck crccheckack{RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::Successful};
        Vector<UInt8> data{crccheckack.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);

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
       // Temporary solution, since we don't have verify function        
        Log_Info(m_paraRef.log) << "Start() Security signature verify begin";
        const UInt8 SecureBootMode = getSecureBootStatus();
        Log_Info(m_paraRef.log) << "Start() Security signature get SecureBootMode"<< static_cast<int>(SecureBootMode);
        // if(SecureBootMode != 1U)
        // {
            Log_Info(m_paraRef.log) << "Start() non-secure boot mode";
            RID_DD02_SecuritySignatureVerifyStartAck riddd02SigVerify{RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::Successful};
            Vector<UInt8> data{riddd02SigVerify.getPayload()};

            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);
        // } else {
        //     Log_Info(m_paraRef.log) << "Start() secure boot mode";
        //     auto diagSecuritySignatureVerifyAck = m_providerPtr->diagSecuritySignatureVerify(reqData).get(); /*PRQA S 0469 ++ */
        //     Vector<UInt8> data{diagSecuritySignatureVerifyAck.getPayload()};
        //     operationOutput.responseData.assign(data.begin(), data.end());
        //     promise.set_value(operationOutput); 
        // }

        Log_Warn(m_paraRef.log) << "Start() Security signature verify end";
        // Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case RID_VERSION_INSTALLATION_gwm: {
        // Response data of positive respone message
        OtaPersistence::setUpdateMD5Data(m_paraRef.persistence, "");
        Log_Info(m_paraRef.log) << "[DiagDownloadrid] Reset MD5 data";
        // reset flag
        if (OtaPersistence::getInstallFirst97(m_paraRef.persistence, false)) {
            OtaPersistence::setInstallFirst97(m_paraRef.persistence, false);
        }
        if (OtaPersistence::getInstallProgressRebootedFlag(m_paraRef.persistence, false)) {
            OtaPersistence::setInstallProgressRebootedFlag(m_paraRef.persistence, false);
        }
        if (OtaPersistence::getInstallCompleted(m_paraRef.persistence, false)) {
            OtaPersistence::setInstallCompleted(m_paraRef.persistence, false);
        }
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
                //if md5 unsame need delete old file.
                Vector<UInt8> sendMd5Binary;
                sendMd5Binary.assign(reqData.begin() + 5, reqData.begin() + 21);
                sendMd5Data = bytesToHex(sendMd5Binary);
                // s_sendMd5Data = sendMd5Data.c_str();
                savedMd5Data = OtaPersistence::getUpdateMD5Data(m_paraRef.persistence, savedMd5Data);
                if(sendMd5Data.empty())
                {
                    Log_Info(m_paraRef.log) << "[DiagDownloadrid] sendMd5Data empty, return 1";
                }
                else if(savedMd5Data.empty())
                {
                    Log_Info(m_paraRef.log) << "[DiagDownloadrid] savedMd5Data empty, update to: " << sendMd5Data;
                }
                else
                {
                    Log_Info(m_paraRef.log) << "[DiagDownloadrid] savedMd5Data: " << savedMd5Data;
                    if (savedMd5Data != sendMd5Data) {
                        Log_Info(m_paraRef.log) << "[DiagDownloadrid] MD5 mismatch, update to: " << sendMd5Data;
                    }
                    else
                    {
                        Log_Info(m_paraRef.log) << "[DiagDownloadrid] MD5 is same return 0";
                        ret = RID_0210_Md5CheckAck::IndicatesType::Successful;
                    }
                }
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
        std::string swPackagePath = "/ota/bsw/update.zip";
        UInt8 CRCdContext = m_providerPtr->getCRCdContext();
        if(CRCdContext == 100)
        {
            swPackagePath = "/ota/bsw/update.zip";
            Log_Info(m_paraRef.log) << "[DiagDownloadrid] CRC need check: update.zip";
        }
        else if(CRCdContext == 101)
        {
            swPackagePath = "/ota/bsw/sign";
            Log_Info(m_paraRef.log) << "[DiagDownloadrid] CRC need check: sign file";
        }
        else if(CRCdContext ==0)
        {
            swPackagePath = "/ota/bsw/log/otaclient.log1";
            Log_Info(m_paraRef.log) << "[DiagDownloadrid] CRC need check: otaclient.log1";
        }
        else if(CRCdContext ==1)
        {
            swPackagePath = "/ota/bsw/log/pkg_manager.log1";
            Log_Info(m_paraRef.log) << "[DiagDownloadrid] CRC need check: pkg_manager.log1";
        }
        else if(CRCdContext ==2)
        {
            swPackagePath = "/ota/bsw/log/vpkg_manager.log1";
            Log_Info(m_paraRef.log) << "[DiagDownloadrid] CRC need check: vpkg_manager.log1";
        }
        else if(CRCdContext ==3)
        {
            swPackagePath = "/ota/bsw/log/rb_dm.log1";
            Log_Info(m_paraRef.log) << "[DiagDownloadrid] CRC need check: rb_dm.log1";
        }
        else
        {
            Log_Info(m_paraRef.log) << "[DiagDownloadrid] bad CRCdContext";
        }
        ara::diag::GenericRoutine::OperationOutput operationOutput{};
        // RID_0211_CRCCheckAck crccheckack{RID_0211_CRCCheckAck::IndicatesType::Successful};
        RID_0211_CRCCheckAck fileMD5Validation = m_providerPtr->diagFileMd5Validation(reqData, swPackagePath).get();
        Vector<UInt8> data{fileMD5Validation.getPayload()};
        if(0<=CRCdContext && CRCdContext<=3)
        {
            Log_Info(m_paraRef.log) << "[DiagDownloadrid] CRCdContext for log"<<CRCdContext<<"actual crc :"<<(int)data[0];
            RID_0211_CRCCheckAck crccheckack{RID_0211_CRCCheckAck::IndicatesType::Successful};
            data = crccheckack.getPayload();
        }
        operationOutput.responseData.assign(data.begin(), data.end());

        Log_Warn(m_paraRef.log) << "Start() crc check end";
        if(data[0] == 0)
        {
            if(CRCdContext == 100)
            {
                Vector<UInt8> sendMd5Binary;
                sendMd5Binary.assign(reqData.begin(), reqData.begin() + 16);
                String sendMd5Data = bytesToHex(sendMd5Binary);
                OtaPersistence::setUpdateMD5Data(m_paraRef.persistence, sendMd5Data.c_str());
                Log_Info(m_paraRef.log) << "[DiagDownloadrid] CRC check: update.zip, set crc MD5: " << sendMd5Data;
            }
            else
            {
                Log_Info(m_paraRef.log) << "[DiagDownloadrid] CRC check: sign file, skip MD5 set";
            }
        }
        else
        {
            Log_Info(m_paraRef.log) << "[DiagDownloadrid] CRC check md5 unsame";
        }
        promise.set_value(operationOutput);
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
        break;
    }
    }
    return promise.get_future();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
