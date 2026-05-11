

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
#include <filesystem>

/* PRQA S 2442,5003, 3242 EOF */
// 3242 # Reserved for future event callback registration.

namespace bosch
{
namespace bsw
{
namespace otaclient
{
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
DiagDeleteHandler::DiagDeleteHandler(ComponentParameterRef& paraRef, std::shared_ptr<DiagProvider> providerPtr)
    : DiagHandlerBase{paraRef}
    , m_providerPtr{providerPtr}
{
    // Reserved for future event callback registration.
    static_cast<void>(m_providerPtr);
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

    if (isInWhilteList(m_pathMasterWhileList, filePath)) {
        // std::filesystem::remove() maps to POSIX unlink() which is synchronous and atomic.
        // Returns true only when the directory entry has been successfully removed.
        // No additional polling verification is needed: a true return is a sufficient guarantee
        // that the file is no longer accessible via this path.
        const bool removed = std::filesystem::remove(filePath.c_str());
        if (!removed) {
            // File does not exist - return NRC 31 (RequestOutOfRange)
            Log_Warn(m_paraRef.log) << "38 delete: File not found: " << filePath;
            ack.setError(UDSMessage::UDSErrorDef::UDSNG);
            ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
        }
        else {
            // File successfully removed
            Log_Info(m_paraRef.log) << "38 delete: File successfully deleted: " << filePath;
        }
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        p.set_value(ack);
        return f;
    }
    else {
        Log_Error(m_paraRef.log) << "38 delete: Path not in whitelist: " << filePath;
        ack.setError(UDSMessage::UDSErrorDef::UDSNG);
        // NRC 31: RequestOutOfRange - path not authorized/in valid range
        ack.setUdsNrcError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
    }

    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
    p.set_value(ack);
    return f;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Future<UDS_34_RequestingtoDownloadAck> DiagDeleteHandler::transferReq(UDS_34_RequestingtoDownload& transferReq)
{
    STUB;
    std::ignore = transferReq;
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
/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
Bool DiagDeleteHandler::isInWhilteList(const Vector<String>& whiltelist, const String& filePath)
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
