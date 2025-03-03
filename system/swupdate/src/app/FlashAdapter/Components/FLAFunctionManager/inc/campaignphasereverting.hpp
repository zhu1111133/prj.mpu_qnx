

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/inc/campaignphasereverting.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGN_PHASE_REVERTING_HPP__
#define CAMPAIGN_PHASE_REVERTING_HPP__
#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "datamgr.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::com::EventId;
class CampaignPhaseReverting : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseReverting>;

    /// Explicit parameterized constructor
    CampaignPhaseReverting(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseReverting(const CampaignPhaseReverting&) = delete;
    /// Move Semantics
    CampaignPhaseReverting(CampaignPhaseReverting&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseReverting& operator=(const CampaignPhaseReverting& that) = delete;
    /// Move Semantics
    CampaignPhaseReverting& operator=(CampaignPhaseReverting&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseReverting() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kReverting = 1U,
        kDone = 2U,
        kCancelling = 3U,
    };

    PhaseId changeSts(const StsId stsId);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseReverting"; }

    PhaseId ucmRevert(const Message& msg);
    PhaseId revertResult(Message& msg);

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseReverting::Error, this, std::placeholders::_1)},
        {MsgId::kPmRevertProcessedSwPackages, std::bind(&CampaignPhaseReverting::ucmRevert, this, std::placeholders::_1)},
    };

    PhaseMap m_revertingMap{
        {MsgId::kError, std::bind(&CampaignPhaseReverting::Error, this, std::placeholders::_1)},
        {MsgId::kFuncCancelAsRevert, std::bind(&CampaignPhaseReverting::revertResult, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kReverting, m_revertingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
    std::ofstream m_stream{};
    Map<ArtifactType, FuncCancelAsRevertRes::Result> m_mapUpdaterResult{};
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  // CAMPAIGN_PHASE_REVERTING_HPP__
