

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

/// @file         src/app/FlashAdapter/Components/EsmRequester/esmrequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef ESMREQUESTER_HPP
#define ESMREQUESTER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/esm_includes.h" /*PRQA S 1012 ++*/
#include "requesterbase.hpp"
namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using com::bosch::wave3::esm::OutputGetSwitchFwUpdateState;
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class EsmRequester : public EventService, public swupdate::app::RequesterBase<com::bosch::wave3::esm::proxy::EsmInterfaceProxy>
{
public:
    using Ptr = std::unique_ptr<EsmRequester>;

    /// Explicit parameterized constructor
    EsmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    EsmRequester(const EsmRequester&) = delete;
    /// Move Semantics
    EsmRequester(EsmRequester&& that) noexcept = delete;
    /// Copy Semantics
    EsmRequester& operator=(const EsmRequester& that) = delete;
    /// Move Semantics
    EsmRequester& operator=(EsmRequester&&) = delete;

    /// Virtual destructor
    ~EsmRequester() override = default;

    void start() override;
    void stop() override;

    void funcSwitchFwUpdateReq(Message& msg);
    void funcResultReadReq(Message& msg);
    void funcFuseStsReadReq(Message& msg);

protected:
    void init() override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "EsmRequester"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    std::mutex m_mutex{};
    ComponentParameterRef& m_paraRef;
    String m_version{""};
    EfuseStatus m_efuseStatus{EfuseStatus::NONE_EFUSE};
    Bool m_efuseStatusGetResult{false};
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //ESMREQUESTER_HPP
