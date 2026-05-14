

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
#include "message_fun.hpp"
#include "message_ucmm.hpp"

/* PRQA S 2442,5003, 3076 EOF */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseCancel::CampaignPhaseCancel(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kCancelling, event}
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseCancel";
    // m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateFailed);
    // notifyProgress();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
    // coverity[unused_value] : Intentional re-initialization pattern.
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCancel::updateFinish(Message& msg)
{
    if (msg.getMsgId() != MsgId::kUcmmUpdateFinish) {
        return failAndIdle("CampaignPhaseCancel::updateFinish");
    }
    const UcmmUpdateFinishReq* const rmsg = static_cast<const UcmmUpdateFinishReq*>(&msg);

    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateFailed);
    notifyProgress();

    constexpr StsId stsId{StsId::kDone};
    Log_Error(m_paraRef.log) << "[Error] updateFinish, result: " << rmsg->getResult();
    cleanup();
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCancel::updateResult(Message& msg)
{
    if (msg.getMsgId() != MsgId::kFuncUpdateResult) {
        return failAndIdle("CampaignPhaseCancel::updateResult");
    }
    const FuncUpdateResultInd* const rmsg = static_cast<const FuncUpdateResultInd*>(&msg);

    m_paraRef.dataMgr->setUpgradeResult(rmsg->getResult());
    m_paraRef.dataMgr->setUpgradeErrorCode(rmsg->getCode());
    m_paraRef.dataMgr->setUpgradeDetailInfo(rmsg->getInfo());
    notifyProgress();

    constexpr StsId stsId{StsId::kDone};
    Log_Error(m_paraRef.log) << "[Error] updateFinish, result: " << rmsg->getResult();
    cleanup();
    return changeSts(stsId);
}

void CampaignPhaseCancel::cleanup() const
{
    cleanCampaignFlags();
    // Next normal installation will clean proactively.
    // m_pkgMgr->cleanup();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
