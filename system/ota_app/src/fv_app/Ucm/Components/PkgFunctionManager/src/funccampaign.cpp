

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

/// @file         src/app/Ucm/Components/FunctionManager/inc/funccampaign.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funccampaign.hpp"
#include "eventinfo.hpp"
#include "campaignphasecheck.hpp"
#include "campaignphaseswp.hpp"
#include "campaignphaseupdating.hpp"
#include "campaignphasecancel.hpp"
#include "campaignphaseactivating.hpp"
#include "campaignphasereverting.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::com::EventId;

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncCampaign::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    // coco begin validated: m_funcMap is never populated in this Ucm FuncCampaign variant, so this branch is dead code.
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    // coco end
    else {
        // Log_Trace(m_paraRef.log) << "FuncCampaign::proc";
        return changePhase(m_phase->proc(msg));
    }
}
void FuncCampaign::Init()
{
    const Bool autoDeploy = OtaPersistence::getAutoDeployTestFlag(m_paraRef.persistence, false);
    if (autoDeploy) {
        std::ignore = changePhase(PhaseId::kUpdating);
    }
    else {
        std::ignore = changePhase(PhaseId::kCheck);
    }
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
    case PhaseId::kCheck: {
        return std::make_unique<CampaignPhaseCheck>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kSwp: {
        return std::make_unique<CampaignPhaseSwp>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kUpdating: {
        return std::make_unique<CampaignPhaseUpdating>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kCancelling: {
        return std::make_unique<CampaignPhaseCancel>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kActivating: {
        return std::make_unique<CampaignPhaseActivating>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kReverting: {
        return std::make_unique<CampaignPhaseReverting>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kIdle:
    // coco begin validated: buildPhase is only called with valid PhaseId values from changeSts; kError and default cases are unreachable.
    case PhaseId::kError:
    default: {
        return nullptr;
    }
    // coco end
    }
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
