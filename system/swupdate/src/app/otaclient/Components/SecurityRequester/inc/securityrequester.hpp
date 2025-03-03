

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

/// @file         src/app/otaclient/Components/SecurityRequester/src/securityrequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef SECURITYREQUESTER_HPP
#define SECURITYREQUESTER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/security_includes.h" /*PRQA S 1012 ++*/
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

class SecurityRequester : public EventService, public swupdate::app::RequesterBase<com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy>
{
public:
    using Ptr = std::unique_ptr<SecurityRequester>;

    /// Explicit parameterized constructor
    SecurityRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    SecurityRequester(const SecurityRequester&) = delete;
    /// Move Semantics
    SecurityRequester(SecurityRequester&& that) noexcept = delete;
    /// Copy Semantics
    SecurityRequester& operator=(const SecurityRequester& that) = delete;
    /// Move Semantics
    SecurityRequester& operator=(SecurityRequester&&) = delete;

    /// Virtual destructor
    ~SecurityRequester() override = default;
    void funcSecurityCheckReq(Message& msg);
    void funcSecurityLifeCycleReq(Message& msg);

    void start() override;
    void stop() override;

    void init() override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "Security"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

    ComponentParameterRef& m_paraRef;
    std::mutex m_mutex{};
    String m_hash{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //SECURITYREQUESTER_HPP
