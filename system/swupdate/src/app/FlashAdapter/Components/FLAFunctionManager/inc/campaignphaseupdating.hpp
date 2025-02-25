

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/inc/campaignphaseupdating.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEUPDATING_HPP
#define CAMPAIGNPHASEUPDATING_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "componentParameterRef.hpp"
#include "message_fun.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
class CampaignPhaseUpdating : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseUpdating>;

    /// Explicit parameterized constructor
    CampaignPhaseUpdating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseUpdating(const CampaignPhaseUpdating&) = delete;
    /// Move Semantics
    CampaignPhaseUpdating(CampaignPhaseUpdating&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseUpdating& operator=(const CampaignPhaseUpdating& that) = delete;
    /// Move Semantics
    CampaignPhaseUpdating& operator=(CampaignPhaseUpdating&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseUpdating() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kUpdating = 1U,
        kCancelling = 2U,
        kDone = 3U,
    };

    PhaseId changeSts(const StsId stsId);
    PhaseId ucmProcessSwPackage(Message& msg);
    PhaseId updateFailed(const Message& msg);
    PhaseId updateResult(Message& msg);

    PhaseId updateSuccess(const Message& msg);
#if 0
    Bool updateMcu();
#endif

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseUpdating"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kIdle},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseUpdating::Error, this, std::placeholders::_1)},
        {MsgId::kPmProcessSwPackage, std::bind(&CampaignPhaseUpdating::ucmProcessSwPackage, this, std::placeholders::_1)},
    };

    PhaseMap m_updatingMap{
        {MsgId::kError, std::bind(&CampaignPhaseUpdating::Error, this, std::placeholders::_1)},
        {MsgId::kUcmmCancellingUpdate, std::bind(&CampaignPhaseUpdating::updateFailed, this, std::placeholders::_1)},
        {MsgId::kUcmmUpdateFinish, std::bind(&CampaignPhaseUpdating::updateSuccess, this, std::placeholders::_1)},
        {MsgId::kFuncStartUpdating, std::bind(&CampaignPhaseUpdating::updateResult, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kUpdating, m_updatingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
    Map<ArtifactType, FuncStartUpdatingRes::Result> m_mapUpdaterResult{};
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEUPDATING_HPP
