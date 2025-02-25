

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/inc/campaignphaserollback.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGN_PHASE_ROLLBACK_HPP__
#define CAMPAIGN_PHASE_ROLLBACK_HPP__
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
class CampaignPhaseRollBack : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseRollBack>;

    /// Explicit parameterized constructor
    CampaignPhaseRollBack(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseRollBack(const CampaignPhaseRollBack&) = delete;
    /// Move Semantics
    CampaignPhaseRollBack(CampaignPhaseRollBack&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseRollBack& operator=(const CampaignPhaseRollBack& that) = delete;
    /// Move Semantics
    CampaignPhaseRollBack& operator=(CampaignPhaseRollBack&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseRollBack() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kRollback = 1U,
        kDone = 2U,
        kCancelling = 3U,
    };

    PhaseId changeSts(const StsId stsId);
    PhaseId ucmGetUpgradeResult(const Message& msg) const;
    PhaseId ucmRollBack(const Message& msg);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseRollBack"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseRollBack::Error, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseRollBack::ucmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmRollback, std::bind(&CampaignPhaseRollBack::ucmRollBack, this, std::placeholders::_1)},
    };

    PhaseMap m_rollBackMap{
        {MsgId::kError, std::bind(&CampaignPhaseRollBack::Error, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kRollback, m_rollBackMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
    std::ofstream m_stream{};
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  // CAMPAIGN_PHASE_ROLLBACK_HPP__
