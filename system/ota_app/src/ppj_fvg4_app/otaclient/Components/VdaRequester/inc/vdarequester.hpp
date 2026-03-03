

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

/// @file         src/app/otaclient/Components/VdaRequester/vdarequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef VDAREQUESTER_HPP
#define VDAREQUESTER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_vda_includes.h" /*PRQA S 1012 ++*/
#include "requesterbase.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 3143, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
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

struct VdaReqCounter
{
    std::atomic<UInt64> swProcessProgressCnt{0};
    void incSwProcessProgressCnt() { swProcessProgressCnt++; }
};

class VdaRequester : public EventService, public swupdate::app::RequesterBase<ara::ucm::pkgmgr::vdi::proxy::VehicleDriverApplicationProxy>
{
public:
    using Ptr = std::unique_ptr<VdaRequester>;

    /// Explicit parameterized constructor
    VdaRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    VdaRequester(const VdaRequester&) = delete;
    /// Move Semantics
    VdaRequester(VdaRequester&& that) noexcept = delete;
    /// Copy Semantics
    VdaRequester& operator=(const VdaRequester& that) = delete;
    /// Move Semantics
    VdaRequester& operator=(VdaRequester&&) = delete;

    /// Virtual destructor
    ~VdaRequester() override;

    void start() override;
    void stop() override;

protected:
    void init() override;

private:
    void approvalRequiredEventReceived();
    void campaignStateEventReceived();
    void safetyConditionsEventReceived();
    void safetyStateEventReceived();

    void sendDriverApproval() const;
    void getApprovalFromDriver();
    void funcGetCampaignStateReq(const Message& msg);
    void swProcessProgressInd(Message& msg);
    void resetInd(const Message& msg);
    void stopQueryThread();

    // thread function to get sw process progress
    void getSwProcessProgress();

    void notifyProgress();

    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    void incSwProcessProgressCnt() { m_reqCounter.incSwProcessProgressCnt(); }
    void logCnt();

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "VdaRequester"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    mutable std::mutex mutex{};
    bool m_approvalRequired;
    bool m_driverApproved;
    CampaignStateType m_campaignStatus{};
    SafetyConditionsVectorType m_safetyConditions;
    SafetyStatesVectorType m_safetyState{};
    ComponentParameterRef& m_paraRef;
    std::atomic<Bool> m_endSwProgressFlag;
    VdaReqCounter m_reqCounter{};
    std::thread m_queryThread{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //VDAREQUESTER_HPP
