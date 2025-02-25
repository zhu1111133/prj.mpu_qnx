

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/DiagRequester/inc/diagrequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DIAGREQUESTER_HPP
#define DIAGREQUESTER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/diag_dtc_includes.h" /*PRQA S 1012 ++*/
#include "requesterbase.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class DiagRequester : public EventService, public swupdate::app::RequesterBase<diag::clear::dtc::proxy::Svi_DiagClearDtcProxy>
{
public:
    using Ptr = std::unique_ptr<DiagRequester>;

    /// Explicit parameterized constructor
    DiagRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    DiagRequester(const DiagRequester&) = delete;
    /// Move Semantics
    DiagRequester(DiagRequester&& that) noexcept = delete;
    /// Copy Semantics
    DiagRequester& operator=(const DiagRequester& that) = delete;
    /// Move Semantics
    DiagRequester& operator=(DiagRequester&&) = delete;

    /// Virtual destructor
    ~DiagRequester() override = default;

    void start() override;
    void stop() override;

    void init() override;

    void clearDTC(Message& msg);

private:
    void sendError(swupdate::com::MsgId msgId, swupdate::com::SeqId seqId, swupdate::com::DstEventId dstId, swupdate::com::ErrorCode code);

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DiagRequester"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    using Lock = std::lock_guard<std::mutex>;
    ComponentParameterRef& m_paraRef;
    std::mutex m_mutex{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIAGREQUESTER_HPP
