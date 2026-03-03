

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

/// @file         src/app/Ucm/Components/PkgFunctionManager/src/campaignphaseactivating.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEACTIVATING_HPP
#define CAMPAIGNPHASEACTIVATING_HPP
#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "datamgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2502, 2524, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::com::EventId;
class CampaignPhaseActivating : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseActivating>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kActivating = 1U,
        kDone = 2U,
        kCancelling = 3U,
        kReverting = 4U,
        kFinishing = 5U,
    };

    /// Explicit parameterized constructor
    CampaignPhaseActivating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseActivating(const CampaignPhaseActivating&) = delete;
    /// Move Semantics
    CampaignPhaseActivating(CampaignPhaseActivating&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseActivating& operator=(const CampaignPhaseActivating& that) = delete;
    /// Move Semantics
    CampaignPhaseActivating& operator=(CampaignPhaseActivating&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseActivating() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseActivating"; }

    PhaseId ucmGetUpgradeResult(const Message& msg) const;
    PhaseId ucmActivate(const Message& msg);
    PhaseId ucmFinish(const Message& msg);
    PhaseId rollback(Message& msg);

    PhaseId fmStartActivatingRes(Message& msg);
    PhaseId fmStartFinishingRes(Message& msg);

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kReverting, PhaseId::kReverting},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseActivating::Error, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseActivating::ucmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmActivate, std::bind(&CampaignPhaseActivating::ucmActivate, this, std::placeholders::_1)},
    };

    PhaseMap m_activatingMap{
        {MsgId::kError, std::bind(&CampaignPhaseActivating::Error, this, std::placeholders::_1)},
        {MsgId::kFuncStartActivating, std::bind(&CampaignPhaseActivating::fmStartActivatingRes, this, std::placeholders::_1)},
        {MsgId::kFuncStartFinishing, std::bind(&CampaignPhaseActivating::fmStartFinishingRes, this, std::placeholders::_1)},
        {MsgId::kPmFinish, std::bind(&CampaignPhaseActivating::ucmFinish, this, std::placeholders::_1)},
        {MsgId::kPmRollback, std::bind(&CampaignPhaseActivating::rollback, this, std::placeholders::_1)},  // scenario: UCM1 activates succeed, UCM2 activates failed, UCM1 stays in activate phase, otaclient triggers rollback, UCM1 also needs rollback.
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kActivating, m_activatingMap},
        {StsId::kFinishing, m_activatingMap},
    };

    StsId m_stsId{StsId::kIdle};
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseActivating::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseActivating::StsId, String> stsMapStr =
        {
            {CampaignPhaseActivating::StsId::kIdle, "kIdle"},
            {CampaignPhaseActivating::StsId::kActivating, "kActivating"},
            {CampaignPhaseActivating::StsId::kDone, "kDone"},
            {CampaignPhaseActivating::StsId::kCancelling, "kCancelling"},
            {CampaignPhaseActivating::StsId::kReverting, "kReverting"},
            {CampaignPhaseActivating::StsId::kFinishing, "kFinishing"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEACTIVING_HPP
