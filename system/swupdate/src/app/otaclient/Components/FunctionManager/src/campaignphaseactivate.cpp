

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

#include "campaignphaseactivate.hpp"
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
CampaignPhaseActivate::CampaignPhaseActivate(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kActivating, event)
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseActivate";
    // must set kActivating here, it could cause vflash ends immediately if we set previous state kInstallSucceed here for DOIP scenario
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivating);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(100));
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(100));
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(0));
    notifyProgress();
}

PhaseId CampaignPhaseActivate::proc(Message& msg)
{
    auto msgId = msg.getMsgId();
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
    OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, false);
    OtaPersistence::setStartRevertFlag(m_paraRef.persistence, false);
    OtaPersistence::setStartActivateFlag(m_paraRef.persistence, false);

    return changeSts(stsId);
}

PhaseId CampaignPhaseActivate::startActivating(const Message& msg)
{
    StsId stsId{StsId::kWorking};
    Log_Debug(m_paraRef.log) << "startActivating";

    if (OtaPersistence::getDoingCampaignFlag(m_paraRef.persistence, false)) {
        OtaPersistence::setStartActivateFlag(m_paraRef.persistence, true);
        // set DoingCampaignFlag to false, so we won't try activate again when soc is reset suddenly during activating.
        OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, false);
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivating);
        notifyProgress();
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncStartActivatingReq>());
    }

    return changeSts(stsId);
}

PhaseId CampaignPhaseActivate::cancelAsRollback(const Message& msg)
{
    STUB;
    StsId stsId{StsId::kReverting};
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRollbackReq>());
    return changeSts(stsId);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
