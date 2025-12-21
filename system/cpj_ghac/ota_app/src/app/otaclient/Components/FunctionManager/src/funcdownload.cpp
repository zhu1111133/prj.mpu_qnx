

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funcdownload.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funcdownload.hpp"
#include "message_diag.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::utl::createDir;
using swupdate::utl::deleteFile;
using swupdate::utl::dirExists;
using swupdate::utl::fileExists;
using swupdate::utl::fileGetDir;
using swupdate::utl::getDiskSpace;

using swupdate::utl::File;

namespace
{
constexpr UInt8 UDS_36CMD_INIT_SEQUENCE_ID = 1;
constexpr UInt8 UDS_36CMD_MAX_SEQUENCE_ID = 0xFF;
}  // namespace

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
FuncDownload::FuncDownload(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : FunctionBase{paraRef, FuncId::kDownload, event}
    , m_pkgMgr{pkgMgr}
    , m_fs{nullptr}
    , m_expectedTransferDataSeq{UDS_36CMD_INIT_SEQUENCE_ID}
{
    Log_Debug(m_paraRef.log) << "create FuncDownload";
}

FuncId FuncDownload::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}

FuncId FuncDownload::diagCreateFile(Message& msg)
{
    STUB;
    Bool bError{false};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagRequestFileReq* const diagRequestFileReq = dynamic_cast<DiagRequestFileReq*>(&msg);
    if (diagRequestFileReq == nullptr) {
        Log_Error(m_paraRef.log) << "not DiagRequestFileReq message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFile), ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    String filePath{diagRequestFileReq->filepath()};
    String destDir{fileGetDir(filePath)};
    if (filePath.empty()) {
        Log_Error(m_paraRef.log) << "file path is empty";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFile), ErrorCode::FilePathInvalid));
        return changeSts(StsId::kIdle);
    }

    if (m_fs != nullptr) {
        m_fs.reset();
        Log_Debug(m_paraRef.log) << "file already open, close";
    }

    if (fileExists(filePath)) {
        deleteFile(filePath);
        Log_Debug(m_paraRef.log) << "file already exit, delete " << filePath;
    }
    if (not dirExists(destDir)) {
        if (createDir(destDir)) {
            Log_Debug(m_paraRef.log) << "Dir not exist, create " << destDir;
        }
        else {
            Log_Error(m_paraRef.log) << "Can't create Folder";
            bError = true;
        }
    }

    // check if the disk space is enough
    if ((getDiskSpace(destDir) > diagRequestFileReq->fileSize())) {
        m_fs = std::make_unique<std::fstream>(filePath.c_str(), std::fstream::out | std::fstream::binary | std::fstream::ate);
        Log_Debug(m_paraRef.log) << "create file:" << filePath.c_str();
    }
    else {
        bError = true;
        Log_Error(m_paraRef.log) << "There is no enough disk memory [" << destDir << "] available:" << getDiskSpace(destDir) << " need:" << diagRequestFileReq->fileSize();
    }

    if (bError) {
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFile), ErrorCode::FileNotOpen));
        Log_Trace(m_paraRef.log) << "changeSts: kIdle";
        return changeSts(StsId::kIdle);
    }

    m_expectedTransferDataSeq = UDS_36CMD_INIT_SEQUENCE_ID;
    m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagRequestFileRes>());
    Log_Trace(m_paraRef.log) << "changeSts: kDataTransfer";
    return changeSts(StsId::kDataTransfer);
}


FuncId FuncDownload::diagRequestDownloadFile(Message& msg)
{
    STUB;
    Bool bError{false};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagRequestDownloadReq* const diagRequestDownloadReq = dynamic_cast<DiagRequestDownloadReq*>(&msg);
    if (diagRequestDownloadReq == nullptr) {
        Log_Error(m_paraRef.log) << "not DiagRequestDownloadReq message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFile), ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    String filePath{diagRequestDownloadReq->filepath()};
    String destDir{fileGetDir(filePath)};
    if (filePath.empty()) {
        Log_Error(m_paraRef.log) << "file path is empty";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFile), ErrorCode::FilePathInvalid));
        return changeSts(StsId::kIdle);
    }

    if (m_fs != nullptr) {
        m_fs.reset();
        Log_Debug(m_paraRef.log) << "file already open, close";
    }

    if (fileExists(filePath)) {
        deleteFile(filePath);
        Log_Debug(m_paraRef.log) << "file already exit, delete " << filePath;
    }
    if (not dirExists(destDir)) {
        if (createDir(destDir)) {
            Log_Debug(m_paraRef.log) << "Dir not exist, create " << destDir;
        }
        else {
            Log_Error(m_paraRef.log) << "Can't create Folder";
            bError = true;
        }
    }

    // check if the disk space is enough
    if ((getDiskSpace(destDir) > diagRequestDownloadReq->fileSize())) {
        m_fs = std::make_unique<std::fstream>(filePath.c_str(), std::fstream::out | std::fstream::binary | std::fstream::ate);
        Log_Debug(m_paraRef.log) << "create file:" << filePath.c_str();
    }
    else {
        bError = true;
        Log_Error(m_paraRef.log) << "There is no enough disk memory [" << destDir << "] available:" << getDiskSpace(destDir) << " need:" << diagRequestDownloadReq->fileSize();
    }

    if (bError) {
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFile), ErrorCode::FileNotOpen));
        Log_Trace(m_paraRef.log) << "changeSts: kIdle";
        return changeSts(StsId::kIdle);
    }

    m_expectedTransferDataSeq = UDS_36CMD_INIT_SEQUENCE_ID;
    m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagRequestDownloadRes>());
    Log_Trace(m_paraRef.log) << "changeSts: kDataTransfer";
    return changeSts(StsId::kDataTransfer);
}


void FuncDownload::incExpectedTransferDataSeq()
{
    if (m_expectedTransferDataSeq < UDS_36CMD_MAX_SEQUENCE_ID) {
        m_expectedTransferDataSeq++;
    }
    else {
        m_expectedTransferDataSeq = 0;
    }
}

FuncDownload::BlockSeqCheckedResult FuncDownload::judgeDiagTransmittingDataSequence(UInt8 seq) const
{
    if (seq == m_expectedTransferDataSeq) {
        return BlockSeqCheckedResult::kExpected;
    }
    else {
        const UInt8 lastSeq = (m_expectedTransferDataSeq > 0 ? static_cast<UInt8>(m_expectedTransferDataSeq - 1) : UDS_36CMD_MAX_SEQUENCE_ID);
        if (seq == lastSeq) {
            return BlockSeqCheckedResult::kDuplicated;
        }
    }
    return BlockSeqCheckedResult::kNotContinuous;
}

FuncId FuncDownload::diagTransferData(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagTransferDataReq* const diagTransferDataReq = dynamic_cast<DiagTransferDataReq*>(&msg);
    if (diagTransferDataReq == nullptr) {
        Log_Error(m_paraRef.log) << "not DiagTransferDataReq message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferData), ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }
    // check the block counter
    const BlockSeqCheckedResult seqResult = judgeDiagTransmittingDataSequence(diagTransferDataReq->blockCounter());
    if (seqResult == BlockSeqCheckedResult::kExpected) {
        if (m_fs != nullptr && m_fs->is_open()) {
            /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
            std::ignore = m_fs->write(reinterpret_cast<const char*>(diagTransferDataReq->data().data()), static_cast<std::streamsize>(diagTransferDataReq->data().size()));  // PRQA S 3080 #RB_DEVIATION_PJ-W3_qacpp_3080
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagTransferDataRes>(diagTransferDataReq->blockCounter()));
            incExpectedTransferDataSeq();
        }
        else {
            Log_Error(m_paraRef.log) << "file is not open";
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferData), ErrorCode::FileNotOpen));
            return changeSts(StsId::kIdle);
        }
    }
    else if (seqResult == BlockSeqCheckedResult::kDuplicated) {
        // it is OK to receive duplicate sequence, just skip the data.
        Log_Info(m_paraRef.log) << "duplicated sequence " << static_cast<UInt16>(diagTransferDataReq->blockCounter());
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagTransferDataRes>(diagTransferDataReq->blockCounter()));
    }
    else {
        Log_Error(m_paraRef.log) << "block sequence error";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferData), ErrorCode::IncorrectBlock));
        return changeSts(StsId::kIdle);
    }

    return changeSts(StsId::kDataTransfer);
}

FuncId FuncDownload::diagTransferExit(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagTransferExitReq* const diagTransferExitReq = dynamic_cast<DiagTransferExitReq*>(&msg);
    if (diagTransferExitReq == nullptr) {
        Log_Error(m_paraRef.log) << "not DiagTransferExitReq message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferExit), ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    if (m_fs != nullptr) {
        m_fs.reset();
        Log_Trace(m_paraRef.log) << "close file";
    }
    else {
        Log_Error(m_paraRef.log) << "file is not open";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferExit), ErrorCode::FileNotOpen));
        return changeSts(StsId::kIdle);
    }
    m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagTransferExitRes>());
    return changeSts(StsId::kIdle);
}

FuncId FuncDownload::changeSts(const FuncDownload::StsId stsId)
{
    m_stsId = stsId;
    if (stsId == StsId::kIdle) {
        return FuncId::kIdle;
    }
    else {
        return getFuncId();
    }
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
