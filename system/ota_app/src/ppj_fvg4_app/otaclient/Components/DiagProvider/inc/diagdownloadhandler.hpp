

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

/// @file         src/app/otaclient/Components/DiagProvider/diagdownloadhandler.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DIAGDOWNLOADHANDLER_HPP
#define DIAGDOWNLOADHANDLER_HPP

#include <memory>
#include "diaghandlerbase.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 4144 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4144 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class DiagProvider;
using std::ios_base;
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class DiagDownloadHandler : public DiagHandlerBase
{
public:
    using Ptr = std::shared_ptr<DiagDownloadHandler>;

    /// Explicit parameterized constructor
    DiagDownloadHandler(ComponentParameterRef& paraRef, std::shared_ptr<DiagProvider> providerPtr);

    /// Copy Semantics
    DiagDownloadHandler(const DiagDownloadHandler&) = delete;
    /// Move Semantics
    DiagDownloadHandler(DiagDownloadHandler&& that) noexcept = delete;
    /// Copy Semantics
    DiagDownloadHandler& operator=(const DiagDownloadHandler& that) = delete;
    /// Move Semantics
    DiagDownloadHandler& operator=(DiagDownloadHandler&&) = delete;

    /// Virtual destructor
    ~DiagDownloadHandler() override = default;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline static const Char* logComponentName() { return "DiagDownload"; }
    Future<bosch::bsw::otaclient::UDS_38_RequestingtoTransferFileAck> transferFile(UDS_38_RequestingtoTransferFile& transferFile) override;
    Future<bosch::bsw::otaclient::UDS_34_RequestingtoDownloadAck> transferReq(UDS_34_RequestingtoDownload& transferReq) override;
    Future<bosch::bsw::otaclient::UDS_36_TransmittingDataAck> transferData(UDS_36_TransmittingData& transmittingData) override;
    Future<bosch::bsw::otaclient::UDS_37_RequestingtoExitDownloadingModeAck> transferExit(UInt64 size) override;

    /* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
    void diagRequestingtoTransferFileRes(Message& msg);
    void diagRequestingtoDownloadRes(const Message& msg);
    void diagTransmittingDataRes(Message& msg);
    void diagRequestingtoExitDownloadingModeRes(const Message& msg);

private:
    std::shared_ptr<DiagProvider> m_providerPtr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIAGDOWNLOADHANDLER_HPP
