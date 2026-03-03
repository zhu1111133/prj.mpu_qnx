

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

/// @file         src/app/Ucmm/Components/VsmProvider/vsmprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef VSMPROVIDER_HPP
#define VSMPROVIDER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_vsm_includes.h" /*PRQA S 1012 ++*/
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

using ara::ucm::pkgmgr::OutputSafetyState;
using ara::ucm::pkgmgr::OutputVehicleCheck;

using SkeletonVSM = ara::ucm::pkgmgr::VehicleStateManager;  /// using ara::ucm::pkgmgr::VehicleStateManager

using SafetyStateOutput = ara::ucm::pkgmgr::OutputSafetyState;    /// using ara::ucm::pkgmgr::OutputSafetyState
using VehicleCheckOutput = ara::ucm::pkgmgr::OutputVehicleCheck;  /// using ara::ucm::pkgmgr::OutputVehicleCheck

using DoPromiseTypeVsm = ara::core::Variant<ara::core::Promise<SafetyStateOutput>,
                                            ara::core::Promise<VehicleCheckOutput>,
                                            ara::core::Promise<void>>;  /// using ara::core::Variant

class VsmProvider : public EventService, public ara::ucm::pkgmgr::skeleton::VehicleStateManagerSkeleton
{
public:
    using Ptr = std::unique_ptr<VsmProvider>;

    /// Explicit parameterized constructor
    VsmProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const ara::com::InstanceIdentifier& instance, ara::com::MethodCallProcessingMode mode);

    /// Copy Semantics
    VsmProvider(const VsmProvider&) = delete;
    /// Move Semantics
    VsmProvider(VsmProvider&& that) noexcept = delete;
    /// Copy Semantics
    VsmProvider& operator=(const VsmProvider& that) = delete;
    /// Move Semantics
    VsmProvider& operator=(VsmProvider&&) = delete;

    /// Virtual destructor
    ~VsmProvider() override;

    Future<OutputSafetyState> SafetyState(const SafetyStatesVectorType input0) override;
    Future<OutputVehicleCheck> VehicleCheck(const bool input0) override;

    void start() override;
    void stop() override;

private:
    void safeMapEmplace(SeqId seqId, DoPromiseTypeVsm&& pr);
//#if 0
//    DoPromiseTypeVsm&& safeMapAt(SeqId seqId);
//    void safeMapErase(SeqId seqId);
//#endif

private:
    void setSafetyConditionsInner(const SafetyConditionsVectorType& safetyConditions);
    void resSafetyState(const Message& msg) const;
    void resVehicleCheck(const Message& msg) const;
    void setSafetyConditions(Message& msg);

    // XXX to be removed
    static ara::core::String toString(const SafetyConditionsVectorType& conditions);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "VsmProvider"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    ComponentParameterRef& m_paraRef;

    SafetyConditionsVectorType m_currSftyConds{};  /// variable that holds the safety conditions currently in use
    ara::core::Map<SeqId, DoPromiseTypeVsm> m_promiseMap{};
    std::mutex m_promiseMapMutex{};  /// protects m_promiseMap
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //VSMPROVIDER_HPP
