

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funccampaign.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funccampaign.hpp"
#include "campaignphasecheck.hpp"
#include "campaignphasevp.hpp"
#include "campaignphaseswp.hpp"
#include "campaignphasecancel.hpp"
#include "eventinfo.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::EventId;

FuncId FuncCampaign::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        Log_Trace(m_paraRef.log) << "FuncCampaign::proc";
        return changePhase(m_phase->proc(msg));
    }
}
void FuncCampaign::Init()
{
    std::ignore = changePhase(PhaseId::kCheck);
}

FuncId FuncCampaign::changePhase(const PhaseId phaseId)
{
    bool changed = (phaseId != PhaseId::kError && m_phaseId != phaseId);
    if (changed) {
        Log_Info(m_paraRef.log) << "FuncCampaign::changePhase " << m_phaseId << "=>" << phaseId;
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
    STUB;
    switch (phaseId) {
    case PhaseId::kCheck:
        return std::make_unique<CampaignPhaseCheck>(m_paraRef, getEvent(), m_pkgMgr);
    case PhaseId::kVp:
        return std::make_unique<CampaignPhaseVp>(m_paraRef, getEvent(), m_pkgMgr);
    case PhaseId::kSwp:
        return std::make_unique<CampaignPhaseSwp>(m_paraRef, getEvent(), m_swPkgMgr);
        //    case PhaseId::kUpdating:
        //        return std::make_unique<CampaignPhaseUpdating>(m_paraRef, getEvent(), m_pkgMgr);
    case PhaseId::kCancelling:
        return std::make_unique<CampaignPhaseCancel>(m_paraRef, getEvent(), m_pkgMgr);
        //    case PhaseId::kActivating:
        //        return std::make_unique<CampaignPhaseActivate>(m_paraRef, getEvent(), m_pkgMgr);
    case PhaseId::kIdle:
    case PhaseId::kError:
    default:
        return nullptr;
    }
}

FuncId FuncCampaign::ucmmReset(Message& msg)
{
    std::ignore = msg;
    return FuncId::kIdle;
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
