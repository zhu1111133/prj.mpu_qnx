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
#include <algorithm>
#include <array>
#include <vector>
#include <sstream>
#include <iomanip>
#include <filesystem>
#include <sys/stat.h>
#include "didmessage.hpp"
#include "serviceconditiontypes.hpp"

/* PRQA S 2442,5003 EOF */

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif

// PRQA S 2442, 5003, 4117, 2427, 5404, 3078, 4297, 3803, 4070, 3840, 4211 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 4117 # current unused variables will be updated later
// 2427 # False positive: Vector copy constructor used, no direct fundamental type access
// 5404 # Argument explicitly cast to unsigned char as per C++ standard requirement
// 3078 # Will fix in the future release
// 4297 # Will fix in the future release
// 3803 # Will fix in the future release
// 4070 # Will fix in the future release
// 3840 # Will fix in the future release
// 4211 # Will fix in the future release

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

inline bool bcdToDec(bosch::bsw::UInt8 bcd, bosch::bsw::UInt8& dec)
{
    const bosch::bsw::UInt8 hi = (bcd >> 4U) & 0x0FU;
    const bosch::bsw::UInt8 lo = bcd & 0x0FU;
    if ((hi > 9U) || (lo > 9U)) {
        return false;
    }
    dec = static_cast<bosch::bsw::UInt8>((hi * 10U) + lo);
    return true;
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


inline int hexNibble(const char c)
{
    if ((c >= '0') && (c <= '9')) {
        return c - '0';
    }
    if ((c >= 'a') && (c <= 'f')) {
        return (c - 'a') + 10;
    }
    if ((c >= 'A') && (c <= 'F')) {
        return (c - 'A') + 10;
    }
    return -1;
}

inline bool hexToBytes(const bosch::bsw::String& hex, bosch::bsw::Vector<bosch::bsw::UInt8>& out)
{
    if (hex.empty() || (hex.size() % 2U != 0U)) {
        return false;
    }

    out.clear();
    out.reserve(hex.size() / 2U);
    for (size_t i = 0; i < hex.size(); i += 2U) {
        const int hi = hexNibble(hex[i]);
        const int lo = hexNibble(hex[i + 1U]);
        if ((hi < 0) || (lo < 0)) {
            out.clear();
            return false;
        }
        out.push_back(static_cast<bosch::bsw::UInt8>((hi << 4) | lo));
    }
    return true;
}

inline ara::core::ErrorCode MakeNrcError(ara::diag::DiagUdsNrcErrc nrc)
{
    const auto& domain = ara::diag::GetDiagUdsNrcDomain();
    return ara::core::ErrorCode(
        static_cast<ara::core::ErrorDomain::CodeType>(nrc),
        domain,
        0);
}

inline const bosch::bsw::otaclient::checker::ServiceCheckStrategy* FindStrategy(uint16_t sid)
{
    const auto& strategies = bosch::bsw::otaclient::checker::g_serviceStrategies;
    const auto it = std::find_if(
        strategies.begin(),
        strategies.end(),
        [sid](const bosch::bsw::otaclient::checker::ServiceCheckStrategy& strategy) { return strategy.serviceId == sid; });

    return (it != strategies.end()) ? &(*it) : nullptr;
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

void DiagDownloadDid::handleFingerPrintF0FFReadData(UInt8& year, UInt8& month, UInt8& day, UInt8& hour, UInt8& minute, UInt8& second, String& data)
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
        const Vector<UInt8> fillData(UDS_F0FFCMD_FINGERPRINT_TOTAL_LEN, 0xFF);
        Vector<UInt8> raw{fillData};
        raw[0] = year;
        raw[1] = month;
        raw[2] = day;
        raw[3] = hour;
        raw[4] = minute;
        raw[5] = second;
        data.assign(raw.begin(), raw.end());
    }
}


void DiagDownloadDid::handleSwVersionRead(String& data)
{
    constexpr UInt8 SW_VERSION_DID_SIZE = 15;  // Must match ARXML DID-SIZE
    const String swVersionFilePath{SW_VERSION_FILE_PATH};
    
    if (data.empty()) {
        std::ifstream file(swVersionFilePath.c_str());
        if (file.is_open()) {
            Log_Info(m_paraRef.log) << "[DiagDownloadDid] Reading SW version from: " << swVersionFilePath;
            std::string line;
            bool foundVersion = false;
            
            // Search for line containing "SW_Version:"
            while (std::getline(file, line)) {
                const size_t swVersionPos = line.find("SW_Version:");
                if (swVersionPos != std::string::npos) {
                    foundVersion = true;
                    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Found SW_Version: " << line;
                    
                    // Extract value after "SW_Version:"
                    const size_t valueStartPos = swVersionPos + 11;  // Length of "SW_Version:"
                    if (valueStartPos < line.length()) {
                        std::string versionValue = line.substr(valueStartPos);
                        
                        // Trim leading whitespace
                        const size_t firstNonSpace = versionValue.find_first_not_of(" \t");
                        if (firstNonSpace != std::string::npos) {
                            versionValue = versionValue.substr(firstNonSpace);
                        }
                        
                        // Trim trailing whitespace
                        const size_t lastNonSpace = versionValue.find_last_not_of(" \n\r\t");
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
                Log_Error(m_paraRef.log) << "[DiagDownloadDid] SW_Version: not found in file: " << swVersionFilePath;
            }
        }
        else {
            Log_Error(m_paraRef.log) << "[DiagDownloadDid] Failed to open file: " << swVersionFilePath;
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
    else {
    }
    
    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Final SW version (size=" << data.size() << "): " << data;
}

bool execCpCmd(const std::string& src, const std::string& dst) {
    //std::string cmd = "cp " + src + " " + dst;
    //int ret = system(cmd.c_str());
    //// if (ret != 0) Log_Error(m_paraRef.log) << "cp failed: " << src << " -> " << dst;
    //return ret == 0;
    
    // avoid use of system() for better security and reliability, 
    // use std::filesystem instead (C++17)
    std::error_code ec;
    const bool ok = std::filesystem::copy_file(src, dst, std::filesystem::copy_options::overwrite_existing, ec);
    // if (!ok) Log_Error(m_paraRef.log) << "copy failed: " << src << " -> " << dst << ", ec=" << ec.message();
    return ok && !ec;
}

UInt32 getFileSize(const std::string& filePath) {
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
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    Log_Debug(m_paraRef.log) << "Start() did is " << dataIdentifier;
    //    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read, sid: " << std::hex << Int32(dataIdentifier);
    ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    auto future = promise.get_future();

    constexpr uint16_t kReadDataByIdentifierSid = 0x22u;
    const checker::ServiceCheckStrategy* strategyPtr = FindStrategy(kReadDataByIdentifierSid);

    if (strategyPtr == nullptr) {
        Log_Error(m_paraRef.log) << "Config Error: No strategy found for SID 0x22.";
        promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kServiceNotSupported));
        return future;
    }

    checker::CheckContext ctx{};
    ctx.currentSession = 0x02u;         // TODO: m_providerPtr->GetCurrentSession();
    ctx.currentSecLevel = 0x02u;        // TODO: m_providerPtr->GetCurrentSecurityLevel();
    ctx.hasData = false;
    ctx.progStateMask = 0xFFFFFFFFu;    // TODO: Query actual program state
    ctx.isFunctionalRequest = false;    // TODO: Derive from metaInfo if available
    ctx.isSuppressPosRespMsgBitSet = false;
    ctx.identifiedSubId = dataIdentifier;

    const checker::UdsNrc nrc = checker::ExecuteChecks(*strategyPtr, ctx);
    if (nrc != checker::kNoError) {
        Log_Warn(m_paraRef.log) << "Policy Check Failed for DID 0x" << std::hex << dataIdentifier
                                << " (Parsed SubID: 0x" << ctx.identifiedSubId
                                << "). NRC: 0x" << static_cast<int>(nrc);
        promise.SetError(MakeNrcError(nrc));
        return future;
    }
    Log_Debug(m_paraRef.log) << "Policy Check Passed for DID 0x" << std::hex << dataIdentifier;

    // Response data of positive respone message
    switch (dataIdentifier) {
    case DID_SOFTWARE_FINGERPRINT_gwm: {
        UInt8 readSupplier = 0;
        UInt8 readYear = 0;
        UInt8 readMonth = 0;
        UInt8 readDay = 0;
        UInt8 readHour = 0;
        UInt8 readMinute = 0;
        UInt8 readSecond = 0;
        String strData{""};
        strData = OtaPersistence::getFingerprintDataF0FF(m_paraRef.persistence, strData);

        // If persistence returned 10 bytes, parse supplier/year/month/day and serial; otherwise fallback to defaults
        Vector<UInt8> raw{};
        if (!hexToBytes(strData, raw)) {
            raw.assign(strData.begin(), strData.end());
        }

        if (raw.empty()) {
            String defaultData{};
            handleFingerPrintF0FFReadData(readYear, readMonth, readDay, readHour, readMinute, readSecond, defaultData);
            raw.assign(defaultData.begin(), defaultData.end());
        }

        if (raw.size() < UDS_F0FFCMD_FINGERPRINT_TOTAL_LEN) {
            Vector<UInt8> filled(UDS_F0FFCMD_FINGERPRINT_TOTAL_LEN, 0xFF);
            const size_t copyLen = (raw.size() < filled.size()) ? raw.size() : filled.size();
            std::copy(raw.begin(), raw.begin() + static_cast<std::ptrdiff_t>(copyLen), filled.begin());
            raw = std::move(filled);
        }

        if (raw.size() >= static_cast<size_t>(UDS_F0FFCMD_FINGERPRINT_TOTAL_LEN)) {
            readYear = static_cast<UInt8>(raw[0]);
            readMonth = static_cast<UInt8>(raw[1]);
            readDay = static_cast<UInt8>(raw[2]);
            readHour = static_cast<UInt8>(raw[3]);
            readMinute = static_cast<UInt8>(raw[4]);
            readSecond = static_cast<UInt8>(raw[5]);
            //Vector<UInt8> rest{raw.begin() + 6, raw.begin() + 48};
            //DID_F0FF_FingerPrintDataReadingAck fingerPrintDataReading(readYear, readMonth, readDay, readHour, readMinute, readSecond, std::move(rest));
            Vector<UInt8> testerSupplierId(raw.begin() + 6, raw.begin() + 10);
            Vector<UInt8> testerSerialNumber(raw.begin() + 10, raw.begin() + 16);
            Vector<UInt8> shopOrGarageCoding(raw.begin() + 16, raw.begin() + 20);
            Vector<UInt8> supplierSpecificFingerPrintData(raw.begin() + 20, raw.begin() + 26);
            Vector<UInt8> fotaMasterNodeSerialNumber(raw.begin() + 26, raw.begin() + 48);
            DID_F0FF_FingerPrintDataReadingAck fingerPrintDataReading(readYear,
                                                                     readMonth,
                                                                     readDay,
                                                                     readHour,
                                                                     readMinute,
                                                                     readSecond,
                                                                     std::move(testerSupplierId),
                                                                     std::move(testerSerialNumber),
                                                                     std::move(shopOrGarageCoding),
                                                                     std::move(supplierSpecificFingerPrintData),
                                                                     std::move(fotaMasterNodeSerialNumber));
            Vector<UInt8> data{fingerPrintDataReading.getPayload()};
            Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read fingerprint F0FF: return data size: " << data.size();
            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);
            Log_Trace(m_paraRef.log) << toString(data);
            break;
        }

        // fallback: no stored fingerprint, use defaults
        // handleFingerPrintReadData(readYear, readMonth, readDay, strData);
        // Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read fingerprint (default): " << strData;
        // Vector<UInt8> vData(strData.begin(), strData.end());
        // Vector<UInt8> serial(6, 0x00);
        // if (vData.size() >= 10) {
        //     serial.assign(vData.begin() + 4, vData.begin() + 10);
        // }
        // DID_F184_FingerPrintDataReadingAck fingerPrintDataReading(readSupplier, readYear, readMonth, readDay, std::move(serial));
        // Vector<UInt8> data{fingerPrintDataReading.getPayload()};
        // Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read fingerprint: return data size: " << data.size();
        // operationOutput.responseData.assign(data.begin(), data.end());
        // promise.set_value(operationOutput);
        // Log_Trace(m_paraRef.log) << toString(data);

        break;
    }
    case DID_SW_VERSION_gwm: {
        // String strData{""};
        // handleSwVersionRead(strData);
        const UInt8 fixedHeader[] = {
            0x2A, 0x2F, 0x01, 0x71,
            0x52, 0x42, 0x5F, 0x41, 0x55, 0x54, 0x4F
        };
        Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read SW Version: S019A06";
        Vector<UInt8> customData{};
        customData.push_back(0x01);
        customData.insert(customData.cend(), std::begin(fixedHeader), std::end(fixedHeader));
        //Node Address
        constexpr char nodeaddr[] = "AAARX-77A";
        for (int i = 0; i < 9; ++i) {
            const unsigned char nodeaddrChar = static_cast<unsigned char>(nodeaddr[i]);
            customData.push_back(static_cast<UInt8>(nodeaddrChar));
        }
        //SWID
        constexpr char swid[] = "S019A04XKN71-FW";
        for (size_t i = 0; i < (sizeof(swid) - 1U); ++i) {
            const unsigned char swidChar = static_cast<unsigned char>(swid[i]);
            customData.push_back(static_cast<UInt8>(swidChar));
        }
        customData.push_back(0x2F);
        customData.push_back(0x2F);
        // Tool Version 
        for (int i = 0; i < 8; ++i) {
            customData.push_back(static_cast<UInt8>('0'));
        }
        // SW Version
        constexpr char strData1[] = "S019A06XKN71101";
        for (size_t i = 0; i < (sizeof(strData1) - 1U); ++i) {
            const unsigned char dataChar = static_cast<unsigned char>(strData1[i]);
            customData.push_back(static_cast<UInt8>(dataChar));
        }
        // Stop
        customData.push_back(0x2F);
        customData.push_back(0x2A);
        // customData.insert(customData.cend(), std::begin(fixedHeader), std::end(fixedHeader));
        // // NodeAddress
        // for (int i = 0; i < 9; ++i) {
        //     const unsigned char nodeaddrChar = static_cast<unsigned char>(nodeaddr[i]);
        //     customData.push_back(static_cast<UInt8>(nodeaddrChar));
        // }
        // // SWID2
        // constexpr char swid1[] = "S019C0WXKN71-MW";
        // for (size_t i = 0; i < (sizeof(swid1) - 1U); ++i) {
        //     const unsigned char swidChar = static_cast<unsigned char>(swid1[i]);
        //     customData.push_back(static_cast<UInt8>(swidChar));
        // }
        // // End
        // customData.push_back(0x2F);
        // customData.push_back(0x2F);
        // // Tool Version
        // for (int i = 0; i < 8; ++i) {
        //     customData.push_back(static_cast<UInt8>('0'));
        // }
        // // SW Version2 
        // constexpr char strData2[] = "S019C01AKN71101";
        // for (size_t i = 0; i < (sizeof(strData1) - 1U); ++i) {
        //     const unsigned char dataChar = static_cast<unsigned char>(strData2[i]);
        //     customData.push_back(static_cast<UInt8>(dataChar));
        // }
        // customData.push_back(0x2F);
        // customData.push_back(0x2A);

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
            auto installProgressObtaining = m_providerPtr->diagInstallationProgressandResultObtaining().get(); /*PRQA S 0469 ++*/
            Vector<UInt8> data{installProgressObtaining.getPayload()};
            const UInt8 progressValue = installProgressObtaining.installProgress;
            Log_Info(m_paraRef.log) << "[DiagDownloadDid] now actually progress is" << static_cast<int>(progressValue) << "%.";
            Log_Info(m_paraRef.log) << "[DiagDownloadDid] get Data is : " << toString(data);
            
            const auto triggerReboot = [this]() {
                if (m_providerPtr) {
                    m_providerPtr->requestSystemReboot();
                    //OtaPersistence::setRebootAfterActivateFlag(m_paraRef.persistence, true);
                    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Triggered system reboot via DiagProvider";
                }
                else {
                    Log_Error(m_paraRef.log) << "[DiagDownloadDid] Trigger reboot failed: m_providerPtr is null";
                }
            };

            if (data.size() <= 5) {
                Log_Error(m_paraRef.log) << "[DiagDownloadDid] Invalid data size: " << data.size();
                break;
            }

            const UInt8 actualProgress = data[5];
            const UInt8 actualStatus = data[4];
            bool needReboot = false;

            if (OtaPersistence::getInstallProgressRebootedFlag(m_paraRef.persistence, false)) {
                if (actualStatus == 0x02) {
                    // return 0x62 if progress not complete
                    data[4] = 0x02;
                    data[5] = 0x62;
                    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Return 98% (0x62). by first rebooted read deploy progress...";
                } else {
                    data[4] = 0x00;
                    data[5] = 0x64;
                    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Rebooted, sent 100% (0x64).";
                }
            }
            else if (actualProgress >= 0x64) {
                if (!OtaPersistence::getInstallFirst97(m_paraRef.persistence, false)) {
                    data[4] = 0x02;
                    data[5] = 0x61;
                    OtaPersistence::setInstallFirst97(m_paraRef.persistence, true);
                    Log_Info(m_paraRef.log) << "[DiagDownloadDid] First time >=100%, sent 97% (0x61).";
                } else {
                    data[4] = 0x02;
                    data[5] = 0x62;
                    OtaPersistence::setInstallProgressRebootedFlag(m_paraRef.persistence, true);
                    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Second time >=100%, sent 98% (0x62), will trigger reboot.";
                    needReboot = true;
                }
            }
            else if (actualProgress >= 0x61) {
                data[4] = 0x02;
                data[5] = 0x61;
                Log_Info(m_paraRef.log) << "[DiagDownloadDid] Progress 97-99%, sent 97% (0x61).";
            }
            else {
                Log_Info(m_paraRef.log) << "[DiagDownloadDid] Normal progress, sent actual value: "
                                        << static_cast<int>(actualProgress) << "%.";
            }

            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);

            Log_Trace(m_paraRef.log) << toString(data);

            if (needReboot) {
                triggerReboot();
            }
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
                constexpr char nodeaddr[] = "AAARX-77A";
                for (int i = 0; i < 9; ++i) {
                    const unsigned char nodeaddrChar = static_cast<unsigned char>(nodeaddr[i]);
                    data.push_back(static_cast<UInt8>(nodeaddrChar));
                }
                constexpr char partNumber[] = "3609104XKN71A";
                for (size_t i = 0; i < (sizeof(partNumber) - 1U); ++i) {
                    const unsigned char partChar = static_cast<unsigned char>(partNumber[i]);
                    data.push_back(static_cast<UInt8>(partChar));
                }
                data.push_back(0x2F);
                data.push_back(0x2F);
                constexpr char serialNumber[] = "260306FFFF";
                for (size_t i = 0; i < (sizeof(serialNumber) - 1U); ++i) {
                    const unsigned char serialChar = static_cast<unsigned char>(serialNumber[i]);
                    data.push_back(static_cast<UInt8>(serialChar));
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
                    // otaclient.log:151KB=154624 bytes
                    {0x2A2F, 0x00000000,0, "otaclien.log", 0x2F2A},
                    // pkg_manager.log:30KB=30720 bytes
                    {0x2A2F, 0x00010000,0, "pkg_manage.log", 0x2F2A},
                    // vpkg_manager.log:34KB=34816 bytes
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
                Log_Info(m_paraRef.log) << "data.size" << data.size();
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
    return future;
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

    for (unsigned char item : data) {
        /* PRQA S 3145, 5404 EOF */
        if ((std::isprint(item) != 0) || (std::isspace(item) != 0)) {
            // valid character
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

Bool DiagDownloadDid::JudgeFingerPrintF0FFWriteData(UInt8 month,
                                                    UInt8 day,
                                                    UInt8 hour,
                                                    UInt8 minute,
                                                    UInt8 second,
                                                    const Vector<UInt8>& testerSupplierId,
                                                    const Vector<UInt8>& testerSerialNumber,
                                                    const Vector<UInt8>& shopOrGarageCoding,
                                                    const Vector<UInt8>& supplierSpecificFingerPrintData,
                                                    const Vector<UInt8>& fotaMasterNodeSerialNumber) const
{
    if (month < UDS_F184CMD_MONTHS_MIN_VALUE || month > UDS_F184CMD_MONTHS_MAX_VALUE) {
        Log_Error(m_paraRef.log) << "Fingerprint F0FF month is illegal! : " << static_cast<UInt32>(month);
        return false;
    }
    if (day < UDS_F184CMD_DAYS_MIN_VALUE || day > UDS_F184CMD_DAYS_MAX_VALUE) {
        Log_Error(m_paraRef.log) << "Fingerprint F0FF day is illegal! : " << static_cast<UInt32>(day);
        return false;
    }
    if (hour < UDS_F0FFCMD_HOURS_MIN_VALUE || hour > UDS_F0FFCMD_HOURS_MAX_VALUE) {
        Log_Error(m_paraRef.log) << "Fingerprint F0FF hour is illegal! : " << static_cast<UInt32>(hour);
        return false;
    }
    if (minute < UDS_F0FFCMD_MINUTES_MIN_VALUE || minute > UDS_F0FFCMD_MINUTES_MAX_VALUE) {
        Log_Error(m_paraRef.log) << "Fingerprint F0FF minute is illegal! : " << static_cast<UInt32>(minute);
        return false;
    }
    if (second < UDS_F0FFCMD_SECONDS_MIN_VALUE || second > UDS_F0FFCMD_SECONDS_MAX_VALUE) {
        Log_Error(m_paraRef.log) << "Fingerprint F0FF second is illegal! : " << static_cast<UInt32>(second);
        return false;
    }

    const auto allBytesAreFF = [this](const Vector<UInt8>& dataField, const char* fieldName) {
        for (const auto item : dataField) {
            if (item != 0xFF) {
                Log_Error(m_paraRef.log) << "Fingerprint F0FF " << fieldName << " is illegal!";
                return false;
            }
        }
        return true;
    };

    if (!allBytesAreFF(testerSupplierId, "tester supplier id")) {
        return false;
    }
    if (!allBytesAreFF(testerSerialNumber, "tester serial number")) {
        return false;
    }
    if (!allBytesAreFF(shopOrGarageCoding, "shop or garage coding")) {
        return false;
    }
    if (!allBytesAreFF(supplierSpecificFingerPrintData, "supplier specific finger print data")) {
        return false;
    }
    if (!allBytesAreFF(fotaMasterNodeSerialNumber, "fota master node serial number")) {
        return false;
    }
    return true;
}

ara::core::Future<void>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
DiagDownloadDid::Write(std::uint16_t dataIdentifier, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Write, sid: " << std::hex << static_cast<Int32>(dataIdentifier);
    ara::core::Promise<void> promise;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    const ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    // Response data of positive respone message
    auto future = promise.get_future();

    constexpr uint16_t kWriteDataByIdentifierSid = 0x2Eu;
    const checker::ServiceCheckStrategy* strategyPtr = FindStrategy(kWriteDataByIdentifierSid);

    if (strategyPtr == nullptr) {
        Log_Error(m_paraRef.log) << "Config Error: No strategy found for SID 0x2E.";
        promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kServiceNotSupported));
        return future;
    }

    checker::CheckContext ctx{};
    ctx.currentSession = 0x02u;         // TODO: m_providerPtr->GetCurrentSession();
    ctx.currentSecLevel = 0x02u;        // TODO: m_providerPtr->GetCurrentSecurityLevel();
    ctx.hasData = false;
    ctx.progStateMask = 0xFFFFFFFFu;    // TODO: Retrieve actual program state
    ctx.isFunctionalRequest = false;
    ctx.isSuppressPosRespMsgBitSet = false;
    ctx.identifiedSubId = dataIdentifier;

    const checker::UdsNrc writeCheck = checker::ExecuteChecks(*strategyPtr, ctx);
    if (writeCheck != checker::kNoError) {
        Log_Warn(m_paraRef.log) << "Policy Check Failed for DID 0x" << std::hex << dataIdentifier
                                << " (Parsed SubID: 0x" << ctx.identifiedSubId
                                << "). NRC: 0x" << static_cast<int>(writeCheck);
        promise.SetError(MakeNrcError(writeCheck));
        return future;
    }
    Log_Debug(m_paraRef.log) << "Policy Check Passed for DID Write 0x" << std::hex << dataIdentifier;

    const Vector<UInt8> reqData{requestData.begin(), requestData.end()};

    if (dataIdentifier == DID_SOFTWARE_FINGERPRINT_gwm) {
        const UInt32 counter = OtaPersistence::getProgrammingAttemptsCounter(m_paraRef.persistence, 0x00);
        if (counter == 3000) {
            Log_Error(m_paraRef.log) << "Max Programming Attempts Counter";
            promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        }
        else {
            OtaPersistence::setProgrammingAttemptsCounter(m_paraRef.persistence, counter + 1);
            DID_F0FF_FingerPrintDataWriting fingerPrintDataWriting{};
            if (!fingerPrintDataWriting.deserialzeMsg(reqData)) {
                Log_Error(m_paraRef.log) << "Write fingerprint F0FF: deserialze failed!";
                promise.SetError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
            }
            else {
                UInt8 decMonth = 0;
                UInt8 decDay = 0;
                UInt8 decHour = 0;
                UInt8 decMinute = 0;
                UInt8 decSecond = 0;
                if (!bcdToDec(fingerPrintDataWriting.month, decMonth)
                    || !bcdToDec(fingerPrintDataWriting.day, decDay)
                    || !bcdToDec(fingerPrintDataWriting.hour, decHour)
                    || !bcdToDec(fingerPrintDataWriting.minute, decMinute)
                    || !bcdToDec(fingerPrintDataWriting.second, decSecond)) {
                    Log_Error(m_paraRef.log) << "Write fingerprint F0FF: BCD decode failed!";
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
                }
                else if (JudgeFingerPrintF0FFWriteData(decMonth,
                                                  decDay,
                                                  decHour,
                                                  decMinute,
                                                  decSecond,
                                                  fingerPrintDataWriting.testerSupplierId,
                                                  fingerPrintDataWriting.testerSerialNumber,
                                                  fingerPrintDataWriting.shopOrGarageCoding,
                                                  fingerPrintDataWriting.supplierSpecificFingerPrintData,
                                                  fingerPrintDataWriting.fotaMasterNodeSerialNumber)) {
                    Vector<UInt8> raw(UDS_F0FFCMD_FINGERPRINT_TOTAL_LEN, 0xFF);
                    raw[0] = fingerPrintDataWriting.year;
                    raw[1] = fingerPrintDataWriting.month;
                    raw[2] = fingerPrintDataWriting.day;
                    raw[3] = fingerPrintDataWriting.hour;
                    raw[4] = fingerPrintDataWriting.minute;
                    raw[5] = fingerPrintDataWriting.second;
                    if (fingerPrintDataWriting.testerSupplierId.size() == 4) {
                        std::copy(fingerPrintDataWriting.testerSupplierId.begin(),
                                  fingerPrintDataWriting.testerSupplierId.end(),
                                  raw.begin() + 6);
                    }
                    if (fingerPrintDataWriting.testerSerialNumber.size() == 6) {
                        std::copy(fingerPrintDataWriting.testerSerialNumber.begin(),
                                  fingerPrintDataWriting.testerSerialNumber.end(),
                                  raw.begin() + 10);
                    }
                    if (fingerPrintDataWriting.shopOrGarageCoding.size() == 4) {
                        std::copy(fingerPrintDataWriting.shopOrGarageCoding.begin(),
                                  fingerPrintDataWriting.shopOrGarageCoding.end(),
                                  raw.begin() + 16);
                    }
                    if (fingerPrintDataWriting.supplierSpecificFingerPrintData.size() == 6) {
                        std::copy(fingerPrintDataWriting.supplierSpecificFingerPrintData.begin(),
                                  fingerPrintDataWriting.supplierSpecificFingerPrintData.end(),
                                  raw.begin() + 20);
                    }
                    if (fingerPrintDataWriting.fotaMasterNodeSerialNumber.size() == 22) {
                        std::copy(fingerPrintDataWriting.fotaMasterNodeSerialNumber.begin(),
                                  fingerPrintDataWriting.fotaMasterNodeSerialNumber.end(),
                                  raw.begin() + 26);
                    }
                    const String combinedData = bytesToHex(raw);
                    OtaPersistence::setFingerprintDataF0FF(m_paraRef.persistence, combinedData);
                    promise.set_value();
                }
                else {
                    Log_Error(m_paraRef.log) << "Write fingerprint F0FF: writing data is illegal!";
                    promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
                }
            }
        }
    }

    return future;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
