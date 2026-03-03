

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

/// @file         src/app/Ucmm/Components/VdaProvider/vdaprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef VDAPROVIDER_HPP
#define VDAPROVIDER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_vda_includes.h" /*PRQA S 1012 ++*/

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 3143, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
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
using swupdate::com::kNewSeqId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

using ara::ucm::pkgmgr::vdi::OutputAllowCampaign;
using ara::ucm::pkgmgr::vdi::OutputCancelCampaign;
using ara::ucm::pkgmgr::vdi::OutputDriverApproval;
using ara::ucm::pkgmgr::vdi::OutputGetCampaignHistory;
using ara::ucm::pkgmgr::vdi::OutputGetSwClusterDescription;
using ara::ucm::pkgmgr::vdi::OutputGetSwPackageDescription;
using ara::ucm::pkgmgr::vdi::OutputGetSwProcessProgress;
using ara::ucm::pkgmgr::vdi::OutputGetSwTransferProgress;

using SkeletonVDA = ara::ucm::pkgmgr::vdi::VehicleDriverApplication;
using CancelCampaignOutput = ara::ucm::pkgmgr::vdi::OutputCancelCampaign;
using AllowCampaignOutput = ara::ucm::pkgmgr::vdi::OutputAllowCampaign;
using DriverApprovalOutput = ara::ucm::pkgmgr::vdi::OutputDriverApproval;
using GetCampaignHistoryOutput = ara::ucm::pkgmgr::vdi::OutputGetCampaignHistory;
using GetSwClusterDescriptionOutput = ara::ucm::pkgmgr::vdi::OutputGetSwClusterDescription;
using GetSwPackageDescriptionOutput = ara::ucm::pkgmgr::vdi::OutputGetSwPackageDescription;
using GetSwProcessProgressOutputVda = ara::ucm::pkgmgr::vdi::OutputGetSwProcessProgress;
using GetSwTransferProgressOutputVda = ara::ucm::pkgmgr::vdi::OutputGetSwTransferProgress;
using DoPromiseTypeVda = ara::core::Variant<ara::core::Promise<CancelCampaignOutput>,
                                            ara::core::Promise<AllowCampaignOutput>,
                                            ara::core::Promise<DriverApprovalOutput>,
                                            ara::core::Promise<GetCampaignHistoryOutput>,
                                            ara::core::Promise<GetSwClusterDescriptionOutput>,
                                            ara::core::Promise<GetSwPackageDescriptionOutput>,
                                            ara::core::Promise<GetSwProcessProgressOutputVda>,
                                            ara::core::Promise<GetSwTransferProgressOutputVda>,
                                            ara::core::Promise<void>>;

struct VdaReqCounter
{
    std::atomic<UInt64> swProcessProgressCnt{0};
    void incSwProcessProgressCnt() { swProcessProgressCnt++; }
};

class VdaProvider : public EventService, public ara::ucm::pkgmgr::vdi::skeleton::VehicleDriverApplicationSkeleton
{
public:
    using Ptr = std::unique_ptr<VdaProvider>;

    /// Explicit parameterized constructor
    VdaProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const ara::com::InstanceIdentifier& instance, ara::com::MethodCallProcessingMode mode);

    /// Copy Semantics
    VdaProvider(const VdaProvider&) = delete;
    /// Move Semantics
    VdaProvider(VdaProvider&& that) noexcept = delete;
    /// Copy Semantics
    VdaProvider& operator=(const VdaProvider& that) = delete;
    /// Move Semantics
    VdaProvider& operator=(VdaProvider&&) = delete;

    /// Virtual destructor
    ~VdaProvider() override;

    Future<OutputCancelCampaign> CancelCampaign(const bool input0) override;
    Future<OutputAllowCampaign> AllowCampaign(void) override;
    Future<OutputDriverApproval> DriverApproval(const bool input0, const SafetyStatesVectorType input1) override;
    Future<OutputGetCampaignHistory> GetCampaignHistory(const uint64_t input0, const uint64_t input1) override;
    Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) override;
    Future<OutputGetSwPackageDescription> GetSwPackageDescription(void) override;
    Future<OutputGetSwProcessProgress> GetSwProcessProgress(void) override;
    Future<OutputGetSwTransferProgress> GetSwTransferProgress(void) override;

    void start() override;
    void stop() override;

private:
    void setCampaignStateInner(CampaignStateType state);
    void setSafetyConditionsInner(const SafetyConditionsVectorType& safetyConditions);
    void setApprovalState(bool state);
    void setSafetyStates(const SafetyStatesVectorType& state);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "VdaProvider"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    // internal messages handlers
    void resCancelCampaign(const Message& msg);
    void resAllowCampaign(const Message& msg);
    void resDriverApproval(const Message& msg);
    void resGetCampaignHistory(Message& msg);
    void resGetSwClusterDescription(Message& msg);
    void resGetSwPackageDescription(Message& msg);
    void resGetSwTransferProgress(Message& msg);
    void resGetSwProcessProgress(Message& msg);
    void setCampaignState(Message& msg);
    void setSafetyConditions(Message& msg);
    void setSafety(Message& msg);
    void setApprovalRequired(Message& msg);

private:
    void safeMapEmplace(SeqId seqId, DoPromiseTypeVda&& pr);
    DoPromiseTypeVda&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    void incSwProcessProgressCnt() { m_reqCounter.incSwProcessProgressCnt(); }
    void logCnt();

private:
    ComponentParameterRef& m_paraRef;
    CampaignStateType m_curCampState{CampaignStateType::kIdle};  /// variable that holds the campaign state currently in use
    bool m_currApprState;                                        /// variable that holds the approval status currently in use
    SafetyConditionsVectorType m_currSftyConds{};                /// variable that holds the safety conditions currently in use
    SafetyStatesVectorType m_currSftyStates{};                   /// variable that holds the safety state currently in use
    std::mutex m_promiseMapMutex{};                              /// protects m_promiseMap
    ara::core::Map<SeqId, DoPromiseTypeVda> m_promiseMap{};
    VdaReqCounter m_reqCounter{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //VDAPROVIDER_HPP
