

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphaseupdating.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "test/campaignphaseupdating.hpp"
#include "message_fun.hpp"
#include "message_ucmm.hpp"
#include <iostream>

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::EventId;

CampaignPhaseUpdating::CampaignPhaseUpdating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kUpdating, event)
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseUpdating";
    notifyProgress();
}
PhaseId CampaignPhaseUpdating::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "CampaignPhaseUpdating::proc : " << msgId << " " << m_stsId;
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseUpdating::changeSts(const CampaignPhaseUpdating::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseUpdating::changeSts " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }
    return phaseid;
}

PhaseId CampaignPhaseUpdating::startUpdating(Message& msg)
{
    Log_Debug(m_paraRef.log) << "startUpdating";
    if (!OtaPersistence::getDoingCampaignFlag(m_paraRef.persistence, false)) {
        OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, true);
    }
    getEvent().sendEvent(msg.getSeqId(), EventId::EventVdaRequester, std::make_unique<FuncSwProcessProgressInd>());
    StsId stsId{StsId::kUpdating};
    return changeSts(stsId);
}

PhaseId CampaignPhaseUpdating::updateFailed(Message& msg)
{
    std::ignore = msg;
    StsId stsId{StsId::kCancelling};
    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kActivateFailed, 0, "Updating failed", ErrorCode::CancelFailed));

    Log_Error(m_paraRef.log) << "[Error] updateFailed";
    return changeSts(stsId);
}

PhaseId CampaignPhaseUpdating::updateFinish(Message& msg)
{
    const UcmmUpdateFinishReq* const rmsg = dynamic_cast<UcmmUpdateFinishReq*>(&msg);
    if (!rmsg) {
        Log_Error(m_paraRef.log) << "not UcmmUpdateFinishReq message";
        return getPhaseId();
    }
    StsId stsId{StsId::kDone};
    Bool result = rmsg->getResult();
    Log_Info(m_paraRef.log) << "update finish, result: " << result;
    OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
    OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, false);
    return changeSts(stsId);
}

PhaseId CampaignPhaseUpdating::cancelAsRevert(Message& msg)
{
    StsId stsId{StsId::kDone};
    getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncCancelAsRevertReq>());
    return changeSts(stsId);
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
