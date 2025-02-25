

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/funccampaign.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funccampaign.hpp"
#include "campaignphasecheck.hpp"
#include "campaignphasetransfer.hpp"
#include "campaignphaseupdating.hpp"
#include "campaignphasecancel.hpp"
#include "campaignphaseactivating.hpp"
#include "campaignphasefinishing.hpp"
#include "campaignphasereverting.hpp"
#include "campaignphaserollback.hpp"
#include "eventinfo.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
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
    case PhaseId::kTransfer: {
        return std::make_unique<CampaignPhaseTransfer>(m_paraRef, m_event, m_pkgMgr);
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
    case PhaseId::kFinishing: {
        return std::make_unique<CampaignPhaseFinishing>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kReverting: {
        return std::make_unique<CampaignPhaseReverting>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kRollback: {
        return std::make_unique<CampaignPhaseRollBack>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kIdle:
    case PhaseId::kError:
    default: {
        return nullptr;
    }
    }
}

#if 0
FuncId FuncCampaign::daGetResult(Message& msg)
{
    std::ignore = msg;
    std::ostringstream out;
    out << "Current phase:";
    out << m_phaseId;
    //    auto res = std::make_unique<DaGetResultRes>(swupdate::com::UpgradeResultType::kUpgrading, out.str(), m_paraRef.dataMgr->getUpgradeErrorCode());
    //    m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::move(res));
    return changePhase(m_phaseId);
}
#endif

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
