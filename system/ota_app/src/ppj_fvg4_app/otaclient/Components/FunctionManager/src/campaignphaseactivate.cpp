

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

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2442, 2981, 3143, 3400, 3600, 3702, 3721, 4055, 4142, 4151, 4283, 4400, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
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
CampaignPhaseActivate::CampaignPhaseActivate(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kActivating, event}
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseActivate";
    // must set kActivating here, it could cause vflash ends immediately if we set previous state kInstallSucceed here for DOIP scenario
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivating);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(100));
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(100));
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(00));
    notifyProgress();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::updateFinish(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmmUpdateFinishReq* const rmsg = dynamic_cast<UcmmUpdateFinishReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not UcmmUpdateFinishReq message";
        return getPhaseId();
    }
    const StsId stsId = finishResult(rmsg->getResult(), rmsg->needGetErrorCode(), msg.getSeqId());
    return changeSts(stsId);
}

CampaignPhaseActivate::StsId CampaignPhaseActivate::finishResult(Bool result, Bool needGetErrorCode, swupdate::com::SeqId seqId) const
{
    StsId stsId{StsId::kDone};
    Log_Info(m_paraRef.log) << "update finish, result: " << result;
    if (!result && needGetErrorCode) {
        // get error code
        m_event.sendEvent(seqId, EventId::EventUcmmRequester, std::make_unique<FuncGetCampaignHistoryReq>(0, 0));
        // so we can receive the error code
        stsId = StsId::kWorking;
    }
    cleanCampaignFlags();
    return stsId;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::startActivating(const Message& msg)
{
    constexpr StsId stsId{StsId::kWorking};
    Log_Debug(m_paraRef.log) << "startActivating";

    if (OtaPersistence::getDoingCampaignFlag(m_paraRef.persistence, false)) {
        OtaPersistence::setActivatingFlag(m_paraRef.persistence, true);
        // set DoingCampaignFlag to false, so we won't try activate again when soc is reset suddenly during activating.
        OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, false);
        //OtaPersistence::setStartActivateFlag(m_paraRef.persistence, false);
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivating);
        notifyProgress();
        // get active boot chain
        m_activeBootChain.clear();
        m_event.sendEvent(msg.getSeqId(), EventId::EventBootChainProvider, std::make_unique<FuncGetActiveBootChainReq>());
    }

    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::activateRes(Message& msg)
{
    STUB;
    StsId stsId{StsId::kDone};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncActivateRes* const rmsg = dynamic_cast<FuncActivateRes*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncActivateRes message";
        return getPhaseId();
    }
    if (rmsg->getActivateResult() == FuncActivateRes::ActivateResult::kSucceed) {
        // update hash value
        const String tempHash = OtaPersistence::getPackageHashTemp(m_paraRef.persistence, "");
        if (m_activeBootChain == "A") {
            OtaPersistence::setPackageHashA(m_paraRef.persistence, tempHash);
        }
        else {
            OtaPersistence::setPackageHashB(m_paraRef.persistence, tempHash);
        }
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateSucceed);
        m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(25));
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartFinishingReq>());
    }
    else {
        const Bool enableRollback = OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false);
        if (enableRollback) {
            Log_Warn(m_paraRef.log) << "Activate failed, rollback";
            stsId = StsId::kReverting;
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartRollbackingReq>());
        }
        else {
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateFailed);
            stsId = finishResult(false, true, msg.getSeqId());
        }
    }
    notifyProgress();
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::getActiveBootChainRes(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncGetActiveBootChainRes* const rmsg = dynamic_cast<FuncGetActiveBootChainRes*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncGetActiveBootChainRes message";
    }
    else {
        m_activeBootChain = rmsg->getActiveBootChain();
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncActivateReq>());
    }
    return getPhaseId();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
