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
#include <sys/stat.h>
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
        // Default to 10 bytes filled with 0x00
        const String fillData(UDS_F184CMD_FINGERPRINT_TOTAL_LEN, '\0');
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

static bool execCpCmd(const std::string& src, const std::string& dst) {
    std::string cmd = "cp " + src + " " + dst;
    int ret = system(cmd.c_str());
    // if (ret != 0) Log_Error(m_paraRef.log) << "cp failed: " << src << " -> " << dst;
    return ret == 0;
}

static UInt32 getFileSize(const std::string& filePath) {
    struct stat st;
    if (stat(filePath.c_str(), &st) != 0) {
        // Log_Error(m_paraRef.log) << "get size failed: " << filePath;
        return 0;
    }
    return static_cast<UInt32>(st.st_size);
}

ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
DiagDownloadDid::Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = dataIdentifier;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    Log_Debug(m_paraRef.log) << "Start() did is " << dataIdentifier;
    //    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read, sid: " << std::hex << Int32(dataIdentifier);
    ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    // Response data of positive respone message
    switch (dataIdentifier) {
    case DID_SOFTWARE_FINGERPRINT_gwm: {
        UInt8 readSupplier = 0;
        UInt8 readYear = 0;
        UInt8 readMonth = 0;
        UInt8 readDay = 0;
        String strData{""};
        strData = OtaPersistence::getFingerprintData(m_paraRef.persistence, strData);

        // If persistence returned 10 bytes, parse supplier/year/month/day and serial; otherwise fallback to defaults
        if (strData.size() >= static_cast<size_t>(UDS_F184CMD_FINGERPRINT_TOTAL_LEN)) {
            Vector<UInt8> raw(strData.begin(), strData.end());
            readSupplier = static_cast<UInt8>(raw[0]);
            readYear = static_cast<UInt8>(raw[1]);
            readMonth = static_cast<UInt8>(raw[2]);
            readDay = static_cast<UInt8>(raw[3]);
            Vector<UInt8> serial{raw.begin() + 4, raw.begin() + 10};
            Vector<UInt8> payload{};
            payload.push_back(readSupplier);
            payload.push_back(readYear);
            payload.push_back(readMonth);
            payload.push_back(readDay);
            payload.insert(payload.end(), serial.begin(), serial.end());
            DID_F184_FingerPrintDataReadingAck fingerPrintDataReading(readSupplier, readYear, readMonth, readDay, std::move(serial));
            Vector<UInt8> data{fingerPrintDataReading.getPayload()};
            Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read fingerprint: return data size: " << data.size();
            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);
            Log_Trace(m_paraRef.log) << toString(data);
            break;
        }

        // fallback: no stored fingerprint, use defaults
        handleFingerPrintReadData(readYear, readMonth, readDay, strData);
        Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read fingerprint (default): " << strData;
        Vector<UInt8> vData(strData.begin(), strData.end());
        Vector<UInt8> serial(6, 0x00);
        if (vData.size() >= 10) {
            serial.assign(vData.begin() + 4, vData.begin() + 10);
        }
        DID_F184_FingerPrintDataReadingAck fingerPrintDataReading(readSupplier, readYear, readMonth, readDay, std::move(serial));
        Vector<UInt8> data{fingerPrintDataReading.getPayload()};
        Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read fingerprint: return data size: " << data.size();
        operationOutput.responseData.assign(data.begin(), data.end());
        promise.set_value(operationOutput);
        Log_Trace(m_paraRef.log) << toString(data);

        break;
    }
case DID_SW_VERSION_gwm: {
    String strData{""};
    handleSwVersionRead(strData);
    const UInt8 fixedHeader[] = {
        0x2A, 0x2F, 0x01, 0x71,
        0x52, 0x42, 0x5F, 0x41, 0x55, 0x54, 0x4F
    };
    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read SW Version: " << strData;
    Vector<UInt8> customData{};
    customData.push_back(0x02);
    customData.insert(customData.end(), std::begin(fixedHeader), std::end(fixedHeader));
    //Node Address
    for (int i = 0; i < 9; ++i) {
        customData.push_back('0');
    }
    //SWID
    const char* swid = "S019A04XKN71-FW";
    for (int i = 0; i < 15; ++i) {
        customData.push_back(swid[i]);
    }
    customData.push_back(0x2F);
    customData.push_back(0x2F);
    // Tool Version 
    for (int i = 0; i < 8; ++i) {
        customData.push_back('0');
    }
    // SW Version
    if (strData.length() == 15) {
        for (char c : strData) {
            customData.push_back(static_cast<UInt8>(c));
        }
    }
    // Stop
    customData.push_back(0x2F);
    customData.push_back(0x2A);
    customData.insert(customData.end(), std::begin(fixedHeader), std::end(fixedHeader));
    // NodeAddress
    for (int i = 0; i < 9; ++i) {
        customData.push_back('0');
    }
    // SWID
    for (int i = 0; i < 15; ++i) {
        customData.push_back(swid[i]);
    }
    // End
    customData.push_back(0x2F);
    customData.push_back(0x2F);
    // Tool Version
    for (int i = 0; i < 8; ++i) {
        customData.push_back('0');
    }
    // SW Version 
    const char* strData1 = "GWM_BL01V4";
    for (int i = 0; i < 10; ++i) {
        customData.push_back(strData1[i]);
    }
    for (int i = 0; i < 5; ++i) {
        customData.push_back(0x20);
    }
    customData.push_back(0x2F);
    customData.push_back(0x2A);

    DID_198D_SwVersionReadingAck swVersionReading(std::move(customData));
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
    case DID_INSTALLATION_PROGRESS_gwm: {
        if (nullptr != m_providerPtr) {
            Log_Warn(m_paraRef.log) << "Start() DID_INSTALLATION_PROGRESS";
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
    case DID_HW_VERSION: {
        {
            Vector<UInt8> data{};
            if (m_providerPtr) {
                Log_Info(m_paraRef.log) << "Start() DID_HW_VERSION AB";
                data.push_back(0x01); /*PRQA S 3715 EOF*/
                data.push_back(0x2A);
                data.push_back(0x2F);
                for (int i = 0; i < 9; ++i) {
                    data.push_back('0');
                }
                const char* partNumber = "3609104XKN71A";
                for (int i = 0; i < 13; ++i) {
                    data.push_back(partNumber[i]);
                }
                data.push_back(0x2F);
                data.push_back(0x2F);
                const char* serialNumber = "260306FFFF";
                for (int i = 0; i < 10; ++i) {
                    data.push_back(serialNumber[i]);
                }
                data.push_back(0x2F);
                data.push_back(0x2A);
                operationOutput.responseData.assign(data.begin(), data.end());
                promise.set_value(operationOutput);
            }
            else {
                Log_Error(m_paraRef.log) << "DiagDownloadDid::Read m_providerPtr is null!";
            }
        }
        break;
    }
    case DID_DIAGmod_VERSION: {
        {
            Vector<UInt8> data{};
            if (m_providerPtr) {
                Log_Info(m_paraRef.log) << "Start() DID_DIAGmod_VERSION";
                data.push_back(0); /*PRQA S 3715 EOF*/
                operationOutput.responseData.assign(data.begin(), data.end());
                promise.set_value(operationOutput);
            }
            else {
                Log_Error(m_paraRef.log) << "DiagDownloadDid::Read m_providerPtr is null!";
            }
        }
        break;
    }
    case DID_LOGFILE_INFORMATION: {
        {
            Vector<UInt8> data{};
            if (m_providerPtr) {
                Log_Info(m_paraRef.log) << "Start() DID_LOGFILE_INFORMATION 1";

                Vector<SingleLogFileInfo> logFiles = {
                    // otaclient.log: 151KB=154624字节
                    {0x2A2F, 0x00000000,0, "otaclien.log", 0x2F2A},
                    // pkg_manager.log: 30KB=30720字节
                    {0x2A2F, 0x00010000,0, "pkg_manage.log", 0x2F2A},
                    // vpkg_manager.log: 34KB=34816字节
                    {0x2A2F, 0x00020000,0, "vpkg_manage.log", 0x2F2A}
                };
                Vector<std::string> log1Paths = {
                    "/ota/bsw/log/otaclient.log1",
                    "/ota/bsw/log/pkg_manager.log1",
                    "/ota/bsw/log/vpkg_manager.log1"
                };
                execCpCmd("/ota/bsw/log/otaclient.log", log1Paths[0]);
                execCpCmd("/ota/bsw/log/pkg_manager.log", log1Paths[1]);
                execCpCmd("/ota/bsw/log/vpkg_manager.log", log1Paths[2]);

                for (size_t i = 0; i < logFiles.size(); ++i) {
                    UInt32 actualSize = getFileSize(log1Paths[i]);
                    if (actualSize > 0) {
                        logFiles[i].memorySize = actualSize;
                    }
                }
                DID_F1BB_SwVersionReadingAck logAck(std::move(logFiles));
                data = logAck.getPayload();
                Log_Info(m_paraRef.log) << "data.size"<<data.size();;
                operationOutput.responseData.assign(data.begin(), data.end());
                promise.set_value(operationOutput);
                Log_Trace(m_paraRef.log) << toString(data);
                // data.push_back('D'); /*PRQA S 3715 EOF*/
                // operationOutput.responseData.assign(data.begin(), data.end());
                // promise.set_value(operationOutput);
            }
            else {
                Log_Error(m_paraRef.log) << "DiagDownloadDid::Read m_providerPtr is null!";
            }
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
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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

    if (dataIdentifier == DID_SOFTWARE_FINGERPRINT_gwm) {
        const UInt32 counter = OtaPersistence::getProgrammingAttemptsCounter(m_paraRef.persistence, 0x00);
        if (counter == 3000) {
            Log_Error(m_paraRef.log) << "Max Programming Attempts Counter";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        else {
            OtaPersistence::setProgrammingAttemptsCounter(m_paraRef.persistence, counter + 1);
            DID_F184_FingerPrintDataWriting fingerPrintDataWriting{};
            std::ignore = fingerPrintDataWriting.deserialzeMsg(reqData);

            // Build 10-byte raw data: supplierId, year, month, day, serial(6)
            Vector<UInt8> raw(UDS_F184CMD_FINGERPRINT_TOTAL_LEN, 0x00);
            raw[0] = fingerPrintDataWriting.supplierId;
            raw[1] = fingerPrintDataWriting.year;
            raw[2] = fingerPrintDataWriting.month;
            raw[3] = fingerPrintDataWriting.day;
            // data vector should contain 6 bytes of serial
            if (fingerPrintDataWriting.data.size() < 6) {
                // left-pad serial to 6 bytes with 0x00
                auto missing = 6 - fingerPrintDataWriting.data.size();
                // insert existing data at the end
                for (size_t i = 0; i < missing; ++i) {
                    raw[4 + i] = 0x00;
                }
                for (size_t i = 0; i < fingerPrintDataWriting.data.size(); ++i) {
                    raw[4 + missing + i] = fingerPrintDataWriting.data[i];
                }
            }
            else {
                for (size_t i = 0; i < 6; ++i) {
                    raw[4 + i] = fingerPrintDataWriting.data[i];
                }
            }

            // Validation: ensure month/day within allowed ranges and printable serial bytes
            String serialStr(raw.begin() + 4, raw.end());
            const String combinedData(raw.begin(), raw.end());
            if (JudgeFingerPrintWriteData(fingerPrintDataWriting.month, fingerPrintDataWriting.day, serialStr)) {
                // Persist year/month/day via existing APIs for compatibility
                OtaPersistence::setFingerPrintYear(m_paraRef.persistence, fingerPrintDataWriting.year);
                OtaPersistence::setFingerPrintMonth(m_paraRef.persistence, fingerPrintDataWriting.month);
                OtaPersistence::setFingerPrintDay(m_paraRef.persistence, fingerPrintDataWriting.day);
                // Persist raw 10-byte fingerprint as string
                OtaPersistence::setFingerprintData(m_paraRef.persistence, combinedData);

                promise.set_value();
            }
            else {
                Log_Error(m_paraRef.log) << "Write fingerprint: writing data is illegal!";
                promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
            }
        }
    }

    return promise.get_future();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
