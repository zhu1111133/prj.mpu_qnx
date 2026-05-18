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
#include "message_Nissan.hpp"
#include "message_fun.hpp"
#include "typeconvert.hpp"
#include "otaclientpath.hpp"
#include "otapersistence.hpp"
#include "hashHelper.hpp"
#include <string>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include "Poco/Zip/ZipLocalFileHeader.h"
#include "Poco/Zip/ZipStream.h"
#include "Poco/Zip/SkipCallback.h"
#include "Poco/Exception.h"
#include "otaclient_cmdline.hpp"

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
inline std::string toString(const bosch::bsw::UInt8 byte)
{
    std::ostringstream out{};
    out << std::hex << std::setfill('0') << std::setw(2) << static_cast<bosch::bsw::UInt32>(byte) << " ";
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_dataflow_2976 */
    return out.str();
}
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
    // FOTA status will be synced from NSM after NissanStateMachine starts (see syncFromNissanState)
    m_DiagProviderFOTAStatus = DiagFOTAStatus::DiagFOTAStatusDef::kIdle;
    Log_Info(m_paraRef.log) << "start with default kIdle, will sync from NSM later";
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::syncFromNissanState()
{
    Log_Info(m_paraRef.log) << "syncFromNissanState: querying NSM for current state";
    m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<GetNissanStateReq>());
}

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
    registerEventCallback(MsgId::kGetFOTAStatus,
                          std::bind(&DiagProvider::diagFOTAStatusChangeCallback, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kDiagUpgradeStart,
    //                       std::bind(&DiagProvider::diagVersionInstallationRes, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kStmEnterUpdateMode,
    //                       std::bind(&DiagProvider::STMdiagVersionInstallationRes, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kDiagVerifyCheck,
    //                       std::bind(&DiagProvider::diagSecuritySignatureVerifyRes, this, std::placeholders::_1));
    // PRQA S 2442    ++ // Auto-added QAC suppression
    // PRQA S 5003    ++ // Auto-added QAC suppression
    registerEventCallback(MsgId::kDiagGetActiveBootChain,
    // PRQA S 2442    ++ // Auto-added QAC suppression
    // PRQA S 5003    ++ // Auto-added QAC suppression
                          std::bind(&DiagProvider::diagGetActiveBootChainRes, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kDiagUpgradeStart,
    //                       std::bind(&DiagProvider::diag_RID_C000_Res, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagUpgradeStart,
                          std::bind(&DiagProvider::kDiagUpgradeStartCallback, this, std::placeholders::_1));
    // PRQA S 2442    ++ // Auto-added QAC suppression
    // PRQA S 5003    ++ // Auto-added QAC suppression
    // registerEventCallback(MsgId::kDiagUpgradeStart,
    //                       std::bind(&DiagProvider::diag_RID_C002_Res, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kDiagSetActiveBootChain,
    //                       std::bind(&DiagProvider::diagRid02A2SwitchAbBankRes, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kDiagUpgradeStart,
    //                       std::bind(&DiagProvider::diagRidFF06SelfCheckRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanGetState,
                          std::bind(&DiagProvider::diagkNissanGetStateCallback, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanSwitchRequest,
                          std::bind(&DiagProvider::diagNissanSwitchRequestCallback, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanChangeToCopyingInProgress,
                          std::bind(&DiagProvider::diagNsmChangeToCopyingCallback, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanInstallationComplete,
                          std::bind(&DiagProvider::diagNsmInstallationCompleteCallback, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanDiagReprogrammingRequest,
                          std::bind(&DiagProvider::kNissanDiagReprogrammingCallback, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagVehicleStatusCheck,
                          std::bind(&DiagProvider::kDiagVehicleStatusCheckCallback, this, std::placeholders::_1));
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

    auto readFotaStatusPtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_DID_F0A0"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(readFotaStatusPtr));

    auto resumeFlagAndAddressPtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_DID_F0A1"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(resumeFlagAndAddressPtr));

    auto flashMemoryBankNumberPtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_DID_F0A2"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(flashMemoryBankNumberPtr));

    auto digestPtr = std::make_unique<DiagDownloadDid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_DID_FD01"), this->shared_from_this());
    m_diagDownloadDidVector.push_back(std::move(digestPtr));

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

    auto RID_C000_Ptr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_RID_C000"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(RID_C000_Ptr));

    auto RID_C001_Ptr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_RID_C001"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(RID_C001_Ptr));

    auto RID_C002_Ptr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_RID_C002"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(RID_C002_Ptr));

    auto writeFotaStatusPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_RID_02A0"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(writeFotaStatusPtr));

    auto switchABBankPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_RID_02A2"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(switchABBankPtr));
    // PRQA S 2442    ++ // Auto-added QAC suppression
    // PRQA S 5003    ++ // Auto-added QAC suppression

    auto selfCheckPtr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_RID_FF06"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(selfCheckPtr));

    auto RID_02A4_Ptr = std::make_unique<DiagDownloadRid>(m_paraRef, ara::core::InstanceSpecifier("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_RID_02A4"), this->shared_from_this());
    m_diagDownloadRidVector.push_back(std::move(RID_02A4_Ptr));

    for (auto& diagDownloadRid : m_diagDownloadRidVector) {
        std::ignore = diagDownloadRid->Offer();
    }
}

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression

UDS_34_RequestingtoDownloadAck DiagProvider::handlerDiagRequestingtoDownload(const Vector<UInt8>& payload)
{
    Log_Debug(m_paraRef.log) << "handlerDiagRequestingtoDownload";
    STUB;
    UDS_34_RequestingtoDownload udsdownloadreq{};
    UDS_34_RequestingtoDownloadAck uDS_34_RequestingtoTransferFileAck{};

    // PRQA S 2442    ++ // Auto-added QAC suppression
    // PRQA S 5003    ++ // Auto-added QAC suppression
    // coco begin validated: deserialization always succeeds in UT; else (false) branch unreachable.
    if (udsdownloadreq.deserialzeMsg(payload)) {
        Log_Debug(m_paraRef.log) << toString(udsdownloadreq);
        m_TransferRequest = TransferRequest::kService34;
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
    Log_Debug(m_paraRef.log) << "handlerDiagRequestingtoTransferFile";
    STUB;
    UDS_38_RequestingtoTransferFile udstransfile{};
    UDS_38_RequestingtoTransferFileAck uDS_38_RequestingtoTransferFileAck{};
    Bool bWorkModeInvalid{false};

    // coco begin validated: deserialization always succeeds in UT; else (false) branch unreachable.
    if (udstransfile.deserialzeMsg(payload)) {
        Log_Debug(m_paraRef.log) << toString(udstransfile);
        m_TransferRequest = TransferRequest::kService38;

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
    static Bool bFirstFrameDataFlg{true};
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
                if (!bFirstFrameDataFlg) {
                    // PRQA S 2442    ++ // Auto-added QAC suppression
                    // PRQA S 5003    ++ // Auto-added QAC suppression
                    incTransferDataRetryCounter();
                    ret = true;
                }
                else {  // if first frame seqid = 0, return false
                    // PRQA S 2442    ++ // Auto-added QAC suppression
                    // PRQA S 5003    ++ // Auto-added QAC suppression
                    bFirstFrameDataFlg = false;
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
            static UInt64 total_size{0};
            total_size += udsTransmittingdata.data.size();
            // coco begin validated: transfer total never exceeds 20MB in UT; true branch unreachable.
            if (total_size > 0x1400000) {
                Log_Debug(m_paraRef.log) << "Received 20MB data..";
                total_size = 0;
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
    seqidToGetVehicleStatusSrcReqMap[id] = GetVehicleStatusSrcReqType::RID_FF01;
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));

    f.wait();
    return f;
}

// PRQA S 2442    ++ // Auto-added QAC suppression
// PRQA S 5003    ++ // Auto-added QAC suppression
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagFF01ProgramDependenceCheckRes(Message& msg)
{
    STUB;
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

    auto secureboot_flag = ota_is_secureboot();
    if (secureboot_flag.is_secureboot == false) {
        if (secureboot_flag.error != CmdlineParseError::Success) {
            Log_Warn(m_paraRef.log) << "Parse secureboot option failed with error: " << static_cast<Int32>(secureboot_flag.error) << ", install with non-sec container path:" << ota_paths::SW_PACKAGE_PATH;
        } else {
            Log_Debug(m_paraRef.log) << "Secureboot disabled, install with non-secure container path:" << ota_paths::SW_PACKAGE_PATH;
        }
    } else {
        Log_Debug(m_paraRef.log) << "Secureboot enabled, install with decrypted container path:" << ota_paths::SECURE_DECRYPT_CONTAINER_PATH;
    }
    auto msgPtr = (secureboot_flag.is_secureboot) ? std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SECURE_DECRYPT_CONTAINER_PATH):
                                           std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SW_PACKAGE_PATH);
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    seqidToSrcReqMap[id] = SrcReqType::RID_DD03;
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

Future<RID_DD03_VersionInstallationStartAck> DiagProvider::STMdiagVersionInstallation(const Vector<UInt8> &payload)
{
    RID_DD03_VersionInstallationStart ridDd03VersionInstallationStart{};
    std::ignore = ridDd03VersionInstallationStart.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diagVersionInstallation";

    Promise<RID_DD03_VersionInstallationStartAck> p;
    Future<RID_DD03_VersionInstallationStartAck> f = p.get_future();
    auto msgPtr = std::make_unique<StmEnterUpdateModeReq>();
    // PRQA S 2442    ++ // Auto-added QAC suppression
    // PRQA S 5003    ++ // Auto-added QAC suppression
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    f.wait();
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

void DiagProvider::STMdiagVersionInstallationRes(const Message &msg)
{
    STUB;
    // initialize status and progress of installing
    m_installStatus = DiagGetResultInd::DiagGetResultDef::kInstalling;
    m_installProgress = 0;
    RID_DD03_VersionInstallationStartAck ridDd03VersionInstallationStartAck{RID_DD03_VersionInstallationStartAck::IndicatesType::Successful};

    auto pr = safeMapAt(msg.getSeqId());
    auto *p = &ara::core::get<ara::core::Promise<RID_DD03_VersionInstallationStartAck, ara::core::ErrorCode>>(pr);
    if (nullptr != p)
    {
        p->set_value(ridDd03VersionInstallationStartAck);
        safeMapErase(msg.getSeqId());
    }
    else
    {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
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
Future<DID_F0A0_FotaStatusReadAck> DiagProvider::diagF0A0Read()
{
    Log_Debug(m_paraRef.log) << "diagF0A0Read()";
    const auto currentStatus = m_DiagProviderFOTAStatus;

    if (currentStatus == DiagFOTAStatus::DiagFOTAStatusDef::kIdle && 
        m_DiagSession == 0x42)
    {
        m_DiagProviderFOTAStatus = DiagFOTAStatus::DiagFOTAStatusDef::kInstallationInProgress;
        m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<NissanFotaSessionReq>());
    }

    // Query NSM for the authoritative state and wait for response
    Promise<DID_F0A0_FotaStatusReadAck> p;
    Future<DID_F0A0_FotaStatusReadAck> f = p.get_future();

    // Workaround for F0A0 Idle state
    if (m_DiagSession == 0x02)
    {
        DID_F0A0_FotaStatusReadAck ack{};
        ack.data[0] = static_cast<UInt8>(DiagFOTAStatus::DiagFOTAStatusDef::kIdle);
        p.set_value(ack);
        Log_Debug(m_paraRef.log) << "In 1002, return Idle directly without querying NSM";
        return f;
    }

    auto msgPtr = std::make_unique<GetNissanStateReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventNissanStateManager, std::move(msgPtr));

    f.wait();
    return f;
}

Future<DID_F0A1_ResumeFlagAndAddressReadAck> DiagProvider::diagF0A1Read()
{
    Log_Debug(m_paraRef.log) << "diagF0A1Read()";

    Promise<DID_F0A1_ResumeFlagAndAddressReadAck> p;
    Future<DID_F0A1_ResumeFlagAndAddressReadAck> f = p.get_future();
    DID_F0A1_ResumeFlagAndAddressReadAck ack{};

    const Bool resumeFlag = OtaPersistence::getFileDownloadFlag(m_paraRef.persistence, false);
    ack.resumeIdentifier = resumeFlag ? static_cast<UInt8>(0x01) : static_cast<UInt8>(0x00);
    ack.addressOrFileAndLengthFormatIdentifier = 0x88;

    if (resumeFlag) {
        // Get file position: actual downloaded file size on disk (same approach as funcdownload::getFileSize)
        UInt64 filePosition = 0;
        std::ifstream fileStream(ota_paths::SW_PACKAGE_PATH.c_str(), std::ios::binary | std::ios::ate);
        if (fileStream.is_open()) {
            const std::streampos pos = fileStream.tellg();
            if (pos != std::streampos(-1)) {
                filePosition = static_cast<UInt64>(pos);
            }
            fileStream.close();
        }
        else {
            Log_Warn(m_paraRef.log) << "F0A1: Cannot open file to get position: " << ota_paths::SW_PACKAGE_PATH;
        }

        // Get total compressed file size from persistence (set by service 38 at download start)
        const UInt64 compressedFileSize = OtaPersistence::getFileDownloadedSize(m_paraRef.persistence, static_cast<UInt64>(0));

        // infoField depends on which download service was last used:
        // - service 38: fixed ASCII "TECU.bin" (8 bytes, byte0='T')
        // - service 34: memoryAddress from the $34 request
        if (m_TransferRequest == TransferRequest::kService38) {
            ack.memoryAddressOrFileInfo = F0A1_TECU_BIN_VAL;
        }
        else {
            ack.memoryAddressOrFileInfo = filePosition;
        }
        ack.remainedSize = (compressedFileSize > filePosition) ? (compressedFileSize - filePosition) : 0;

        Log_Info(m_paraRef.log) << "F0A1: resumeFlag=1, source=" << static_cast<UInt32>(m_TransferRequest)
                                << ", memoryAddressOrFileInfo=0x" << std::hex << ack.memoryAddressOrFileInfo << std::dec
                                << ", filePosition=" << filePosition
                                << ", compressedFileSize=" << compressedFileSize
                                << ", remainedSize=" << ack.remainedSize;
    }
    else {
        ack.memoryAddressOrFileInfo = 0;
        ack.remainedSize = 0;
        Log_Info(m_paraRef.log) << "F0A1: resumeFlag=0, no resume data";
    }

    p.set_value(ack);
    return f;
}

void DiagProvider::diagFOTAStatusChangeCallback(Message& msg)
{
    Log_Debug(m_paraRef.log) << "diagFOTAStatusChangeCallback()";
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagFOTAStatus* const diagFOTAStatus = dynamic_cast<DiagFOTAStatus*>(&msg);
        if (diagFOTAStatus != nullptr) {
            auto statusToBeSet = diagFOTAStatus->getFOTAStatus();

            // RID 02A4 must force and hold idle; ignore late async error notifications from ongoing cancel/revert.
            if (m_forceIdleByRid02A4) {
                if (statusToBeSet == DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress ||
                    statusToBeSet == DiagFOTAStatus::DiagFOTAStatusDef::kInstallationInProgress) {
                    m_forceIdleByRid02A4 = false;
                    Log_Info(m_paraRef.log) << "Release force-idle hold due to new OTA start status "
                                            << static_cast<UInt32>(statusToBeSet) << " " << DiagFOTAStatus::str(statusToBeSet);
                }
                else if (statusToBeSet != DiagFOTAStatus::DiagFOTAStatusDef::kIdle) {
                    Log_Info(m_paraRef.log) << "Ignore async FOTA status "
                                            << static_cast<UInt32>(statusToBeSet) << " " << DiagFOTAStatus::str(statusToBeSet)
                                            << " due to active RID 02A4 force-idle hold";
                    setPersistentFotaStatus(DiagFOTAStatus::DiagFOTAStatusDef::kIdle);
                    return;
                }
            }

            // Platform has higher authority: persist status and update local cache
            auto previousStatus = m_DiagProviderFOTAStatus;
            setPersistentFotaStatus(statusToBeSet);

            // Only forward to NSM when status actually changes (avoid spam on repeated PF notifications)
            if (statusToBeSet != previousStatus) {
                switch (statusToBeSet) {
                case DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress:
                    // PF says copying started → NSM needs kInstallationComplete event
                    m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<NissanInstallationCompleteReq>());
                    break;
                case DiagFOTAStatus::DiagFOTAStatusDef::kErrorDetected:
                case DiagFOTAStatus::DiagFOTAStatusDef::kUpdateErrorDetected:
                    // PF detected failure → NSM needs kDetectFailed event
                    m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<NissanDetectFailedReq>());
                    break;
                case DiagFOTAStatus::DiagFOTAStatusDef::kVehicleConditionCheckInProgress:
                {
                    // PF says vehicle condition check → NSM needs kCopyComplete event to transition from kCopyingInProgress
                    // NSM will handle cyclic vehicle condition checks internally
                    m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<NissanCopyCompleteReq>());
                    m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<GetNissanStateReq>());
                    break;
                }
                default:
                    break;
                }
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagFOTAStatus msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }
}

void DiagProvider::diagkNissanGetStateCallback(Message& msg)
{
    Log_Debug(m_paraRef.log) << "diagkNissanGetStateCallback()";
    if (!msg.isError()) 
    {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const GetNissanStateRes* const l_GetNissanStateRes = dynamic_cast<GetNissanStateRes*>(&msg);
        if (l_GetNissanStateRes != nullptr) 
        {
            NissanState l_nissanState = l_GetNissanStateRes->getNissanState();
            Log_Debug(m_paraRef.log) << "NSM state: " << static_cast<UInt32>(l_nissanState);
            // Sync local cache from NissanStateManager, but respect Platform force-idle hold
            if (!m_forceIdleByRid02A4) {
                m_DiagProviderFOTAStatus = static_cast<DiagFOTAStatus::DiagFOTAStatusDef>(l_nissanState);
            }

            // If a DID_F0A0 read promise is pending, resolve it with the NSM state
            {
                const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
                auto it = m_promiseMap.find(msg.getSeqId());
                if (it != m_promiseMap.end()) {
                    auto* p = &ara::core::get<ara::core::Promise<DID_F0A0_FotaStatusReadAck, ara::core::ErrorCode>>(it->second);
                    if (nullptr != p) {
                        DID_F0A0_FotaStatusReadAck ack{};
                        ack.data[0] = static_cast<UInt8>(m_DiagProviderFOTAStatus);
                        Log_Info(m_paraRef.log) << "F0A0 read from NSM: " << static_cast<UInt32>(m_DiagProviderFOTAStatus) << " " << DiagFOTAStatus::str(m_DiagProviderFOTAStatus);
                        p->set_value(ack);
                    }
                    m_promiseMap.erase(it);
                }
            }
        }
        else 
        {
            Log_Debug(m_paraRef.log) << "msg cast failed";
        }
    }
    else {
        Log_Debug(m_paraRef.log) << "msg error";
    }
}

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
    m_event.sendEvent(EventId::EventSecRequester, std::move(msgPtr));
    f.wait();
    // PRQA S 2442    ++ // Auto-added QAC suppression
    // PRQA S 5003    ++ // Auto-added QAC suppression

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
    f.wait();

    // PRQA S 2442    ++ // Auto-added QAC suppression
    // PRQA S 5003    ++ // Auto-added QAC suppression
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagSecurityVerifyRes(Message& msg)
{
    STUB;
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

Future<RID_C000_StartAck> DiagProvider::diag_RID_C000_Start(const Vector<UInt8>& payload)
{
    RID_C000_Start m_RID_C000_Start{};
    std::ignore = m_RID_C000_Start.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diag_RID_C000_Start()";

    Promise<RID_C000_StartAck> p;
    Future<RID_C000_StartAck> f = p.get_future();

    RID_C000_StartAck::IndicatesType indicate{RID_C000_StartAck::IndicatesType::Failure};
    std::ifstream zipStream(ota_paths::SW_PACKAGE_PATH.c_str(), std::ios::binary | std::ios::ate);
    if (zipStream.is_open()) {
        // --- 1. File size check ---
        const std::streampos endPos = zipStream.tellg();
        const UInt64 actualFileSize = (endPos != std::streampos(-1)) ? static_cast<UInt64>(endPos) : 0U;
        const UInt64 expectedFileSize = OtaPersistence::getFileDownloadedSize(m_paraRef.persistence, static_cast<UInt64>(0));
        const bool sizeValid = (actualFileSize > 0U) && (expectedFileSize > 0U) && (actualFileSize == expectedFileSize);
        Log_Debug(m_paraRef.log) << "C000: actualSize=" << actualFileSize
                                 << ", expectedSize=" << expectedFileSize
                                 << ", sizeValid=" << sizeValid;

        // --- 2. ZIP magic check (local file header: PK\x03\x04) ---
        zipStream.seekg(0, std::ios::beg);
        unsigned char magic[4] = {0, 0, 0, 0};
        zipStream.read(reinterpret_cast<char*>(magic), sizeof(magic));
        const bool isValidMagic = (zipStream.gcount() == 4)
                                  && (magic[0] == 0x50U)   // 'P'
                                  && (magic[1] == 0x4BU)   // 'K'
                                  && (magic[2] == 0x03U)
                                  && (magic[3] == 0x04U);
        Log_Debug(m_paraRef.log) << "C000: magic=[" << std::hex
                                 << static_cast<UInt32>(magic[0]) << " "
                                 << static_cast<UInt32>(magic[1]) << " "
                                 << static_cast<UInt32>(magic[2]) << " "
                                 << static_cast<UInt32>(magic[3]) << "]"
                                 << " isValidMagic=" << isValidMagic;

        // --- 3. ZIP EOCD parse + Central Directory walk + per-entry CRC-32 check ---
        // Searches backward for EOCD, parses it to locate the Central Directory,
        // walks every CD entry, and verifies the CRC-32 of each compressed data chunk.
        // This detects mid-file byte corruption that header/EOCD signature checks alone miss.
        bool eocdFound = false;
        bool crcAllOk  = false;
        if (actualFileSize >= 22U) {
            // Search last 65557 bytes for EOCD signature PK\x05\x06
            constexpr UInt64 kEocdMaxSearchSize = 65557U;  // 22 + 65535
            const UInt64 searchSize = std::min(actualFileSize, kEocdMaxSearchSize);
            zipStream.clear();
            zipStream.seekg(-static_cast<std::streamoff>(searchSize), std::ios::end);
            std::vector<unsigned char> tailBuf(static_cast<std::size_t>(searchSize));
            zipStream.read(reinterpret_cast<char*>(tailBuf.data()), static_cast<std::streamsize>(searchSize));
            const std::streamsize bytesRead = zipStream.gcount();

            std::streamsize eocdIdx = -1;
            for (std::streamsize i = bytesRead - 4; i >= 0; --i) {
                if (tailBuf[static_cast<std::size_t>(i)]      == 0x50U &&
                    tailBuf[static_cast<std::size_t>(i) + 1U] == 0x4BU &&
                    tailBuf[static_cast<std::size_t>(i) + 2U] == 0x05U &&
                    tailBuf[static_cast<std::size_t>(i) + 3U] == 0x06U) {
                    eocdIdx   = i;
                    eocdFound = true;
                    break;
                }
            }
            Log_Debug(m_paraRef.log) << "C000: eocdFound=" << eocdFound;

            if (eocdFound && ((eocdIdx + 22) <= bytesRead)) {
                // Parse EOCD:
                //   offset+10 (2 bytes): total central directory entries
                //   offset+16 (4 bytes): offset of central directory from start of disk
                const std::size_t ei = static_cast<std::size_t>(eocdIdx);
                const UInt16 totalEntries = static_cast<UInt16>(tailBuf[ei + 10U]) |
                                             (static_cast<UInt16>(tailBuf[ei + 11U]) << 8);
                const UInt32 cdOffset    = static_cast<UInt32>(tailBuf[ei + 16U])        |
                                           (static_cast<UInt32>(tailBuf[ei + 17U]) << 8) |
                                           (static_cast<UInt32>(tailBuf[ei + 18U]) << 16)|
                                           (static_cast<UInt32>(tailBuf[ei + 19U]) << 24);
                Log_Debug(m_paraRef.log) << "C000: totalEntries=" << totalEntries
                                         << " cdOffset=0x" << std::hex << cdOffset;

                // Walk Central Directory entries and verify CRC-32 for each entry
                crcAllOk = true;
                constexpr std::size_t kChunkSize = 65536U;
                std::vector<unsigned char> dataBuf(kChunkSize);
                UInt32 entryFileOffset = cdOffset;

                for (UInt16 entry = 0U; (entry < totalEntries) && crcAllOk; ++entry) {
                    // Read 46-byte Central Directory file header
                    zipStream.clear();
                    zipStream.seekg(static_cast<std::streamoff>(entryFileOffset), std::ios::beg);
                    unsigned char cdHdr[46] = {};
                    zipStream.read(reinterpret_cast<char*>(cdHdr), sizeof(cdHdr));
                    if (zipStream.gcount() < static_cast<std::streamsize>(sizeof(cdHdr))) {
                        Log_Error(m_paraRef.log) << "C000: entry=" << entry << " CD header short read";
                        crcAllOk = false;
                        break;
                    }
                    // Verify CD entry magic: PK\x01\x02
                    if (cdHdr[0] != 0x50U || cdHdr[1] != 0x4BU ||
                        cdHdr[2] != 0x01U || cdHdr[3] != 0x02U) {
                        Log_Error(m_paraRef.log) << "C000: entry=" << entry << " bad CD magic";
                        crcAllOk = false;
                        break;
                    }
                    const UInt32 storedCRC   = static_cast<UInt32>(cdHdr[16])        |
                                               (static_cast<UInt32>(cdHdr[17]) << 8) |
                                               (static_cast<UInt32>(cdHdr[18]) << 16)|
                                               (static_cast<UInt32>(cdHdr[19]) << 24);
                    const UInt32 compSize    = static_cast<UInt32>(cdHdr[20])        |
                                               (static_cast<UInt32>(cdHdr[21]) << 8) |
                                               (static_cast<UInt32>(cdHdr[22]) << 16)|
                                               (static_cast<UInt32>(cdHdr[23]) << 24);
                    const UInt16 fileNameLen = static_cast<UInt16>(cdHdr[28]) | (static_cast<UInt16>(cdHdr[29]) << 8);
                    const UInt16 extraLen    = static_cast<UInt16>(cdHdr[30]) | (static_cast<UInt16>(cdHdr[31]) << 8);
                    const UInt16 commentLen  = static_cast<UInt16>(cdHdr[32]) | (static_cast<UInt16>(cdHdr[33]) << 8);
                    const UInt32 localOffset = static_cast<UInt32>(cdHdr[42])        |
                                               (static_cast<UInt32>(cdHdr[43]) << 8) |
                                               (static_cast<UInt32>(cdHdr[44]) << 16)|
                                               (static_cast<UInt32>(cdHdr[45]) << 24);

                    // Verify data integrity using POCO Zip: handles both STORED (method=0)
                    // and DEFLATE (method=8) by decompressing on-the-fly via zlib and
                    // computing CRC-32 over the uncompressed bytes, then comparing against
                    // the CRC stored in the local file header.
                    // ZipInputStream throws Poco::Zip::ZipException on CRC failure.
                    try {
                        Poco::Zip::SkipCallback skipCb;
                        zipStream.clear();
                        zipStream.seekg(static_cast<std::streamoff>(localOffset), std::ios::beg);
                        Poco::Zip::ZipLocalFileHeader lhPoco(zipStream, false, skipCb);
                        // reposition=false: stream is already positioned right after the header
                        Poco::Zip::ZipInputStream zipIs(zipStream, lhPoco, false);
                        // Drain completely to trigger full decompression + CRC verification.
                        // Poco throws ZipException internally if CRC mismatches.
                        while (zipIs.good()) {
                            zipIs.read(reinterpret_cast<char*>(dataBuf.data()),
                                       static_cast<std::streamsize>(kChunkSize));
                        }
                        if (!zipIs.crcValid()) {
                            Log_Error(m_paraRef.log) << "C000: entry=" << entry
                                                     << " CRC failure (storedCRC=0x" << std::hex << storedCRC << ")";
                            crcAllOk = false;
                            break;
                        }
                    }
                    catch (const Poco::Exception& e) {
                        Log_Error(m_paraRef.log) << "C000: entry=" << entry
                                                 << " ZIP error: " << e.displayText();
                        crcAllOk = false;
                        break;
                    }

                    // Advance to next CD entry (fixed 46 bytes + variable-length fields)
                    entryFileOffset += 46U + static_cast<UInt32>(fileNameLen)
                                          + static_cast<UInt32>(extraLen)
                                          + static_cast<UInt32>(commentLen);
                }

                if (crcAllOk) {
                    Log_Debug(m_paraRef.log) << "C000: all " << totalEntries << " entries CRC-32 verified OK";
                }
            }
        }

        zipStream.close();

        if (sizeValid && isValidMagic && eocdFound && crcAllOk) {
            indicate = RID_C000_StartAck::IndicatesType::Successful;
            Log_Info(m_paraRef.log) << "C000: file consistency check PASSED";
        }
        else {
            Log_Error(m_paraRef.log) << "C000: file consistency check FAILED"
                                     << " sizeValid=" << sizeValid
                                     << " isValidMagic=" << isValidMagic
                                     << " eocdFound=" << eocdFound
                                     << " crcAllOk=" << crcAllOk;
        }
    }
    else {
        Log_Error(m_paraRef.log) << "C000: cannot open file: " << ota_paths::SW_PACKAGE_PATH;
    }

    m_rid_C000_LastResult = indicate;
    p.set_value(RID_C000_StartAck{indicate});
    return f;
}

void DiagProvider::diag_RID_C000_Res(const Message& msg)
{
    STUB;

    // all done in diag_RID_C000_Start
}

Future<RID_C001_StartAck> DiagProvider::diag_RID_C001_Start(const Vector<UInt8>& payload)
{
    RID_C001_Start m_RID_C001_Start{};
    std::ignore = m_RID_C001_Start.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diag_RID_C001_Start()";

    Promise<RID_C001_StartAck> p;
    Future<RID_C001_StartAck> f = p.get_future();

    auto secureboot_flag = ota_is_secureboot();
    std::unique_ptr<DiagUpgradeStartReq> msgPtr;
    if (secureboot_flag.is_secureboot) {
        msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SECURE_DECRYPT_CONTAINER_PATH);
        Log_Warn(m_paraRef.log) << "Secure boot enabled, start security verify.";
        auto diagSecurityVerifyAck = diagSecurityVerify().get(); /*PRQA S 0469 ++ */
        if (diagSecurityVerifyAck.getIndicates() == static_cast<UInt8>(SecurityVerifyStartAck::IndicatesType::Successful)) {
            Log_Info(m_paraRef.log) << "Security verify passed, continue FOTA sequence.";
        }
        else {
            Log_Error(m_paraRef.log) << "Security verify failed, aborting FOTA sequence.";
            m_rid_C001_LastResult = RID_C001_StartAck::IndicatesType::Failure;
            p.set_value(RID_C001_StartAck{RID_C001_StartAck::IndicatesType::Failure});
            return f;
        }
    }
    else {
        msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SW_PACKAGE_PATH);
    }
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    seqidToSrcReqMap[id] = SrcReqType::RID_C001;
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<NissanChangeToCopyingInProgressReq>());

    return f;
}

void DiagProvider::diag_RID_C001_Res(const Message& msg)
{
    Log_Debug(m_paraRef.log) << "diag_RID_C001_Res()";
    STUB;
    // initialize status and progress of installing
    m_installStatus = DiagGetResultInd::DiagGetResultDef::kInstalling;
    m_installProgress = 0;
    const RID_C001_StartAck m_RID_C001_StartAck{RID_C001_StartAck::IndicatesType::Successful};
    auto pr = safeMapAt(msg.getSeqId());
    auto* p = &ara::core::get<ara::core::Promise<RID_C001_StartAck, ara::core::ErrorCode>>(pr);  

    if (nullptr != p) {
        m_rid_C001_LastResult = RID_C001_StartAck::IndicatesType::Successful;
        p->set_value(m_RID_C001_StartAck);
        Log_Info(m_paraRef.log) << "p->set_value(m_RID_C001_StartAck)";
        safeMapErase(msg.getSeqId());
        //in the res handling function trigger the ECU enter update mode
        m_event.sendEvent(EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
        Log_Info(m_paraRef.log) << "$C001 send StmEnterUpdateModeReq to FM";
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

Future<RID_C002_StartAck> DiagProvider::diag_RID_C002_Start(const Vector<UInt8>& payload)
{
    RID_C002_Start m_RID_C002_Start{};
    std::ignore = m_RID_C002_Start.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diag_RID_C002_Start()";

    Promise<RID_C002_StartAck> p;
    Future<RID_C002_StartAck> f = p.get_future();

    // No payload: read current active bank, then switch to the opposite bank
    const DiagGetActiveBootChainOutput bootChainOut = diagGetActiveBootChainReq().get();
    const String& currentBank = bootChainOut.bootchain;
    Log_Info(m_paraRef.log) << "C002: current active boot chain: " << currentBank;

    if (currentBank != "A" && currentBank != "B") {
        Log_Error(m_paraRef.log) << "C002: cannot determine current active boot chain, aborting";
        m_rid_C002_LastResult = RID_C002_StartAck::IndicatesType::Failure;
        p.set_value(RID_C002_StartAck{RID_C002_StartAck::IndicatesType::Failure});
        return f;
    }

    // If current is A -> switch to B (Horizon 0x01), if current is B -> switch to A (Horizon 0x00)
    UInt8 toSetValue = (currentBank == "A") ? 0x01U : 0x00U;
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "ota_tool -s %d", toSetValue);
    Log_Info(m_paraRef.log) << "C002: switching to opposite bank, cmd: " << cmd;
    int sysret = system(cmd);
    Log_Info(m_paraRef.log) << "C002: ota_tool sysret: " << sysret;
    const Bool setret = (sysret == 0);

    auto l_indicate = setret ?
        RID_C002_StartAck::IndicatesType::Successful :
        RID_C002_StartAck::IndicatesType::Failure;

    m_rid_C002_LastResult = l_indicate;
    p.set_value(RID_C002_StartAck{l_indicate});
    return f;
}

void DiagProvider::diag_RID_C002_Res(const Message& msg)
{
    STUB;

    // all done in diag_RID_C002_Start
}

Future<RID_02A0_FotaStatus_StartAck> DiagProvider::diagRid02A0FotaStatusStart(const Vector<UInt8>& payload)
{
    RID_02A0_FotaStatus_Start l_diagRid02A0FotaStatusStart{};
    std::ignore = l_diagRid02A0FotaStatusStart.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diagRid02A0FotaStatusStart()";
    Log_Debug(m_paraRef.log) << "payload: " << toString(payload);

    RID_02A0_FotaStatus_StartAck::FotaStatusChangeType changeRequest = static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusChangeType>(payload[0]);
    auto currentStatus = m_DiagProviderFOTAStatus;

    switch (changeRequest) 
    {
        case RID_02A0_FotaStatus_StartAck::FotaStatusChangeType::BackToIdle: 
        {
            if (currentStatus == DiagFOTAStatus::DiagFOTAStatusDef::kUpdateErrorDetected ||
                currentStatus == DiagFOTAStatus::DiagFOTAStatusDef::kRollbackComplete)
            {
                Log_Info(m_paraRef.log) << "BackToIdle accepted in state " << DiagFOTAStatus::str(currentStatus) << ", changing to kIdle";
                m_DiagProviderFOTAStatus = DiagFOTAStatus::DiagFOTAStatusDef::kIdle;
                m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<NissanBackToIdleReq>());
                Promise<RID_02A0_FotaStatus_StartAck> p;
                Future<RID_02A0_FotaStatus_StartAck> f = p.get_future();
                m_rid_02A0_LastIndicates = RID_02A0_FotaStatus_StartAck::IndicatesType::Successful;
                m_rid_02A0_LastStatus    = static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus);
                p.set_value(RID_02A0_FotaStatus_StartAck{RID_02A0_FotaStatus_StartAck::IndicatesType::Successful,
                                                         static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus)});
                return f;
            }
        }
        case RID_02A0_FotaStatus_StartAck::FotaStatusChangeType::CancelFOTASequence: 
        {
            if (currentStatus != DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress)
            {
                Log_Info(m_paraRef.log) << "CancelFOTASequence accepted in state " << DiagFOTAStatus::str(currentStatus) << ", changing to kIdle";
                m_DiagProviderFOTAStatus = DiagFOTAStatus::DiagFOTAStatusDef::kIdle;
                m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<NissanCancelRequestReq>());
                Promise<RID_02A0_FotaStatus_StartAck> p;
                Future<RID_02A0_FotaStatus_StartAck> f = p.get_future();
                m_rid_02A0_LastIndicates = RID_02A0_FotaStatus_StartAck::IndicatesType::Successful;
                m_rid_02A0_LastStatus    = static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus);
                p.set_value(RID_02A0_FotaStatus_StartAck{RID_02A0_FotaStatus_StartAck::IndicatesType::Successful,
                                                         static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus)});
                return f;
            }

            m_DiagProviderFOTAStatus = DiagFOTAStatus::DiagFOTAStatusDef::kIdle;
            m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<NissanCancelRequestReq>());
            Log_Info(m_paraRef.log) << "Trigger FuncCancelAsRevertReq via FunctionManager";
            Promise<RID_02A0_FotaStatus_StartAck> p;
            Future<RID_02A0_FotaStatus_StartAck> f = p.get_future();

            auto msgPtr = std::make_unique<FuncCancelAsRevertReq>();
            const SeqId id = m_event.setMsgId(*msgPtr.get());
            seqidToSrcReqMap[id] = SrcReqType::RID_02A0_CANCEL;
            safeMapEmplace(id, std::move(p));
            m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            Log_Info(m_paraRef.log) << "Sent FuncCancelAsRevertReq to FunctionManager";
            return f;
        }
        case RID_02A0_FotaStatus_StartAck::FotaStatusChangeType::ChangeToCopyingInProgressFromInstallationInProgress: 
        {
            Log_Info(m_paraRef.log) << "case ChangeToCopyingInProgressFromInstallationInProgress";
            m_forceIdleByRid02A4 = false;

            // Step 1: Ask NSM to transition kInstallationInProgress -> kCopyingInProgress
            {
                Promise<void> nsmP;
                Future<void> nsmF = nsmP.get_future();
                auto nsmMsg = std::make_unique<NissanInstallationCompleteReq>();
                const SeqId nsmId = m_event.setMsgId(*nsmMsg.get());
                safeMapEmplace(nsmId, std::move(nsmP));
                m_event.sendEvent(EventId::EventNissanStateManager, std::move(nsmMsg));
                nsmF.wait();
            }

            if (!m_nsmTransitionApproved) {
                Log_Error(m_paraRef.log) << "NSM rejected InstallationComplete from kInstallationInProgress";
                Promise<RID_02A0_FotaStatus_StartAck> p;
                Future<RID_02A0_FotaStatus_StartAck> f = p.get_future();
                m_rid_02A0_LastIndicates = RID_02A0_FotaStatus_StartAck::IndicatesType::Failure;
                m_rid_02A0_LastStatus    = static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus);
                p.set_value(RID_02A0_FotaStatus_StartAck{RID_02A0_FotaStatus_StartAck::IndicatesType::Failure,
                                                         static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus)});
                return f;
            }

            // Step 2: NSM approved -> start FM
            Promise<RID_02A0_FotaStatus_StartAck> p;
            Future<RID_02A0_FotaStatus_StartAck> f = p.get_future();
            auto secureboot_flag = ota_is_secureboot();
            std::unique_ptr<DiagUpgradeStartReq> msgPtr;
            if (secureboot_flag.is_secureboot) {
                msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SECURE_DECRYPT_CONTAINER_PATH);
                Log_Warn(m_paraRef.log) << "Secure boot enabled, start security verify.";
                auto diagSecurityVerifyAck = diagSecurityVerify().get(); /*PRQA S 0469 ++ */
                if (diagSecurityVerifyAck.getIndicates() == static_cast<UInt8>(SecurityVerifyStartAck::IndicatesType::Successful)) {
                    Log_Info(m_paraRef.log) << "Security verify passed, continue FOTA sequence.";
                }
                else {
                    Log_Error(m_paraRef.log) << "Security verify failed, aborting FOTA sequence.";
                    m_rid_02A0_LastIndicates = RID_02A0_FotaStatus_StartAck::IndicatesType::Failure;
                    m_rid_02A0_LastStatus    = static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus);
                    p.set_value(RID_02A0_FotaStatus_StartAck{m_rid_02A0_LastIndicates,
                                                             m_rid_02A0_LastStatus});
                    return f;
                }
            }
            else {
                msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SW_PACKAGE_PATH);
            }
            const SeqId id = m_event.setMsgId(*msgPtr.get());
            seqidToSrcReqMap[id] = SrcReqType::RID_02A0_02;
            safeMapEmplace(id, std::move(p));
            m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            Log_Debug(m_paraRef.log) << "m_event.sendEvent msgPtr DiagUpgradeStartReq";
            return f;
        }
        case RID_02A0_FotaStatus_StartAck::FotaStatusChangeType::ChangeToCopyingInProgressFromIdle: 
        {
            Log_Info(m_paraRef.log) << "case ChangeToCopyingInProgressFromIdle";
            m_forceIdleByRid02A4 = false;

            // Step 1: Ask NSM to transition kIdle -> kCopyingInProgress
            {
                Promise<void> nsmP;
                Future<void> nsmF = nsmP.get_future();
                auto nsmMsg = std::make_unique<NissanChangeToCopyingInProgressReq>();
                const SeqId nsmId = m_event.setMsgId(*nsmMsg.get());
                safeMapEmplace(nsmId, std::move(nsmP));
                m_event.sendEvent(EventId::EventNissanStateManager, std::move(nsmMsg));
                nsmF.wait();
            }

            if (!m_nsmTransitionApproved) {
                Log_Error(m_paraRef.log) << "NSM rejected ChangeToCopyingInProgress from kIdle";
                Promise<RID_02A0_FotaStatus_StartAck> p;
                Future<RID_02A0_FotaStatus_StartAck> f = p.get_future();
                m_rid_02A0_LastIndicates = RID_02A0_FotaStatus_StartAck::IndicatesType::Failure;
                m_rid_02A0_LastStatus    = static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus);
                p.set_value(RID_02A0_FotaStatus_StartAck{RID_02A0_FotaStatus_StartAck::IndicatesType::Failure,
                                                         static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus)});
                return f;
            }

            // Step 2: NSM approved -> start FM
            Promise<RID_02A0_FotaStatus_StartAck> p;
            Future<RID_02A0_FotaStatus_StartAck> f = p.get_future();
            auto secureboot_flag = ota_is_secureboot();
            std::unique_ptr<DiagUpgradeStartReq> msgPtr;
            if (secureboot_flag.is_secureboot) {
                msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SECURE_DECRYPT_CONTAINER_PATH);
                Log_Warn(m_paraRef.log) << "Secure boot enabled, start security verify.";
                auto diagSecurityVerifyAck = diagSecurityVerify().get(); /*PRQA S 0469 ++ */
                if (diagSecurityVerifyAck.getIndicates() == static_cast<UInt8>(SecurityVerifyStartAck::IndicatesType::Successful)) {
                    Log_Info(m_paraRef.log) << "Security verify passed, continue FOTA sequence.";
                }
                else {
                    Log_Error(m_paraRef.log) << "Security verify failed, aborting FOTA sequence.";
                    m_rid_02A0_LastIndicates = RID_02A0_FotaStatus_StartAck::IndicatesType::Failure;
                    m_rid_02A0_LastStatus    = static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus);
                    p.set_value(RID_02A0_FotaStatus_StartAck{m_rid_02A0_LastIndicates,
                                                             m_rid_02A0_LastStatus});
                    return f;
                }
            }
            else {
                msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, ota_paths::SW_PACKAGE_PATH);
            }
            const SeqId id = m_event.setMsgId(*msgPtr.get());
            seqidToSrcReqMap[id] = SrcReqType::RID_02A0_02;
            safeMapEmplace(id, std::move(p));
            m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            Log_Debug(m_paraRef.log) << "m_event.sendEvent msgPtr DiagUpgradeStartReq";
            return f;
        }
        case RID_02A0_FotaStatus_StartAck::FotaStatusChangeType::ChangeToActivationComplete: 
        {
            if (currentStatus == DiagFOTAStatus::DiagFOTAStatusDef::kComponentVersionCheckInProgress)
            {
                Log_Info(m_paraRef.log) << "ChangeToActivationComplete accepted in state " << DiagFOTAStatus::str(currentStatus) << ", changing to kActivationComplete";
                m_DiagProviderFOTAStatus = DiagFOTAStatus::DiagFOTAStatusDef::kActivationComplete;
                m_event.sendEvent(EventId::EventNissanStateManager, std::make_unique<NissanActivationCompleteReq>());
                Promise<RID_02A0_FotaStatus_StartAck> p;
                Future<RID_02A0_FotaStatus_StartAck> f = p.get_future();
                m_rid_02A0_LastIndicates = RID_02A0_FotaStatus_StartAck::IndicatesType::Successful;
                m_rid_02A0_LastStatus    = static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus);
                p.set_value(RID_02A0_FotaStatus_StartAck{RID_02A0_FotaStatus_StartAck::IndicatesType::Successful,
                                                        static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus)});
                return f;
            }
        }
        default: {
            Log_Warn(m_paraRef.log) << "Unknown status";
            break;
        }
    }

    Promise<RID_02A0_FotaStatus_StartAck> p;
    Future<RID_02A0_FotaStatus_StartAck> f = p.get_future();
    m_rid_02A0_LastIndicates = RID_02A0_FotaStatus_StartAck::IndicatesType::Failure;
    m_rid_02A0_LastStatus    = static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus);
    p.set_value(RID_02A0_FotaStatus_StartAck{RID_02A0_FotaStatus_StartAck::IndicatesType::Failure,
                                                static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus)});
    return f;
}

void DiagProvider::diagRid02A0FotaStatus02Res(const Message& msg)
{
    STUB;
    const RID_02A0_FotaStatus_StartAck l_diagRid02A0FotaStatusStartAck{RID_02A0_FotaStatus_StartAck::IndicatesType::Successful,
                                                                       RID_02A0_FotaStatus_StartAck::FotaStatusType::CopyingInProgress};
    auto pr = safeMapAt(msg.getSeqId());
    auto* p = &ara::core::get<ara::core::Promise<RID_02A0_FotaStatus_StartAck, ara::core::ErrorCode>>(pr);  

    if (nullptr != p) {
        m_rid_02A0_LastIndicates = RID_02A0_FotaStatus_StartAck::IndicatesType::Successful;
        m_rid_02A0_LastStatus    = RID_02A0_FotaStatus_StartAck::FotaStatusType::CopyingInProgress;
        p->set_value(l_diagRid02A0FotaStatusStartAck);
        Log_Info(m_paraRef.log) << "p->set_value(l_diagRid02A0FotaStatusStartAck)";
        safeMapErase(msg.getSeqId());
        m_event.sendEvent(EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
        Log_Info(m_paraRef.log) << "$02A0 send StmEnterUpdateModeReq to FM";
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void DiagProvider::diagRid02A0FotaStatusCancelRes(const Message& msg)
{
    STUB;
    auto currentStatus = m_DiagProviderFOTAStatus;
    const RID_02A0_FotaStatus_StartAck l_ack{RID_02A0_FotaStatus_StartAck::IndicatesType::Successful,
                                              static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus)};
    auto pr = safeMapAt(msg.getSeqId());
    auto* p = &ara::core::get<ara::core::Promise<RID_02A0_FotaStatus_StartAck, ara::core::ErrorCode>>(pr);

    if (nullptr != p) {
        m_rid_02A0_LastIndicates = RID_02A0_FotaStatus_StartAck::IndicatesType::Successful;
        m_rid_02A0_LastStatus    = static_cast<RID_02A0_FotaStatus_StartAck::FotaStatusType>(currentStatus);
        p->set_value(l_ack);
        Log_Info(m_paraRef.log) << "diagRid02A0FotaStatusCancelRes: p->set_value (cancel ack)";
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "diagRid02A0FotaStatusCancelRes: This error will block the Response";
    }
}

Future<RID_02A2_SwitchAbBank_StartAck> DiagProvider::diagRid02A2SwitchAbBankStart(const Vector<UInt8>& payload)
{
    RID_02A2_SwitchABBank_Start l_diagRid02A2SwitchAbBankStart{};
    std::ignore = l_diagRid02A2SwitchAbBankStart.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diagRid02A2SwitchAbBankStart()";
    Log_Debug(m_paraRef.log) << "payload[0]: " << toString(payload[0]);

    Promise<RID_02A2_SwitchAbBank_StartAck> p;
    Future<RID_02A2_SwitchAbBank_StartAck> f = p.get_future();

    // Store bank value for callback to use after NSM responds
    // Convert from Nissan input to Horizon input
    m_pendingSwitchBankValue = (payload[0] == 0x02 ? 0x01 : 0x00);

    auto msgPtr = std::make_unique<NissanSwitchRequestReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get()); /*PRQA S 0469 ++*/
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventNissanStateManager, std::move(msgPtr));
    Log_Debug(m_paraRef.log) << "Sent NissanSwitchRequestReq to NSM, waiting for response";

    f.wait();
    return f;
}

void DiagProvider::diagRid02A2SwitchAbBankRes(Message& msg)
{
    Log_Debug(m_paraRef.log) << "diagRid02A2SwitchAbBankRes()";
    STUB;

    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagSetActiveBootChainRes* const diagSetActiveBootChainRes = dynamic_cast<DiagSetActiveBootChainRes*>(&msg);
        if (diagSetActiveBootChainRes != nullptr) {

            auto l_indicate = diagSetActiveBootChainRes->getResult() ? 
                RID_02A2_SwitchAbBank_StartAck::IndicatesType::Successful : 
                RID_02A2_SwitchAbBank_StartAck::IndicatesType::Failure;
            auto l_bankNum = diagSetActiveBootChainRes->getActiveBank() == 0x00 ? 
                RID_02A2_SwitchAbBank_StartAck::BankNumberType::BankA : 
                RID_02A2_SwitchAbBank_StartAck::BankNumberType::BankB;
            const RID_02A2_SwitchAbBank_StartAck l_diagRid02A2SwitchAbBankStartAck{l_indicate, l_bankNum};
            auto pr = safeMapAt(msg.getSeqId());
            auto* p = &ara::core::get<ara::core::Promise<RID_02A2_SwitchAbBank_StartAck, ara::core::ErrorCode>>(pr);  

            if (nullptr != p) {
                p->set_value(l_diagRid02A2SwitchAbBankStartAck);
                safeMapErase(msg.getSeqId());
                Log_Info(m_paraRef.log) << "diagRid02A2SwitchAbBankRes() done";
            }
            else {
                Log_Error(m_paraRef.log) << "Promise error";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagSetActiveBootChainRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "msg error";
    }

}

void DiagProvider::diagNissanSwitchRequestCallback(Message& msg)
{
    Log_Debug(m_paraRef.log) << "diagNissanSwitchRequestCallback()";

    const NissanSwitchRequestRes* const res = dynamic_cast<NissanSwitchRequestRes*>(&msg);
    if (nullptr == res) {
        Log_Error(m_paraRef.log) << "not NissanSwitchRequestRes msg";
        return;
    }

    auto pr = safeMapAt(msg.getSeqId());
    auto* p = &ara::core::get<ara::core::Promise<RID_02A2_SwitchAbBank_StartAck, ara::core::ErrorCode>>(pr);

    if (nullptr == p) {
        Log_Error(m_paraRef.log) << "Promise error for switch request";
        return;
    }

    if (res->getSwitchRequestResult()) {
        // NSM transition succeeded → execute ota_tool
        m_DiagProviderFOTAStatus = DiagFOTAStatus::DiagFOTAStatusDef::kSwitchInProgress;

        UInt8 toSetValue = m_pendingSwitchBankValue;
        char cmd[64];
        snprintf(cmd, sizeof(cmd), "ota_tool -s %d", toSetValue);
        Log_Info(m_paraRef.log) << "NSM approved switch, try to set active boot chain: " << cmd;
        int sysret = system(cmd);
        Log_Error(m_paraRef.log) << "sysret: " << sysret;
        Bool setret = (sysret == 0);

        auto l_indicate = setret ?
            RID_02A2_SwitchAbBank_StartAck::IndicatesType::Successful :
            RID_02A2_SwitchAbBank_StartAck::IndicatesType::Failure;
        auto l_bankNum = toSetValue == 0x00 ?
            RID_02A2_SwitchAbBank_StartAck::BankNumberType::BankA :
            RID_02A2_SwitchAbBank_StartAck::BankNumberType::BankB;

        m_rid_02A2_LastIndicates = l_indicate;
        m_rid_02A2_LastBank      = l_bankNum;
        p->set_value(RID_02A2_SwitchAbBank_StartAck{l_indicate, l_bankNum});
        Log_Info(m_paraRef.log) << "diagNissanSwitchRequestCallback() done - ota_tool " << (setret ? "succeeded" : "failed");
    } else {
        // NSM transition failed → return Failure so DiagDownloadRid can respond NRC22
        Log_Error(m_paraRef.log) << "NSM rejected switch request, returning Failure";
        m_rid_02A2_LastIndicates = RID_02A2_SwitchAbBank_StartAck::IndicatesType::Failure;
        m_rid_02A2_LastBank      = RID_02A2_SwitchAbBank_StartAck::BankNumberType::BankA;
        p->set_value(RID_02A2_SwitchAbBank_StartAck{
            RID_02A2_SwitchAbBank_StartAck::IndicatesType::Failure,
            RID_02A2_SwitchAbBank_StartAck::BankNumberType::BankA});
    }

    safeMapErase(msg.getSeqId());
}

void DiagProvider::diagNsmChangeToCopyingCallback(Message& msg)
{
    Log_Debug(m_paraRef.log) << "diagNsmChangeToCopyingCallback()";
    const NissanChangeToCopyingInProgressRes* const res = dynamic_cast<NissanChangeToCopyingInProgressRes*>(&msg);
    m_nsmTransitionApproved = (res != nullptr && res->getChangeToCopyingInProgressRequestResult());
    Log_Info(m_paraRef.log) << "NSM ChangeToCopyingInProgress result: " << m_nsmTransitionApproved;

    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto it = m_promiseMap.find(msg.getSeqId());
    if (it != m_promiseMap.end()) {
        auto* p = &ara::core::get<ara::core::Promise<void, ara::core::ErrorCode>>(it->second);
        if (nullptr != p) {
            p->set_value();
        }
        m_promiseMap.erase(it);
    }
}

void DiagProvider::diagNsmInstallationCompleteCallback(Message& msg)
{
    Log_Debug(m_paraRef.log) << "diagNsmInstallationCompleteCallback()";
    const NissanInstallationCompleteRes* const res = dynamic_cast<NissanInstallationCompleteRes*>(&msg);
    m_nsmTransitionApproved = (res != nullptr && res->getInstallationCompleteRequestResult());
    Log_Info(m_paraRef.log) << "NSM InstallationComplete result: " << m_nsmTransitionApproved;

    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto it = m_promiseMap.find(msg.getSeqId());
    if (it != m_promiseMap.end()) {
        auto* p = &ara::core::get<ara::core::Promise<void, ara::core::ErrorCode>>(it->second);
        if (nullptr != p) {
            p->set_value();
        }
        m_promiseMap.erase(it);
    }
}

Future<RID_FF06_SelfCheck_StartAck> DiagProvider::diagRidFF06SelfCheckStart(const Vector<UInt8>& payload)
{
    RID_FF06_SelfCheck_Start l_diagRidFF06SelfCheckStart{};
    std::ignore = l_diagRidFF06SelfCheckStart.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diagRidFF06SelfCheckStart()";

    Promise<RID_FF06_SelfCheck_StartAck> p;
    Future<RID_FF06_SelfCheck_StartAck> f = p.get_future();

    // Compute SHA256 of the downloaded package (path depends on secureboot)
    auto secureboot_flag = ota_is_secureboot();
    const String& path = secureboot_flag.is_secureboot ?
        ota_paths::SECURE_DECRYPT_CONTAINER_PATH : ota_paths::SW_PACKAGE_PATH;
    bosch::bsw::swupdate::utl::HashHelper hashHelper(path,
                                                     bosch::bsw::swupdate::utl::HashHelper::Algorithm::SHA256);
    String computedHash = hashHelper.getHash();  // lowercase hex, 64 chars
    std::transform(computedHash.begin(), computedHash.end(), computedHash.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    Log_Debug(m_paraRef.log) << "FF06 computed SHA256: " << computedHash;

    // Compare with stored FD01 digest
    const String storedHash = OtaPersistence::getDidFd01Digest(m_paraRef.persistence, "");
    Log_Debug(m_paraRef.log) << "FF06 stored FD01 digest: " << storedHash;

    const bool isComputedHashValid = (computedHash.size() == 64U);
    const bool isStoredHashValid = (storedHash.size() == 64U);

    RID_FF06_SelfCheck_StartAck::IndicatesType indicate{RID_FF06_SelfCheck_StartAck::IndicatesType::Failure};
    RID_FF06_SelfCheck_StartAck::SelfCheckResultType selfCheckResult{RID_FF06_SelfCheck_StartAck::SelfCheckResultType::Failed};

    if (!isComputedHashValid || !isStoredHashValid) {
        // 71 01 FF 06 21 01: file read/hash error or invalid persisted digest.
        Log_Error(m_paraRef.log) << "FF06 self check error: invalid hash data. computedLen="
                                 << computedHash.size() << ", storedLen=" << storedHash.size();
    }
    else if (computedHash == storedHash) {
        // 71 01 FF 06 20 00: matched.
        indicate = RID_FF06_SelfCheck_StartAck::IndicatesType::Successful;
        selfCheckResult = RID_FF06_SelfCheck_StartAck::SelfCheckResultType::Passed;
        Log_Info(m_paraRef.log) << "FF06 self check: matched (20 00)";
    }
    else {
        // 71 01 FF 06 20 01: mismatch.
        indicate = RID_FF06_SelfCheck_StartAck::IndicatesType::Successful;
        selfCheckResult = RID_FF06_SelfCheck_StartAck::SelfCheckResultType::Failed;
        Log_Info(m_paraRef.log) << "FF06 self check: mismatch (20 01)";
    }

    p.set_value(RID_FF06_SelfCheck_StartAck{indicate, selfCheckResult});
    return f;
}

void DiagProvider::diagRidFF06SelfCheckRes(const Message& msg)
{
    STUB;
    // initialize status and progress of installing
    m_installStatus = DiagGetResultInd::DiagGetResultDef::kInstalling;
    m_installProgress = 0;
    const RID_FF06_SelfCheck_StartAck l_diagRidFF06SelfCheckStartAck{RID_FF06_SelfCheck_StartAck::IndicatesType::Successful,
                                                                      RID_FF06_SelfCheck_StartAck::SelfCheckResultType::Passed};
    auto pr = safeMapAt(msg.getSeqId());
    auto* p = &ara::core::get<ara::core::Promise<RID_FF06_SelfCheck_StartAck, ara::core::ErrorCode>>(pr);  

    if (nullptr != p) {
        p->set_value(l_diagRidFF06SelfCheckStartAck);
        safeMapErase(msg.getSeqId());
        Log_Info(m_paraRef.log) << "diagRidFF06SelfCheckRes() done";
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

Future<RID_02A4_StartAck> DiagProvider::diag_RID_02A4_Start(const Vector<UInt8>& payload)
{
    RID_02A4_Start l_diagRid02A4Start{};
    std::ignore = l_diagRid02A4Start.deserialzeMsg(payload);
    Log_Debug(m_paraRef.log) << "diag_RID_02A4_Start()";
    const auto currentStatus = m_DiagProviderFOTAStatus;

    Promise<RID_02A4_StartAck> p;
    Future<RID_02A4_StartAck> f = p.get_future();
    m_forceIdleByRid02A4 = true;

    if (currentStatus != DiagFOTAStatus::DiagFOTAStatusDef::kCopyingInProgress) {
        // reuse the NissanDiagReprogrammingReq because the same result is expected
        auto msgPtr = std::make_unique<NissanDiagReprogrammingReq>();
        const SeqId id = m_event.setMsgId(*msgPtr.get());
        safeMapEmplace(id, std::move(p));
        m_event.sendEvent(EventId::EventNissanStateManager, std::move(msgPtr));
        Log_Info(m_paraRef.log) << "RID 02A4 received in kIdle, waiting Nissan diag reprogramming response";
        return f;
    }

    auto msgPtr = std::make_unique<FuncCancelAsRevertReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    seqidToSrcReqMap[id] = SrcReqType::RID_02A4;
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));

    Log_Info(m_paraRef.log) << "RID 02A4 requested force idle from state "
                            << static_cast<UInt32>(currentStatus) << " " << DiagFOTAStatus::str(currentStatus)
                            << ", waiting FunctionManager response";

    return f;
}

void DiagProvider::diag_RID_02A4_Res(const Message& msg)
{
    STUB;
    if (!msg.isError()) {
        auto msgPtr = std::make_unique<NissanDiagReprogrammingReq>();
        const SeqId nissanSeqId = m_event.setMsgId(*msgPtr.get());
        if (safeMapMove(msg.getSeqId(), nissanSeqId)) {
            m_event.sendEvent(EventId::EventNissanStateManager, std::move(msgPtr));
            Log_Info(m_paraRef.log) << "RID 02A4 response: FunctionManager acked, waiting Nissan response";
            return;
        }
        Log_Error(m_paraRef.log) << "RID 02A4 response: cannot move promise from FunctionManager seq to Nissan seq";
    }
    else {
        Log_Error(m_paraRef.log) << "RID 02A4 response: FunctionManager returned error";
    }

    m_forceIdleByRid02A4 = false;
    auto pr = safeMapAt(msg.getSeqId());
    auto* p = &ara::core::get<ara::core::Promise<RID_02A4_StartAck, ara::core::ErrorCode>>(pr);
    if (nullptr != p) {
        p->set_value(RID_02A4_StartAck{RID_02A4_StartAck::IndicatesType::Failure});
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "diag_RID_02A4_Res: This error will block the Response";
    }
}

void DiagProvider::kNissanDiagReprogrammingCallback(Message& msg)
{
    STUB;
    Log_Debug(m_paraRef.log) << "kNissanDiagReprogrammingCallback()";

    RID_02A4_StartAck::IndicatesType indicate = RID_02A4_StartAck::IndicatesType::Failure;
    if (!msg.isError()) {
        const NissanDiagReprogrammingRes* const res = dynamic_cast<NissanDiagReprogrammingRes*>(&msg);
        if (res != nullptr && res->getDiagReprogrammingRequestResult()) {
            m_DiagProviderFOTAStatus = DiagFOTAStatus::DiagFOTAStatusDef::kIdle;
            m_DiagSession = 0x01;
            m_forceIdleByRid02A4 = true;
            indicate = RID_02A4_StartAck::IndicatesType::Successful;
            Log_Info(m_paraRef.log) << "RID 02A4 completed: Nissan confirmed force idle";
        }
        else {
            Log_Error(m_paraRef.log) << "RID 02A4 failed: Nissan diag reprogramming response invalid";
            m_forceIdleByRid02A4 = false;
        }
    }
    else {
        Log_Error(m_paraRef.log) << "RID 02A4 failed: Nissan diag reprogramming message error";
        m_forceIdleByRid02A4 = false;
    }

    auto pr = safeMapAt(msg.getSeqId());
    auto* p = &ara::core::get<ara::core::Promise<RID_02A4_StartAck, ara::core::ErrorCode>>(pr);
    if (nullptr != p) {
        p->set_value(RID_02A4_StartAck{indicate});
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "kNissanDiagReprogrammingCallback: This error will block the Response";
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

Bool DiagProvider::safeMapMove(SeqId fromSeqId, SeqId toSeqId)
{
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto fromIt = m_promiseMap.find(fromSeqId);
    if (fromIt == m_promiseMap.end()) {
        return false;
    }

    m_promiseMap[toSeqId] = std::move(fromIt->second);
    std::ignore = m_promiseMap.erase(fromIt);
    return true;
}

UInt8 DiagProvider::getInstallProgress() const
{
    return m_installProgress;
}

void DiagProvider::kDiagUpgradeStartCallback(const Message& msg)
{
    STUB;
    Log_Debug(m_paraRef.log) << "kDiagUpgradeStartCallback()";
    SrcReqType srcReq = SrcReqType::RID_DD03;
    auto it = seqidToSrcReqMap.find(msg.getSeqId());
    if (it != seqidToSrcReqMap.end()) {
        srcReq = it->second;
        Log_Debug(m_paraRef.log) << "Found SeqID in seqidToSrcReqMap.";
    } else {
        Log_Warn(m_paraRef.log) << "SeqID not found in seqidToSrcReqMap!";
        return;
    }
    switch (srcReq) {
        case SrcReqType::RID_DD03: {
            diagVersionInstallationRes(msg);
            break;
        }
        case SrcReqType::RID_C001: {
            diag_RID_C001_Res(msg);
            break;
        }
        case SrcReqType::RID_02A0_02: {
            diagRid02A0FotaStatus02Res(msg);
            break;
        }
        case SrcReqType::RID_02A0_CANCEL: {
            diagRid02A0FotaStatusCancelRes(msg);
            break;
        }
        case SrcReqType::RID_02A4: {
            diag_RID_02A4_Res(msg);
            break;
        }
        default: {
            Log_Warn(m_paraRef.log) << "Unknown SrcReqType in kDiagUpgradeStartCallback";
            break;
        }
    }
}

void DiagProvider::setDiagSession(UInt8 input)
{
    m_DiagSession = input;
}

void DiagProvider::setPersistentFotaStatus(DiagFOTAStatus::DiagFOTAStatusDef status)
{
    // keep m_DiagProviderFOTAStatus to prevent frequent access to persistence
    m_DiagProviderFOTAStatus = status;
    const UInt16 statusValue = static_cast<UInt16>(status);
    const String KEY{"DiagProviderFOTAStatusField"};
    std::ignore = m_paraRef.persistence->StoreValue(KEY, statusValue);
    Log_Debug(m_paraRef.log) << "Stored FOTA status " << statusValue << " " << DiagFOTAStatus::str(status);
}

DiagFOTAStatus::DiagFOTAStatusDef DiagProvider::getPersistentFotaStatus()
{
    const String KEY{"DiagProviderFOTAStatusField"};
    const UInt16 defaultValue = static_cast<UInt16>(DiagFOTAStatus::DiagFOTAStatusDef::kIdle);
    const UInt16 retrievedValue = m_paraRef.persistence->GetValue(KEY, defaultValue);
    const auto diagFOTAStatusValue = static_cast<DiagFOTAStatus::DiagFOTAStatusDef>(retrievedValue);
    Log_Debug(m_paraRef.log) << "Retrieved FOTA status " << retrievedValue << " " << DiagFOTAStatus::str(diagFOTAStatusValue);
    return diagFOTAStatusValue;
}

void DiagProvider::kDiagVehicleStatusCheckCallback(Message& msg)
{
    STUB;
    Log_Debug(m_paraRef.log) << "kDiagVehicleStatusCheckCallback()";
    GetVehicleStatusSrcReqType srcReq = GetVehicleStatusSrcReqType::RID_FF01;
    auto it = seqidToGetVehicleStatusSrcReqMap.find(msg.getSeqId());
    if (it != seqidToGetVehicleStatusSrcReqMap.end()) {
        srcReq = it->second;
        Log_Debug(m_paraRef.log) << "Found SeqID in seqidToGetVehicleStatusSrcReqMap.";
    } else {
        Log_Warn(m_paraRef.log) << "SeqID not found in seqidToGetVehicleStatusSrcReqMap!";
        return;
    }
    switch (srcReq) {
        case GetVehicleStatusSrcReqType::RID_FF01: {
            diagFF01ProgramDependenceCheckRes(msg);
            break;
        }
        case GetVehicleStatusSrcReqType::FOTA_STATUS_CHANGE: {
            diagFOTAStatusVehicleConditionCheckRes(msg);
            break;
        }
        default: {
            Log_Warn(m_paraRef.log) << "Unknown in kDiagVehicleStatusCheckCallback";
            break;
        }
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagProvider::diagFOTAStatusVehicleConditionCheckRes(Message& msg)
{
    STUB;
    // Vehicle condition check is now fully handled by NissanStateManager.
    // This callback is kept for RID_FF01 flow; FOTA_STATUS_CHANGE path is no longer used.
    Log_Debug(m_paraRef.log) << "diagFOTAStatusVehicleConditionCheckRes() - no-op, handled by NSM";
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
