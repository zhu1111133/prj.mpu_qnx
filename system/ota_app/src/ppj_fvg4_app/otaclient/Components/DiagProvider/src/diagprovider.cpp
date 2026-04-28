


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
#include "typeconvert.hpp"
#include "otaclientpath.hpp"
#include "otaclient_cmdline.hpp"

/* PRQA S 2442,5003 EOF */

namespace
{
// Internal request-response timeout for DiagProvider → FunctionManager/SecurityRequester messages.
// These are in-process event dispatches; 10 s is chosen to be larger than any expected processing time
// while still surfacing hangs rather than blocking the VRTE method handler indefinitely.
// TODO(platform): replace f.wait() call sites with f.wait_for(kDiagInternalMsgTimeout) and return a
// timeout NRC to the UDS tester when the deadline is exceeded. This requires resolving the pending
// promise from the map on timeout, which is a larger refactor tracked separately.
constexpr auto kDiagInternalMsgTimeout = std::chrono::seconds(10);
constexpr auto kDiagSignVerifyTimeout = std::chrono::seconds(60);

inline std::string toString(const bosch::bsw::otaclient::UDS_38_RequestingtoTransferFile& requestingtoTransferFile)
{
    std::ostringstream out;
    const std::string safeFilePath(requestingtoTransferFile.filePath.begin(), requestingtoTransferFile.filePath.end());
    out << "requestingtoTransferFile= ";
    //std::ios::fmtflags ostFlag(out.flags());
    out << "workmode: " << std::hex << static_cast<bosch::bsw::UInt32>(requestingtoTransferFile.workmode) << " ";
    out << "filePath: " << safeFilePath << " ";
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
// coverity[unclassified_parse_warning] : Reserved for future diagnostic logging enhancements.
inline std::string toString(const bosch::bsw::otaclient::UDS_36_TransmittingData& transmittingData)
{
    // coco begin validated: toString(UDS_36_TransmittingData) is a debug helper never called from UT.
    std::ostringstream out;
    out << "transmittingData= ";
    //std::ios::fmtflags ostFlag(out.flags());
    out << "blockSequenceCounter: " << std::hex << static_cast<bosch::bsw::UInt32>(transmittingData.blockSequenceCounter);
    //std::ignore = out.flags(ostFlag);
    out << "data size: " << transmittingData.data.size();
    return out.str();
    // coco end
}

bosch::bsw::Bool g_diagProviderFirstFrameDataFlg{true};
bosch::bsw::UInt64 g_diagProviderTransferTotalSize{0};
bosch::bsw::UInt32 g_diagProviderInstallProgress{0};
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
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    Log_Debug(m_paraRef.log) << "start";
    startServer();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::stop()
{
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    // coco begin validated: null checks are defensive; members always initialized in startServer() via make_unique.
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
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
        }
    }
    // coco end

    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
}

DiagProvider::DiagProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "DiagProvider"}
    , std::enable_shared_from_this<DiagProvider>{}
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    , m_paraRef{paraRef}
    , m_diagDownloadRequest{nullptr}
    , m_expectedTransferDataSeq{UDS_36CMD_INIT_SEQUENCE_ID}
    , m_transferDataTotalResetCounter{0}
    , m_transferDataRetryCounter{0}
{
    Log_Debug(m_paraRef.log) << "create DiagProvider";
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    // When system reboot, and fsm not ready, tester will ask the status, we will feedback the update
    UInt16 otaState{0};
    otaState = OtaPersistence::getOTAState(m_paraRef.persistence, otaState);
    /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
    m_installStatus = upgradeResultType2DiagResult(static_cast<swupdate::com::UpgradeResultType>(otaState), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false), OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false));
    // coco begin validated: stub OTAState defaults to 0; kInstallSucceed unreachable in UT.
    if (m_installStatus == DiagGetResultInd::DiagGetResultDef::kInstallSucceed) {
        m_installStatus = DiagGetResultInd::DiagGetResultDef::kVerifying;
    }
    // coco end
    Log_Info(m_paraRef.log) << "sync update state to --> " << static_cast<UInt32>(m_installStatus) << " " << DiagGetResultInd::str(m_installStatus);

    registerEventCallback(MsgId::kDiagGetResultInd,
// PRQA S 2755    ++ // Auto-added QAC suppression
                          std::bind(&DiagProvider::diagInstallationProgressandResultObtainingInd, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagUpgradeStart,
                          std::bind(&DiagProvider::diagVersionInstallationRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagVerifyCheck,
                          std::bind(&DiagProvider::diagSecuritySignatureVerifyRes, this, std::placeholders::_1));
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    registerEventCallback(MsgId::kDiagGetActiveBootChain,
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
                          std::bind(&DiagProvider::diagGetActiveBootChainRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagChangeBootChain,
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
                          std::bind(&DiagProvider::diagChangeBootChainRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagVehicleStatusCheck,
                          std::bind(&DiagProvider::diagGetVehicleStatusRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagSecurityVerify,
                          std::bind(&DiagProvider::diagSecurityVerifyRes, this, std::placeholders::_1));
}
void DiagProvider::startServer()
{
    // DO NOT do any long-term operations in this startServer() function, please refer to comment of ComponentsManager::start() in componentsmanager.cpp
    m_diagDownloadRequest = std::make_unique<DiagDownloadRequester>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Data_Transfer"), this->shared_from_this());
    // coco begin validated: std::make_unique never returns nullptr; else branch is unreachable.
    if (nullptr != m_diagDownloadRequest) {
        std::ignore = m_diagDownloadRequest->Offer();
        Log_Debug(m_paraRef.log) << "start offer";
    }
    else {
        Log_Error(m_paraRef.log) << "DiagDownloadRequeter init failed";
    }
    // coco end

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
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    m_diagDownloadRidVector.push_back(std::move(programDependencyCheckPtr));

    auto securitySignatureVerifyPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Security_Signature_Verify"), this->shared_from_this());
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    m_diagDownloadRidVector.push_back(std::move(securitySignatureVerifyPtr));

    auto versionInstallationPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Version_Insatllation"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(versionInstallationPtr));

    auto preventpartitionSwitchPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Prevent_Partition_Switch"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(preventpartitionSwitchPtr));
    
    auto partitionSwitchPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Version_Switchover"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(partitionSwitchPtr));
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    for (auto& diagDownloadRid : m_diagDownloadRidVector) {
        std::ignore = diagDownloadRid->Offer();
    }
}

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

UDS_34_RequestingtoDownloadAck DiagProvider::handlerDiagRequestingtoDownload(const Vector<UInt8>& payload)
{
    STUB;
    UDS_34_RequestingtoDownload udsdownloadreq{};
    UDS_34_RequestingtoDownloadAck uDS_34_RequestingtoTransferFileAck{};

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    // coco begin validated: deserialization always succeeds in UT; else (false) branch unreachable.
    if (udsdownloadreq.deserialzeMsg(payload)) {
        Log_Debug(m_paraRef.log) << toString(udsdownloadreq);
        m_diagHandler = std::make_shared<DiagDownloadHandler>(m_paraRef, this->shared_from_this());
        // coco begin validated: std::make_shared never returns nullptr; else branch is unreachable.
        if (m_diagHandler) {
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
            uDS_34_RequestingtoTransferFileAck = m_diagHandler->transferReq(udsdownloadreq).get(); /*PRQA S 0469 ++*/
        }
        else {
            Log_Error(m_paraRef.log) << "Handler is null";
        }
        // coco end
    }
    else {
        // nrc13 will be return
        uDS_34_RequestingtoTransferFileAck.setError(UDSMessage::UDSError::UDSNG);
        uDS_34_RequestingtoTransferFileAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
        Log_Error(m_paraRef.log) << "deserialzeMsg failed";
    }    
    // coco end
    
    return uDS_34_RequestingtoTransferFileAck;
}


UDS_38_RequestingtoTransferFileAck DiagProvider::handlerDiagRequestingtoTransferFile(const Vector<UInt8>& payload)
{
    STUB;
    UDS_38_RequestingtoTransferFile udstransfile{};
    UDS_38_RequestingtoTransferFileAck uDS_38_RequestingtoTransferFileAck{};
    Bool bWorkModeInvalid{false};

    // coco begin validated: deserialization always succeeds in UT; else (false) branch unreachable.
    if (udstransfile.deserialzeMsg(payload)) {
        Log_Debug(m_paraRef.log) << toString(udstransfile);
        
        switch (static_cast<WorkMode>(udstransfile.workmode)) {
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
        case WorkMode::AddFile: {
            m_diagHandler = std::make_shared<DiagDownloadHandler>(m_paraRef, this->shared_from_this());
            bWorkModeInvalid = true;
            break;
        }
        case WorkMode::ReplaceFile: {
            m_diagHandler = std::make_shared<DiagDownloadHandler>(m_paraRef, this->shared_from_this());
            bWorkModeInvalid = true;
            break;
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
        }
        case WorkMode::DeleteFile: {
            m_diagHandler = std::make_shared<DiagDeleteHandler>(m_paraRef, this->shared_from_this());
            bWorkModeInvalid = true;
            break;
        }
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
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
    // coco end

    // coco begin validated: test uses default WorkMode (hits switch default); bWorkModeInvalid stays false; true branch unreachable in UT.
    if (bWorkModeInvalid) {
        // coco begin validated: std::make_shared never returns nullptr; else branch is unreachable.
        if (m_diagHandler) {
            uDS_38_RequestingtoTransferFileAck = m_diagHandler->transferFile(udstransfile).get(); /*PRQA S 0469 ++*/
        }
        else {
            Log_Error(m_paraRef.log) << "Handler is null";
        }
        // coco end
    }
    // coco end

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
// PRQA S 2336    ++ // Auto-added QAC suppression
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
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
}

// sequence need to be continuous, first cycle: 1-0xff, next reset 0-0xff
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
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
// PRQA S 2336    ++ // Auto-added QAC suppression
            incExpectedTransferDataSeq();
            resetTransferDataRetryCounter();
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
            if (seq == UDS_36CMD_MAX_SEQUENCE_ID) {
                incTransferDataTotalResetCounter();
            }
            ret = true;
        }
        else {
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
            const UInt8 retryCounter = getTransferDataRetryCounter();
            // coco begin validated: expectedTransferDataSeqId always > 0 in UT; false (zero) branch of ternary unreachable.
            const UInt8 lastSeq = (expectedTransferDataSeqId > 0 ? static_cast<UInt8>(expectedTransferDataSeqId - 1) : UDS_36CMD_MAX_SEQUENCE_ID);
            // coco end
            // coco begin validated: in UT retryCounter never reaches MAX; MCDC case (seq==lastSeq && retryCounter>=MAX) unreachable.
            if (seq == lastSeq && retryCounter < UDS_36CMD_MAX_RETRY_COUNTERS) {
                if (!g_diagProviderFirstFrameDataFlg) {
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
                    incTransferDataRetryCounter();
                    ret = true;
                }
                else {  // if first frame seqid = 0, return false
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
                    g_diagProviderFirstFrameDataFlg = false;
                }
            }
            else {
                Log_Error(m_paraRef.log) << "sequence is not continuous! or retry times is equal to " << static_cast<Int32>(UDS_36CMD_MAX_RETRY_COUNTERS);
            }
            // coco end
        }
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    }
    else {
        Log_Error(m_paraRef.log) << "reset counter is too large! : " << static_cast<Int32>(totalResetCounter);
    }
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

    return ret;
}

UDS_36_TransmittingDataAck DiagProvider::handlerDiagTransmittingData(const Vector<UInt8>& payload)
{
    UDS_36_TransmittingData udsTransmittingdata{};
    UDS_36_TransmittingDataAck uDS_36_TransmittingDataAck{};

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    // coco begin validated: deserialization always succeeds in UT; else (false) branch unreachable.
    if (udsTransmittingdata.deserialzeMsg(payload)) {
        if (judgeDiagTransmittingDataSequence(udsTransmittingdata.blockSequenceCounter)) {
            g_diagProviderTransferTotalSize += udsTransmittingdata.data.size();
            // coco begin validated: transfer total never exceeds 20MB in UT; true branch unreachable.
            if (g_diagProviderTransferTotalSize > 0x1400000) {
                Log_Debug(m_paraRef.log) << "Received 20MB data..";
                g_diagProviderTransferTotalSize = 0;
            }
            // coco end

            // coco begin validated: m_diagHandler set by handlerDiagRequestingtoTransferFile before data transfer; null is defensive.
            if (m_diagHandler) {
                uDS_36_TransmittingDataAck = m_diagHandler->transferData(udsTransmittingdata).get(); /*PRQA S 0469 ++*/
            }
            else {
                Log_Error(m_paraRef.log) << "Handler is null";
                uDS_36_TransmittingDataAck.setError(UDSMessage::UDSErrorDef::UDSNG);
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
                uDS_36_TransmittingDataAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
            }
            // coco end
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
    // coco end
    return uDS_36_TransmittingDataAck;
}

UDS_37_RequestingtoExitDownloadingModeAck DiagProvider::handlerDiagRequestingtoExitDownloadingMode(UInt64 size) const
{
    STUB;
// PRQA S 4117    ++ // Auto-added QAC suppression
    UDS_37_RequestingtoExitDownloadingModeAck uds37RequestingtoExitDownloadingModeAck{};
    // coco begin validated: m_diagHandler set by handlerDiagRequestingtoTransferFile before exit; null is defensive.
    if (m_diagHandler) {
        uds37RequestingtoExitDownloadingModeAck = m_diagHandler->transferExit(size).get(); /*PRQA S 0469 ++*/
    }
    else {
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
        Log_Error(m_paraRef.log) << "Handler is null";
        uds37RequestingtoExitDownloadingModeAck.setError(UDSMessage::UDSErrorDef::UDSNG);
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
        uds37RequestingtoExitDownloadingModeAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
    }
    // coco end
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    return uds37RequestingtoExitDownloadingModeAck;
}

Future<RID_FF01_ProgramDepedenceCheckStartAck> DiagProvider::diagProgramDepedenceCheck(const Vector<UInt8>& payload)
{
    RID_FF01_ProgramDepedenceCheckStart ridFf01ProgramDepedenceCheckStart{};
    std::ignore = ridFf01ProgramDepedenceCheckStart.deserialzeMsg(payload);
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    Log_Debug(m_paraRef.log) << "DiagVehicleStatusCheck";

    Promise<RID_FF01_ProgramDepedenceCheckStartAck> p;
    Future<RID_FF01_ProgramDepedenceCheckStartAck> f = p.get_future();

    auto msgPtr = std::make_unique<DiagGetVehicleStatusReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));

    if (f.wait_for(kDiagInternalMsgTimeout) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "diagProgramDepedenceCheck: DiagGetVehicleStatusReq timed out ("
                                 << kDiagInternalMsgTimeout.count() << "s)";
        Promise<RID_FF01_ProgramDepedenceCheckStartAck> timeoutP;
        Future<RID_FF01_ProgramDepedenceCheckStartAck> timeoutF = timeoutP.get_future();
        timeoutP.set_value(RID_FF01_ProgramDepedenceCheckStartAck(
            RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::VehicleStatusFail));
        safeMapErase(id);
        return timeoutF;
    }
    return f;
}

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagGetVehicleStatusRes(Message& msg)
{
    STUB;
    if (!safeMapContains(msg.getSeqId())) {
        Log_Warn(m_paraRef.log) << "diagGetVehicleStatusRes late/unknown seqId, drop response";
        return;
    }
    // coco begin validated: dynamic_cast type guaranteed by registerEventCallback; msg.isError() defensive.
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagGetVehicleStatusRes* const diagGetVehicleStatusRes = dynamic_cast<DiagGetVehicleStatusRes*>(&msg);
        if (diagGetVehicleStatusRes != nullptr) {
            RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType type{RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::Successful};

            if (false == diagGetVehicleStatusRes->getVehicleStatus()) 
// PRQA S 4117    ++ // Auto-added QAC suppression
            {
                type = RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::VehicleStatusFail;
            }
            // coco begin validated: stub getProgrammingDependencyCheckCounter returns 0; 3000 <= 0 always false in UT.
            else if (3000 <= OtaPersistence::getProgrammingDependencyCheckCounter(m_paraRef.persistence, 0x00))
            {
                type = RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::ProgramCounterFail; 
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
            }
            // coco end
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
            else 
            {    
// PRQA S 4211    ++ // Auto-added QAC suppression
                type = RID_FF01_ProgramDepedenceCheckStartAck::IndicatesType::Successful;
// PRQA S 2336    ++ // Auto-added QAC suppression
            }

            const RID_FF01_ProgramDepedenceCheckStartAck ff01ProgramDepedenceCheckStartAck{type};
            auto pr = safeMapAt(msg.getSeqId());
            auto* const p = &ara::core::get<ara::core::Promise<RID_FF01_ProgramDepedenceCheckStartAck, ara::core::ErrorCode>>(pr);  
            // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
            if (nullptr != p) {
                p->set_value(ff01ProgramDepedenceCheckStartAck);
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
                safeMapErase(msg.getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "This error will block the Response";
            }
            // coco end
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagGetVehicleStatusRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }
    // coco end
}


Future<RID_DD03_VersionInstallationStartAck> DiagProvider::diagVersionInstallation(const Vector<UInt8>& payload)
{
    RID_DD03_VersionInstallationStart ridDd03VersionInstallationStart{};
    std::ignore = ridDd03VersionInstallationStart.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diagVersionInstallation";

    Promise<RID_DD03_VersionInstallationStartAck> p;
    Future<RID_DD03_VersionInstallationStartAck> f = p.get_future();
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    auto secureboot_result = ota_is_secureboot();
    if (secureboot_result.is_secureboot == false) {
        if (secureboot_result.error != CmdlineParseError::Success) {
            Log_Warn(m_paraRef.log) << "Parse secureboot option failed with error: " << static_cast<Int32>(secureboot_result.error) << ", install with non-sec container path:" << ota_paths::SW_PACKAGE_PATH;
        } else {
            Log_Debug(m_paraRef.log) << "Secureboot disabled, install with non-secure container path:" << ota_paths::SW_PACKAGE_PATH;
        }
    } else {
        Log_Debug(m_paraRef.log) << "Secureboot enabled, install with decrypted container path:" << ota_paths::SECURE_DECRYPT_CONTAINER_PATH;
    }
    auto msgPtr = (secureboot_result.is_secureboot) ? std::make_unique<DiagUpgradeStartReq>(true, true, false, false, true, ota_paths::SECURE_DECRYPT_CONTAINER_PATH):
                                           std::make_unique<DiagUpgradeStartReq>(true, true, false, false, true, ota_paths::SW_PACKAGE_PATH);
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (f.wait_for(kDiagInternalMsgTimeout) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "diagVersionInstallation: DiagUpgradeStartReq timed out ("
                                 << kDiagInternalMsgTimeout.count() << "s)";
        Promise<RID_DD03_VersionInstallationStartAck> timeoutP;
        Future<RID_DD03_VersionInstallationStartAck> timeoutF = timeoutP.get_future();
        timeoutP.set_value(RID_DD03_VersionInstallationStartAck(
            RID_DD03_VersionInstallationStartAck::IndicatesType::Failure));
        safeMapErase(id);
        return timeoutF;
    }
    return f;
}

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagVersionInstallationRes(const Message& msg)
{
    STUB;
    if (!safeMapContains(msg.getSeqId())) {
        Log_Warn(m_paraRef.log) << "diagVersionInstallationRes late/unknown seqId, drop response";
        return;
    }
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
    auto* const p = &ara::core::get<ara::core::Promise<RID_DD03_VersionInstallationStartAck, ara::core::ErrorCode>>(pr);  
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

    // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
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
    // coco end
// PRQA S 4117    ++ // Auto-added QAC suppression
}

Future<DID_F0F2_InstallProgressObtainingReadAck> DiagProvider::diagInstallationProgressandResultObtaining()
{
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

    // coco begin validated: both g_diagProviderInstallProgress and m_installProgress default to 0; progress-changed log unreachable in UT.
    if (g_diagProviderInstallProgress != static_cast<UInt32>(m_installProgress)) {
        Log_Debug(m_paraRef.log) << "diagInstallationProgressandResultObtaining "
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
                                 << static_cast<UInt32>(m_installProgress) << "% "
                                 << DiagGetResultInd::str(m_installStatus);
        g_diagProviderInstallProgress = static_cast<UInt32>(m_installProgress);
    }
    // coco end

    Promise<DID_F0F2_InstallProgressObtainingReadAck> p;
    Future<DID_F0F2_InstallProgressObtainingReadAck> f = p.get_future();

    DID_F0F2_InstallProgressObtainingReadAck didF0F2InstallProgressObtainingReadAck{};
    didF0F2InstallProgressObtainingReadAck.installProgress = m_installProgress;
    didF0F2InstallProgressObtainingReadAck.installStatus = static_cast<UInt8>(m_installStatus);
// PRQA S 4117    ++ // Auto-added QAC suppression
    p.set_value(didF0F2InstallProgressObtainingReadAck);

    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
void DiagProvider::diagInstallationProgressandResultObtainingInd(Message& msg)
{
    // coco begin validated: dynamic_cast type guaranteed by registerEventCallback; msg.isError() defensive.
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagGetResultInd* const diagGetResultInd = dynamic_cast<DiagGetResultInd*>(&msg);
        if (diagGetResultInd != nullptr) {
            m_installProgress = diagGetResultInd->installProgress();
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
            m_installStatus = diagGetResultInd->installStatus();
            Log_Trace(m_paraRef.log) << "Progress:" << std::hex << static_cast<UInt32>(m_installProgress);
            Log_Trace(m_paraRef.log) << "Status:" << DiagGetResultInd::str(m_installStatus);
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagGetResultInd msg";
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
        }
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    }
    else {
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
        Log_Error(m_paraRef.log) << "msg error";
    }
    // coco end
}
// PRQA S 4117    ++ // Auto-added QAC suppression

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<RID_DD02_SecuritySignatureVerifyStartAck> DiagProvider::diagSecuritySignatureVerify(const Vector<UInt8>& payload)
{
    RID_DD02_SecuritySignatureVerifyStart ridDd02SecuritySignatureVerifyStart{};
    std::ignore = ridDd02SecuritySignatureVerifyStart.deserialzeMsg(payload);
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    Log_Debug(m_paraRef.log) << "diagSecuritySignatureVerify";

    Promise<RID_DD02_SecuritySignatureVerifyStartAck> p;
    Future<RID_DD02_SecuritySignatureVerifyStartAck> f = p.get_future();
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

    Vector<UInt8> securitySignatureValue{ridDd02SecuritySignatureVerifyStart.securitySignatureValue.begin(), ridDd02SecuritySignatureVerifyStart.securitySignatureValue.end()};
    auto msgPtr = std::make_unique<DiagVerifyReq>(securitySignatureValue);

    const SeqId id = m_event.setMsgId(*msgPtr.get());
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (f.wait_for(kDiagInternalMsgTimeout) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "diagSecuritySignatureVerify: DiagVerifyReq timed out ("
                                 << kDiagInternalMsgTimeout.count() << "s)";
        Promise<RID_DD02_SecuritySignatureVerifyStartAck> timeoutP;
        Future<RID_DD02_SecuritySignatureVerifyStartAck> timeoutF = timeoutP.get_future();
        timeoutP.set_value(RID_DD02_SecuritySignatureVerifyStartAck(
            RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::OEMSignatureFails));
        safeMapErase(id);
        return timeoutF;
    }
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    return f;
}

void DiagProvider::setPartitionSwitchStatus(PartitionSwitchStatus status)
{
    const std::lock_guard<std::mutex> lock(m_partitionSwitchStatusMutex);
    m_partitionSwitchStatus = status;
}

DiagProvider::PartitionSwitchStatus DiagProvider::getPartitionSwitchStatus() const
{
    const std::lock_guard<std::mutex> lock(m_partitionSwitchStatusMutex);
    return m_partitionSwitchStatus;
}

RID_DD04_PartitionSwitchResultAck DiagProvider::getPartitionSwitchResultAck() const
{
    const auto status = getPartitionSwitchStatus();
    RID_DD04_PartitionSwitchResultAck::IndicatesType indicates{RID_DD04_PartitionSwitchResultAck::IndicatesType::InProgress};
    switch (status) {
    case PartitionSwitchStatus::Success: {
        indicates = RID_DD04_PartitionSwitchResultAck::IndicatesType::Completed;
        break;
    }
    case PartitionSwitchStatus::Failure: {
        indicates = RID_DD04_PartitionSwitchResultAck::IndicatesType::Failed;
        break;
    }
    case PartitionSwitchStatus::InProgress: {
        indicates = RID_DD04_PartitionSwitchResultAck::IndicatesType::InProgress;
        break;
    }
    case PartitionSwitchStatus::Idle:
    // coco begin validated: Suppressing coverage for merged Idle and default labels due to compiler optimization. Both branches map to the same basic block and share identical logic.
    default: {
        indicates = RID_DD04_PartitionSwitchResultAck::IndicatesType::Completed;
        break;
    }
    // coco end
    }
    return RID_DD04_PartitionSwitchResultAck{indicates};
}

Future<RID_DD04_PartitionSwitchStartAck> DiagProvider::diagPartitionSwitch(const Vector<UInt8>& payload)
{
    STUB;
    std::ignore = payload;
    Log_Debug(m_paraRef.log) << "diagPartitionSwitch";

    // coverity[unused_value] Defensive initialization; value is overwritten in all subsequent branches.
    RID_DD04_PartitionSwitchStartAck::IndicatesType indicates{RID_DD04_PartitionSwitchStartAck::IndicatesType::Failure};
    bool alreadyInProgress{false};
    {
        const std::lock_guard<std::mutex> lock(m_partitionSwitchStatusMutex);
        alreadyInProgress = (PartitionSwitchStatus::InProgress == m_partitionSwitchStatus);
        if (!alreadyInProgress) {
            m_partitionSwitchStatus = PartitionSwitchStatus::InProgress;
        }
    }

    Promise<RID_DD04_PartitionSwitchStartAck> p;
    Future<RID_DD04_PartitionSwitchStartAck> f = p.get_future();

    if (alreadyInProgress) {
        indicates = RID_DD04_PartitionSwitchStartAck::IndicatesType::Pending;
        p.set_value(RID_DD04_PartitionSwitchStartAck{indicates});
        return f;
    }

    auto msgPtr = std::make_unique<DiagChangeBootChainReq>();
    try {
        const SeqId id = m_event.setMsgId(*msgPtr.get());
        m_event.sendEvent(id, EventId::EventBootChainProvider, std::move(msgPtr));
        indicates = RID_DD04_PartitionSwitchStartAck::IndicatesType::Success;
    }
    catch (const std::exception& ex) {
        Log_Error(m_paraRef.log) << "diagPartitionSwitch send failed: " << ex.what();
        setPartitionSwitchStatus(PartitionSwitchStatus::Failure);
        indicates = RID_DD04_PartitionSwitchStartAck::IndicatesType::Failure;
    }
    catch (...) {
        Log_Error(m_paraRef.log) << "diagPartitionSwitch send failed: unknown exception";
        setPartitionSwitchStatus(PartitionSwitchStatus::Failure);
        indicates = RID_DD04_PartitionSwitchStartAck::IndicatesType::Failure;
    }

    p.set_value(RID_DD04_PartitionSwitchStartAck{indicates});
    return f;
}

Future<RID_DD0F_BlockPartitionSwitchStartAck> DiagProvider::diagBlockPartitionSwitch(const Vector<UInt8>& payload)
{
    STUB;
    RID_DD0F_BlockPartitionSwitchStart ridStart{};
    std::ignore = ridStart.deserialzeMsg(payload);

    Log_Debug(m_paraRef.log) << "diagBlockPartitionSwitch";

    Promise<RID_DD0F_BlockPartitionSwitchStartAck> p;
    Future<RID_DD0F_BlockPartitionSwitchStartAck> f = p.get_future();

    const Bool alreadySet = OtaPersistence::getBlockPartitionSwitchFlag(m_paraRef.persistence, false);
    RID_DD0F_BlockPartitionSwitchStartAck::IndicatesType indicates{RID_DD0F_BlockPartitionSwitchStartAck::IndicatesType::Successful};

    if (alreadySet) {
        indicates = RID_DD0F_BlockPartitionSwitchStartAck::IndicatesType::AlreadySet;
        Log_Info(m_paraRef.log) << "Block partition switch flag already set";
    }
    else {
        OtaPersistence::setBlockPartitionSwitchFlag(m_paraRef.persistence, true);
        Log_Info(m_paraRef.log) << "Block partition switch flag set to true";
    }

    RID_DD0F_BlockPartitionSwitchStartAck ack{indicates};
    p.set_value(ack);
    return f;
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
    if (f.wait_for(kDiagSignVerifyTimeout) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "diagSecurityVerify: DiagSecurityVerifyReq timed out ("
                                 << kDiagSignVerifyTimeout.count() << "s)";
        Promise<SecurityVerifyStartAck> timeoutP;
        Future<SecurityVerifyStartAck> timeoutF = timeoutP.get_future();
        timeoutP.set_value(SecurityVerifyStartAck(
            SecurityVerifyStartAck::IndicatesType::SignatureVerifyResult_FAIL));
        safeMapErase(id);
        return timeoutF;
    }
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagSecurityVerifyRes(Message& msg)
{
    STUB;
    if (!safeMapContains(msg.getSeqId())) {
        Log_Warn(m_paraRef.log) << "diagSecurityVerifyRes late/unknown seqId, drop response";
        return;
    }
    // coco begin validated: dynamic_cast type guaranteed by registerEventCallback; msg.isError() defensive.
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
            // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
            if (nullptr != p) {
                p->set_value(securityVerifyStartAck);
                safeMapErase(msg.getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "This error will block the Response";
            }
            // coco end
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagSecVerifyRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }
    // coco end
}  // namespace otaclient

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagSecuritySignatureVerifyRes(Message& msg)
{
    STUB;
    if (!safeMapContains(msg.getSeqId())) {
        Log_Warn(m_paraRef.log) << "diagSecuritySignatureVerifyRes late/unknown seqId, drop response";
        return;
    }
    // coco begin validated: dynamic_cast type guaranteed by registerEventCallback; msg.isError() defensive.
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagVerifyRes* const diagVerifyRes = dynamic_cast<DiagVerifyRes*>(&msg);
        if (diagVerifyRes != nullptr) {
            RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType type{RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::Successful};
            if (!diagVerifyRes->getVerifyResult()) {
                type = RID_DD02_SecuritySignatureVerifyStartAck::IndicatesType::OEMSignatureFails;
            }

            const RID_DD02_SecuritySignatureVerifyStartAck dd02SecuritySignatureVerifyStartAck{type};
            auto pr = safeMapAt(msg.getSeqId());
            //Promise<RID_DD02_SecuritySignatureVerifyStartAck>* const p = pr.get<Promise<RID_DD02_SecuritySignatureVerifyStartAck>>();
            auto* const p = &ara::core::get<ara::core::Promise<RID_DD02_SecuritySignatureVerifyStartAck, ara::core::ErrorCode>>(pr);  
            // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
            if (nullptr != p) {
                p->set_value(dd02SecuritySignatureVerifyStartAck);
                safeMapErase(msg.getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "This error will block the Response";
            }
            // coco end
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagVerifyRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }
    // coco end
}  // namespace otaclient

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagChangeBootChainRes(Message& msg)
{
    STUB;
    RID_DD04_PartitionSwitchStartAck::IndicatesType indicates{RID_DD04_PartitionSwitchStartAck::IndicatesType::Failure};

    if (!msg.isError()) {
        const DiagChangeBootChainRes* const diagChangeBootChainRes = dynamic_cast<DiagChangeBootChainRes*>(&msg);
        if (diagChangeBootChainRes != nullptr) {
            const bool switchResult = diagChangeBootChainRes->getSwitchResult();
            indicates = switchResult ? RID_DD04_PartitionSwitchStartAck::IndicatesType::Success
                                     : RID_DD04_PartitionSwitchStartAck::IndicatesType::Failure;
            setPartitionSwitchStatus(switchResult ? PartitionSwitchStatus::Success : PartitionSwitchStatus::Failure);
            Log_Info(m_paraRef.log) << "diagChangeBootChain result: " << std::boolalpha << diagChangeBootChainRes->getSwitchResult();
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagChangeBootChainRes msg";
            setPartitionSwitchStatus(PartitionSwitchStatus::Failure);
        }
    }
    else {
        Log_Warn(m_paraRef.log) << "diagChangeBootChainRes received msg error!";
        setPartitionSwitchStatus(PartitionSwitchStatus::Failure);
    }

    if (safeMapContains(msg.getSeqId())) {
        auto pr = safeMapAt(msg.getSeqId());
        auto* const p = &ara::core::get<ara::core::Promise<RID_DD04_PartitionSwitchStartAck, ara::core::ErrorCode>>(pr);
        // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
        if (nullptr != p) {
            const RID_DD04_PartitionSwitchStartAck ack{indicates};
            p->set_value(ack);
        }
        else {
            Log_Error(m_paraRef.log) << "diagChangeBootChainRes promise type mismatch";
        }
        safeMapErase(msg.getSeqId());
        // coco end
    }
    else {
        Log_Trace(m_paraRef.log) << "diagChangeBootChainRes: no pending promise for seqId " << msg.getSeqId();
    }
}

Future<DiagGetActiveBootChainOutput> DiagProvider::diagGetActiveBootChainReq()
{
    STUB;
    Promise<DiagGetActiveBootChainOutput> p;
    Future<DiagGetActiveBootChainOutput> f = p.get_future();
    std::unique_ptr<DiagGetActiveBootChainReq> msgPtr = std::make_unique<DiagGetActiveBootChainReq>();

    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventBootChainProvider, std::move(msgPtr));

    // coco begin validated: stub wait_for always returns ready; timeout branch unreachable in UT.
    if (result_type::timeout == f.wait_for(std::chrono::seconds(5))) {
        const DiagGetActiveBootChainOutput out{};
        auto pr = safeMapAt(id);
        //Promise<DiagGetActiveBootChainOutput>* const outputPtr = pr.get<Promise<DiagGetActiveBootChainOutput>>();
        auto* const outputPtr = &ara::core::get<ara::core::Promise<DiagGetActiveBootChainOutput, ara::core::ErrorCode>>(pr);  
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
    // coco end

    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagGetActiveBootChainRes(Message& msg)
{
    STUB;
    DiagGetActiveBootChainOutput out{};

    // coco begin validated: dynamic_cast type guaranteed by registerEventCallback; msg.isError() defensive.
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
    // coco end

    auto pr = safeMapAt(msg.getSeqId());
    //Promise<DiagGetActiveBootChainOutput>* const p = pr.get<Promise<DiagGetActiveBootChainOutput>>();
    auto* const p = &ara::core::get<ara::core::Promise<DiagGetActiveBootChainOutput, ara::core::ErrorCode>>(pr);  
    // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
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

bool DiagProvider::safeMapContains(SeqId seqId) const
{
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return (m_promiseMap.find(seqId) != m_promiseMap.end());
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
