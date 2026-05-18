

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

/// @file         src/app/otaclient/Components/DiagProvider/diagprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "diagprovider.hpp"
#include "udsmessage.hpp"
#include "message_diag.hpp"
#include "message_fun.hpp"
#include "typeconvert.hpp"
#include "otaclientpath.hpp"

#include <cstdlib>
#include <fstream>
#include <chrono>

// PRQA S 5003, 2442 EOF
// PRQA S 2442, 5003 EOF
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # STUB and ErrorL macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace
{
inline std::string toString(const bosch::bsw::otaclient::UDS_38_RequestingtoTransferFile& requestingtoTransferFile)
{
    std::ostringstream out;
    out << "requestingtoTransferFile= ";
    //std::ios::fmtflags ostFlag(out.flags());
    out << "workmode: " << std::hex << static_cast<bosch::bsw::UInt32>(requestingtoTransferFile.workmode) << " ";
    out << "filePath: " << requestingtoTransferFile.filePath.data() << " ";
    out << "dataForamt: " << std::hex << static_cast<bosch::bsw::UInt32>(requestingtoTransferFile.dataForamt) << " ";
    out << "fileSizeParameterLen: " << std::hex << static_cast<bosch::bsw::UInt32>(requestingtoTransferFile.fileSizeParameterLen) << " ";
    out << "fileSize: " << std::hex << requestingtoTransferFile.fileSize << " ";
    //std::ignore = out.flags(ostFlag);
    out << "ending";
    return out.str();
}


inline std::string toString(const bosch::bsw::otaclient::UDS_34_RequestingtoDownload& requestingtoDownload)
{
    std::ostringstream out;
    out << "requestingtoDownload= ";
    out << "dataForamtId: " << std::hex << static_cast<bosch::bsw::UInt32>(requestingtoDownload.dataForamtId) << " ";
    out << "addressAndLengthForamtId: " << std::hex << static_cast<bosch::bsw::UInt32>(requestingtoDownload.addressAndLengthForamtId) << " ";
    //out << "memoryAddress: " << std::hex << static_cast<bosch::bsw::UInt32>(requestingtoDownload.memoryAddress) << " ";
    //out << "memorySize: " << std::hex << static_cast<bosch::bsw::UInt32>(requestingtoDownload.memorySize) << " ";
    out << "ending";
    return out.str();
}

/* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
inline std::string toString(const bosch::bsw::otaclient::UDS_36_TransmittingData& transmittingData)
{
    std::ostringstream out;
    out << "transmittingData= ";
    //std::ios::fmtflags ostFlag(out.flags());
    out << "blockSequenceCounter: " << std::hex << static_cast<bosch::bsw::UInt32>(transmittingData.blockSequenceCounter);
    //std::ignore = out.flags(ostFlag);
    out << "data size: " << transmittingData.data.size();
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
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::start()
{
    // DO NOT do any long-term operations in this start() function, please refer to comment of ComponentsManager::start() in componentsmanager.cpp
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    startServer();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::stop()
{
    if (nullptr != m_diagDownloadRequest) {
        m_diagDownloadRequest->StopOffer();
        Log_Debug(m_paraRef.log) << "stop offer";
    }

    for (auto& diagDownloadDid : m_diagDownloadDidVector) {
        if (diagDownloadDid != nullptr) {
            diagDownloadDid->StopOffer();
        }
    }

    for (auto& diagDownloadRid : m_diagDownloadRidVector) {
        if (diagDownloadRid != nullptr) {
            diagDownloadRid->StopOffer();
        }
    }

    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
}

void DiagProvider::requestSystemReboot()
{
    Log_Info(m_paraRef.log) << "[requestSystemReboot] =========request system reboot, sent progress 98%.";
    getEvent().sendEvent(swupdate::com::kNewSeqId,
                         EventId::EventStmRequester,
                         std::make_unique<FuncSystemRebootReq>());
}

DiagProvider::DiagProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "DiagProvider"}
    , std::enable_shared_from_this<DiagProvider>{}
    , m_paraRef{paraRef}
    , m_diagDownloadRequest{nullptr}
    , m_expectedTransferDataSeq{UDS_36CMD_INIT_SEQUENCE_ID}
    , m_transferDataTotalResetCounter{0}
    , m_transferDataRetryCounter{0}
{
    Log_Debug(m_paraRef.log) << "create DiagProvider";
    // When system reboot, and fsm not ready, tester will ask the status, we will feedback the update
    UInt16 otaState{0};
    otaState = OtaPersistence::getOTAState(m_paraRef.persistence, otaState);
    /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
    m_installStatus = upgradeResultType2DiagResult(static_cast<swupdate::com::UpgradeResultType>(otaState), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false), OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false));
    if (m_installStatus == DiagGetResultInd::DiagGetResultDef::kInstallSucceed) {
        m_installStatus = DiagGetResultInd::DiagGetResultDef::kVerifying;
    }
    Log_Info(m_paraRef.log) << "sync update state to --> " << static_cast<UInt32>(m_installStatus) << " " << DiagGetResultInd::str(m_installStatus);

    registerEventCallback(MsgId::kDiagGetResultInd,
                          std::bind(&DiagProvider::diagInstallationProgressandResultObtainingInd, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagUpgradeStart,
                          std::bind(&DiagProvider::diagVersionInstallationRes, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kDiagVerifyCheck,
    //                       std::bind(&DiagProvider::diagSecuritySignatureVerifyRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagGetActiveBootChain,
                          std::bind(&DiagProvider::diagGetActiveBootChainRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagVehicleStatusCheck,
                          std::bind(&DiagProvider::diagGetVehicleStatusRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagSecurityVerify,
                          std::bind(&DiagProvider::diagSecuritySignatureVerifyRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagMd5Check,
                          std::bind(&DiagProvider::diagFileMd5ValidationRes, this, std::placeholders::_1));
}
void DiagProvider::startServer()
{
    // DO NOT do any long-term operations in this startServer() function, please refer to comment of ComponentsManager::start() in componentsmanager.cpp
    m_diagDownloadRequest = std::make_unique<DiagDownloadRequester>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Data_Transfer"), this->shared_from_this());
    if (nullptr != m_diagDownloadRequest) {
        std::ignore = m_diagDownloadRequest->Offer();
        Log_Debug(m_paraRef.log) << "start offer";
    }
    else {
        Log_Error(m_paraRef.log) << "DiagDownloadRequeter init failed";
    }

    auto fingerPrintDataPtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Fingerprint_Data"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(fingerPrintDataPtr));

    auto currentPartitionInfoPtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Current_Partition_Info"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(currentPartitionInfoPtr));

    auto programAttemptsNumPtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Program_Attempts_Num"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(programAttemptsNumPtr));

    auto installResultsPtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Install_Results"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(installResultsPtr));

    auto programSuccessNumPtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Program_Success_Num"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(programSuccessNumPtr));

    auto hashvaluePtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Hash_Value"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(hashvaluePtr));

    auto swVersionPtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_SW_Version"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(swVersionPtr));
    for (auto& diagDownloadDid : m_diagDownloadDidVector) {
        std::ignore = diagDownloadDid->Offer();
    }

    auto programDependencyCheckPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Program_Dependency_Check"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(programDependencyCheckPtr));

    auto securitySignatureVerifyPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Security_Signature_Verify"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(securitySignatureVerifyPtr));

    auto versionInstallationPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Version_Insatllation"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(versionInstallationPtr));
    for (auto& diagDownloadRid : m_diagDownloadRidVector) {
        std::ignore = diagDownloadRid->Offer();
    }
}


UDS_34_RequestingtoDownloadAck DiagProvider::handlerDiagRequestingtoDownload(const Vector<UInt8>& payload)
{
    STUB;
    UDS_34_RequestingtoDownload udsdownloadreq{};
    UDS_34_RequestingtoDownloadAck uDS_34_RequestingtoTransferFileAck{};

    if (udsdownloadreq.deserialzeMsg(payload)) {
        Log_Debug(m_paraRef.log) << toString(udsdownloadreq);
        m_diagHandler = std::make_shared<DiagDownloadHandler>(m_paraRef, this->shared_from_this());
        if (m_diagHandler) {
            uDS_34_RequestingtoTransferFileAck = m_diagHandler->transferReq(udsdownloadreq).get(); /*PRQA S 0469 ++*/
        }
        else {
            Log_Error(m_paraRef.log) << "Handler is null";
        }
    }
    else {
        // nrc13 will be return
        uDS_34_RequestingtoTransferFileAck.setError(UDSMessage::UDSError::UDSNG);
        uDS_34_RequestingtoTransferFileAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
        Log_Error(m_paraRef.log) << "deserialzeMsg failed";
    }    
    
    return uDS_34_RequestingtoTransferFileAck;
}


UDS_38_RequestingtoTransferFileAck DiagProvider::handlerDiagRequestingtoTransferFile(const Vector<UInt8>& payload)
{
    STUB;
    UDS_38_RequestingtoTransferFile udstransfile{};
    UDS_38_RequestingtoTransferFileAck uDS_38_RequestingtoTransferFileAck{};
    Bool bWorkModeInvalid{false};

    if (udstransfile.deserialzeMsg(payload)) {
        Log_Debug(m_paraRef.log) << toString(udstransfile);
        
        switch (static_cast<WorkMode>(udstransfile.workmode)) {
        case WorkMode::AddFile: {
            m_diagHandler = std::make_shared<DiagDownloadHandler>(m_paraRef, this->shared_from_this());
            bWorkModeInvalid = true;
            break;
        }
        case WorkMode::ReplaceFile: {
            m_diagHandler = std::make_shared<DiagDownloadHandler>(m_paraRef, this->shared_from_this());
            bWorkModeInvalid = true;
            break;
        }
        case WorkMode::DeleteFile: {
            m_diagHandler = std::make_shared<DiagDeleteHandler>(m_paraRef, this->shared_from_this());
            bWorkModeInvalid = true;
            break;
        }
        case WorkMode::ReadFile: {
            m_diagHandler = std::make_shared<DiagUploadHandler>(m_paraRef, this->shared_from_this());
            bWorkModeInvalid = true;
            break;
        }
        case WorkMode::ResumeFile: {
            m_diagHandler = std::make_shared<DiagResumeHandler>(m_paraRef, this->shared_from_this());
            bWorkModeInvalid = true;
            break;
        }
        default: {
            // nrc31 will be return, when modeOfOperation is invalid
            Log_Error(m_paraRef.log) << "not support workmode" << static_cast<UInt32>(udstransfile.workmode);
            uDS_38_RequestingtoTransferFileAck.setError(UDSMessage::UDSError::UDSNG);
            uDS_38_RequestingtoTransferFileAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
            break;
        }
        }
    }
    else {
        // nrc13 will be return
        uDS_38_RequestingtoTransferFileAck.setError(UDSMessage::UDSError::UDSNG);
        uDS_38_RequestingtoTransferFileAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
        Log_Error(m_paraRef.log) << "deserialzeMsg failed";
    }

    if (bWorkModeInvalid) {
        const WorkMode wm = static_cast<WorkMode>(udstransfile.workmode);
        const bool dataFormatRequired = (wm == WorkMode::AddFile) || (wm == WorkMode::ReplaceFile) || (wm == WorkMode::ReadFile)
                                        || (wm == WorkMode::ResumeFile);
        if (dataFormatRequired && !isValidUds38DataFormatIdentifier(udstransfile.dataForamt)) {
            Log_Error(m_paraRef.log) << "invalid dataFormatIdentifier for RequestFileTransfer: 0x"
                                     << std::hex << static_cast<UInt32>(udstransfile.dataForamt);
            uDS_38_RequestingtoTransferFileAck.setError(UDSMessage::UDSError::UDSNG);
            uDS_38_RequestingtoTransferFileAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
        }
        else if (m_diagHandler) {
            uDS_38_RequestingtoTransferFileAck = m_diagHandler->transferFile(udstransfile).get(); /*PRQA S 0469 ++*/
        }
        else {
            Log_Error(m_paraRef.log) << "Handler is null";
        }
    }

    return uDS_38_RequestingtoTransferFileAck;
}

void DiagProvider::resetTransferDataCounter()
{
    m_expectedTransferDataSeq = UDS_36CMD_INIT_SEQUENCE_ID;
    m_transferDataTotalResetCounter = 0;
    m_transferDataRetryCounter = 0;
}

UInt8 DiagProvider::getExpectedTransferDataSeq() const
{
    return m_expectedTransferDataSeq;
}

void DiagProvider::incExpectedTransferDataSeq()
{
    if (m_expectedTransferDataSeq < UDS_36CMD_MAX_SEQUENCE_ID) {
        m_expectedTransferDataSeq++;
    }
    else {
        m_expectedTransferDataSeq = 0;
    }
}

UInt8 DiagProvider::getTransferDataRetryCounter() const
{
    return m_transferDataRetryCounter;
}
void DiagProvider::resetTransferDataRetryCounter()
{
    m_transferDataRetryCounter = 0;
}
void DiagProvider::incTransferDataRetryCounter()
{
    m_transferDataRetryCounter++;
}
UInt16 DiagProvider::getTransferDataTotalResetCounter() const
{
    return m_transferDataTotalResetCounter;
}

void DiagProvider::incTransferDataTotalResetCounter()
{
    m_transferDataTotalResetCounter++;
}

// sequence need to be continuous, first cycle: 1-0xff, next reset 0-0xff
Bool DiagProvider::judgeDiagTransmittingDataSequence(UInt8 seq)
{
    Bool ret{false};
    const UInt16 totalResetCounter = getTransferDataTotalResetCounter();
    //Log_Debug(m_paraRef.log) << "receive seq: " << UInt32(seq) << " current seq: " << UInt32(expectedTransferDataSeqId)
    //    << ", total reset counter: " << UInt32(expectedTransferDataSeqId);
    if (totalResetCounter <= UDS_36CMD_MAX_RESET_COUNTERS) {
        const UInt8 expectedTransferDataSeqId = getExpectedTransferDataSeq();
        // judge whether the sequence is continuous
        if (seq == expectedTransferDataSeqId) {
            incExpectedTransferDataSeq();
            resetTransferDataRetryCounter();
            if (seq == UDS_36CMD_MAX_SEQUENCE_ID) {
                incTransferDataTotalResetCounter();
            }
            ret = true;
        }
        else {
            const UInt8 retryCounter = getTransferDataRetryCounter();
            const UInt8 lastSeq = (expectedTransferDataSeqId > 0 ? static_cast<UInt8>(expectedTransferDataSeqId - 1) : UDS_36CMD_MAX_SEQUENCE_ID);
            if (seq == lastSeq && retryCounter < UDS_36CMD_MAX_RETRY_COUNTERS) {
                if (!m_firstFrameDataFlag) {
                    incTransferDataRetryCounter();
                    ret = true;
                }
                else {  // if first frame seqid = 0, return false
                    m_firstFrameDataFlag = false;
                }
            }
            else {
                Log_Error(m_paraRef.log) << "sequence is not continuous! or retry times is equal to " << static_cast<Int32>(UDS_36CMD_MAX_RETRY_COUNTERS);
            }
        }
    }
    else {
        Log_Error(m_paraRef.log) << "reset counter is too large! : " << static_cast<Int32>(totalResetCounter);
    }

    return ret;
}

UDS_36_TransmittingDataAck DiagProvider::handlerDiagTransmittingData(const Vector<UInt8>& payload)
{
    UDS_36_TransmittingData udsTransmittingdata{};
    UDS_36_TransmittingDataAck uDS_36_TransmittingDataAck{};

    if (udsTransmittingdata.deserialzeMsg(payload)) {
        if (judgeDiagTransmittingDataSequence(udsTransmittingdata.blockSequenceCounter)) {
            m_totalReceivedSize += udsTransmittingdata.data.size();
            if (m_totalReceivedSize > 0x1400000) {
                Log_Debug(m_paraRef.log) << "Received 20MB data..";
                m_totalReceivedSize = 0;
            }

            if (m_diagHandler) {
                uDS_36_TransmittingDataAck = m_diagHandler->transferData(udsTransmittingdata).get(); /*PRQA S 0469 ++*/
            }
            else {
                Log_Error(m_paraRef.log) << "Handler is null";
                uDS_36_TransmittingDataAck.setError(UDSMessage::UDSErrorDef::UDSNG);
                uDS_36_TransmittingDataAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
            }
        }
        else {
            Log_Error(m_paraRef.log) << "handlerDiagTransmittingData: data sequence is not correct or reset counter overflow!";
            uDS_36_TransmittingDataAck.setError(UDSMessage::UDSErrorDef::UDSNG);
            uDS_36_TransmittingDataAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kWrongBlockSequenceCounter);
        }
    }
    else {
        Log_Error(m_paraRef.log) << "deserialzeMsg failed";
        uDS_36_TransmittingDataAck.setError(UDSMessage::UDSErrorDef::UDSNG);
        uDS_36_TransmittingDataAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
    }
    return uDS_36_TransmittingDataAck;
}

void DiagProvider::set_expectedUploadCounter(UInt8 counter) 
{
    m_expectedUploadCounter = counter;
}

bool DiagProvider::judgecounter(UInt8 counter) {
    if (counter == m_expectedUploadCounter) {
        m_expectedUploadCounter++;
        return true;
    }
    else if (counter == 0) {
        m_expectedUploadCounter = 1;
        return true;
    }
    else {
        return false;
    }
}

UInt8  DiagProvider::getCRCdContext() {
    return m_crc_file_kd;
}

void  DiagProvider::setCRCdContext(UInt8 crc_file_kd) {
        m_crc_file_kd = crc_file_kd;
        Log_Info(m_paraRef.log) << "[DiagProvider] set m_crc_file_kd " << (int)m_crc_file_kd;
}

void  DiagProvider::resetFileReadContext(UInt8 up_file_kd) {
    if (up_file_kd >= 0 && up_file_kd <= 3) {
        m_fileCtxs[up_file_kd].readOffset = 0;
        m_fileCtxs[up_file_kd].totalReadSize = 0;
    }
}

bool DiagProvider::readFileData(const std::string& filePath, FileReadContext& ctx, UInt64 readLen, Vector<UInt8>& outData) {
    std::ifstream file(filePath, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        Log_Error(m_paraRef.log) << "Failed to open file: " << filePath << std::endl;
        return false;
    }

    UInt64 fileSize = 0;
    try {
        fileSize = std::filesystem::file_size(filePath);
    } catch (const std::filesystem::filesystem_error& e) {
        Log_Error(m_paraRef.log) << "Get file size failed: " << e.what() << std::endl;
        file.close();
        return false;
    }
    if (ctx.readOffset >= fileSize) {
        Log_Info(m_paraRef.log) << "File " << filePath << " read to end (offset: " << ctx.readOffset << ")" << std::endl;
        file.close();
        outData.clear();
        return true;
    }

    UInt64 actualReadLen = std::min(readLen, fileSize - ctx.readOffset);

    file.seekg(ctx.readOffset, std::ios::beg);
    if (!file.good()) {
        Log_Error(m_paraRef.log) << "Seek file " << filePath << " to offset " << ctx.readOffset << " failed" << std::endl;
        file.close();
        return false;
    }

    outData.resize(actualReadLen);
    file.read(reinterpret_cast<char*>(outData.data()), actualReadLen);
    if (file.fail() && !file.eof()) {
        Log_Error(m_paraRef.log) << "Read file " << filePath << " failed (offset: " << ctx.readOffset << ")" << std::endl;
        file.close();
        outData.clear();
        return false;
    }

    ctx.readOffset += actualReadLen;
    ctx.totalReadSize += actualReadLen;

    Log_Info(m_paraRef.log) << "Read file " << filePath << " success: offset=" << ctx.readOffset 
                            << ", readLen=" << actualReadLen << ", totalRead=" << ctx.totalReadSize << std::endl;

    file.close();
    return true;
}

UDS_36_TransmittingDataAck DiagProvider::handlerDiagTransmittingUploadData(const Vector<UInt8>& payload,UInt8 up_file_kd)
{
    UDS_36_TransmittingData udsTransmittingdata{};
    UDS_36_TransmittingDataAck uDS_36_TransmittingDataAck{};

    if (udsTransmittingdata.deserialzeMsg(payload)) {
        if (judgecounter(udsTransmittingdata.blockSequenceCounter))
        {
            
            const UInt64 READ_LEN = 0x5000; // 20KB
            std::string filePath;
            FileReadContext* ctx = nullptr;
            switch (up_file_kd) {
                case 0: {
                    filePath = "/ota/bsw/log/otaclient.log1";
                    ctx = &m_fileCtxs[0];
                    break;
                }
                case 1: {
                    filePath = "/ota/bsw/log/pkg_manager.log1";
                    ctx = &m_fileCtxs[1];
                    break;
                }
                case 2: {
                    filePath = "/ota/bsw/log/vpkg_manager.log1";
                    ctx = &m_fileCtxs[2];
                    break;
                }
                case 3: {
                    filePath = "/ota/bsw/log/rb_dm.log1";
                    ctx = &m_fileCtxs[3];
                    break;
                }
                default: {
                    Log_Error(m_paraRef.log) << "Invalid up_file_kd: " << (int)up_file_kd << std::endl;
                    uDS_36_TransmittingDataAck.setError(UDSMessage::UDSErrorDef::UDSNG);
                    uDS_36_TransmittingDataAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
                    return uDS_36_TransmittingDataAck;
                }
            }
            Vector<UInt8> readData;
            if (!readFileData(filePath, *ctx, READ_LEN, readData)) {
                Log_Error(m_paraRef.log) << "Read file " << filePath << " failed" << std::endl;
                uDS_36_TransmittingDataAck.setError(UDSMessage::UDSErrorDef::UDSNG);
                uDS_36_TransmittingDataAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kGeneralReject);
                return uDS_36_TransmittingDataAck;
            }
            uDS_36_TransmittingDataAck.transferResponseParameterRecord = std::move(readData);
            uDS_36_TransmittingDataAck.blockSequenceCounter = udsTransmittingdata.blockSequenceCounter;
            // Log_Info(m_paraRef.log) << "Handler 0x36 request success: blockCounter=" << (int)udsTransmittingdata.blockSequenceCounter
                        // << ", file=" << filePath << ", dataLen=" << uDS_36_TransmittingDataAck.transferResponseParameterRecord.size() << std::endl;
        }
        else {
            Log_Error(m_paraRef.log) << "handlerDiagTransmittingData: upload data sequence is not correct or reset counter overflow!"<<(int)udsTransmittingdata.blockSequenceCounter;
            uDS_36_TransmittingDataAck.setError(UDSMessage::UDSErrorDef::UDSNG);
            uDS_36_TransmittingDataAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kWrongBlockSequenceCounter);
        }
    }
    else {
        Log_Error(m_paraRef.log) << "deserialzeMsg failed";
        uDS_36_TransmittingDataAck.setError(UDSMessage::UDSErrorDef::UDSNG);
        uDS_36_TransmittingDataAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
    }
    return uDS_36_TransmittingDataAck;
}

UDS_37_RequestingtoExitDownloadingModeAck DiagProvider::handlerDiagRequestingtoExitDownloadingMode(UInt64 size) const
{
    STUB;
    UDS_37_RequestingtoExitDownloadingModeAck uds37RequestingtoExitDownloadingModeAck{};
    if (m_diagHandler) {
        uds37RequestingtoExitDownloadingModeAck = m_diagHandler->transferExit(size).get(); /*PRQA S 0469 ++*/
    }
    else {
        Log_Error(m_paraRef.log) << "Handler is null";
        uds37RequestingtoExitDownloadingModeAck.setError(UDSMessage::UDSErrorDef::UDSNG);
        uds37RequestingtoExitDownloadingModeAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
    }
    return uds37RequestingtoExitDownloadingModeAck;
}

Future<RID_FF01_ProgramDepedenceCheckStartAck> DiagProvider::diagProgramDepedenceCheck(const Vector<UInt8>& payload)
{
    RID_FF01_ProgramDepedenceCheckStart ridFf01ProgramDepedenceCheckStart{};
    std::ignore = ridFf01ProgramDepedenceCheckStart.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "DiagVehicleStatusCheck";

    Promise<RID_FF01_ProgramDepedenceCheckStartAck> p;
    Future<RID_FF01_ProgramDepedenceCheckStartAck> f = p.get_future();

    auto msgPtr = std::make_unique<DiagGetVehicleStatusReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));

    f.wait();
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagGetVehicleStatusRes(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagGetVehicleStatusRes* const diagGetVehicleStatusRes = dynamic_cast<DiagGetVehicleStatusRes*>(&msg);
        if (diagGetVehicleStatusRes != nullptr) {
            RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType type{RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::Successful};

            if (false == diagGetVehicleStatusRes->getVehicleStatus()) 
            {
                type = RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::VehicleStatusFail;
            }
            else if (3000 <= OtaPersistence::getProgrammingDependencyCheckCounter(m_paraRef.persistence, 0x00))
            {
                type = RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::ProgramCounterFail; 
            }
            else 
            {    
                type = RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::Successful;
            }

            const RID_FF01_ProgramDepedenceCheckStartAck ff01ProgramDepedenceCheckStartAck{type};
            auto pr = safeMapAt(msg.getSeqId());
            auto* p = &ara::core::get<ara::core::Promise<RID_FF01_ProgramDepedenceCheckStartAck, ara::core::ErrorCode>>(pr);  
            if (nullptr != p) {
                p->set_value(ff01ProgramDepedenceCheckStartAck);
                safeMapErase(msg.getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "This error will block the Response";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagGetVehicleStatusRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }
}


Future<RID_DD03_VersionInstallationStartAck> DiagProvider::diagVersionInstallation(const Vector<UInt8>& payload)
{
    RID_DD03_VersionInstallationStart ridDd03VersionInstallationStart{};
    std::ignore = ridDd03VersionInstallationStart.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diagVersionInstallation";

    Promise<RID_DD03_VersionInstallationStartAck> p;
    Future<RID_DD03_VersionInstallationStartAck> f = p.get_future();

    //auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SW_PACKAGE_PATH);
    // disable reboot, because rebooted called by install progress.
    auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SW_PACKAGE_PATH);
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagVersionInstallationRes(const Message& msg)
{
    STUB;
    // initialize status and progress of installing
    m_installStatus = DiagGetResultInd::DiagGetResultDef::kInstalling;
    m_installProgress = 0;
    const RID_DD03_VersionInstallationStartAck ridDd03VersionInstallationStartAck{RID_DD03_VersionInstallationStartAck::IndicatesType::Successful};
    // if (!msg.isError()) {
    //     DiagUpgradeStartRes& diagUpgradeStartRes = static_cast<DiagUpgradeStartRes&>(msg);
    //     std::ignore = diagUpgradeStartRes;
    // }
    // else {
    // }
    auto pr = safeMapAt(msg.getSeqId());
    //Promise<RID_DD03_VersionInstallationStartAck>* const p = pr.get<Promise<RID_DD03_VersionInstallationStartAck>>();
    auto* p = &ara::core::get<ara::core::Promise<RID_DD03_VersionInstallationStartAck, ara::core::ErrorCode>>(pr);  

    if (nullptr != p) {
        p->set_value(ridDd03VersionInstallationStartAck);
        safeMapErase(msg.getSeqId());
        //in the res handling function trigger the ECU enter update mode
        m_event.sendEvent(EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
        Log_Info(m_paraRef.log) << "$DD03 send StmEnterUpdateModeReq to FM";
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

Future<DID_F0F2_InstallProgressObtainingReadAck> DiagProvider::diagInstallationProgressandResultObtaining()
{
    // 100 would case vflash/tester stop, should report kInstallSucceed and 100 at the same time
    // if (m_installStatus != DiagGetResultInd::DiagGetResultDef::kInstallSucceed && m_installProgress == 100) {
    //     m_installProgress = 99;
    // }

    if (m_lastInstallProgress != static_cast<UInt32>(m_installProgress)) {
        Log_Debug(m_paraRef.log) << "diagInstallationProgressandResultObtaining "
                                 << static_cast<UInt32>(m_installProgress) << "% "
                                 << DiagGetResultInd::str(m_installStatus);
        m_lastInstallProgress = static_cast<UInt32>(m_installProgress);
    }

    Promise<DID_F0F2_InstallProgressObtainingReadAck> p;
    Future<DID_F0F2_InstallProgressObtainingReadAck> f = p.get_future();

    DID_F0F2_InstallProgressObtainingReadAck didF0F2InstallProgressObtainingReadAck{};
    didF0F2InstallProgressObtainingReadAck.installProgress = m_installProgress;

    //switch (m_installStatus)
    //{
    //    case DiagGetResultInd::DiagGetResultDef::kInstallFailed:  // 0x04
    //        m_installStatus = DiagGetResultInd::DiagGetResultDef::kOtherFailures;
    //        break;
    //    case DiagGetResultInd::DiagGetResultDef::kVerifyFailed:   // 0x05
    //        m_installStatus = DiagGetResultInd::DiagGetResultDef::kOtherFailures;
    //        break;
    //    case DiagGetResultInd::DiagGetResultDef::kVerifying:      // 0x03
    //        m_installStatus = DiagGetResultInd::DiagGetResultDef::kInstalling;
    //        break;
    //    case DiagGetResultInd::DiagGetResultDef::kInvalid:        // 0xFF
    //        m_installStatus = DiagGetResultInd::DiagGetResultDef::kVerifying;
    //        break;
    //    default:
    //        break;
    //}
    UInt8 mappedStatus = 0x03;  // 0x03 = No Flash Req (default)
    switch (m_installStatus) {
        case DiagGetResultInd::DiagGetResultDef::kInstallSucceed:
        case DiagGetResultInd::DiagGetResultDef::kUpdateSucceed:
        case DiagGetResultInd::DiagGetResultDef::kPartitionSyncSucceed:
        case DiagGetResultInd::DiagGetResultDef::kRevertSucceed: {
            mappedStatus = 0x00;  // Installation Success
            break;
        }
        case DiagGetResultInd::DiagGetResultDef::kInstallFailed:
        case DiagGetResultInd::DiagGetResultDef::kVerifyFailed:
        case DiagGetResultInd::DiagGetResultDef::kPartitionSyncFailed:
        case DiagGetResultInd::DiagGetResultDef::kRevertFailed:
        case DiagGetResultInd::DiagGetResultDef::kOtherFailures: {
            mappedStatus = 0x01;  // Installation Failed
            break;
        }
        case DiagGetResultInd::DiagGetResultDef::kInstalling:
        case DiagGetResultInd::DiagGetResultDef::kVerifying:
        case DiagGetResultInd::DiagGetResultDef::kPartitionSyncing:
        case DiagGetResultInd::DiagGetResultDef::kReverting: {
            mappedStatus = 0x02;  // Flashing Data
            break;
        }
        case DiagGetResultInd::DiagGetResultDef::kInvalid:
        default: {
            mappedStatus = 0x03;  // No Flash Req
            break;
        }
    }

    didF0F2InstallProgressObtainingReadAck.installStatus = mappedStatus;
    p.set_value(didF0F2InstallProgressObtainingReadAck);

    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagInstallationProgressandResultObtainingInd(Message& msg)
{
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagGetResultInd* const diagGetResultInd = dynamic_cast<DiagGetResultInd*>(&msg);
        if (diagGetResultInd != nullptr) {
            m_installProgress = diagGetResultInd->installProgress();
            m_installStatus = diagGetResultInd->installStatus();
            Log_Trace(m_paraRef.log) << "Progress:" << std::hex << static_cast<UInt32>(m_installProgress);
            Log_Trace(m_paraRef.log) << "Status:" << DiagGetResultInd::str(m_installStatus);

            // Write mapped progress to shared file for diag_app to read (tmpfs, <0.1ms)
            UInt8 mappedSts = 0x03;
            switch (m_installStatus) {
                case DiagGetResultInd::DiagGetResultDef::kInstallSucceed:
                case DiagGetResultInd::DiagGetResultDef::kUpdateSucceed:
                case DiagGetResultInd::DiagGetResultDef::kPartitionSyncSucceed:
                case DiagGetResultInd::DiagGetResultDef::kRevertSucceed: {
                    mappedSts = 0x00;
                    break;
                }
                case DiagGetResultInd::DiagGetResultDef::kInstallFailed:
                case DiagGetResultInd::DiagGetResultDef::kVerifyFailed:
                case DiagGetResultInd::DiagGetResultDef::kPartitionSyncFailed:
                case DiagGetResultInd::DiagGetResultDef::kRevertFailed:
                case DiagGetResultInd::DiagGetResultDef::kOtherFailures: {
                    mappedSts = 0x01;
                    break;
                }
                case DiagGetResultInd::DiagGetResultDef::kInstalling:
                case DiagGetResultInd::DiagGetResultDef::kVerifying:
                case DiagGetResultInd::DiagGetResultDef::kPartitionSyncing:
                case DiagGetResultInd::DiagGetResultDef::kReverting: {
                    mappedSts = 0x02;
                    break;
                }
                default: {
                    mappedSts = 0x03;
                    break;
                }
            }
            std::ofstream pf("/tmp/ota_bsw_install_progress", std::ios::trunc);
            if (pf.is_open()) {
                const auto now = std::chrono::system_clock::now();
                const auto epoch = std::chrono::duration_cast<std::chrono::seconds>(
                    now.time_since_epoch()).count();
                pf << static_cast<int>(mappedSts) << "\n"
                   << static_cast<int>(m_installProgress) << "\n"
                   << epoch << "\n";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagGetResultInd msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<RID_DD02_SecuritySignatureVerifyStartAck> DiagProvider::diagSecuritySignatureVerify(const Vector<UInt8>& payload)
{
    // RID_DD02_SecuritySignatureVerifyStart ridDd02SecuritySignatureVerifyStart{};
    // std::ignore = ridDd02SecuritySignatureVerifyStart.deserialzeMsg(payload);
    std::ignore = payload; //Adapt PF achievement diagSecurityVerify
    Log_Debug(m_paraRef.log) << "diagSecuritySignatureVerify";

    Promise<RID_DD02_SecuritySignatureVerifyStartAck> p;
    Future<RID_DD02_SecuritySignatureVerifyStartAck> f = p.get_future();

    //Vector<UInt8> securitySignatureValue{ridDd02SecuritySignatureVerifyStart.securitySignatureValue.begin(), ridDd02SecuritySignatureVerifyStart.securitySignatureValue.end()};
    //auto msgPtr = std::make_unique<DiagVerifyReq>(securitySignatureValue);
    auto msgPtr = std::make_unique<DiagSecurityVerifyReq>(); //Adapt PF achievement diagSecurityVerify

    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventSecRequester, std::move(msgPtr));
    f.wait();

    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagSecuritySignatureVerifyRes(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        const DiagSecurityVerifyRes* const diagSecurityVerifyRes = dynamic_cast<DiagSecurityVerifyRes*>(&msg);
        if (diagSecurityVerifyRes != nullptr) {
            RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType type{
                RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::Successful};
 
            if (diagSecurityVerifyRes->getSecurityVerifyResult() != 
                DiagSecurityVerifyRes::SecurityVerifyResult::E_SUCCESS) {
                type = RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::OEMSignatureFails;
            }
 
            const RID_DD02_SecuritySignatureVerifyStartAck dd02SecuritySignatureVerifyStartAck{type};
            auto pr = safeMapAt(msg.getSeqId());
            //Promise<RID_DD02_SecuritySignatureVerifyStartAck>* const p = pr.get<Promise<RID_DD02_SecuritySignatureVerifyStartAck>>();
            auto* const p = &ara::core::get<ara::core::Promise<RID_DD02_SecuritySignatureVerifyStartAck, ara::core::ErrorCode>>(pr);  
            if (nullptr != p) {
                p->set_value(dd02SecuritySignatureVerifyStartAck);
                safeMapErase(msg.getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "This error will block the Response";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagSecurityVerifyRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }
}  // namespace otaclient

Future<RID_0211_CRCCheckAck> DiagProvider::diagFileMd5Validation(const Vector<UInt8>& payload,const std::string& filePath)
{
    RID_0211_CRCCheckStart ridFF11FileMD5ValidationStart{};
    std::ignore = ridFF11FileMD5ValidationStart.deserialzeMsg(payload);
    m_fileMD5ValueDiagReq = Vector<UInt8>(ridFF11FileMD5ValidationStart.fileMD5Value.begin(), ridFF11FileMD5ValidationStart.fileMD5Value.end());

    Log_Debug(m_paraRef.log) << "diagFileMd5Validation";

    Promise<RID_0211_CRCCheckAck> p;
    Future<RID_0211_CRCCheckAck> f = p.get_future();

    auto msgPtr = std::make_unique<DiagMd5Req>(filePath);
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventSecRequester, std::move(msgPtr));
    f.wait();
    return f;
}

void DiagProvider::diagFileMd5ValidationRes(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        const DiagMd5Res* const diagMd5Res = dynamic_cast<DiagMd5Res*>(&msg);
        if (diagMd5Res != nullptr) {
            RID_0211_CRCCheckAck fileMD5ValidationAck{};
            auto md5Result = diagMd5Res->getMd5Result();

            if (md5Result.empty()) {
                fileMD5ValidationAck.m_indicates = RID_0211_CRCCheckAck::IndicatesType::Failure;
            } else {
                const Vector<UInt8> m_md5Value(md5Result.begin(), md5Result.end());

                String sendMd5Data = bytesToHex(m_md5Value);
                Log_Info(m_paraRef.log) << "[Diagprovider] diagFileMd5ValidationRes md5 is: " << sendMd5Data;

                if (m_md5Value == m_fileMD5ValueDiagReq) {
                    fileMD5ValidationAck.m_indicates = RID_0211_CRCCheckAck::IndicatesType::Successful;
                } else {
                    fileMD5ValidationAck.m_indicates = RID_0211_CRCCheckAck::IndicatesType::Failure;
                }
            }

            auto pr = safeMapAt(msg.getSeqId());
            ara::core::Promise<RID_0211_CRCCheckAck, ara::core::ErrorCode>* const p = &ara::core::get<ara::core::Promise<RID_0211_CRCCheckAck, ara::core::ErrorCode>>(pr);
            if (nullptr != p) {
                p->set_value(fileMD5ValidationAck);
                safeMapErase(msg.getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "This error will block the Response";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagMd5Res msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<SecurityVerifyStartAck> DiagProvider::diagSecurityVerify()
{
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    Log_Debug(m_paraRef.log) << "diagSecurityVerify";

    Promise<SecurityVerifyStartAck> p;
    Future<SecurityVerifyStartAck> f = p.get_future();
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

    auto msgPtr = std::make_unique<DiagSecurityVerifyReq>();

    const SeqId id = m_event.setMsgId(*msgPtr.get());
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventSecRequester, std::move(msgPtr));
    f.wait();

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagSecurityVerifyRes(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagSecurityVerifyRes* const diagSecurityVerifyRes = dynamic_cast<DiagSecurityVerifyRes*>(&msg);
        if (diagSecurityVerifyRes != nullptr) {
            SecurityVerifyStartAck::IndicatesType type{SecurityVerifyStartAck::IndicatesType::Successful};
            DiagSecurityVerifyRes::SecurityVerifyResult result = diagSecurityVerifyRes->getSecurityVerifyResult();
            type = static_cast<SecurityVerifyStartAck::IndicatesType>(result);

            const SecurityVerifyStartAck securityVerifyStartAck{type};
            auto pr = safeMapAt(msg.getSeqId());
            //Promise<SecurityVerifyStartAck>* const p = pr.get<Promise<SecurityVerifyStartAck>>();
            auto* p = &ara::core::get<ara::core::Promise<SecurityVerifyStartAck, ara::core::ErrorCode>>(pr);  
            if (nullptr != p) {
                p->set_value(securityVerifyStartAck);
                safeMapErase(msg.getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "This error will block the Response";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagSecVerifyRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }
}  // namespace otaclient

Future<DiagGetActiveBootChainOutput> DiagProvider::diagGetActiveBootChainReq()
{
    STUB;
    Promise<DiagGetActiveBootChainOutput> p;
    Future<DiagGetActiveBootChainOutput> f = p.get_future();
    std::unique_ptr<DiagGetActiveBootChainReq> msgPtr = std::make_unique<DiagGetActiveBootChainReq>();

    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventBootChainProvider, std::move(msgPtr));

    if (result_type::timeout == f.wait_for(std::chrono::seconds(5))) {
        const DiagGetActiveBootChainOutput out{};
        auto pr = safeMapAt(id);
        //Promise<DiagGetActiveBootChainOutput>* const outputPtr = pr.get<Promise<DiagGetActiveBootChainOutput>>();
        auto* outputPtr = &ara::core::get<ara::core::Promise<DiagGetActiveBootChainOutput, ara::core::ErrorCode>>(pr);  
        if (nullptr != outputPtr) {
            /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
            outputPtr->set_value(out);
            safeMapErase(id);
        }
        else {
            Log_Error(m_paraRef.log) << "This error will block the Response";
        }
        Log_Warn(m_paraRef.log) << "Timeout";
    }

    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagGetActiveBootChainRes(Message& msg)
{
    STUB;
    DiagGetActiveBootChainOutput out{};

    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagGetActiveBootChainRes* const rmsg = dynamic_cast<DiagGetActiveBootChainRes*>(&msg);
        if (rmsg != nullptr) {
            out.bootchain = rmsg->getActiveBootChain();
            Log_Info(m_paraRef.log) << "get active bootchain: " << out.bootchain;
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagGetActiveBootChainRes msg";
        }
    }
    else {
        Log_Warn(m_paraRef.log) << "diagGetActiveBootChainRes received msg error!";
    }

    auto pr = safeMapAt(msg.getSeqId());
    //Promise<DiagGetActiveBootChainOutput>* const p = pr.get<Promise<DiagGetActiveBootChainOutput>>();
    auto* p = &ara::core::get<ara::core::Promise<DiagGetActiveBootChainOutput, ara::core::ErrorCode>>(pr);  
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DiagProvider::safeMapEmplace(SeqId seqId, DiagProvider::DoPromiseType&& pr)
{
    Log_Trace(m_paraRef.log) << "safeMapEmplace:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_promiseMap.emplace(seqId, std::move(pr));
}
DiagProvider::DoPromiseType&& DiagProvider::safeMapAt(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapAt:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}
void DiagProvider::safeMapErase(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapErase:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    std::ignore = m_promiseMap.erase(seqId);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
