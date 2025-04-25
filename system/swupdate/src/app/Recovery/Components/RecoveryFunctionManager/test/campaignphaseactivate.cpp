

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphaseactivate.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "test/campaignphaseactivate.hpp"
#include "message_fun.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::EventId;

CampaignPhaseActivate::CampaignPhaseActivate(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kActivating, event)
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseActivate";
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivating);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, (Percent)100);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, (Percent)100);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, (Percent)0);
    notifyProgress();
}
PhaseId CampaignPhaseActivate::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "CampaignPhaseActivate::proc : " << msgId << " " << m_stsId;
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseActivate::changeSts(const CampaignPhaseActivate::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseActivate::changeSts " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }
    return phaseid;
}
PhaseId CampaignPhaseActivate::updateFinish(Message& msg)
{
    std::ignore = msg;
    StsId stsId{StsId::kDone};
    Log_Debug(m_paraRef.log) << "updateFinish";

    OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
    OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, false);

    return changeSts(stsId);
}

PhaseId CampaignPhaseActivate::startActivating(Message& msg)
{
    StsId stsId{StsId::kWorking};
    Log_Debug(m_paraRef.log) << "startActivating";

    if (OtaPersistence::getDoingCampaignFlag(m_paraRef.persistence, false)) {
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivating);
        notifyProgress();
        getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncStartActivatingReq>());
    }

    return changeSts(stsId);
}

PhaseId CampaignPhaseActivate::cancelAsRollback(Message& msg)
{
    StsId stsId{StsId::kDone};
    getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncCancelAsRollbackReq>());
    return changeSts(stsId);
}

PhaseId CampaignPhaseActivate::cancelAsRevert(Message& msg)
{
    StsId stsId{StsId::kDone};
    getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncCancelAsRevertReq>());
    return changeSts(stsId);
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
