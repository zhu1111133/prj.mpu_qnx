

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/CampaignPhaseRevert.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "campaignphaserevert.hpp"
#include "message_fun.hpp"
#include "message_ucmm.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseRevert::CampaignPhaseRevert(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kReverting, event)
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseRevert";
    notifyProgress();
}
PhaseId CampaignPhaseRevert::proc(Message& msg)
{
    auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "CampaignPhaseRevert::proc : " << msgId << " " << m_stsId;
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseRevert::changeSts(const CampaignPhaseRevert::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    Log_Debug(m_paraRef.log) << "CampaignPhaseRevert::changeSts " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }
    return phaseid;
}

PhaseId CampaignPhaseRevert::updateFinish(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    UcmmUpdateFinishReq* rmsg = dynamic_cast<UcmmUpdateFinishReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not UcmmUpdateFinishReq message";
        return getPhaseId();
    }
    StsId stsId{StsId::kDone};
    Bool result = rmsg->getResult();
    Log_Info(m_paraRef.log) << "update finish, result: " << result;
    if (!result && rmsg->needGetErrorCode()) {
        // get error code
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncGetCampaignHistoryReq>(0, 0));
        stsId = StsId::kWorking;
    }

    OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
    OtaPersistence::setStartRevertFlag(m_paraRef.persistence, false);
    OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, false);
    OtaPersistence::setStartActivateFlag(m_paraRef.persistence, false);

    return changeSts(stsId);
}

PhaseId CampaignPhaseRevert::cancelAsRollback(const Message& msg)
{
    STUB;
    StsId stsId{StsId::kWorking};
    // set StartUpdateFlag to false, so when we run to revert instead of update in next reboot
    OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kRollbacking);
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncCancelAsRollbackReq>());
    return changeSts(stsId);
}

PhaseId CampaignPhaseRevert::cancelAsRevert(const Message& msg)
{
    STUB;
    StsId stsId{StsId::kWorking};
    // set StartRevertFlag to false, so we won't try revert again and again if any error happens
    OtaPersistence::setStartRevertFlag(m_paraRef.persistence, false);
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kReverting);
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncCancelAsRevertReq>());
    return changeSts(stsId);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
