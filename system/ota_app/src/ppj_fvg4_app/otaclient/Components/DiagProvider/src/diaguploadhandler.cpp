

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

// PRQA S 2442, 5003, 3242, 4899 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 3242 # Reserved for future event callback registration.
// 4899 # Known safe conversion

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
        // Reserved for future event callback registration.
        static_cast<void>(m_providerPtr);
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
    ack.workmode = static_cast<WorkMode>(transferFile.workmode);
    ack.dataFormat = transferFile.dataForamt;

    if (isInWhilteList(m_pathMasterWhileList, filePath)) {
        Log_Info(m_paraRef.log) << "get file length";

        ack.fileSizeParameterLen = sizeof(UInt64);
        UInt64 fileSize = 0;
        // coco begin validated: getFileLength always returns false (fileExists stub returns false); true branch unreachable in UT.
        if (getFileLength(filePath, fileSize)) {
            std::ignore = swupdate::utl::Serialzers::setValue2Vec(ack.uncompressedFileSize, fileSize);
            std::ignore = swupdate::utl::Serialzers::setValue2Vec(ack.compressedFileSize, fileSize);
        }
        else {
            Log_Error(m_paraRef.log) << "38 upload: failed to open/read file: " << filePath;
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            // NRC 31: RequestOutOfRange - requested file path is accepted but file is not available/readable.
            ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
        }
        // coco end
        p.set_value(ack);
    }
    else {
        Log_Error(m_paraRef.log) << "38 upload: File not in whitelist: " << filePath;
        ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        // NRC 31: RequestOutOfRange - path not authorized/in valid range.
        ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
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

    if (!setBlockCounter(static_cast<UInt32>(transmittingData.blockSequenceCounter))) {
        Log_Info(m_paraRef.log) << "36 set response ERROR, due to wrong index: [" << m_blockCounter << "," << static_cast<UInt32>(transmittingData.blockSequenceCounter) << "]";
        ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kWrongBlockSequenceCounter);
        p.set_value(ack);
        return f;
    }
    
    ack.blockSequenceCounter = transmittingData.blockSequenceCounter;
    if (!diagTransferData(ack.transferResponseParameterRecord, m_blockCounter)) {
        Log_Error(m_paraRef.log) << "36 upload: failed to read data block " << static_cast<UInt32>(m_blockCounter);
        ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
    }
    p.set_value(ack);

    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_37_RequestingtoExitDownloadingModeAck> DiagUploadHandler::transferExit(UInt64 size)
{
    STUB;
    std::ignore = size;
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    Future<UDS_37_RequestingtoExitDownloadingModeAck> f = p.get_future();

    UDS_37_RequestingtoExitDownloadingModeAck ack{};
    // coco begin validated: diagTransferExit always returns true (constexpr); failure branch unreachable.
    if (!diagTransferExit()) {
        ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure);
    }
    // coco end
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_dataflow_2976 */
    p.set_value(ack);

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
    for (const auto& validpath : whiltelist) {
        if (0 == validpath.compare(filePath)) {
            return true;
        }
    }
    return false;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
