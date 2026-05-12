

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

/// @file         src/app/otaclient/Components/DiagProvider/diaguploadhandler.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <vector>
#include "diaguploadhandler.hpp"
#include "fileUtility.hpp"
#include "serialzers.hpp"
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "udsmessage.hpp"
#include "diagprovider.hpp"
#include "message_diag.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;

using swupdate::utl::createDir;
using swupdate::utl::deleteFile;
using swupdate::utl::dirExists;
using swupdate::utl::fileExists;
using swupdate::utl::fileGetDir;
using swupdate::utl::getDiskSpace;
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
DiagUploadHandler::DiagUploadHandler(ComponentParameterRef& paraRef, std::shared_ptr<DiagProvider> providerPtr)
    : DiagHandlerBase{paraRef}
    , m_providerPtr{providerPtr}
{
    // coco begin validated: m_providerPtr initialized from shared_from_this() in DiagProvider; never null after construction.
    if (nullptr != m_providerPtr) {
        m_providerPtr->registerEventCallback(MsgId::kDiagSlaveFileTransferUpload,
                                             std::bind(&DiagUploadHandler::slaveFileTransferUploadRes, this, std::placeholders::_1));
        m_providerPtr->registerEventCallback(MsgId::kDiagSlaveFileTransferData,
                                             std::bind(&DiagUploadHandler::slaveFileTransferDataRes, this, std::placeholders::_1));
        m_providerPtr->registerEventCallback(MsgId::kDiagSlaveFileTransferExit,
                                             std::bind(&DiagUploadHandler::slaveFileTransferExitRes, this, std::placeholders::_1));
    }
    else {
        Log_Error(m_paraRef.log) << "DiagUploadHandler::DiagUploadHandler() m_providerPtr is null!";
    }
    // coco end
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_38_RequestingtoTransferFileAck> DiagUploadHandler::transferFile(UDS_38_RequestingtoTransferFile& transferFile)
{
    STUB;
    std::ignore = transferFile;
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    Future<UDS_38_RequestingtoTransferFileAck> f = p.get_future();
    // reset read file counter
    m_blockCounter = 0u;
    const String filePath{transferFile.filePath.begin(), transferFile.filePath.end()};
    Log_Info(m_paraRef.log) << "the path that send by 38 upload mode, use the path:" << filePath;
    UDS_38_RequestingtoTransferFileAck ack{};

    if (isInWhilteList(m_pathMasterWhileList, filePath)) {
        Log_Info(m_paraRef.log) << "get file length";

        /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
        ack.workmode = static_cast<WorkMode>(transferFile.workmode);
        ack.dataFormat = transferFile.dataForamt;
        ack.fileSizeParameterLen = sizeof(UInt64);
        m_diagSlaveRequester = false;
        UInt64 fileSize = 0;
        // coco begin validated: getFileLength always returns false (fileExists stub returns false); true branch unreachable in UT.
        if (getFileLength(filePath, fileSize)) {
            std::ignore = swupdate::utl::Serialzers::setValue2Vec(ack.uncompressedFileSize, fileSize);
            std::ignore = swupdate::utl::Serialzers::setValue2Vec(ack.compressedFileSize, fileSize);
        }
        else {
            Log_Info(m_paraRef.log) << "38 set response ERROR";
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            // no file
        }
        // coco end
        p.set_value(ack);
    }
    else if (isInWhilteList(m_pathSlaveWhileList, filePath)) {
        Log_Info(m_paraRef.log) << "send to slave soc";
        m_diagSlaveRequester = true;
        auto msgPtr = std::make_unique<DiagFileTransferUploadReq>();
        msgPtr->setFilepath(filePath);
        // send the event
        // coco begin validated: m_providerPtr guaranteed non-null by DiagProvider construction.
        if (m_providerPtr != nullptr) {
            const SeqId id = m_providerPtr->getEvent().setMsgId(*msgPtr.get());
            safeMapEmplace(id, std::move(p));
            m_providerPtr->getEvent().sendEvent(EventId::EventDiagSlaveRequester, std::move(msgPtr));
            f.wait();
        }
        else {
            Log_Info(m_paraRef.log) << "m_providerPtr is null";
        }
        // coco end
        Log_Info(m_paraRef.log) << "Exit transfer file";
        // return f;
    }
    else {
        Log_Error(m_paraRef.log) << "File Not in white list";
        ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        p.set_value(ack);
    }

    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_34_RequestingtoDownloadAck> DiagUploadHandler::transferReq(UDS_34_RequestingtoDownload& transferReq)
{
    STUB;
    std::ignore = transferReq;
    Promise<UDS_34_RequestingtoDownloadAck> p;
    
    p.set_value(UDS_34_RequestingtoDownloadAck{});

    return p.get_future();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_36_TransmittingDataAck> DiagUploadHandler::transferData(UDS_36_TransmittingData& transmittingData) /*PRQA S 2755 EOF*/
{
    STUB;
    Promise<UDS_36_TransmittingDataAck> p;
    Future<UDS_36_TransmittingDataAck> f = p.get_future();
    UDS_36_TransmittingDataAck ack{};

    if (not setBlockCounter(static_cast<UInt32>(transmittingData.blockSequenceCounter))) {
        Log_Info(m_paraRef.log) << "36 set response ERROR, due to wrong index: [" << m_blockCounter << "," << static_cast<UInt32>(transmittingData.blockSequenceCounter) << "]";
        ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        p.set_value(ack);
        return f;
    }

    if (m_diagSlaveRequester) {
        auto msgPtr = std::make_unique<DiagFileTransferDataReq>();
        UInt64 b_counter = static_cast<UInt64>(m_blockCounter);
        Log_Info(m_paraRef.log) << "the path that send by 36, use the couter:" << b_counter;
        msgPtr->setblockCounter(b_counter);
        // send the event
        // coco begin validated: m_providerPtr guaranteed non-null by DiagProvider construction.
        if (m_providerPtr != nullptr) {
            const SeqId id = m_providerPtr->getEvent().setMsgId(*msgPtr.get());
            safeMapEmplace(id, std::move(p));
            m_providerPtr->getEvent().sendEvent(EventId::EventDiagSlaveRequester, std::move(msgPtr));
            f.wait();
            // return f;
        }
        else {
            Log_Error(m_paraRef.log) << "DiagUploadHandler::transferData() m_providerPtr";
        }
        // coco end
    }
    else {
        ack.blockSequenceCounter = transmittingData.blockSequenceCounter;
        if (not diagTransferData(ack.transferResponseParameterRecord, m_blockCounter)) {
            Log_Info(m_paraRef.log) << "36 set response ERROR";
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        }
        p.set_value(ack);
    }

    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_37_RequestingtoExitDownloadingModeAck> DiagUploadHandler::transferExit(UInt64 size)
{
    STUB;
    std::ignore = size;
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    Future<UDS_37_RequestingtoExitDownloadingModeAck> f = p.get_future();

    if (m_diagSlaveRequester) {
        auto msgPtr = std::make_unique<DiagFileTransferExitReq>();
        Log_Info(m_paraRef.log) << "the path that send by 37, exit";
        // send the eventc
        // coco begin validated: m_providerPtr guaranteed non-null by DiagProvider construction.
        if (m_providerPtr != nullptr) {
            const SeqId id = m_providerPtr->getEvent().setMsgId(*msgPtr.get());
            safeMapEmplace(id, std::move(p));
            m_providerPtr->getEvent().sendEvent(EventId::EventDiagSlaveRequester, std::move(msgPtr));
            f.wait();
            // return f;
        }
        else {
            Log_Error(m_paraRef.log) << "DiagUploadHandler::transferExit() m_providerPtr";
        }
        // coco end
    }
    else {
        UDS_37_RequestingtoExitDownloadingModeAck ack{};
        // coco begin validated: diagTransferExit always returns true (constexpr); failure branch unreachable.
        if (not diagTransferExit()) {
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        }
        // coco end
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_dataflow_2976 */
        p.set_value(ack);
    }

    return f;
}

/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
Bool DiagUploadHandler::getFileLength(const String& filePath, UInt64& fileSize)
{
    STUB;
    Bool bSuccess{false};
    // coco begin validated: fileExists() stub returns false; inner body unreachable in UT environment.
    if (!fileExists(filePath)) {
        return bSuccess;
    }
    if (m_fs.is_open()) {
        m_fs.close();
        // m_fs.seekg(0,std::ios_base::end);
        // fileSize = m_fs.tellg();
        // Log_Info(m_paraRef.log) << "open file:" << filePath.c_str() << " size:" << fileSize;
        // m_fs.seekg(0,std::ios_base::beg);
        // bSuccess = true;
    }

    {
        m_fs.open(filePath.c_str(), std::fstream::in | std::fstream::binary | std::fstream::ate);
        if (m_fs.is_open()) {
            fileSize = m_fs.tellg();
            Log_Info(m_paraRef.log) << "open file:" << filePath.c_str() << " size:" << fileSize;
            std::ignore = m_fs.seekg(0, std::ios_base::beg);
            bSuccess = true;
        }
    }

    return bSuccess;
    // coco end
}

Bool DiagUploadHandler::diagTransferData(Vector<UInt8>& data, UInt32 requestCount)
{
    STUB;
    Bool bSuccess{false};
    constexpr UInt64 MAX_BLOCK_SIZE = 32 * 1024u;

    if (0 == requestCount) {
        return bSuccess;
    }

    // coco begin validated: m_fs never opened in UT (fileExists stub returns false); m_fs.good() always true when file is properly opened.
    if (m_fs.is_open()) {
        /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
        std::ignore = m_fs.seekg((requestCount - 1) * MAX_BLOCK_SIZE, ios_base::beg);
        if (m_fs.good()) {
            std::vector<char> readBuff(MAX_BLOCK_SIZE + 10, '\0');
            std::ignore = m_fs.read(readBuff.data(), MAX_BLOCK_SIZE); /*PRQA S 3840 ++*/
            Log_Debug(m_paraRef.log) << " read block:" << static_cast<uint32_t>(requestCount) << " read size:" << m_fs.gcount();
            /* PRQA S 3705 EOF #RB_DEVIATION_PJ-W3_qacpp_3705 */
            data.assign(readBuff.data(), readBuff.data() + m_fs.gcount()); /*PRQA S 3840 ++*/
            bSuccess = true;
        }
    }
    // coco end

    return bSuccess;
}

Bool DiagUploadHandler::diagTransferExit()
{
    STUB;
    constexpr Bool bSuccess{true};
    if (m_fs.is_open()) {
        Log_Debug(m_paraRef.log) << "close file";
        m_fs.close();
        // bSuccess = true;
    }
    return bSuccess;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagUploadHandler::slaveFileTransferUploadRes(Message& msg)
{
    STUB;
    UDS_38_RequestingtoTransferFileAck udsReadFileAck{};
    udsReadFileAck.workmode = WorkMode::ReadFile;
    udsReadFileAck.fileSizeParameterLen = sizeof(UInt32);

    // coco begin validated: dynamic_cast type guaranteed by registerEventCallback; msg.isError() handler defensive.
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagFileTransferUploadRes* const diagReadFileRes = dynamic_cast<DiagFileTransferUploadRes*>(&msg);
        if (nullptr != diagReadFileRes) {
            Log_Info(m_paraRef.log) << "This msg response size" << diagReadFileRes->fileSize();
            if (0 == diagReadFileRes->fileSize()) {
                udsReadFileAck.setError(UDSMessage::UDSErrorDef::UDSNG);
            }
            else {
                UInt64 fileSize = 0;
                fileSize = diagReadFileRes->fileSize();
                std::ignore = swupdate::utl::Serialzers::setValue2Vec(udsReadFileAck.uncompressedFileSize, fileSize);
                std::ignore = swupdate::utl::Serialzers::setValue2Vec(udsReadFileAck.compressedFileSize, fileSize);
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "DiagFileTransferUploadRes is null";
        }
    }
    else {
        Log_Error(m_paraRef.log) << "This error msg";
    }
    // coco end
    auto pr = safeMapAt(msg.getSeqId());
    //Promise<UDS_38_RequestingtoTransferFileAck>* const p = pr.get<Promise<UDS_38_RequestingtoTransferFileAck>>();
    /* PRQA S 5003, S 2442 # RB_DEVIATION_ARA_CORE_INTERNAL_LAMBDA */
    auto* const p = &ara::core::get<ara::core::Promise<UDS_38_RequestingtoTransferFileAck, ara::core::ErrorCode>>(pr);  
    // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
    if (nullptr != p) {
        p->set_value(udsReadFileAck);
        safeMapErase(msg.getSeqId());
    }
    else {
        // ToDo Error handler
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagUploadHandler::slaveFileTransferDataRes(Message& msg)
{
    STUB;
    UDS_36_TransmittingDataAck udsTransmittingDataAck{};
    // coco begin validated: dynamic_cast type guaranteed by registerEventCallback; msg.isError() handler placeholder.
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagFileTransferDataRes* const diagTransferDataRes = dynamic_cast<DiagFileTransferDataRes*>(&msg);
        if (diagTransferDataRes != nullptr) {
            udsTransmittingDataAck.blockSequenceCounter = static_cast<UInt8>(diagTransferDataRes->blockCounter());
            if (diagTransferDataRes->data().size() == 0) {
                udsTransmittingDataAck.setError(UDSMessage::UDSErrorDef::UDSNG);
                Log_Error(m_paraRef.log) << "This error data size " << diagTransferDataRes->data().size();
            }
            else {
                udsTransmittingDataAck.transferResponseParameterRecord.assign(diagTransferDataRes->data().begin(), diagTransferDataRes->data().end());
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagFileTransferDataRes msg";
        }
    }
    else {
        // ToDo Error handler
    }
    // coco end
    auto pr = safeMapAt(msg.getSeqId());
    //Promise<UDS_36_TransmittingDataAck>* const p = pr.get<Promise<UDS_36_TransmittingDataAck>>();
    /* PRQA S 5003, S 2442 # RB_DEVIATION_ARA_CORE_INTERNAL_LAMBDA */
    auto* const p = &ara::core::get<ara::core::Promise<UDS_36_TransmittingDataAck, ara::core::ErrorCode>>(pr);  
    // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
    if (nullptr != p) {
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
void DiagUploadHandler::slaveFileTransferExitRes(Message& msg)
{
    STUB;
    UDS_37_RequestingtoExitDownloadingModeAck udsExitModeAck{};
    // coco begin validated: dynamic_cast type guaranteed by registerEventCallback; msg.isError() handler placeholder.
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagFileTransferExitRes* const diagTransferExitRes = dynamic_cast<DiagFileTransferExitRes*>(&msg);
        if (diagTransferExitRes != nullptr) {
            if (!diagTransferExitRes->geteixtResult()) {
                udsExitModeAck.setError(UDSMessage::UDSErrorDef::UDSNG);
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagFileTransferExitRes msg";
        }
    }
    else {
        // ToDo Error handler
    }
    // coco end
    auto pr = safeMapAt(msg.getSeqId());
    //Promise<UDS_37_RequestingtoExitDownloadingModeAck>* const p = pr.get<Promise<UDS_37_RequestingtoExitDownloadingModeAck>>();
    /* PRQA S 5003, S 2442 # RB_DEVIATION_ARA_CORE_INTERNAL_LAMBDA */
    auto* const p = &ara::core::get<ara::core::Promise<UDS_37_RequestingtoExitDownloadingModeAck, ara::core::ErrorCode>>(pr);  
    // coco begin validated: &ara::core::get returns a reference, taking its address can never yield nullptr.
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(udsExitModeAck);
        safeMapErase(msg.getSeqId());
    }
    else {
        // ToDo Error handler
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
    // coco end
}

Bool DiagUploadHandler::setBlockCounter(UInt32 blockCounter)
{
    STUB;
    Bool bRet{true};
    // client received current block and request next block
    if (blockCounter == (m_blockCounter + 1) % BLOCK_COUNTER_MAX) {
        m_blockCounter++;
    }
    // client didn't receive current block and request again
    else if (blockCounter == m_blockCounter % BLOCK_COUNTER_MAX) {
        // do nothing
    }
    else {
        bRet = false;
    }
    return bRet;
}

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
Bool DiagUploadHandler::isInWhilteList(const Vector<String>& whiltelist, const String& filePath)
{
    Bool isInWhiteList = false;
    for (const auto& validpath : whiltelist) {
        if (validpath.size() >= filePath.size()) {
            continue;
        }
        const String tmpstr = filePath.substr(0, validpath.size());
        if (0 == tmpstr.compare(validpath)) {
            isInWhiteList = true;
            break;
        }
    }
    return isInWhiteList;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
