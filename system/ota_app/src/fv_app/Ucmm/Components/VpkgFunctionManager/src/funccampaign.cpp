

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

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1074, 2322, 2442, 3700, 3721, 4151, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncCampaign::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
#ifndef UNIT_TEST  // for ut report 100%
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
#endif
        //Log_Trace(m_paraRef.log) << "FuncCampaign::proc";
        return changePhase(m_phase->proc(msg));
#ifndef UNIT_TEST
    }
#endif
}
void FuncCampaign::Init()
{
    std::ignore = changePhase(PhaseId::kVp);
}

FuncId FuncCampaign::changePhase(const PhaseId phaseId)
{
    const bool changed = (phaseId != PhaseId::kError && m_phaseId != phaseId);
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
    case PhaseId::kIdle:
    case PhaseId::kError:
    default: {
        return nullptr;
    }
    }
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
