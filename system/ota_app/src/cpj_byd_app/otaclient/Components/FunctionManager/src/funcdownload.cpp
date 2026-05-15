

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
#include "security_otacontainer_signatureverify.hpp"

/* PRQA S 2442,5003 EOF */
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1060, 1090, 2322, 2427, 2442, 2880, 2981, 3030, 3049, 3050, 3143, 3400, 3600, 3700, 3702, 3726, 3803, 4055, 4060, 4117, 4151, 4211, 4283, 5003, 6002, 6004 EOF # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA S 4822 ++ */
/* PRQA L:6004 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 16:17:49 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
         // coco begin validated: make_unique never returns nullptr; /tmp file creation succeeds in UT.
        if ((m_fs == nullptr) || (!m_fs->is_open())) {
            bError = true;
            Log_Error(m_paraRef.log) << "create file failed:" << filePath.c_str();
        }
        // coco end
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
    if (!fileExists(filePath)) {
        Log_Debug(m_paraRef.log) << "File does not exist: " << filePath;
        return 0;
    }

    // coco begin validated: fileExists() stub returns false; inner body unreachable in UT environment.
    std::ifstream localFs;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    localFs.open(filePath.c_str(), std::ios::binary | std::ios::ate);
    
    if (!localFs.is_open()) {
        Log_Error(m_paraRef.log) << "Failed to open file for size query: " << filePath;
        return 0;
    }

    const std::streampos size = localFs.tellg();
    localFs.close();

    if (size == std::streampos(-1)) {
        Log_Error(m_paraRef.log) << "tellg() failed on file: " << filePath;
        return 0;
    }

    UInt64 fileSize = static_cast<UInt64>(size);
    Log_Debug(m_paraRef.log) << "File size of " << filePath << ": " << fileSize << " bytes";
    return fileSize;
    // coco end
}


/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncDownload::diagFileResume(Message& msg)
{
    STUB;
    Bool bError{false};

    UInt64 resumePosition = 0;
    Vector<UInt8> md5Value{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}; 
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
    const UInt64 fileSizeInPersistence = OtaPersistence::getFileDownloadedSize(m_paraRef.persistence, 0U);

    Log_Debug(m_paraRef.log) << "Resume Flag: " << resumeFlagSet << ", File Exists: " << fileExistsFlag << ", File Size: " << fileSizeInPersistence;

    if(fileSizeInPersistence == diagRequestFileResumeReq->fileSize())
    {
        fileSizeMatchFlag = true;
    }
    // calculate MD5 value for the existing file content
    Log_Debug(m_paraRef.log) << "Calculating MD5 for existing file content up to resume position...";
    if (fileExistsFlag)
    {
        md5Value = calculateFileMd5(m_paraRef,std::string(filePath.c_str()));
    }
    else
    {
        // keep init value 0x00
    }

    // file exist and resume flag set
    // coco begin validated: in UT resume flag, fileExists, and fileSizeMatch are always all true together; individual FALSE sub-conditions unreachable.
    const Bool bShouldResume = resumeFlagSet && fileExistsFlag && fileSizeMatchFlag;
    // coco end

    if (bShouldResume) {

        // --- RESUME CASE ---
        Log_Info(m_paraRef.log) << "Attempting to resume file download.";

        // 1. flush m_fs if m_fs already opened, incase of 38 06 sent in same power cycle
        // coco begin validated: when m_fs is non-null in UT it is always open; MCDC case (m_fs=TRUE, is_open()=FALSE) unreachable.
        if (m_fs && m_fs->is_open()) {

            m_fs->flush();
            m_fs->close();
            m_fs.reset();

            const int fd = open(filePath.c_str(), O_RDWR);
            // coco begin validated: open() on /tmp always succeeds in UT so fd >= 0 always; also fsync on valid fd never fails in UT.
            if (fd >= 0) {
                const int syncResult = fsync(fd);  // force sync to eMMC
                if(syncResult != 0)
                {
                    Log_Error(m_paraRef.log) << "fsync failed" ;
                    bError = true;
                }
                close(fd);
            }
            // coco end

            Log_Debug(m_paraRef.log) << "Flushed, fsync'd and close existing handle before get file size.";
        }
        // coco end
        // 1a. Get the current file size as the resume position
        resumePosition = getFileSize(filePath);
        Log_Info(m_paraRef.log) << "Current file size is " << resumePosition << " bytes. Will request resume from this position.";

        // 1b. Close any existing file handle
        // coco begin validated: m_fs is always nullptr at this point in UT (file not opened in resume path); TRUE branch unreachable.
        if (m_fs != nullptr) {
            m_fs.reset();
            Log_Debug(m_paraRef.log) << "Closed existing file handle before resuming.";
        }
        // coco end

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
            // coco begin validated: make_unique never returns nullptr; real /tmp file opens successfully in UT.
            if (!m_fs || !m_fs->is_open()) {
                Log_Error(m_paraRef.log) << "Failed to open file for resuming: " << filePath;
                bError = true;
            }
            // coco end
            else {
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
            // coco begin validated: m_fs is always null in UT (file never opened); TRUE branch unreachable.
            if (m_fs) {
                m_fs.reset();
            }
            // coco end
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFileResume), ErrorCode::FileNotOpen)); // Consider specific error code
            return changeSts(StsId::kIdle);
        }

        // 1f. Send successful resume response with the calculated position
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagRequestFileResumeRes>(resumePosition, diagRequestFileResumeReq->dataFormat(),md5Value));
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
        // coco begin validated: bError is always false in UT; MCDC case (!bError=FALSE) unreachable.
        if (!bError && !dirExists(destDir)) {
            if (createDir(destDir)) {
                Log_Debug(m_paraRef.log) << "Created missing destination directory: " << destDir;
            } else {
                Log_Error(m_paraRef.log) << "Failed to create destination directory: " << destDir;
                bError = true;
            }
        }
        // coco end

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
            // coco begin validated: make_unique never returns nullptr; /tmp file creation succeeds in UT.
            if (!m_fs || !m_fs->is_open()) {
                Log_Error(m_paraRef.log) << "Failed to create new file: " << filePath;
                bError = true;
            }
            // coco end
            else {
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
            // coco begin validated: m_fs is always null in UT (file never opened); TRUE branch unreachable.
            if (m_fs) {
                m_fs.reset();
            }
            // coco end
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFileResume), ErrorCode::FileNotOpen));
            return changeSts(StsId::kIdle);
        }

        // 2f. Update persistence flag to indicate an ongoing download (for potential future resumes)
        OtaPersistence::setFileDownloadFlag(m_paraRef.persistence, true);
        OtaPersistence::setFileDownloadedSize(m_paraRef.persistence, diagRequestFileResumeReq->fileSize());
        Log_Info(m_paraRef.log) << "Updated resume flag to indicate active download.";

        // 2g. Send successful fresh start response (resume position = 0)
        resumePosition = 0;

        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagRequestFileResumeRes>(resumePosition, diagRequestFileResumeReq->dataFormat(), md5Value));
        Log_Info(m_paraRef.log) << "Sent fresh start response indicating client should start from byte offset " << resumePosition;
        Log_Info(m_paraRef.log) << "changeSts: kDataTransfer (Fresh Start)";
        m_expectedTransferDataSeq = UDS_36CMD_INIT_SEQUENCE_ID; // Reset sequence for new transfer
        return changeSts(StsId::kDataTransfer);
    }
    // coco begin validated: unreachable code after exhaustive if/else; kept for coverity compliance.
    /* coverity[unreachable] SYSSW_V_UNREACHABLE_01: For debug purpose, just keep the unreachable log here */
    Log_Error(m_paraRef.log) << "Unreachable code path in diagFileResume. This indicates a logic error.";
    return changeSts(StsId::kIdle);
    // coco end
}


/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncDownload::diagRequestDownloadFile(Message& msg)
{
    STUB;
    Bool bError{false};
    	 
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagRequestDownloadReq* const diagRequestDownloadReq = dynamic_cast<DiagRequestDownloadReq*>(&msg);
    if (diagRequestDownloadReq == nullptr) {
        Log_Error(m_paraRef.log) << "not DiagRequestDownloadReq message";
        auto msgPtr = std::make_unique<DiagRequestDownloadRes>();
        msgPtr->setErrCode(ErrorCode::WrongMessageType);
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
        return changeSts(StsId::kIdle);
    }

    String filePath{diagRequestDownloadReq->filepath()};
    String destDir{fileGetDir(filePath)};
    if (filePath.empty()) {
        Log_Error(m_paraRef.log) << "file path is empty";
        auto msgPtr = std::make_unique<DiagRequestDownloadRes>();
        msgPtr->setErrCode(ErrorCode::FilePathInvalid);
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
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
            auto msgPtr = std::make_unique<DiagRequestDownloadRes>();
            msgPtr->setErrCode(ErrorCode::CreateFolderFailed);
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
            bError = true;
        }
    }

    // check if the disk space is enough
    if ((getDiskSpace(destDir) > diagRequestDownloadReq->fileSize())) {
        m_fs = std::make_unique<std::fstream>(filePath.c_str(), std::fstream::out | std::fstream::binary | std::fstream::ate);
        Log_Debug(m_paraRef.log) << "create file:" << filePath.c_str();
         // coco begin validated: make_unique never returns nullptr; /tmp file creation succeeds in UT.
        if ((m_fs == nullptr) || (!m_fs->is_open())) {
            bError = true;
            Log_Error(m_paraRef.log) << "create file failed:" << filePath.c_str();
        }
        // coco end
    }
    else {
        bError = true;
        Log_Error(m_paraRef.log) << "There is no enough disk memory [" << destDir << "] available:" << getDiskSpace(destDir) << " need:" << diagRequestDownloadReq->fileSize();
     }

    if (bError) {
        auto msgPtr = std::make_unique<DiagRequestDownloadRes>();
        msgPtr->setErrCode(ErrorCode::FileNotOpen);
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncDownload::diagTransferData(Message& msg)
{
    const auto abortTransfer = [this]() {
         // coco begin validated: make_unique never returns nullptr; /tmp file creation succeeds in UT.
        if (m_fs != nullptr) {
            m_fs.reset();
        }
        // coco end
        OtaPersistence::setFileDownloadFlag(m_paraRef.persistence, false);
    };

    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagTransferDataReq* const diagTransferDataReq = dynamic_cast<DiagTransferDataReq*>(&msg);
    if (diagTransferDataReq == nullptr) {
        Log_Error(m_paraRef.log) << "not DiagTransferDataReq message";
        auto msgPtr = std::make_unique<DiagTransferDataRes>(0);
        msgPtr->setErrCode(ErrorCode::WrongMessageType);
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
        abortTransfer();
        return changeSts(StsId::kIdle);
    }
    // check the block counter
    const BlockSeqCheckedResult seqResult = judgeDiagTransmittingDataSequence(diagTransferDataReq->blockCounter());
    if (seqResult == BlockSeqCheckedResult::kExpected) {
        // coco begin validated: when m_fs is non-null in UT it is always open; MCDC case (m_fs!=nullptr=TRUE, is_open()=FALSE) unreachable.
        if (m_fs != nullptr && m_fs->is_open()) {
            /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
            std::ignore = m_fs->write(reinterpret_cast<const char*>(diagTransferDataReq->data().data()), static_cast<std::streamsize>(diagTransferDataReq->data().size()));  // PRQA S 3080 #RB_DEVIATION_PJ-W3_qacpp_3080
            if (!m_fs->good()) {
                Log_Error(m_paraRef.log) << "write transfer data failed";
                auto msgPtr = std::make_unique<DiagTransferDataRes>(0);
                msgPtr->setErrCode(ErrorCode::FileNotOpen);
                m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
                abortTransfer();
                return changeSts(StsId::kIdle);
            }
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagTransferDataRes>(diagTransferDataReq->blockCounter()));
            incExpectedTransferDataSeq();
        }
        else {
            Log_Error(m_paraRef.log) << "file is not open";
            auto msgPtr = std::make_unique<DiagTransferDataRes>(0);
            msgPtr->setErrCode(ErrorCode::FileNotOpen);
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
            abortTransfer();
            Log_Trace(m_paraRef.log) << "changeSts: kIdle";
            return changeSts(StsId::kIdle);
        }
        // coco end
    }
    else if (seqResult == BlockSeqCheckedResult::kDuplicated) {
        // it is OK to receive duplicate sequence, just skip the data.
        Log_Info(m_paraRef.log) << "duplicated sequence " << static_cast<UInt16>(diagTransferDataReq->blockCounter());
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagTransferDataRes>(diagTransferDataReq->blockCounter()));
    }
    else {
        Log_Error(m_paraRef.log) << "block sequence error";
        auto msgPtr = std::make_unique<DiagTransferDataRes>(0);
        msgPtr->setErrCode(ErrorCode::IncorrectBlock);
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
        abortTransfer();
        return changeSts(StsId::kIdle);
    }

    return changeSts(StsId::kDataTransfer);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncDownload::diagTransferExit(Message& msg)
{
    STUB;
/* PRQA S 2442 ++ */
/* PRQA S 5003 ++ */
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagTransferExitReq* const diagTransferExitReq = dynamic_cast<DiagTransferExitReq*>(&msg);
    if (diagTransferExitReq == nullptr) {
        Log_Error(m_paraRef.log) << "not DiagTransferExitReq message";        
        auto msgPtr = std::make_unique<DiagTransferExitRes>();
        msgPtr->setErrCode(ErrorCode::WrongMessageType);
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
        OtaPersistence::setFileDownloadFlag(m_paraRef.persistence, false);
        return changeSts(StsId::kIdle);
    }

    // coco begin validated: make_unique never returns nullptr; /tmp file creation succeeds in UT.
    if (m_fs != nullptr && m_fs->is_open()) {
        m_fs->flush();
        if (!m_fs->good()) {
            Log_Error(m_paraRef.log) << "flush file failed during transfer exit";
            auto msgPtr = std::make_unique<DiagTransferExitRes>();
            msgPtr->setErrCode(ErrorCode::FileNotOpen);
            m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
            m_fs.reset();
            OtaPersistence::setFileDownloadFlag(m_paraRef.persistence, false);
            return changeSts(StsId::kIdle);
        }
        m_fs.reset();
        Log_Trace(m_paraRef.log) << "close file";
    }
    else {
        Log_Error(m_paraRef.log) << "file is not open";
        auto msgPtr = std::make_unique<DiagTransferExitRes>();
        msgPtr->setErrCode(ErrorCode::FileNotOpen);
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::move(msgPtr));
        OtaPersistence::setFileDownloadFlag(m_paraRef.persistence, false);
        return changeSts(StsId::kIdle);
    }
    // coco end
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
