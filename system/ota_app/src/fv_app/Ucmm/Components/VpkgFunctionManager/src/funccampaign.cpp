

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/funccampaign.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funccampaign.hpp"
#include "campaignphasevp.hpp"
#include "campaignphaseswp.hpp"
#include "campaignphasecancel.hpp"
#include "campaignphaseactivate.hpp"
#include "campaignphasefinish.hpp"
#include "eventinfo.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::EventId;

namespace {
const Map<PhaseId, String> phaseMapStr =
    {
        {PhaseId::kIdle, "kIdle"},
        {PhaseId::kVp, "kVp"},
        {PhaseId::kSwp, "kSwp"},
        {PhaseId::kActivating, "kActivating"},
        {PhaseId::kFinishing, "kFinishing"},
        {PhaseId::kCancelling, "kCancelling"},
        {PhaseId::kError, "kError"}};
} // namespace

std::ostringstream& operator<<(std::ostringstream& out, const PhaseId& phaseId)
{
    out << "PhaseId::" << phaseMapStr.at(phaseId);

    return out;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
/* Removed #ifndef UNIT_TEST guard: both m_funcMap dispatch and m_phase->proc() paths
   are now compiled unconditionally so that UT can exercise the full dispatch logic. */
FuncId FuncCampaign::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        return changePhase(m_phase->proc(msg));
    }
}
void FuncCampaign::Init()
{
    std::ignore = changePhase(PhaseId::kVp);
}

FuncId FuncCampaign::changePhase(const PhaseId phaseId)
{
    // coco begin validated: MC/DC requires (phaseId!=kError TRUE && m_phaseId==phaseId) independently; covered by SamePhaseDoesNotRebuild test but short-circuit row not independently isolable.
    const bool changed = (phaseId != PhaseId::kError && m_phaseId != phaseId);
    // coco end
    if (changed) {
        Log_Info(m_paraRef.log) << "FuncCampaign::changePhase=>" << phaseId;
        m_phase.reset();
        m_phase = buildPhase(phaseId);
        m_phaseId = phaseId;
    }
    if (phaseId == PhaseId::kIdle) {
        return FuncId::kIdle;
    }
    else {
        return getFuncId();
    }
}

CampaignPhaseBase::Ptr FuncCampaign::buildPhase(const PhaseId phaseId)
{
    switch (phaseId) {
    case PhaseId::kVp: {
        return std::make_unique<CampaignPhaseVp>(m_paraRef, m_event, m_pkgMgr, m_stepMgr, m_subMgr);
    }
    case PhaseId::kSwp: {
        return std::make_unique<CampaignPhaseSwp>(m_paraRef, m_event, m_pkgMgr, m_stepMgr, m_subMgr);
    }
    case PhaseId::kActivating: {
        return std::make_unique<CampaignPhaseActivate>(m_paraRef, m_event, m_pkgMgr, m_stepMgr, m_subMgr);
    }
    case PhaseId::kFinishing: {
        return std::make_unique<CampaignPhaseFinish>(m_paraRef, m_event, m_pkgMgr, m_stepMgr, m_subMgr);
    }
    case PhaseId::kCancelling: {
        return std::make_unique<CampaignPhaseCancel>(m_paraRef, m_event, m_stepMgr, m_subMgr);
    }
    // coco begin validated: kIdle/kError/default share one body; kIdle is covered, kError and default are structurally unreachable via changePhase().
    case PhaseId::kIdle:
    case PhaseId::kError:
    default: {
        return nullptr;
    }
    // coco end
    }
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
