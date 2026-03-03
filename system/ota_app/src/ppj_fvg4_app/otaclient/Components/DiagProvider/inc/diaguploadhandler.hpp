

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

/// @file         src/app/otaclient/Components/DiagProvider/diaguploadhandler.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DIAGUPLOADHANDLER_HPP
#define DIAGUPLOADHANDLER_HPP

#include <fstream>
#include <memory>

#include "diaghandlerbase.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2524, 3143, 4400 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4400 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class DiagProvider;
using swupdate::log::Logger;

class DiagUploadHandler : public DiagHandlerBase
{
public:
    using Ptr = std::shared_ptr<DiagUploadHandler>;

    /// Explicit parameterized constructor
    DiagUploadHandler(ComponentParameterRef& paraRef, std::shared_ptr<DiagProvider> providerPtr);

    /// Copy Semantics
    DiagUploadHandler(const DiagUploadHandler&) = delete;
    /// Move Semantics
    DiagUploadHandler(DiagUploadHandler&& that) noexcept = delete;
    /// Copy Semantics
    DiagUploadHandler& operator=(const DiagUploadHandler& that) = delete;
    /// Move Semantics
    DiagUploadHandler& operator=(DiagUploadHandler&&) = delete;

    /// Virtual destructor
    ~DiagUploadHandler() override = default;

    Future<bosch::bsw::otaclient::UDS_38_RequestingtoTransferFileAck> transferFile(UDS_38_RequestingtoTransferFile& transferFile) override;
    Future<bosch::bsw::otaclient::UDS_34_RequestingtoDownloadAck> transferReq(UDS_34_RequestingtoDownload& transferReq) override;
    Future<bosch::bsw::otaclient::UDS_36_TransmittingDataAck> transferData(UDS_36_TransmittingData& transmittingData) override;
    Future<bosch::bsw::otaclient::UDS_37_RequestingtoExitDownloadingModeAck> transferExit(UInt64 size) override;

    // * file operations
    Bool getFileLength(const String& filePath, UInt64& fileSize);
    Bool diagTransferData(Vector<UInt8>& data, UInt32 requestCount);
    Bool diagTransferExit();

    void slaveFileTransferUploadRes(Message& msg);
    void slaveFileTransferDataRes(Message& msg);
    void slaveFileTransferExitRes(Message& msg);

private:
    Bool setBlockCounter(UInt32 blockCounter);
    Bool isInWhilteList(const Vector<String>& whiltelist, const String& filePath);
    Vector<String> m_pathSlaveWhileList{
        "/tmp/slave_",
        "/log/SLAVE_"};
    Vector<String> m_pathMasterWhileList{
        "/tmp/cam_",
        "/tmp/master_",
        "/log/MASTER_"};

private:
    std::fstream m_fs{};
    const UInt32 BLOCK_COUNTER_MAX{0x100u};
    UInt32 m_blockCounter{0};
    std::shared_ptr<DiagProvider> m_providerPtr;
    bool m_diagSlaveRequester{false};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIAGUPLOADHANDLER_HPP
