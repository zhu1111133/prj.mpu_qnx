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

ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
DiagDownloadDid::Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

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
    case DID_SOFTWARE_FINGERPRINT: {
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
            Vector<UInt8> serial{raw.cbegin() + 4, raw.cbegin() + 10};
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

    for (const auto item : data) {
        // pragma m2cpp suppress 5404 "Argument explicitly cast to unsigned char as per C++ standard requirement"
        // PRQA S 3145 5404 EOF
        if (static_cast<bool>(std::isprint(static_cast<unsigned char>(item)) || std::isspace(static_cast<unsigned char>(item)))) { 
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

    if (dataIdentifier == DID_SOFTWARE_FINGERPRINT) {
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
                const auto missing = 6 - fingerPrintDataWriting.data.size();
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
            const String serialStr(raw.cbegin() + 4, raw.cend());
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

    return future;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
