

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphasecancel.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasecancel.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
CampaignPhaseCancel::CampaignPhaseCancel(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kCancelling, event)
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseCancel";
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateFailed);
    notifyProgress();
}
PhaseId CampaignPhaseCancel::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "CampaignPhaseCancel::proc : " << msgId << " " << m_stsId;
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseCancel::changeSts(const CampaignPhaseCancel::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseCancel::changeSts " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }
    return phaseid;
}
PhaseId CampaignPhaseCancel::updateFinish(Message& msg)
{
    std::ignore = msg;
    StsId stsId{StsId::kDone};
    Log_Error(m_paraRef.log) << "[Error] updateFinish";
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstallFailed);
    m_paraRef.dataMgr->setDetailInfo("Update Failed");
    notifyProgress();
    OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
    OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, false);
    m_pkgMgr->cleanup();
    return changeSts(stsId);
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
