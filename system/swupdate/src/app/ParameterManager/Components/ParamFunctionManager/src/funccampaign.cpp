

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
#include "campaignphasecancel.hpp"
#include "campaignphaseactivating.hpp"
#include "campaignphaseintegritycheck.hpp"
#include "campaignphaseinstall.hpp"
#include "message_fun.hpp"
#include "message_param.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
using bosch::bsw::swupdate::com::EventId;

FuncId FuncCampaign::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        // Log_Trace(m_paraRef.log) << "FuncCampaign::proc";
        return changePhase(m_phase->proc(msg));
    }
}

FuncId FuncCampaign::changePhase(const PhaseId phaseId)
{
    bool changed = (phaseId != PhaseId::kError && m_phaseId != phaseId);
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
    case PhaseId::kIntegrityCheck:
        return std::make_unique<CampaignPhaseIntegrityCheck>(m_paraRef, m_event, m_pkgMgr);
    case PhaseId::kCancelling:
        return std::make_unique<CampaignPhaseCancel>(m_paraRef, m_event, m_pkgMgr);
    case PhaseId::kActivating:
        return std::make_unique<CampaignPhaseActivating>(m_paraRef, m_event, m_pkgMgr);
    case PhaseId::kInstallPkg:
        return std::make_unique<CampaignPhaseInstall>(m_paraRef, m_event, m_pkgMgr);
    case PhaseId::kIdle:
    case PhaseId::kError:
    default:
        return nullptr;
    }
}
FuncId FuncCampaign::startIntegrityCheck(const Message& msg)
{
    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterIntegrityCheck>());
    return changePhase(PhaseId::kIntegrityCheck);
}

FuncId FuncCampaign::installPkgPreCheck(const Message& msg)
{
    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterInstallPreCheck>());
    return changePhase(PhaseId::kInstallPkg);
}
FuncId FuncCampaign::rollbackPkg(const Message& msg)
{
    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterRollbackReq>(msg.getSeqId()));
    return changePhase(PhaseId::kInstallPkg);
}
FuncId FuncCampaign::finishPkg(const Message& msg)
{
    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterFinishReq>(msg.getSeqId()));
    return changePhase(PhaseId::kInstallPkg);
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch
