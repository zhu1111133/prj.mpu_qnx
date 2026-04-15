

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

/* PRQA S 2442,5003 EOF */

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
// coverity[unclassified_parse_warning] : Reserved for future diagnostic logging enhancements.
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
    // CY: confirm with PF to comment the following code to avoid the status being changed from "succeed" to "verifying"
    //if (m_installStatus == DiagGetResultInd::DiagGetResultDef::kInstallSucceed) {
    //    m_installStatus = DiagGetResultInd::DiagGetResultDef::kVerifying;
    //}
    Log_Info(m_paraRef.log) << "sync update state to --> " << static_cast<UInt32>(m_installStatus) << " " << DiagGetResultInd::str(m_installStatus);

    //reset the flag for resume feature, NRC24- When file transfer finished and 38 06 return NRC24
    OtaPersistence::setFileTransferFinishedFlag(m_paraRef.persistence, false);
    Log_Info(m_paraRef.log) << "Reset File transfer finished flag to false";

    //temp change, init value of SecureBootMode and DummySecurityContainer flag
    OtaPersistence::setSecureBootMode(m_paraRef.persistence, true);
    OtaPersistence::setDummySecurityContainer(m_paraRef.persistence, true);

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
    registerEventCallback(MsgId::kDiagVehicleStatusCheck,
                          std::bind(&DiagProvider::diagGetVehicleStatusRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagMd5Check,
                          std::bind(&DiagProvider::diagFileMd5ValidationRes, this, std::placeholders::_1));
	registerEventCallback(MsgId::kDiagSecurityVerify,
                          std::bind(&DiagProvider::diagSecurityVerifyRes, this, std::placeholders::_1));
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
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    m_diagDownloadRidVector.push_back(std::move(programDependencyCheckPtr));

    auto securitySignatureVerifyPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Security_Signature_Verify"), this->shared_from_this());
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    m_diagDownloadRidVector.push_back(std::move(securitySignatureVerifyPtr));

    auto versionInstallationPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Version_Installation"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(versionInstallationPtr));

    auto softwareInstallProgressCheckPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_SW_Install_Progress_Check"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(softwareInstallProgressCheckPtr));

    auto softwareInstallStatusCheckPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_SW_Install_Status_Check"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(softwareInstallStatusCheckPtr));

    auto fileMD5ValidationPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_File_MD5_Validation"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(fileMD5ValidationPtr));

    auto digitalSignaturePtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Digital_Signature"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(digitalSignaturePtr));

    auto encryptionFactorDistributionPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Encryption_Factor_Distribution"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(encryptionFactorDistributionPtr));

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
    if (udsdownloadreq.deserialzeMsg(payload)) {
        Log_Debug(m_paraRef.log) << toString(udsdownloadreq);
        m_diagHandler = std::make_shared<DiagDownloadHandler>(m_paraRef, this->shared_from_this());
        if (m_diagHandler) {
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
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

    if (bWorkModeInvalid) {
        if (m_diagHandler) {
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
            const UInt8 lastSeq = (expectedTransferDataSeqId > 0 ? static_cast<UInt8>(expectedTransferDataSeqId - 1) : UDS_36CMD_MAX_SEQUENCE_ID);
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
    if (udsTransmittingdata.deserialzeMsg(payload)) {
        if (judgeDiagTransmittingDataSequence(udsTransmittingdata.blockSequenceCounter)) {
            g_diagProviderTransferTotalSize += udsTransmittingdata.data.size();
            if (g_diagProviderTransferTotalSize > 0x1400000) {
                Log_Debug(m_paraRef.log) << "Received 20MB data..";
                g_diagProviderTransferTotalSize = 0;
            }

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

UDS_37_RequestingtoExitDownloadingModeAck DiagProvider::handlerDiagRequestingtoExitDownloadingMode(UInt64 size) const
{
    STUB;
// PRQA S 4117    ++ // Auto-added QAC suppression
    UDS_37_RequestingtoExitDownloadingModeAck uds37RequestingtoExitDownloadingModeAck{};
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
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    return uds37RequestingtoExitDownloadingModeAck;
}

Future<RID_0203_ProgramDepedenceCheckStartAck> DiagProvider::diagProgramDepedenceCheck(const Vector<UInt8>& payload)
{
    RID_0203_ProgramDepedenceCheckStart rid0203ProgramDepedenceCheckStart{};
    std::ignore = rid0203ProgramDepedenceCheckStart.deserialzeMsg(payload);
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    Log_Debug(m_paraRef.log) << "DiagVehicleStatusCheck";

    Promise<RID_0203_ProgramDepedenceCheckStartAck> p;
    Future<RID_0203_ProgramDepedenceCheckStartAck> f = p.get_future();

    auto msgPtr = std::make_unique<DiagGetVehicleStatusReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));

    f.wait();
    return f;
}

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagGetVehicleStatusRes(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagGetVehicleStatusRes* const diagGetVehicleStatusRes = dynamic_cast<DiagGetVehicleStatusRes*>(&msg);
        if (diagGetVehicleStatusRes != nullptr) {
            RID_0203_ProgramDepedenceCheckStartAck::IndicatesType type{RID_0203_ProgramDepedenceCheckStartAck::IndicatesType::Successful};
            //Log_Warn(m_paraRef.log) << "diagGetVehicleStatusRes->getVehicleStatus()" << std::hex << static_cast<int>(diagGetVehicleStatusRes->getVehicleStatus()) << std::dec;

            if (VEHICLE_SPEED_RESULT == diagGetVehicleStatusRes->getVehicleStatus()) 
// PRQA S 4117    ++ // Auto-added QAC suppression
            {
                type = RID_0203_ProgramDepedenceCheckStartAck::IndicatesType::VehicleSpeedFail;
            }
            else if (GEAR_POSITION_RESULT == diagGetVehicleStatusRes->getVehicleStatus()) 
            {
                type = RID_0203_ProgramDepedenceCheckStartAck::IndicatesType::GearPositionFail;
            }
            else if (VOLTAGE_LOW_RESULT == diagGetVehicleStatusRes->getVehicleStatus()) 
            {
                type = RID_0203_ProgramDepedenceCheckStartAck::IndicatesType::VoltageLowFail;
            }
            else if (VOLTAGE_HIGH_RESULT == diagGetVehicleStatusRes->getVehicleStatus()) 
            {
                type = RID_0203_ProgramDepedenceCheckStartAck::IndicatesType::VoltageHighFail;
            }
            /*else if (3000 <= OtaPersistence::getProgrammingDependencyCheckCounter(m_paraRef.persistence, 0x00))
            {
                type = RID_0203_ProgramDepedenceCheckStartAck::IndicatesType::ProgramCounterFail; 
            } BYD has no such requirements*/
            else 
            {    
// PRQA S 4211    ++ // Auto-added QAC suppression
                type = RID_0203_ProgramDepedenceCheckStartAck::IndicatesType::Successful;
// PRQA S 2336    ++ // Auto-added QAC suppression
            }

            const RID_0203_ProgramDepedenceCheckStartAck l_ProgramDepedenceCheckStartAck{type};
            auto pr = safeMapAt(msg.getSeqId());
            auto* p = &ara::core::get<ara::core::Promise<RID_0203_ProgramDepedenceCheckStartAck, ara::core::ErrorCode>>(pr);  
            if (nullptr != p) {
                p->set_value(l_ProgramDepedenceCheckStartAck);
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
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
Future<RID_FF12_VersionInstallationStartAck> DiagProvider::diagVersionInstallation(const Vector<UInt8>& payload)
{
    RID_FF12_VersionInstallationStart ridFF12VersionInstallationStart{};
    std::ignore = ridFF12VersionInstallationStart.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diagVersionInstallation";

    Promise<RID_FF12_VersionInstallationStartAck> p;
    Future<RID_FF12_VersionInstallationStartAck> f = p.get_future();
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

    const UInt8 SecureBootMode = OtaPersistence::getSecureBootMode(m_paraRef.persistence, 0U);
    auto msgPtr = (SecureBootMode == 0U) ? std::make_unique<DiagUpgradeStartReq>(true, true, true, false, true, ota_paths::SW_PACKAGE_PATH):
                                           std::make_unique<DiagUpgradeStartReq>(true, true, true, false, true, ota_paths::SECURE_DECRYPT_CONTAINER_PATH);
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    // Do NOT wait here — result arrives asynchronously via diagVersionInstallationRes callback
    return f;
}

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagVersionInstallationRes(const Message& msg)
{
    STUB;
    // initialize status and progress of installing
    m_installStatus = DiagGetResultInd::DiagGetResultDef::kInstalling;
    m_installProgress = 0;
    const RID_FF12_VersionInstallationStartAck ridFF12VersionInstallationStartAck{RID_FF12_VersionInstallationStartAck::IndicatesType::Successful};
    // if (!msg.isError()) {
    //     DiagUpgradeStartRes& diagUpgradeStartRes = static_cast<DiagUpgradeStartRes&>(msg);
    //     std::ignore = diagUpgradeStartRes;
    // }
    // else {
    // }
    auto pr = safeMapAt(msg.getSeqId());
    //Promise<RID_FF12_VersionInstallationStartAck>* const p = pr.get<Promise<RID_FF12_VersionInstallationStartAck>>();
    auto* p = &ara::core::get<ara::core::Promise<RID_FF12_VersionInstallationStartAck, ara::core::ErrorCode>>(pr);  
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

    if (nullptr != p) {
        p->set_value(ridFF12VersionInstallationStartAck);
        safeMapErase(msg.getSeqId());
        //in the res handling function trigger the ECU enter update mode
        m_event.sendEvent(EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
        Log_Info(m_paraRef.log) << "$FF12 send StmEnterUpdateModeReq to FM";
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
// PRQA S 4117    ++ // Auto-added QAC suppression
}

Future<DID_F0F2_InstallProgressObtainingReadAck> DiagProvider::diagInstallationProgressandResultObtaining()
{
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

    if (g_diagProviderInstallProgress != static_cast<UInt32>(m_installProgress)) {
        Log_Debug(m_paraRef.log) << "diagInstallationProgressandResultObtaining "
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
                                 << static_cast<UInt32>(m_installProgress) << "% "
                                 << DiagGetResultInd::str(m_installStatus);
        g_diagProviderInstallProgress = static_cast<UInt32>(m_installProgress);
    }

    Promise<DID_F0F2_InstallProgressObtainingReadAck> p;
    Future<DID_F0F2_InstallProgressObtainingReadAck> f = p.get_future();

    DID_F0F2_InstallProgressObtainingReadAck didF0F2InstallProgressObtainingReadAck{};
    didF0F2InstallProgressObtainingReadAck.installProgress = m_installProgress;
    didF0F2InstallProgressObtainingReadAck.installStatus = static_cast<UInt8>(m_installStatus);
// PRQA S 4117    ++ // Auto-added QAC suppression
    p.set_value(didF0F2InstallProgressObtainingReadAck);

    return f;
}

Future<RID_FF13_SoftwareInstallProgressCheckStartAck> DiagProvider::diagSoftwareInstallProgressCheck()
{
    static UInt32 installProgress{0};

    // 100 would case vflash/tester stop, should report kInstallSucceed and 100 at the same time
    if (m_installStatus != DiagGetResultInd::DiagGetResultDef::kInstallSucceed && m_installProgress == 100) {
        m_installProgress = 99;
    }
    if (m_installProgress != 0x00U)
    {
        if ((m_installStatus == DiagGetResultInd::DiagGetResultDef::kOtherFailures) 
        || (m_installStatus == DiagGetResultInd::DiagGetResultDef::kInstallFailed) 
        || (m_installStatus == DiagGetResultInd::DiagGetResultDef::kVerifyFailed)
        || (m_installStatus == DiagGetResultInd::DiagGetResultDef::kRevertFailed)
        || (m_installStatus == DiagGetResultInd::DiagGetResultDef::kPartitionSyncFailed))
        {
            m_installProgress = 0xFF;
        }
        else
        {
            // do nothing
        }
    }

    if (installProgress != static_cast<UInt32>(m_installProgress)) {
        Log_Debug(m_paraRef.log) << "diagInstallationProgressandResultObtaining "
                                 << static_cast<UInt32>(m_installProgress) << "% "
                                 << DiagGetResultInd::str(m_installStatus);
        installProgress = static_cast<UInt32>(m_installProgress);
    }
    Promise<RID_FF13_SoftwareInstallProgressCheckStartAck> p;
    Future<RID_FF13_SoftwareInstallProgressCheckStartAck> f = p.get_future();

    RID_FF13_SoftwareInstallProgressCheckStartAck ridFF13SoftwareInstallProgressCheckAck{};
    ridFF13SoftwareInstallProgressCheckAck.installProgress = m_installProgress;
    p.set_value(ridFF13SoftwareInstallProgressCheckAck);

    return f;
}

Future<RID_FF14_SoftwareInstallStatusCheckStartAck> DiagProvider::diagSoftwareInstallStatusCheck()
{
    Promise<RID_FF14_SoftwareInstallStatusCheckStartAck> p;
    Future<RID_FF14_SoftwareInstallStatusCheckStartAck> f = p.get_future();

    RID_FF14_SoftwareInstallStatusCheckStartAck ridFF14SoftwareInstallStatusCheckAck{};
    Log_Info(m_paraRef.log) << "diagSoftwareInstallStatusCheck " << DiagGetResultInd::str(m_installStatus);
    if (m_installStatus == DiagGetResultInd::DiagGetResultDef::kUpdateSucceed)
    {
        ridFF14SoftwareInstallStatusCheckAck.installStatus = RID_FF14_SoftwareInstallStatusCheckStartAck::IndicatesType::Successful;
    }
    else if (m_installStatus == DiagGetResultInd::DiagGetResultDef::kInstalling
        || m_installStatus == DiagGetResultInd::DiagGetResultDef::kVerifying
        || m_installStatus == DiagGetResultInd::DiagGetResultDef::kInstallSucceed)
    {
        ridFF14SoftwareInstallStatusCheckAck.installStatus = RID_FF14_SoftwareInstallStatusCheckStartAck::IndicatesType::InProgress;
    }
    else 
    {
        ridFF14SoftwareInstallStatusCheckAck.installStatus = RID_FF14_SoftwareInstallStatusCheckStartAck::IndicatesType::Failure;
    }
    p.set_value(ridFF14SoftwareInstallStatusCheckAck);

    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
void DiagProvider::diagInstallationProgressandResultObtainingInd(Message& msg)
{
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
    // Do NOT wait here, result arrives asynchronously via diagSecurityVerifyRes callback
    //f.wait();

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagSecuritySignatureVerifyRes(Message& msg)
{
    STUB;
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
            if (nullptr != p) {
                p->set_value(dd02SecuritySignatureVerifyStartAck);
                safeMapErase(msg.getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "This error will block the Response";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagVerifyRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }
}  // namespace otaclient

// coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release.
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

// coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release.
void DiagProvider::diagSecurityVerifyRes(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagSecurityVerifyRes* const diagSecurityVerifyRes = dynamic_cast<DiagSecurityVerifyRes*>(&msg);
        if (diagSecurityVerifyRes != nullptr) {
            SecurityVerifyStartAck::IndicatesType type{SecurityVerifyStartAck::IndicatesType::Successful};
            const DiagSecurityVerifyRes::SecurityVerifyResult result = diagSecurityVerifyRes->getSecurityVerifyResult();
            type = static_cast<SecurityVerifyStartAck::IndicatesType>(result);

            const SecurityVerifyStartAck securityVerifyStartAck{type};
            auto pr = safeMapAt(msg.getSeqId());
            //Promise<SecurityVerifyStartAck>* const p = pr.get<Promise<SecurityVerifyStartAck>>();
            auto* const p = &ara::core::get<ara::core::Promise<SecurityVerifyStartAck, ara::core::ErrorCode>>(pr);  
            if (nullptr != p) {
                p->set_value(securityVerifyStartAck);
                safeMapErase(msg.getSeqId());
            }
            else {
                Log_Error(m_paraRef.log) << "This error will block the Response";
            }
            // Async chain: after security verify completes, trigger or abort installation
            if (type == SecurityVerifyStartAck::IndicatesType::Successful) {
                Log_Warn(m_paraRef.log) << "diagSecurityVerifyRes: success, triggering async installation";
                std::ignore = diagVersionInstallation(m_pendingInstallPayload);
            } else {
                Log_Error(m_paraRef.log) << "diagSecurityVerifyRes: security verify failed, marking progress 0xFF";
                m_installProgress = 0xFFU;
                m_installStatus = DiagGetResultInd::DiagGetResultDef::kVerifyFailed;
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

Future<RID_FF11_FileMD5ValidationStartAck> DiagProvider::diagFileMd5Validation(const Vector<UInt8>& payload,const std::string& filePath)
{
    RID_FF11_FileMD5ValidationStart ridFF11FileMD5ValidationStart{};
    std::ignore = ridFF11FileMD5ValidationStart.deserialzeMsg(payload);
    m_fileMD5ValueDiagReq = Vector<UInt8>(ridFF11FileMD5ValidationStart.fileMD5Value.begin(), ridFF11FileMD5ValidationStart.fileMD5Value.end());

    Log_Debug(m_paraRef.log) << "diagFileMd5Validation";

    Promise<RID_FF11_FileMD5ValidationStartAck> p;
    Future<RID_FF11_FileMD5ValidationStartAck> f = p.get_future();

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
            RID_FF11_FileMD5ValidationStartAck fileMD5ValidationAck{};
            auto md5Result = diagMd5Res->getMd5Result();

            if (md5Result.empty()) {
                fileMD5ValidationAck.m_indicateStatus = RID_FF11_FileMD5ValidationStartAck::IndicatesType::Failure;
            } else {
                fileMD5ValidationAck.m_md5Value = Vector<UInt8>(md5Result.begin(), md5Result.end());
                if (fileMD5ValidationAck.m_md5Value == m_fileMD5ValueDiagReq) {
                    fileMD5ValidationAck.m_indicateStatus = RID_FF11_FileMD5ValidationStartAck::IndicatesType::Successful;
                } else {
                    fileMD5ValidationAck.m_indicateStatus = RID_FF11_FileMD5ValidationStartAck::IndicatesType::Failure;
                }
            }

            auto pr = safeMapAt(msg.getSeqId());
            auto* p = &ara::core::get<ara::core::Promise<RID_FF11_FileMD5ValidationStartAck, ara::core::ErrorCode>>(pr);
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
    auto* const p = &ara::core::get<ara::core::Promise<DiagGetActiveBootChainOutput, ara::core::ErrorCode>>(pr);  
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
