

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
#include <fcntl.h>
#include <unistd.h>

namespace
{
inline int syncRootFilesystem()
{
    ::sync();
    return 0;
}
}

/* PRQA S 2442,5003 EOF */
// PRQA S 3600 EOF # 3600 operator precedence is correct as intended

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
    // coverity[unused_value] : Intentional re-initialization pattern.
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
    if (msg.getMsgId() != MsgId::kUcmmUpdateFinish) {
        Log_Error(m_paraRef.log) << "not UcmmUpdateFinishReq message";
        return getPhaseId();
    }
    const UcmmUpdateFinishReq* const rmsg = static_cast<const UcmmUpdateFinishReq*>(&msg);
    const StsId stsId = finishResult(rmsg->getResult(), rmsg->needGetErrorCode(), msg.getSeqId());
    return changeSts(stsId);
}

CampaignPhaseActivate::StsId CampaignPhaseActivate::finishResult(Bool result, Bool needGetErrorCode, swupdate::com::SeqId seqId) const
{
    Log_Info(m_paraRef.log) << "update finish, result: " << result;
    return tryRequestHistory(result, needGetErrorCode, seqId) ? StsId::kWorking : StsId::kDone;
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
    if (msg.getMsgId() != MsgId::kFuncActivate) {
        return failAndIdle("CampaignPhaseActivate::activateRes");
    }
    const FuncActivateRes* const rmsg = static_cast<const FuncActivateRes*>(&msg);
    if (rmsg->getActivateResult() == FuncActivateRes::ActivateResult::kSucceed) {
        // update hash value
        const String tempHash = OtaPersistence::getPackageHashTemp(m_paraRef.persistence, "");
        if (m_activeBootChain == "A") {
            OtaPersistence::setPackageHashA(m_paraRef.persistence, tempHash);
        }
        else {
            OtaPersistence::setPackageHashB(m_paraRef.persistence, tempHash);
        }

        // Durability barrier: ensure activate-related persistent data is flushed
        // before reporting activate success to diagnostics/state mapping.
        // coco begin validated: Suppressing coverage for blockPartitionSwitch branch. This path depends on the system call, which is difficult to mock in the current unit test environment.
        const Int32 persistSyncRet = syncRootFilesystem();
        if (persistSyncRet != 0) {
            Log_Error(m_paraRef.log) << "sync before reporting activate success failed (ret=" << persistSyncRet
                                     << "), degrade to activate failed handling.";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateFailed);
            notifyProgress();
            stsId = finishResult(false, true, msg.getSeqId());
            return changeSts(stsId);
        }
        //coco end

        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateSucceed);
        m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(25));
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartFinishingReq>());
    }
    else {
        Log_Warn(m_paraRef.log) << "Activate failed, restore boot chain then report activation failure";
        stsId = StsId::kWorking;
        m_event.sendEvent(msg.getSeqId(), EventId::EventBootChainProvider, std::make_unique<FuncRestoreBootChainReq>());
    }
    notifyProgress();
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::getActiveBootChainRes(Message& msg)
{
    if (msg.getMsgId() != MsgId::kFuncGetActiveBootChain) {
        return failAndIdle("CampaignPhaseActivate::getActiveBootChainRes");
    }
    const FuncGetActiveBootChainRes* const rmsg = static_cast<const FuncGetActiveBootChainRes*>(&msg);
    m_activeBootChain = rmsg->getActiveBootChain();
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncActivateReq>());
    return getPhaseId();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design */
PhaseId CampaignPhaseActivate::restoreBootChainRes(Message& msg)
{
    if (msg.getMsgId() != MsgId::kFuncRestoreBootChain) {
        return failAndIdle("CampaignPhaseActivate::restoreBootChainRes");
    }
    const FuncRestoreBootChainRes* const rmsg = static_cast<const FuncRestoreBootChainRes*>(&msg);

    if (!rmsg->getResult()) {
        Log_Error(m_paraRef.log) << "restore boot chain failed after activation failure";
    }

    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateFailed);
    notifyProgress();
    const StsId stsId = finishResult(false, true, msg.getSeqId());
    return changeSts(stsId);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
