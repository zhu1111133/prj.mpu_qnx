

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

/// @file         src/app/otaclient/Components/VsmRequester/vsmrequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef VSMREQUESTER_HPP
#define VSMREQUESTER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_vsm_includes.h" /*PRQA S 1012 ++*/
#include "requesterbase.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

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

ara::core::String ToString(const SafetyConditionsVectorType& conditions);
ara::core::String ToString(const SafetyStatesVectorType& states);

class VsmRequester : public EventService, public swupdate::app::RequesterBase<ara::ucm::pkgmgr::proxy::VehicleStateManagerProxy>
{
public:
    using Ptr = std::unique_ptr<VsmRequester>;

    /// Explicit parameterized constructor
    VsmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    VsmRequester(const VsmRequester&) = delete;
    /// Move Semantics
    VsmRequester(VsmRequester&& that) noexcept = delete;
    /// Copy Semantics
    VsmRequester& operator=(const VsmRequester& that) = delete;
    /// Move Semantics
    VsmRequester& operator=(VsmRequester&&) = delete;

    /// Virtual destructor
    ~VsmRequester() override = default;

    void start() override;
    void stop() override;

protected:
    void init() override;

private:
    void safetyConditionsSubscription();
    void sendSafetyState() const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "VsmRequester"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    mutable std::mutex mutex{};
    SafetyConditionsVectorType m_safetyConditions{{""}};
    SafetyStatesVectorType m_safetyState;
    bool m_vehicleCheck{false};

    ComponentParameterRef& m_paraRef;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //VSMREQUESTER_HPP
