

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

/// @file         src/app/otaclient/Components/DiagProvider/diagdeletehandler.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DIAGDELETEHANDLER_HPP
#define DIAGDELETEHANDLER_HPP

#include <memory>
#include "diaghandlerbase.hpp"
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2524 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2524 # (optional) re-enable last rule; remove or adjust as needed */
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
class DiagDeleteHandler : public DiagHandlerBase
{
public:
    using Ptr = std::shared_ptr<DiagDeleteHandler>;

    /// Explicit parameterized constructor
    DiagDeleteHandler(ComponentParameterRef& paraRef, std::shared_ptr<DiagProvider> providerPtr);

    /// Copy Semantics
    DiagDeleteHandler(const DiagDeleteHandler&) = delete;
    /// Move Semantics
    DiagDeleteHandler(DiagDeleteHandler&& that) noexcept = delete;
    /// Copy Semantics
    DiagDeleteHandler& operator=(const DiagDeleteHandler& that) = delete;
    /// Move Semantics
    DiagDeleteHandler& operator=(DiagDeleteHandler&&) = delete;

    /// Virtual destructor
    ~DiagDeleteHandler() override = default;

    void slaveFileTransferDeleteRes(Message& msg);

    Future<bosch::bsw::otaclient::UDS_38_RequestingtoTransferFileAck> transferFile(UDS_38_RequestingtoTransferFile& transferFile) override;
    Future<bosch::bsw::otaclient::UDS_34_RequestingtoDownloadAck> transferReq(UDS_34_RequestingtoDownload& transferReq) override;
    Future<bosch::bsw::otaclient::UDS_36_TransmittingDataAck> transferData(UDS_36_TransmittingData& transmittingData) override;
    Future<bosch::bsw::otaclient::UDS_37_RequestingtoExitDownloadingModeAck> transferExit(UInt64 size) override;

private:
    Bool isInWhilteList(const Vector<String>& whiltelist, const String& filePath);
    Vector<String> m_pathSlaveWhileList{
        "/tmp/slave_",
        "/log/SLAVE_"};
    Vector<String> m_pathMasterWhileList{
        "/tmp/cam_",
        "/tmp/master_",
        "/log/MASTER_"};

private:
    std::shared_ptr<DiagProvider> m_providerPtr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIAGDELETEHANDLER_HPP
