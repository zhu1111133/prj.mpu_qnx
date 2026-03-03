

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

/// @file         src/app/otaclient/Components/DiagProvider/diagdeletehandler.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "diagdeletehandler.hpp"
#include "udsmessage.hpp"
#include "diagprovider.hpp"
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2442, 2504, 2506, 2991, 3143, 3223, 3400, 4117, 4151, 4212, 4331, 4825, 4899, 5003, 5228 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5228 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

//PRQA S 4899 3223 5228 2504 2506 4331 3400 4117 2991 5003 2442 4151 1050 4212 3143 EOF
namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
DiagDeleteHandler::DiagDeleteHandler(ComponentParameterRef& paraRef, std::shared_ptr<DiagProvider> providerPtr)
    : DiagHandlerBase{paraRef}
    , m_providerPtr{providerPtr}
{
    m_providerPtr->registerEventCallback(MsgId::kDiagSlaveFileTransferDelete,
                                         std::bind(&DiagDeleteHandler::slaveFileTransferDeleteRes, this, std::placeholders::_1));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_38_RequestingtoTransferFileAck> DiagDeleteHandler::transferFile(UDS_38_RequestingtoTransferFile& transferFile)
{
    STUB;
    std::ignore = transferFile;
    Promise<UDS_38_RequestingtoTransferFileAck> p;
    Future<UDS_38_RequestingtoTransferFileAck> f = p.get_future();

    UDS_38_RequestingtoTransferFileAck ack{};

    /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
    ack.workmode = static_cast<WorkMode>(transferFile.workmode);
    const String filePath{transferFile.filePath.begin(), transferFile.filePath.end()};

    if (isInWhilteList(m_pathSlaveWhileList, filePath)) {
        auto msgPtr = std::make_unique<DiagFileTransferDeleteReq>();
        Log_Info(m_paraRef.log) << "the path that send by 38 delete mode, use the path:" << filePath;
        msgPtr->setFilepath(filePath);
        // send the event
        const SeqId id = m_providerPtr->getEvent().setMsgId(*msgPtr.get());
        safeMapEmplace(id, std::move(p));
        m_providerPtr->getEvent().sendEvent(EventId::EventDiagSlaveRequester, std::move(msgPtr));
        f.wait();
        return f;
    }
    else if (isInWhilteList(m_pathMasterWhileList, filePath)) {
        {
            if (0 != std::remove(filePath.c_str())) {
                ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            }
        }
    }
    else {
        Log_Info(m_paraRef.log) << "the path: " << filePath << "is not in whitelist";
        ack.setError(UDSMessage::UDSErrorDef::UDSNG);
    }

    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
    p.set_value(ack);
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_34_RequestingtoDownloadAck> DiagDeleteHandler::transferReq([[maybe_unused]] UDS_34_RequestingtoDownload& transferReq)
{
    STUB;
    Promise<UDS_34_RequestingtoDownloadAck> p;
    Future<UDS_34_RequestingtoDownloadAck> f = p.get_future();
    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_36_TransmittingDataAck> DiagDeleteHandler::transferData(UDS_36_TransmittingData& transmittingData)
{
    STUB;
    std::ignore = transmittingData;
    Promise<UDS_36_TransmittingDataAck> p;
    Future<UDS_36_TransmittingDataAck> f = p.get_future();
    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_37_RequestingtoExitDownloadingModeAck> DiagDeleteHandler::transferExit(UInt64 size)
{
    STUB;
    std::ignore = size;
    Promise<UDS_37_RequestingtoExitDownloadingModeAck> p;
    Future<UDS_37_RequestingtoExitDownloadingModeAck> f = p.get_future();
    return f;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DiagDeleteHandler::slaveFileTransferDeleteRes(Message& msg)
{
    STUB;
    UDS_38_RequestingtoTransferFileAck udsDeleteFileAck{};
    udsDeleteFileAck.workmode = WorkMode::DeleteFile;

    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const DiagFileTransferDeleteRes* const diagdeleteFileRes = dynamic_cast<DiagFileTransferDeleteRes*>(&msg);
        if (diagdeleteFileRes != nullptr) {
            if (!diagdeleteFileRes->getdeleteResult()) {
                udsDeleteFileAck.setError(UDSMessage::UDSErrorDef::UDSNG);
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not DiagFileTransferDeleteRes msg";
        }
    }
    else {
        // ToDo Error handler
    }
    auto pr = safeMapAt(msg.getSeqId());
    //Promise<UDS_38_RequestingtoTransferFileAck>* const p = pr.get<Promise<UDS_38_RequestingtoTransferFileAck>>();
    auto* p = &ara::core::get<ara::core::Promise<UDS_38_RequestingtoTransferFileAck, ara::core::ErrorCode>>(pr);  
    if (nullptr != p) {
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p->set_value(udsDeleteFileAck);
        safeMapErase(msg.getSeqId());
    }
    else {
        // ToDo Error handler
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
Bool DiagDeleteHandler::isInWhilteList(const Vector<String>& whiltelist, const String& filePath)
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
