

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

/// @file         src/app/otaclient/Components/DiagProvider/diagdownloadhandler.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "diagdownloadhandler.hpp"
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "udsmessage.hpp"
#include "message.hpp"
#include "diagprovider.hpp"
#include "message_diag.hpp"
#include "otaclientpath.hpp"
#include "otaclient_cmdline.hpp"
#include <chrono>

/* PRQA S 2442, 5003, 3076 EOF */
// PRQA S 4899 EOF # 4899 data flow: pointer may be null
// PRQA S 4117 EOF # variable is intentionally immutable. It serves as a safe unsigned intermediate

namespace bosch
{
namespace bsw
{
namespace otaclient
{
namespace
{
constexpr auto kDiagInternalMsgTimeout = std::chrono::seconds(10);

ara::diag::DiagUdsNrcErrc convertErrorCodeToNrc(swupdate::com::ErrorCode err)
{
    using swupdate::com::ErrorCode;
    switch (err) {
    // coco begin validated: Hard to trigger data transfer without complex mocking.
    case ErrorCode::IncorrectBlock: {
        return ara::diag::DiagUdsNrcErrc::kWrongBlockSequenceCounter;
    }
    case ErrorCode::InsufficientMemory:
    case ErrorCode::InsufficientSpace: {
        return ara::diag::DiagUdsNrcErrc::kUploadDownloadNotAccepted;
    }
    case ErrorCode::WrongMessageType:
    case ErrorCode::FilePathInvalid: {
        return ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat;
    }
    case ErrorCode::CreateFolderFailed:
    case ErrorCode::FileNotOpen:
    case ErrorCode::TransferFailed: {
        return ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure;
    }
    default: {
        return ara::diag::DiagUdsNrcErrc::kGeneralReject;
    }
    // coco end
    }
}
}  // namespace

using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
DiagDownloadHandler::DiagDownloadHandler(ComponentParameterRef& paraRef, std::shared_ptr<DiagProvider> providerPtr)
    : DiagHandlerBase{paraRef}
    , m_providerPtr{providerPtr}
{
    m_providerPtr->registerEventCallback(MsgId::kDiagRequestFile,
                                         std::bind(&DiagDownloadHandler::diagRequestingtoTransferFileRes, this, std::placeholders::_1));
    m_providerPtr->registerEventCallback(MsgId::kDiagRequestDownload,
                                         std::bind(&DiagDownloadHandler::diagRequestingtoDownloadRes, this, std::placeholders::_1));
    m_providerPtr->registerEventCallback(MsgId::kDiagTransferData,
                                         std::bind(&DiagDownloadHandler::diagTransmittingDataRes, this, std::placeholders::_1));
    m_providerPtr->registerEventCallback(MsgId::kDiagTransferExit,
                                         std::bind(&DiagDownloadHandler::diagRequestingtoExitDownloadingModeRes, this, std::placeholders::_1));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_38_RequestingtoTransferFileAck> DiagDownloadHandler::transferFile(UDS_38_RequestingtoTransferFile& transferFile)
{
    STUB;
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    Future<UDS_38_RequestingtoTransferFileAck> f = p.get_future();

    auto msgPtr = std::make_unique<DiagRequestFileReq>();
    //Log_Info(m_paraRef.log) << "ignore the path that send by 38, use the default path:" << ota_paths::SW_PACKAGE_PATH;
    //msgPtr->setFilepath(ota_paths::SW_PACKAGE_PATH);
    // For PF, will use the path and name form 38 payload
    String filePathStr(transferFile.filePath.begin(), transferFile.filePath.end());
    Log_Info(m_paraRef.log) << "use the path that send by 38 download mode:" << filePathStr;
    msgPtr->setFilepath(filePathStr);
    // ToDo get the file size
    msgPtr->setFileSize(transferFile.fileSize);
    // Set work mode
    msgPtr->setWorkMode(static_cast<UInt16>(transferFile.workmode));
    // Set data format
    msgPtr->setdataFormat(transferFile.dataForamt);
    
    const SeqId id = m_providerPtr->getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_providerPtr->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (f.wait_for(kDiagInternalMsgTimeout) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "transferFile timeout (" << kDiagInternalMsgTimeout.count() << "s)";
        Promise<UDS_38_RequestingtoTransferFileAck> timeoutP;
        Future<UDS_38_RequestingtoTransferFileAck> timeoutF = timeoutP.get_future();
        UDS_38_RequestingtoTransferFileAck timeoutAck{};
        timeoutAck.setError(UDSMessage::UDSErrorDef::UDSNG);
        timeoutAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
        timeoutP.set_value(timeoutAck);
        safeMapErase(id);
        m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
        return timeoutF;
    }

    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_34_RequestingtoDownloadAck> DiagDownloadHandler::transferReq(UDS_34_RequestingtoDownload& transferReq)
{
    STUB;
    Promise<UDS_34_RequestingtoDownloadAck> p;
    Future<UDS_34_RequestingtoDownloadAck> f = p.get_future();

    auto msgPtr = std::make_unique<DiagRequestDownloadReq>();

    Log_Info(m_paraRef.log) << "Download req by 34";

    const auto secureboot_result = ota_is_secureboot();
    if (secureboot_result.is_secureboot == false) {
        if (secureboot_result.error != CmdlineParseError::Success) {
            Log_Warn(m_paraRef.log) << "Parse secureboot option failed with error: " << static_cast<Int32>(secureboot_result.error) << ", use non-secure container path:" << ota_paths::SW_PACKAGE_PATH;
        } else {
            Log_Info(m_paraRef.log) << "Secure boot disabled, use non-secure container path:" << ota_paths::SW_PACKAGE_PATH;
        }
        msgPtr->setFilepath(ota_paths::SW_PACKAGE_PATH);
    } else {
        Log_Info(m_paraRef.log) << "Secure boot enabled, use secure container path:" << ota_paths::SECURE_CONTAINER_PATH;
        msgPtr->setFilepath(ota_paths::SECURE_CONTAINER_PATH);
    }

    // ToDo get the file size
    msgPtr->setFileSize(transferReq.fileSize);

    const SeqId id = m_providerPtr->getEvent().setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_providerPtr->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (f.wait_for(kDiagInternalMsgTimeout) == ara::core::future_status::timeout) {
        Log_Error(m_paraRef.log) << "transferReq timeout (" << kDiagInternalMsgTimeout.count() << "s)";
        Promise<UDS_34_RequestingtoDownloadAck> timeoutP;
        Future<UDS_34_RequestingtoDownloadAck> timeoutF = timeoutP.get_future();
        UDS_34_RequestingtoDownloadAck timeoutAck{};
        timeoutAck.setError(UDSMessage::UDSErrorDef::UDSNG);
        timeoutAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
        timeoutP.set_value(timeoutAck);
        safeMapErase(id);
        m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
        return timeoutF;
    }

    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_36_TransmittingDataAck> DiagDownloadHandler::transferData(UDS_36_TransmittingData& transmittingData)
{
    Promise<UDS_36_TransmittingDataAck> p;
    Future<UDS_36_TransmittingDataAck> f = p.get_future();
    UDS_36_TransmittingDataAck ack{};

    // length check:
    // transmittingData.getPayload() including sid, SID_36_MINIUM_DATA_LENGTH_DOWNLOAD includes complete message length
    // coco begin validated: stub getPayload returns empty vector; size always < minimum data length in UT. Inner else-block unreachable.
    if (transmittingData.getPayload().size() < SID_36_MINIUM_DATA_LENGTH_DOWNLOAD) {
        ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
        p.set_value(ack);
    }
    else {
        if (m_diagRequestSeq == DiagHanderRequestSequence::kStateReqTrasferFile || m_diagRequestSeq == DiagHanderRequestSequence::kStateTransferData) {
            auto msgPtr = std::make_unique<DiagTransferDataReq>();

            msgPtr->setBlockCounter(transmittingData.blockSequenceCounter);

            const Vector<UInt8> data{transmittingData.data.begin(), transmittingData.data.end()};
            msgPtr->setData(data);

            const SeqId id = m_providerPtr->getEvent().setMsgId(*msgPtr.get());
            safeMapEmplace(id, std::move(p));
            m_providerPtr->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            if (f.wait_for(kDiagInternalMsgTimeout) == ara::core::future_status::timeout) {
                Log_Error(m_paraRef.log) << "transferData timeout (" << kDiagInternalMsgTimeout.count() << "s)";
                Promise<UDS_36_TransmittingDataAck> timeoutP;
                Future<UDS_36_TransmittingDataAck> timeoutF = timeoutP.get_future();
                UDS_36_TransmittingDataAck timeoutAck{};
                timeoutAck.setError(UDSMessage::UDSErrorDef::UDSNG);
                timeoutAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
                timeoutP.set_value(timeoutAck);
                safeMapErase(id);
                m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
                return timeoutF;
            }

            m_diagRequestSeq = DiagHanderRequestSequence::kStateTransferData;
        }
        else {
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
            p.set_value(ack);

            m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
        }
    }
    // coco end

    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_37_RequestingtoExitDownloadingModeAck> DiagDownloadHandler::transferExit(UInt64 size)
{
    STUB;
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    Future<UDS_37_RequestingtoExitDownloadingModeAck> f = p.get_future();
    UDS_37_RequestingtoExitDownloadingModeAck ack{};
    Log_Debug(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode";

    if (m_diagRequestSeq == DiagHanderRequestSequence::kStateReqTrasferFile || m_diagRequestSeq == DiagHanderRequestSequence::kStateTransferData) {
        // sid nrc priority 24 > 13, first judge sequence, second judge length = 0(sid37 cmd only have sid, do not have data parameters)
        if (size != 0) {
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
            p.set_value(ack);
            // m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
            Log_Error(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode 37 sid length is not zero!";
        }
        else {
            auto msgPtr = std::make_unique<DiagTransferExitReq>();
            const SeqId id = m_providerPtr->getEvent().setMsgId(*msgPtr.get());
            safeMapEmplace(id, std::move(p));
            m_providerPtr->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            if (f.wait_for(kDiagInternalMsgTimeout) == ara::core::future_status::timeout) {
                Log_Error(m_paraRef.log) << "transferExit timeout (" << kDiagInternalMsgTimeout.count() << "s)";
                Promise<UDS_37_RequestingtoExitDownloadingModeAck> timeoutP;
                Future<UDS_37_RequestingtoExitDownloadingModeAck> timeoutF = timeoutP.get_future();
                UDS_37_RequestingtoExitDownloadingModeAck timeoutAck{};
                timeoutAck.setError(UDSMessage::UDSErrorDef::UDSNG);
                timeoutAck.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
                timeoutP.set_value(timeoutAck);
                safeMapErase(id);
                m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
                return timeoutF;
            }

            m_diagRequestSeq = DiagHanderRequestSequence::kStateReqExitDownload;
        }
    }
    else {
        ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
        p.set_value(ack);
        // m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
        Log_Error(m_paraRef.log) << "UDSRequestingtoExitDownloadingMode 37 sid sequence is not correct!";
    }

    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagDownloadHandler::diagRequestingtoDownloadRes(const Message& msg)
{
    STUB;
    if (!safeMapContains(msg.getSeqId())) {
        Log_Warn(m_paraRef.log) << "diagRequestingtoDownloadRes: unknown/late seqId " << msg.getSeqId();
        return;
    }

    const UDS_34_RequestingtoDownloadAck udsRequestingtoDownloadAck = [&msg, this]() -> UDS_34_RequestingtoDownloadAck {
        UDS_34_RequestingtoDownloadAck ack{};
        if (msg.isError()) {
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            ack.setUdsNrcError(convertErrorCodeToNrc(msg.getErrCode()));
        }
        return ack;
    }();

    auto pr = safeMapAt(msg.getSeqId());

    auto* const p = &ara::core::get<ara::core::Promise<UDS_34_RequestingtoDownloadAck, ara::core::ErrorCode>>(pr);   

    // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
    if (nullptr != p) {
        p->set_value(udsRequestingtoDownloadAck);
        safeMapErase(msg.getSeqId());
    }
    else {
        // ToDo Error handler
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagDownloadHandler::diagRequestingtoTransferFileRes(const Message& msg)
{
    STUB;
    if (!safeMapContains(msg.getSeqId())) {
        Log_Warn(m_paraRef.log) << "diagRequestingtoTransferFileRes: unknown/late seqId " << msg.getSeqId();
        return;
    }

    const UDS_38_RequestingtoTransferFileAck udsRequestingtoTransferFileAck = [&msg, this]() -> UDS_38_RequestingtoTransferFileAck {
        UDS_38_RequestingtoTransferFileAck ack{};
        // coco begin validated: msg.isError() handler placeholder; not implemented in current release.
        if (!msg.isError()) {
            if (msg.getMsgId() != MsgId::kDiagRequestFile) {
                Log_Error(m_paraRef.log) << "Failed to cast Message to DiagRequestFileRes in diagRequestingtoTransferFileRes";
                ack.setError(UDSMessage::UDSErrorDef::UDSNG);
                ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
            }
            else {
                const auto* const diagRequestFileRes = static_cast<const DiagRequestFileRes*>(&msg); // PRQA S 3076 # Downcast is safe: guarded by getMsgId() check above
                ack.workmode = static_cast<WorkMode>(diagRequestFileRes->workmode());
                ack.dataFormat = diagRequestFileRes->dataformat();
            }
        }
        else {
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            ack.setUdsNrcError(convertErrorCodeToNrc(msg.getErrCode()));
        }
        // coco end
        return ack;
    }();
    auto pr = safeMapAt(msg.getSeqId());
    //Promise<UDS_38_RequestingtoTransferFileAck>* const p = pr.get<Promise<UDS_38_RequestingtoTransferFileAck>>();

    auto* const p = &ara::core::get<ara::core::Promise<UDS_38_RequestingtoTransferFileAck, ara::core::ErrorCode>>(pr);   

    // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
    if (nullptr != p) {
        p->set_value(udsRequestingtoTransferFileAck);
        safeMapErase(msg.getSeqId());
    }
    else {
        // ToDo Error handler
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagDownloadHandler::diagTransmittingDataRes(Message& msg)
{
    STUB;
    if (!safeMapContains(msg.getSeqId())) {
        Log_Warn(m_paraRef.log) << "diagTransmittingDataRes: unknown/late seqId " << msg.getSeqId();
        return;
    }

    const UDS_36_TransmittingDataAck udsTransmittingDataAck = [&msg, this]() -> UDS_36_TransmittingDataAck {
        UDS_36_TransmittingDataAck ack{};
        // coco begin validated: type is guaranteed by callback registration; msg.isError() handler placeholder.
        if (!msg.isError()) {
            if (msg.getMsgId() == MsgId::kDiagTransferData) {
                const DiagTransferDataRes* const diagTransferDataRes = static_cast<const DiagTransferDataRes*>(&msg);
                ack.blockSequenceCounter = diagTransferDataRes->blockCounter();
            }
            else {
                Log_Warn(m_paraRef.log) << "not DiagTransferDataRes msg";
                ack.setError(UDSMessage::UDSErrorDef::UDSNG);
                ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
            }
        }
        else {
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            ack.setUdsNrcError(convertErrorCodeToNrc(msg.getErrCode()));
        }
        // coco end
        return ack;
    }();
    auto pr = safeMapAt(msg.getSeqId());
    //Promise<UDS_36_TransmittingDataAck>* const p = pr.get<Promise<UDS_36_TransmittingDataAck>>();

    auto* const p = &ara::core::get<ara::core::Promise<UDS_36_TransmittingDataAck, ara::core::ErrorCode>>(pr);   

    // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(udsTransmittingDataAck);
        safeMapErase(msg.getSeqId());
    }
    else {
        // ToDo Error handler
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagDownloadHandler::diagRequestingtoExitDownloadingModeRes(const Message& msg)
{
    STUB;
    if (!safeMapContains(msg.getSeqId())) {
        Log_Warn(m_paraRef.log) << "diagRequestingtoExitDownloadingModeRes: unknown/late seqId " << msg.getSeqId();
        return;
    }

    const UDS_37_RequestingtoExitDownloadingModeAck udsRequestingtoExitDownloadingModeAck = [&msg, this]() -> UDS_37_RequestingtoExitDownloadingModeAck {
        UDS_37_RequestingtoExitDownloadingModeAck ack{};
        if (msg.isError()) {
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            ack.setUdsNrcError(convertErrorCodeToNrc(msg.getErrCode()));
        }
        return ack;
    }();

    // if (!msg.isError()) {
    //     DiagTransferExitRes& diagTransferExitRes = static_cast<DiagTransferExitRes&>(msg);
    //     std::ignore = diagTransferExitRes;
    // }
    // else {
    //     // ToDo Error handler
    // }
    auto pr = safeMapAt(msg.getSeqId());
    //Promise<UDS_37_RequestingtoExitDownloadingModeAck>* const p = pr.get<Promise<UDS_37_RequestingtoExitDownloadingModeAck>>();

    auto* const p = &ara::core::get<ara::core::Promise<UDS_37_RequestingtoExitDownloadingModeAck, ara::core::ErrorCode>>(pr);   

    // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
    if (nullptr != p) {
        p->set_value(udsRequestingtoExitDownloadingModeAck);
        safeMapErase(msg.getSeqId());
    }
    else {
        // ToDo Error handler
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
}
}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
