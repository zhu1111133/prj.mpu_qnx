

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
#include "requesterbase.hpp"
#include "sign_verify.h"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class SecurityRequester : public EventService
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
    virtual ~SecurityRequester() = default;
    void funcSecurityCheckReq(Message& msg);

    void start() override;
    void stop() override;

private:
    inline const Char* logComponentName() const { return "Security"; }

    ComponentParameterRef& m_paraRef;
    std::mutex m_mutex;
    //bosch::bsw::security::SigVerify m_SigVerify;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //SECURITYREQUESTER_HPP
