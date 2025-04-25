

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

#include "test/funcdownload.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using swupdate::utl::createDir;
using swupdate::utl::deleteFile;
using swupdate::utl::dirExists;
using swupdate::utl::fileExists;
using swupdate::utl::fileGetDir;
using swupdate::utl::getDiskSpace;

using swupdate::utl::File;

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
    const DiagRequestFileReq* const diagRequestFileReq = dynamic_cast<DiagRequestFileReq*>(&msg);
    Bool bError{false};
    if (nullptr != diagRequestFileReq) {
        String filePath{diagRequestFileReq->filepath()};
        String destDir{fileGetDir(filePath)};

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
            // ToDo create file
            m_fs.open(filePath.c_str(), std::fstream::out | std::fstream::binary | std::fstream::ate);
            Log_Debug(m_paraRef.log) << "create file:" << filePath.c_str();
        }
        else {
            bError = true;
            Log_Error(m_paraRef.log) << "There is no enough disk memory [" << destDir << "] available:" << getDiskSpace(destDir) << " need:" << diagRequestFileReq->fileSize();
        }
    }
    else {
        bError = true;
    }

    if (bError) {
        if (nullptr != diagRequestFileReq) {
            getEvent().sendEvent(msg.getSeqId(), diagRequestFileReq->getSrcId(), std::make_unique<DiagRequestFileRes>());
        }
        Log_Trace(m_paraRef.log) << "changeSts: kIdle";
        return changeSts(StsId::kIdle);
    }
    if (nullptr != diagRequestFileReq) {
        getEvent().sendEvent(msg.getSeqId(), diagRequestFileReq->getSrcId(), std::make_unique<DiagRequestFileRes>());
    }
    Log_Trace(m_paraRef.log) << "changeSts: kDataTransfer";
    return changeSts(StsId::kDataTransfer);
}
FuncId FuncDownload::diagTransferData(Message& msg)
{
    const DiagTransferDataReq* const diagTransferDataReq = dynamic_cast<DiagTransferDataReq*>(&msg);
    // TODO check the block counter

    if (nullptr != diagTransferDataReq && m_fs.is_open()) {
        m_fs.write((char*)diagTransferDataReq->data().data(), diagTransferDataReq->data().size());
        getEvent().sendEvent(msg.getSeqId(), diagTransferDataReq->getSrcId(), std::make_unique<DiagTransferDataRes>(diagTransferDataReq->blockCounter()));
    }
    else {
        Log_Error(m_paraRef.log) << "file is not open";
        if (nullptr != diagTransferDataReq) {
            getEvent().sendEvent(msg.getSeqId(), diagTransferDataReq->getSrcId(), std::make_unique<DiagTransferDataRes>(diagTransferDataReq->blockCounter()));
        }
        return changeSts(StsId::kIdle);
    }

    return changeSts(StsId::kDataTransfer);
}
FuncId FuncDownload::diagTransferExit(Message& msg)
{
    STUB;
    const DiagTransferExitReq* const diagTransferExitReq = dynamic_cast<DiagTransferExitReq*>(&msg);
    if (nullptr != diagTransferExitReq && m_fs.is_open()) {
        m_fs.close();
        Log_Trace(m_paraRef.log) << "close file";
    }
    else {
        Log_Error(m_paraRef.log) << "file is not open";
        if (nullptr != diagTransferExitReq) {
            getEvent().sendEvent(msg.getSeqId(), diagTransferExitReq->getSrcId(), std::make_unique<DiagTransferExitRes>());
        }
        return changeSts(StsId::kIdle);
    }
    if (nullptr != diagTransferExitReq) {
        getEvent().sendEvent(msg.getSeqId(), diagTransferExitReq->getSrcId(), std::make_unique<DiagTransferExitRes>());
    }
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

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
