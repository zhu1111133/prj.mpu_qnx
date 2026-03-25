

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
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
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

    // can get resume flag here for further handling
    const Bool updateFlag = OtaPersistence::getFileDownloadFlag(m_paraRef.persistence, false);
    Log_Info(m_paraRef.log) << "funcdownload get file download flag; " << updateFlag;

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

    //update the flag for resume feature
    OtaPersistence::setFileDownloadFlag(m_paraRef.persistence, true);
    OtaPersistence::setFileDownloadedSize(m_paraRef.persistence, diagRequestFileReq->fileSize());
    Log_Info(m_paraRef.log) << "funcdownload req file transfer, update resume flag to true";    

    m_expectedTransferDataSeq = UDS_36CMD_INIT_SEQUENCE_ID;
    m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagRequestFileRes>(diagRequestFileReq->workMode(), diagRequestFileReq->dataFormat()));
    Log_Trace(m_paraRef.log) << "changeSts: kDataTransfer";
    return changeSts(StsId::kDataTransfer);
}


UInt64 FuncDownload::getFileSize(const String& filePath) {
    // Early existence check (optional, tellg will also fail if not exist)
    if (!fileExists(filePath)) {
        Log_Debug(m_paraRef.log) << "File does not exist: " << filePath;
        return 0;
    }

    std::ifstream localFs(filePath.c_str(), std::ios::binary | std::ios::ate);
    
    if (!localFs.is_open()) {
        Log_Error(m_paraRef.log) << "Failed to open file for size query: " << filePath;
        return 0;
    }

    std::streampos size = localFs.tellg();
    localFs.close(); // RAII would do this anyway, but explicit is clear

    if (size == std::streampos(-1)) {
        Log_Error(m_paraRef.log) << "tellg() failed on file: " << filePath;
        return 0;
    }

    UInt64 fileSize = static_cast<UInt64>(size);
    Log_Debug(m_paraRef.log) << "File size of " << filePath << ": " << fileSize << " bytes";
    return fileSize;
}


FuncId FuncDownload::diagFileResume(Message& msg)
{
    STUB;
    Bool bError{false};

    UInt64 resumePosition = 0;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagRequestFileResumeReq* const diagRequestFileResumeReq = dynamic_cast<DiagRequestFileResumeReq*>(&msg);
    if (diagRequestFileResumeReq == nullptr) {
        Log_Error(m_paraRef.log) << "not DiagRequestFileResumeReq message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFileResume), ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    String filePath{diagRequestFileResumeReq->filepath()};
    String destDir{fileGetDir(filePath)};
    if (filePath.empty()) {
        Log_Error(m_paraRef.log) << "file path is empty";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFileResume), ErrorCode::FilePathInvalid));
        return changeSts(StsId::kIdle);
    }

    // check requested file exist and resume flag
    const Bool resumeFlagSet = OtaPersistence::getFileDownloadFlag(m_paraRef.persistence, false);
    const Bool fileExistsFlag = fileExists(filePath);

    Bool fileSizeMatchFlag = false;
    const UInt64 fileSizeInPersistence = OtaPersistence::getFileDownloadedSize(m_paraRef.persistence, fileSizeInPersistence);

    Log_Debug(m_paraRef.log) << "Resume Flag: " << resumeFlagSet << ", File Exists: " << fileExistsFlag << ", File Size: " << fileSizeInPersistence;

    if(fileSizeInPersistence == diagRequestFileResumeReq->fileSize())
    {
        fileSizeMatchFlag = true;
    }
    // file exist and resume flag set
    Bool bShouldResume = resumeFlagSet && fileExistsFlag && fileSizeMatchFlag;

    if (bShouldResume) {

        // --- RESUME CASE ---
        Log_Info(m_paraRef.log) << "Attempting to resume file download.";

        // 1. flush m_fs if m_fs already opened, incase of 38 06 sent in same power cycle
        if (m_fs && m_fs->is_open()) {

            m_fs->flush();
            m_fs->close();
            m_fs.reset();

            int fd = open(filePath.c_str(), O_RDWR);
            if (fd >= 0) {
                int syncResult = fsync(fd);  // force sync to eMMC
                if(syncResult != 0)
                {
                    Log_Error(m_paraRef.log) << "fsync failed" ;
                    bError = true;
                }
                close(fd);
            }

            Log_Debug(m_paraRef.log) << "Flushed, fsync'd and close existing handle before get file size.";
        }
        // 1a. Get the current file size as the resume position
        resumePosition = getFileSize(filePath);
        Log_Info(m_paraRef.log) << "Current file size is " << resumePosition << " bytes. Will request resume from this position.";

        // 1b. Close any existing file handle
        if (m_fs != nullptr) {
            m_fs.reset();
            Log_Debug(m_paraRef.log) << "Closed existing file handle before resuming.";
        }

        // 1c. Ensure destination directory exists
        if (!dirExists(destDir)) {
            if (createDir(destDir)) {
                Log_Debug(m_paraRef.log) << "Created missing destination directory: " << destDir;
            } else {
                Log_Error(m_paraRef.log) << "Failed to create destination directory: " << destDir;
                bError = true;
            }
        }

        // 1d. Check disk space for remaining data
        // Assuming diagRequestFileResumeReq->fileSize() gives the TOTAL expected file size
        UInt64 totalFileSize = diagRequestFileResumeReq->fileSize();
        if (resumePosition > totalFileSize) {
             Log_Error(m_paraRef.log) << "Existing file (" << resumePosition << " bytes) is larger than expected size (" << totalFileSize << " bytes). Cannot resume.";
             bError = true;
        } else {
            UInt64 remainingBytesNeeded = totalFileSize - resumePosition;
            UInt64 availableSpace = getDiskSpace(destDir);
            if (availableSpace <= remainingBytesNeeded) {
                Log_Error(m_paraRef.log) << "Insufficient disk space for resume. Available: " << availableSpace << " bytes, Needed: " << remainingBytesNeeded << " bytes.";
                bError = true;
            } else {
                Log_Debug(m_paraRef.log) << "Sufficient disk space for resume. Available: " << availableSpace << " bytes, Needed: " << remainingBytesNeeded << " bytes.";
            }
        }

        if (!bError) {
            // 1e. Open file for appending/resuming
            // Using 'ate' (at end) allows seeking back if needed, 'app' forces append-only.
            // 'ate' is generally preferred for flexibility.
            m_fs = std::make_unique<std::fstream>(filePath.c_str(), std::fstream::in | std::fstream::out | std::fstream::binary | std::fstream::ate);
            // Alternative for strict append-only: std::fstream::out | std::fstream::binary | std::fstream::app
            if (!m_fs || !m_fs->is_open()) {
                Log_Error(m_paraRef.log) << "Failed to open file for resuming: " << filePath;
                bError = true;
            } else {
                Log_Debug(m_paraRef.log) << "Successfully opened file for resuming at position " << resumePosition << ": " << filePath;
                // Optional: Verify position (good practice)
                // std::streampos actualPos = m_fs->tellp();
                // if (static_cast<UInt64>(actualPos) != resumePosition) {
                //     Log_Warning(m_paraRef.log) << "File pointer position (" << actualPos << ") differs from calculated resume position (" << resumePosition << ").";
                // }
            }
        }

        if (bError) {
            // Clean up on error during resume setup
            if (m_fs) m_fs.reset();
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFileResume), ErrorCode::FileNotOpen)); // Consider specific error code
            return changeSts(StsId::kIdle);
        }

        // 1f. Send successful resume response with the calculated position
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagRequestFileResumeRes>(resumePosition, diagRequestFileResumeReq->dataFormat()));
        Log_Info(m_paraRef.log) << "Sent resume response indicating client should start from byte offset " << resumePosition;
        Log_Trace(m_paraRef.log) << "changeSts: kDataTransfer (Resuming)";
        // Note: m_expectedTransferDataSeq logic needs review based on your customer sequence numbering scheme
        m_expectedTransferDataSeq = UDS_36CMD_INIT_SEQUENCE_ID; // Reset sequence for new transfer
        return changeSts(StsId::kDataTransfer);
      
    }
    else {
        // --- START FROM BEGINNING (REPLACE MODE) CASE ---
        Log_Info(m_paraRef.log) << "Starting fresh file download (replace mode).";

        // 2a. Close any existing file handle
        if (m_fs != nullptr) {
            m_fs.reset();
            Log_Debug(m_paraRef.log) << "Closed existing file handle before fresh start.";
        }

        // 2b. Delete existing file if present
        if (fileExistsFlag) {
            deleteFile(filePath);
            Log_Debug(m_paraRef.log) << "Deleted existing file: " << filePath;
        }

        // 2c. Ensure destination directory exists
        if (!bError && !dirExists(destDir)) {
            if (createDir(destDir)) {
                Log_Debug(m_paraRef.log) << "Created missing destination directory: " << destDir;
            } else {
                Log_Error(m_paraRef.log) << "Failed to create destination directory: " << destDir;
                bError = true;
            }
        }

        // 2d. Check disk space for the entire new file
        if (!bError) {
            UInt64 requiredSpace = diagRequestFileResumeReq->fileSize();
            UInt64 availableSpace = getDiskSpace(destDir);
            if (availableSpace <= requiredSpace) {
                Log_Error(m_paraRef.log) << "Insufficient disk space for new file. Available: " << availableSpace << " bytes, Needed: " << requiredSpace << " bytes.";
                bError = true;
            } else {
                Log_Debug(m_paraRef.log) << "Sufficient disk space for new file. Available: " << availableSpace << " bytes, Needed: " << requiredSpace << " bytes.";
            }
        }

        if (!bError) {
            // 2e. Create new empty file
            m_fs = std::make_unique<std::fstream>(filePath.c_str(), std::fstream::out | std::fstream::binary | std::fstream::ate);
            if (!m_fs || !m_fs->is_open()) {
                Log_Error(m_paraRef.log) << "Failed to create new file: " << filePath;
                bError = true;
            } else {
                Log_Debug(m_paraRef.log) << "Successfully created new file: " << filePath;
                // No need close it since in download handle function need use it.
                //m_fs->close(); 
                //m_fs.reset();   // Release the handle, will be reopened by TransferData probably, or reopen here in ate/app mode if needed now
                 // Re-open in ate mode if you need the handle open right away for some reason in replace mode
                 // m_fs = std::make_unique<std::fstream>(filePath.c_str(), std::fstream::out | std::fstream::binary | std::fstream::ate);
            }
        }

        if (bError) {
            // Clean up on error during fresh start setup
            if (m_fs) m_fs.reset();
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFileResume), ErrorCode::FileNotOpen));
            return changeSts(StsId::kIdle);
        }

        // 2f. Update persistence flag to indicate an ongoing download (for potential future resumes)
        OtaPersistence::setFileDownloadFlag(m_paraRef.persistence, true);
        Log_Info(m_paraRef.log) << "Updated resume flag to indicate active download.";

        // 2g. Send successful fresh start response (resume position = 0)
        resumePosition = 0;
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagRequestFileResumeRes>(resumePosition, diagRequestFileResumeReq->dataFormat()));
        Log_Info(m_paraRef.log) << "Sent fresh start response indicating client should start from byte offset " << resumePosition;
        Log_Info(m_paraRef.log) << "changeSts: kDataTransfer (Fresh Start)";
        m_expectedTransferDataSeq = UDS_36CMD_INIT_SEQUENCE_ID; // Reset sequence for new transfer
        return changeSts(StsId::kDataTransfer);
    }
    // Should not be reached, but added for completeness/safety
    Log_Error(m_paraRef.log) << "Unreachable code path in diagFileResume. This indicates a logic error.";
    return changeSts(StsId::kIdle);
}


FuncId FuncDownload::diagRequestDownloadFile(Message& msg)
{
    STUB;
    Bool bError{false};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagRequestDownloadReq* const diagRequestDownloadReq = dynamic_cast<DiagRequestDownloadReq*>(&msg);
    if (diagRequestDownloadReq == nullptr) {
        Log_Error(m_paraRef.log) << "not DiagRequestDownloadReq message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestDownload), ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    String filePath{diagRequestDownloadReq->filepath()};
    String destDir{fileGetDir(filePath)};
    if (filePath.empty()) {
        Log_Error(m_paraRef.log) << "file path is empty";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestDownload), ErrorCode::FilePathInvalid));
        return changeSts(StsId::kIdle);
    }

    const UInt64 startAddress = diagRequestDownloadReq->startAddress();
    Log_Info(m_paraRef.log) << "diagRequestDownloadFile: startAddress=" << startAddress
                            << ", fileSize=" << diagRequestDownloadReq->fileSize();

    if (m_fs != nullptr) {
        m_fs.reset();
        Log_Debug(m_paraRef.log) << "file already open, close";
    }

    if (startAddress > 0) {
        // --- APPEND/RESUME CASE: startAddress > 0 means append data to existing file ---
        Log_Info(m_paraRef.log) << "startAddress > 0, attempting to open existing file for append at offset " << startAddress;

        if (!fileExists(filePath)) {
            Log_Error(m_paraRef.log) << "startAddress > 0 but file does not exist: " << filePath;
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestDownload), ErrorCode::FileNotOpen));
            return changeSts(StsId::kIdle);
        }

        // Flush and fsync existing file to ensure consistent size on disk
        if (m_fs && m_fs->is_open()) {
            m_fs->flush();
            m_fs->close();
            m_fs.reset();

            int fd = open(filePath.c_str(), O_RDWR);
            if (fd >= 0) {
                int syncResult = fsync(fd);
                if (syncResult != 0) {
                    Log_Error(m_paraRef.log) << "fsync failed";
                    bError = true;
                }
                close(fd);
            }
            Log_Debug(m_paraRef.log) << "Flushed, fsync'd and closed existing handle.";
        }

        // Verify actual file size matches startAddress
        const UInt64 actualFileSize = getFileSize(filePath);
        Log_Info(m_paraRef.log) << "Actual file size on disk: " << actualFileSize << ", requested startAddress: " << startAddress;

        if (actualFileSize != startAddress) {
            Log_Error(m_paraRef.log) << "File size mismatch: actual=" << actualFileSize << " != startAddress=" << startAddress;
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestDownload), ErrorCode::FileNotOpen));
            return changeSts(StsId::kIdle);
        }

        // Check disk space for remaining data
        const UInt64 remainingBytes = diagRequestDownloadReq->fileSize();
        const UInt64 availableSpace = getDiskSpace(destDir);
        if (availableSpace <= remainingBytes) {
            Log_Error(m_paraRef.log) << "Insufficient disk space for append. Available: " << availableSpace << " bytes, Needed: " << remainingBytes << " bytes.";
            bError = true;
        }

        if (!bError) {
            // Open existing file for append (in|out|binary|ate puts write pointer at end)
            m_fs = std::make_unique<std::fstream>(filePath.c_str(), std::fstream::in | std::fstream::out | std::fstream::binary | std::fstream::ate);
            if (!m_fs || !m_fs->is_open()) {
                Log_Error(m_paraRef.log) << "Failed to open file for append: " << filePath;
                bError = true;
            } else {
                Log_Debug(m_paraRef.log) << "Opened file for append at position " << startAddress << ": " << filePath;
            }
        }

        if (bError) {
            if (m_fs) m_fs.reset();
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestDownload), ErrorCode::FileNotOpen));
            return changeSts(StsId::kIdle);
        }
    }
    else {
        // --- FRESH START CASE: startAddress == 0 means create new file ---
        if (fileExists(filePath)) {
            deleteFile(filePath);
            Log_Debug(m_paraRef.log) << "file already exist, delete " << filePath;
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
        if (!bError && (getDiskSpace(destDir) > diagRequestDownloadReq->fileSize())) {
            m_fs = std::make_unique<std::fstream>(filePath.c_str(), std::fstream::out | std::fstream::binary | std::fstream::ate);
            Log_Debug(m_paraRef.log) << "create file:" << filePath.c_str();
        }
        else if (!bError) {
            bError = true;
            Log_Error(m_paraRef.log) << "There is no enough disk memory [" << destDir << "] available:" << getDiskSpace(destDir) << " need:" << diagRequestDownloadReq->fileSize();
        }

        if (bError) {
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestDownload), ErrorCode::FileNotOpen));
            Log_Trace(m_paraRef.log) << "changeSts: kIdle";
            return changeSts(StsId::kIdle);
        }
    }

    // update the flag for resume feature (same as diagCreateFile does for service 38)
    const UInt64 totalFileSize = startAddress + diagRequestDownloadReq->fileSize();
    OtaPersistence::setFileDownloadFlag(m_paraRef.persistence, true);
    OtaPersistence::setFileDownloadedSize(m_paraRef.persistence, totalFileSize);
    Log_Info(m_paraRef.log) << "diagRequestDownloadFile req, update resume flag to true, totalFileSize=" << totalFileSize;

    m_expectedTransferDataSeq = UDS_36CMD_INIT_SEQUENCE_ID;
    m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagRequestDownloadRes>(startAddress));
    Log_Info(m_paraRef.log) << "diagRequestDownloadFile: sent response with startAddress=" << startAddress;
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
            m_fs->flush();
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
    
    //update the flag for resume feature
    OtaPersistence::setFileDownloadFlag(m_paraRef.persistence, false);
    Log_Info(m_paraRef.log) << "File transfer exit, update resume flag to false";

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
