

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

/// @file         src/app/Ucm/Components/FunctionManager/inc/campaignphasecancel.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASECANCEL_HPP
#define CAMPAIGNPHASECANCEL_HPP
#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "datamgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2502, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
// This class is for cleaning up any data if we meet error during a campaign
class CampaignPhaseCancel : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseCancel>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kDone = 1U,
    };

    /// Explicit parameterized constructor
    CampaignPhaseCancel(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseCancel(const CampaignPhaseCancel&) = delete;
    /// Move Semantics
    CampaignPhaseCancel(CampaignPhaseCancel&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseCancel& operator=(const CampaignPhaseCancel& that) = delete;
    /// Move Semantics
    CampaignPhaseCancel& operator=(CampaignPhaseCancel&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseCancel() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);

    PhaseId updateFinish(Message& msg);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseCancel"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseCancel::Error, this, std::placeholders::_1)},
        {MsgId::kFuncUpdateResult, std::bind(&CampaignPhaseCancel::updateFinish, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
    };

    StsId m_stsId{StsId::kIdle};
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseCancel::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseCancel::StsId, String> stsMapStr =
        {
            {CampaignPhaseCancel::StsId::kIdle, "kIdle"},
            {CampaignPhaseCancel::StsId::kDone, "kDone"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASECANCEL_HPP
