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

/// @file         src/app/otaclient/Components/DiagProvider/diagdownloaddid.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       mse1sgh
/// @version
/// @remarks
#include "diagdownloaddid.hpp"
#include "diagprovider.hpp"
#include "typesdefine.hpp"

#include <ara/diag/diag_uds_nrc_error_domain.h> /*PRQA S 1012 ++*/
#include <ara/diag/generic_data_identifier.h>   /*PRQA S 1012 ++*/
#include <memory>
#include <cctype>
#include <fstream>

#include "didmessage.hpp"

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif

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
DiagDownloadDid::DiagDownloadDid(ComponentParameterRef& paraRef, ara::core::InstanceSpecifier insSpecifier, DiagProvider::Ptr providerPtr)
    : ara::diag::GenericDataIdentifier{std::move(insSpecifier)}
    , m_paraRef{paraRef}
    , m_providerPtr{providerPtr}
{
    Log_Debug(m_paraRef.log) << "DiagDownloadDid";
}

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
void DiagDownloadDid::handleFingerPrintReadData(UInt8& year, UInt8& month, UInt8& day, String& data)
{
    if (year == 0) {
        year = UDS_F184CMD_YEARS_DEFAULT_VALUE;
    }
    if (month == 0) {
        month = UDS_F184CMD_MONTHS_DEFAULT_VALUE;
    }
    if (day == 0) {
        day = UDS_F184CMD_DAYS_DEFAULT_VALUE;
    }
    if (data.empty()) {
        //const String fillData(UDS_F184CMD_FINGERPRINT_DEFAULT_FILL_LEN, ' ');  // fingerprint default value is 0x20(space), total(16) - default("BOSCH") = 11
        //data = UDS_F184CMD_FINGERPRINT_DEFAULT_VALUE + fillData;               /*PRQA S 3840 EOF*/
        const String fillData(UDS_F184CMD_FINGERPRINT_TOTAL_LEN, ' ');
        data = fillData;
    }
}


void DiagDownloadDid::handleSwVersionRead(String& data)
{
    constexpr UInt8 SW_VERSION_DID_SIZE = 15;  // Must match ARXML DID-SIZE
    
    if (data.empty()) {
        std::ifstream file(SW_VERSION_FILE_PATH);
        if (file.is_open()) {
            Log_Info(m_paraRef.log) << "[DiagDownloadDid] Reading SW version from: " << SW_VERSION_FILE_PATH;
            std::string line;
            bool foundVersion = false;
            
            // Search for line containing "SW_Version:"
            while (std::getline(file, line)) {
                size_t swVersionPos = line.find("SW_Version:");
                if (swVersionPos != std::string::npos) {
                    foundVersion = true;
                    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Found SW_Version: " << line;
                    
                    // Extract value after "SW_Version:"
                    size_t valueStartPos = swVersionPos + 11;  // Length of "SW_Version:"
                    if (valueStartPos < line.length()) {
                        std::string versionValue = line.substr(valueStartPos);
                        
                        // Trim leading whitespace
                        size_t firstNonSpace = versionValue.find_first_not_of(" \t");
                        if (firstNonSpace != std::string::npos) {
                            versionValue = versionValue.substr(firstNonSpace);
                        }
                        
                        // Trim trailing whitespace
                        size_t lastNonSpace = versionValue.find_last_not_of(" \n\r\t");
                        if (lastNonSpace != std::string::npos) {
                            versionValue = versionValue.substr(0, lastNonSpace + 1);
                        }
                        
                        data = versionValue;
                        Log_Info(m_paraRef.log) << "[DiagDownloadDid] SW version extracted: " << data;
                    }
                    break;
                }
            }
            file.close();
            
            if (!foundVersion) {
                Log_Error(m_paraRef.log) << "[DiagDownloadDid] SW_Version: not found in file: " << SW_VERSION_FILE_PATH;
            }
        }
        else {
            Log_Error(m_paraRef.log) << "[DiagDownloadDid] Failed to open file: " << SW_VERSION_FILE_PATH;
        }
        
        if (data.empty()) {
            Log_Warn(m_paraRef.log) << "[DiagDownloadDid] SW version is empty, using default UNKNOWN";
            data = "UNKNOWN";
        }
    }
    
    // Ensure data is exactly 15 bytes to match ARXML DID-SIZE
    if (data.size() < SW_VERSION_DID_SIZE) {
        // Pad with spaces if too short
        data.resize(SW_VERSION_DID_SIZE, ' ');
    } else if (data.size() > SW_VERSION_DID_SIZE) {
        // Truncate if too long
        data.resize(SW_VERSION_DID_SIZE);
    }
    
    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Final SW version (size=" << data.size() << "): " << data;
}

ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
DiagDownloadDid::Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = dataIdentifier;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    //    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read, sid: " << std::hex << Int32(dataIdentifier);
    ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    // Response data of positive respone message
    switch (dataIdentifier) {
    case DID_SOFTWARE_FINGERPRINT: {
        UInt8 readYear = 0;
        UInt8 readMonth = 0;
        UInt8 readDay = 0;
        String strData{""};
        readYear = OtaPersistence::getFingerPrintYear(m_paraRef.persistence, readYear);
        readMonth = OtaPersistence::getFingerPrintMonth(m_paraRef.persistence, readMonth);
        readDay = OtaPersistence::getFingerPrintDay(m_paraRef.persistence, readDay);
        strData = OtaPersistence::getFingerprintData(m_paraRef.persistence, strData);

        handleFingerPrintReadData(readYear, readMonth, readDay, strData);
        Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read fingerprint: " << strData;
        Vector<UInt8> vData(strData.begin(), strData.end());
        DID_F184_FingerPrintDataReadingAck fingerPrintDataReading(readYear, readMonth, readDay, std::move(vData));
        Vector<UInt8> data{fingerPrintDataReading.getPayload()};
        Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read fingerprint: return data size: " << data.size();
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);

        break;
    }
    case DID_SW_VERSION: {
        String strData{""};
        handleSwVersionRead(strData);
        Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read SW Version: " << strData;
        Vector<UInt8> vData(strData.begin(), strData.end());
        DID_198D_SwVersionReadingAck swVersionReading(std::move(vData));
        Vector<UInt8> data{swVersionReading.getPayload()};
        Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read SW Version: return data size: " << data.size();
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);

        break;
    }
    case DID_CURRENT_RUNNING_PATITION_INFO: {
        // this is workaroud for bootchain read by otaclient
        {
            Vector<UInt8> data{};
            String activeBootChain{""};

            // ToDo use HR interface
            if (m_providerPtr) {
                const DiagGetActiveBootChainOutput out = m_providerPtr->diagGetActiveBootChainReq().get();
                activeBootChain = out.bootchain;
                if (!activeBootChain.empty()) {
                    if (activeBootChain == "A") {
                        Log_Info(m_paraRef.log) << "activeBootChain A";
                        data.push_back('A'); /*PRQA S 3715 EOF*/
                        operationOutput.responseData.assign(data.begin(), data.end());
                        promise.set_value(operationOutput);
                    }
                    else if (activeBootChain == "B") {
                        Log_Info(m_paraRef.log) << "activeBootChain B";
                        data.push_back('B');
                        operationOutput.responseData.assign(data.begin(), data.end());
                        promise.set_value(operationOutput);
                    }
                    else {
                        Log_Error(m_paraRef.log) << "can't get active bootchain";
                        promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
                    }
                }
                else {
                    Log_Error(m_paraRef.log) << "get current active bootchain error";
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
                }
                Log_Info(m_paraRef.log) << "[DiagDownloadDid] current running bootchain: " << activeBootChain;
            }
            else {
                Log_Error(m_paraRef.log) << "DiagDownloadDid::Read m_providerPtr is null!";
            }
        }
        break;
    }

    case DID_NUMBER_OF_PROGRAM_ATTEMPTS: {
        UInt32 counter{0};
        counter = OtaPersistence::getProgrammingAttemptsCounter(m_paraRef.persistence, counter);

        DID_F0F1_ProgrammingCounterReadAck numberProgrammingCounterReading(counter);
        Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read programming counters: " << counter;

        Vector<UInt8> data{numberProgrammingCounterReading.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);

        Log_Trace(m_paraRef.log) << toString(data);

        break;
    }
    case DID_INSTALLATION_PROGRESS: {
        if (nullptr != m_providerPtr) {
            auto installProgressObtaining = m_providerPtr->diagInstallationProgressandResultObtaining().get(); /*PRQA S 0469 ++*/

            Vector<UInt8> data{installProgressObtaining.getPayload()};
            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);

            Log_Trace(m_paraRef.log) << toString(data);
        }
        else {
            Log_Error(m_paraRef.log) << "m_providerPtr is Null";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }

        break;
    }
    case DID_NUMBER_OF_PROGRAM_SUCCESS: {
        UInt32 installSuccessCounter{0};
        installSuccessCounter = OtaPersistence::getProgrammingDependencyCheckCounter(m_paraRef.persistence, installSuccessCounter);

        Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read install successed counter obtain: " << installSuccessCounter;
        DID_F0F3_InstallSuccessCounterObtainingReadAck installSuccessCounterObtaining(installSuccessCounter);

        Vector<UInt8> data{installSuccessCounterObtaining.getPayload()};

        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);

        break;
    }
    case DID_HASH_VALUE: {
        String activeBootChain{""};
        String hash;
        if (m_providerPtr) {
            const DiagGetActiveBootChainOutput out = m_providerPtr->diagGetActiveBootChainReq().get();
            activeBootChain = out.bootchain;
            if (!activeBootChain.empty()) {
                if (activeBootChain == "A") {
                    hash = OtaPersistence::getPackageHashA(m_paraRef.persistence, "");
                    Log_Info(m_paraRef.log) << "activeBootChain A, hash: " << hash;
                }
                else {
                    hash = OtaPersistence::getPackageHashB(m_paraRef.persistence, "");
                    Log_Info(m_paraRef.log) << "activeBootChain B, hash: " << hash;
                }
            }
            else {
                Log_Error(m_paraRef.log) << "get current active bootchain error, can not get package hash";
            }
        }
        else {
            Log_Error(m_paraRef.log) << "m_providerPtr is Null";
        }
        if (hash.empty()) {
            hash = "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF";
        }
        operationOutput.responseData.assign(hash.begin(), hash.end());
        promise.set_value(operationOutput);

        break;
    }
    case DID_F194: {
        Log_Info(m_paraRef.log) << "F194 dummy logic";

        DID_F194_ReadAck m_DID_F194_ReadAck{0};
        Vector<UInt8> data{m_DID_F194_ReadAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case DID_F195: {
        Log_Info(m_paraRef.log) << "F195 dummy logic";

        DID_F195_ReadAck m_DID_F195_ReadAck{0};
        Vector<UInt8> data{m_DID_F195_ReadAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case DID_F012_VEHICLE_MANUFACTURER_SPARE_PART_NUMBER_N: {
        Log_Info(m_paraRef.log) << "F012 dummy logic";

        DID_F012_VehicleManufacturerSparePartNumberNissanReadAck l_DID_F012_VehicleManufacturerSparePartNumberNissanReadAck{};
        Vector<UInt8> data{l_DID_F012_VehicleManufacturerSparePartNumberNissanReadAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case DID_F0A0_FOTA_STATUS: {
        Log_Info(m_paraRef.log) << "Read F0A0";
        if (nullptr != m_providerPtr) {
            auto l_diagF0A0Read = m_providerPtr->f_diagF0A0Read().get(); /*PRQA S 0469 ++*/
            Vector<UInt8> data{l_diagF0A0Read.getPayload()};
            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);
            Log_Trace(m_paraRef.log) << toString(data);
        }
        else {
            Log_Error(m_paraRef.log) << "m_providerPtr is Null";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        break;
    }
    case DID_F0A1_RESUME_FLAG_AND_ADDRESS: {

        Log_Info(m_paraRef.log) << "F0A1 dummy logic";

        DID_F0A1_ResumeFlagAndAddressReadAck l_DID_F0A1_ResumeFlagAndAddressReadAck{};
        Vector<UInt8> data{l_DID_F0A1_ResumeFlagAndAddressReadAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case DID_F0A2_FLASH_MEMORY_BANK_NUMBER: {
        Log_Info(m_paraRef.log) << "Read F0A2";

        DID_F0A2_FlashMemoryBankNumberReadAck l_DID_F0A2_FlashMemoryBankNumberReadAck{};
        // Vector<UInt8> data{l_DID_F0A2_FlashMemoryBankNumberReadAck.getPayload()};
        Vector<UInt8> data{};
        if (m_providerPtr) {
            const DiagGetActiveBootChainOutput out = m_providerPtr->diagGetActiveBootChainReq().get();
            if (!out.bootchain.empty()) {
                if (out.bootchain == "A") {
                    Log_Debug(m_paraRef.log) << "out.bootchain A";
                    data.push_back(DID_F0A2_BANK_A); /*PRQA S 3715 EOF*/
                    operationOutput.responseData.assign(data.begin(), data.end());
                    promise.set_value(operationOutput);
                }
                else if (out.bootchain == "B") {
                    Log_Debug(m_paraRef.log) << "out.bootchain B";
                    data.push_back(DID_F0A2_BANK_B);
                    operationOutput.responseData.assign(data.begin(), data.end());
                    promise.set_value(operationOutput);
                }
                else {
                    Log_Error(m_paraRef.log) << "can't get active bootchain";
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
                }
            }
            else {
                Log_Error(m_paraRef.log) << "get current active bootchain error";
                promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
            }
        }
        else {
            Log_Error(m_paraRef.log) << "DiagDownloadDid::Read m_providerPtr is null!";
        }
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    case DID_DIGEST_FD01: {
        Log_Info(m_paraRef.log) << "FD01 dummy logic";

        DID_FD01_DigestReadAck l_DID_FD01_DigestReadAck{};
        Vector<UInt8> data{l_DID_FD01_DigestReadAck.getPayload()};
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        
        Log_Trace(m_paraRef.log) << toString(data);
        break;
    }
    default: {
        Log_Error(m_paraRef.log) << "[DiagDownloadDid] Unsupported DID: " << std::hex << dataIdentifier;
        promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
        break;
    }
    }
    return promise.get_future();
}

Bool DiagDownloadDid::JudgeFingerPrintWriteData(UInt8 month, UInt8 day, String data) const
{
    Bool ret{false};
    if (month < UDS_F184CMD_MONTHS_MIN_VALUE || month > UDS_F184CMD_MONTHS_MAX_VALUE) {
        Log_Error(m_paraRef.log) << "Fingerprint month is illegal! : " << static_cast<UInt32>(month);
        return ret;
    }
    if (day < UDS_F184CMD_DAYS_MIN_VALUE || day > UDS_F184CMD_DAYS_MAX_VALUE) {
        Log_Error(m_paraRef.log) << "Fingerprint day is illegal! : " << static_cast<UInt32>(day);
        return ret;
    }

    for (const auto item : data) {
        if (std::isprint(static_cast<unsigned char>(item)) || std::isspace(static_cast<unsigned char>(item))) { /*PRQA S 3145 EOF*/
            ret = true;
        }
        else {
            ret = false;
            Log_Error(m_paraRef.log) << "Finger print data is illegal!";
            break;
        }
    }
    return ret;
}

ara::core::Future<void>
DiagDownloadDid::Write(std::uint16_t dataIdentifier, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = dataIdentifier;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Write, sid: " << std::hex << static_cast<Int32>(dataIdentifier);
    ara::core::Promise<void> promise;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    const ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    // Response data of positive respone message

    const Vector<UInt8> reqData{requestData.begin(), requestData.end()};

    switch (dataIdentifier) {
        case DID_SOFTWARE_FINGERPRINT: {
            const UInt32 counter = OtaPersistence::getProgrammingAttemptsCounter(m_paraRef.persistence, 0x00);
            if (counter == 3000) {
                Log_Error(m_paraRef.log) << "Max Programming Attempts Counter";
                promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
            }
            else {
                OtaPersistence::setProgrammingAttemptsCounter(m_paraRef.persistence, counter + 1);
                DID_F184_FingerPrintDataWriting fingerPrintDataWriting{};
                std::ignore = fingerPrintDataWriting.deserialzeMsg(reqData);
                Vector<UInt8> fpData(UDS_F184CMD_FINGERPRINT_TOTAL_LEN, 0x20);
                if (fingerPrintDataWriting.data.size() < UDS_F184CMD_FINGERPRINT_TOTAL_LEN) {
                    /* PRQA S 3000 EOF # RB_DEVIATION_PJ-W3_qacpp_3000 */
                    std::ignore = fpData.erase(fpData.cbegin(), fpData.cbegin() + fingerPrintDataWriting.data.size());
                    std::ignore = fpData.insert(fpData.cbegin(), fingerPrintDataWriting.data.cbegin(), fingerPrintDataWriting.data.cend());
                }
                else {
                    fpData.clear();
                    std::ignore = fpData.insert(fpData.cbegin(), fingerPrintDataWriting.data.cbegin(), fingerPrintDataWriting.data.cbegin() + UDS_F184CMD_FINGERPRINT_TOTAL_LEN);
                }

                const String data{fpData.begin(), fpData.end()};
                if (JudgeFingerPrintWriteData(fingerPrintDataWriting.month, fingerPrintDataWriting.day, data)) {
                    OtaPersistence::setFingerPrintYear(m_paraRef.persistence, fingerPrintDataWriting.year);
                    OtaPersistence::setFingerPrintMonth(m_paraRef.persistence, fingerPrintDataWriting.month);
                    OtaPersistence::setFingerPrintDay(m_paraRef.persistence, fingerPrintDataWriting.day);
                    OtaPersistence::setFingerprintData(m_paraRef.persistence, data);

                    promise.set_value();
                }
                else {
                    Log_Error(m_paraRef.log) << "Write fingerprint: writing data is illegal!";
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
                }
            }

            break;
        }
        case DID_DIGEST_FD01: {
            DID_FD01_DigestWriteAck m_DID_FD01_DigestWriteAck{};
            std::ignore = m_DID_FD01_DigestWriteAck.deserialzeMsg(reqData);

            promise.set_value();

            break;
        }

        default: {
            Log_Error(m_paraRef.log) << "[DiagDownloadDid] Unsupported DID: " << std::hex << dataIdentifier;
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
            break;
        }
    }

    return promise.get_future();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
