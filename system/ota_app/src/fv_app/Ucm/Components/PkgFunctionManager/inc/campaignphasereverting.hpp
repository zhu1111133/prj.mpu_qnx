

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

/// @file         src/app/Ucm/Components/FunctionManager/inc/campaignphasereverting.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEREVERTING_HPP
#define CAMPAIGNPHASEREVERTING_HPP
#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "datamgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2502, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
class CampaignPhaseReverting : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseReverting>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kWorking = 1U,
        kDone = 2U,
        kCancelling = 3U,
    };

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
    PhaseId changeSts(const StsId stsId);

    PhaseId revert(Message& msg);
    PhaseId rollback(Message& msg);
    PhaseId updateResult(Message& msg);
    PhaseId ucmGetUpgradeResult(const Message& msg) const;
    PhaseId revertRes(Message& msg);
    PhaseId rollbackRes(Message& msg);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseReverting"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseReverting::Error, this, std::placeholders::_1)},
        {MsgId::kPmRevertProcessedSwPackages, std::bind(&CampaignPhaseReverting::revert, this, std::placeholders::_1)},
        {MsgId::kPmRollback, std::bind(&CampaignPhaseReverting::rollback, this, std::placeholders::_1)},
        {MsgId::kFuncUpdateResult, std::bind(&CampaignPhaseReverting::updateResult, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseReverting::ucmGetUpgradeResult, this, std::placeholders::_1)},
    };

    PhaseMap m_workingMap{
        {MsgId::kError, std::bind(&CampaignPhaseReverting::Error, this, std::placeholders::_1)},
        {MsgId::kPmRevertProcessedSwPackages, std::bind(&CampaignPhaseReverting::revert, this, std::placeholders::_1)},
        {MsgId::kPmRollback, std::bind(&CampaignPhaseReverting::rollback, this, std::placeholders::_1)},
        {MsgId::kFuncCancelAsRevert, std::bind(&CampaignPhaseReverting::revertRes, this, std::placeholders::_1)},
        {MsgId::kFuncCancelAsRollback, std::bind(&CampaignPhaseReverting::rollbackRes, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseReverting::ucmGetUpgradeResult, this, std::placeholders::_1)},
    };
    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kWorking, m_workingMap},
    };

    StsId m_stsId{StsId::kIdle};
    swupdate::com::UpgradeResultType m_lastUpgradeType{swupdate::com::UpgradeResultType::kActivateSucceed};
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseReverting::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseReverting::StsId, String> stsMapStr =
        {
            {CampaignPhaseReverting::StsId::kIdle, "kIdle"},
            {CampaignPhaseReverting::StsId::kWorking, "kWorking"},
            {CampaignPhaseReverting::StsId::kDone, "kDone"},
            {CampaignPhaseReverting::StsId::kCancelling, "kCancelling"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASECANCEL_HPP
