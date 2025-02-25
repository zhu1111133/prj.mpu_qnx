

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

/// @file         src/app/Ucm/Components/StmRequester/stmrequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef STMREQUESTER_HPP
#define STMREQUESTER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/stm_includes.h" /*PRQA S 1012 ++*/
#include "requesterbase.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class StmRequester : public EventService, public swupdate::app::RequesterBase<ara::sm::update_request::proxy::UpdateRequestProxy>
{
public:
    using Ptr = std::unique_ptr<StmRequester>;

    /// Explicit parameterized constructor
    StmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    void start() override;
    void stop() override;

    /// Copy Semantics
    StmRequester(const StmRequester&) = delete;
    /// Move Semantics
    StmRequester(StmRequester&& that) noexcept = delete;
    /// Copy Semantics
    StmRequester& operator=(const StmRequester& that) = delete;
    /// Move Semantics
    StmRequester& operator=(StmRequester&&) = delete;

    /// Virtual destructor
    ~StmRequester() override = default;

private:
    void init() override;

    void requestUpdateSession(Message& msg);
    void stopUpdateSession(Message& msg);
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "StmRequester"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    using Lock = std::lock_guard<std::mutex>;
    std::mutex m_mutex{};
    ComponentParameterRef& m_paraRef;
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //STMREQUESTER_HPP
