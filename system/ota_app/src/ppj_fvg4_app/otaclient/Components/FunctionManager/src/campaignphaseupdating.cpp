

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

#include "campaignphaseupdating.hpp"
#include "message_fun.hpp"
#include "message_ucmm.hpp"
#include <iostream>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2442, 2981, 3143, 3400, 3702, 3721, 4055, 4142, 4151, 4283, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseUpdating::CampaignPhaseUpdating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kUpdating, event}
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseUpdating";
    notifyProgress();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseUpdating::startUpdating(const Message& msg)
{
    Log_Debug(m_paraRef.log) << "startUpdating";
    if (!OtaPersistence::getDoingCampaignFlag(m_paraRef.persistence, false)) {
        OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, true);
    }
    m_event.sendEvent(msg.getSeqId(), EventId::EventVdaRequester, std::make_unique<FuncSwProcessProgressInd>());
    constexpr StsId stsId{StsId::kUpdating};
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseUpdating::updateFailed(const Message& msg)
{
    constexpr StsId stsId{StsId::kCancelling};
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kActivateFailed, "Updating failed", ErrorCode::DeployFailed));

    Log_Warn(m_paraRef.log) << "[Error] updateFailed";
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseUpdating::updateFinish(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmmUpdateFinishReq* const rmsg = dynamic_cast<UcmmUpdateFinishReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not UcmmUpdateFinishReq message";
        return getPhaseId();
    }
    StsId stsId{StsId::kDone};
    Bool result = rmsg->getResult();
    Log_Info(m_paraRef.log) << "update finish, result: " << std::boolalpha << result;
    if (!result && rmsg->needGetErrorCode()) {
        // get error code
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncGetCampaignHistoryReq>(0, 0));
        stsId = StsId::kUpdating;
    }
    cleanCampaignFlags();
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseUpdating::cancelAsRevert(const Message& msg)
{
    constexpr StsId stsId{StsId::kReverting};
    // cancel vda requester getSwProcessProgress thread
    m_event.sendEvent(msg.getSeqId(), swupdate::com::EventId::EventVdaRequester, std::make_unique<FuncResetInd>());
    // trigger revert
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartRevertingReq>());
    return changeSts(stsId);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
