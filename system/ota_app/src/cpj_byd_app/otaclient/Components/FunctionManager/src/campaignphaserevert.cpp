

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
#include <cstdlib>

/* PRQA S 2442,5003 EOF */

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
    : CampaignPhaseBase{paraRef, PhaseId::kReverting, event}
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseRevert";
    //Keep the original progress when reverting, in case progress rollback, such as 90%->55%->100%
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kReverting);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(100));
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(100));
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(50));
    notifyProgress();
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseRevert::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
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
    // coverity[unused_value] : Intentional re-initialization pattern.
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseRevert::updateFinish(Message& msg)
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

CampaignPhaseRevert::StsId CampaignPhaseRevert::finishResult(Bool result, Bool needGetErrorCode, swupdate::com::SeqId seqId) const
{
    Log_Info(m_paraRef.log) << "update finish, result: " << result;
    return tryRequestHistory(result, needGetErrorCode, seqId) ? StsId::kWorking : StsId::kDone;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseRevert::startRollbacking(const Message& msg)
{
    STUB;
    constexpr StsId stsId{StsId::kWorking};
    // set StartUpdateFlag to false, so when we run to revert instead of update in next reboot
    OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kRollbacking);
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncCancelAsRollbackReq>());
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseRevert::startReverting(const Message& msg)
{
    STUB;
    constexpr StsId stsId{StsId::kWorking};
    // set StartRevertFlag to false, so we won't try revert again and again if any error happens
    OtaPersistence::setStartRevertFlag(m_paraRef.persistence, false);
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kReverting);
    notifyProgress();
    // get active boot chain
    m_activeBootChain.clear();
    m_event.sendEvent(msg.getSeqId(), EventId::EventBootChainProvider, std::make_unique<FuncGetActiveBootChainReq>());

    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseRevert::cancelAsRollbackRes(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncCancelAsRollbackRes* const rmsg = dynamic_cast<FuncCancelAsRollbackRes*>(&msg);
    if (nullptr == rmsg) {
        return failAndIdle("CampaignPhaseRevert::cancelAsRollbackRes");
    }
    StsId stsId{StsId::kDone};
    Bool result = rmsg->getRollbackResult();
    Log_Info(m_paraRef.log) << "rollback result: " << result;
    // m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(80));
    // notifyProgress();
    // do not request back to update mode nor reboot if we fail to rollback
    if (result) {
        OtaPersistence::setStartRevertFlag(m_paraRef.persistence, true);
        std::this_thread::sleep_for(std::chrono::seconds(1));
        // request enter update mode for reverting software. Looks like no need to request system mode change as we do activation in UPDATE mode.
        // For Lion to actively request a rollback, we need to switch the boot chain, so a reboot is required.
        Log_Info(m_paraRef.log) << "CampaignPhaseRevert request system mode change --> update";
        Log_Info(m_paraRef.log) << "reboot system";
        m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kSWUpdate));
        m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
    }
    else {
        stsId = finishResult(false, true, msg.getSeqId());
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseRevert::cancelAsRevertRes(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncCancelAsRevertRes* const rmsg = dynamic_cast<FuncCancelAsRevertRes*>(&msg);
    if (nullptr == rmsg) {
        return failAndIdle("CampaignPhaseRevert::cancelAsRevertRes");
    }
    // coverity[unused_value] : Intentional re-initialization pattern.
    StsId stsId{StsId::kDone};
    Bool result = rmsg->getRevertResult();
    Log_Info(m_paraRef.log) << "revert result: " << result;
    // m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(100));
    // notifyProgress();
    // do not request back to normal mode if we fail to revert
    if (result) {
        // update hash value
        if (m_activeBootChain == "A") {
            String tempHash = OtaPersistence::getPackageHashA(m_paraRef.persistence, "");
            Log_Info(m_paraRef.log) << "update boot chain B hash with active A: " << tempHash;
            OtaPersistence::setPackageHashB(m_paraRef.persistence, tempHash);
        }
        else {
            String tempHash = OtaPersistence::getPackageHashB(m_paraRef.persistence, "");
            Log_Info(m_paraRef.log) << "update boot chain A hash with active B: " << tempHash;
            OtaPersistence::setPackageHashA(m_paraRef.persistence, tempHash);
        }

        OtaPersistence::setReportFinalSucceedFlag(m_paraRef.persistence, true);

        // Durability barrier: ensure revert-success related flags/hashes are flushed
        // before changing mode/rebooting and before reporting final progress.
        // coco begin validated: Suppressing coverage for blockPartitionSwitch branch. This path depends on the system call, which is difficult to mock in the current unit test environment.
        const Int32 persistSyncRet = system("sync"); // PRQA S 5031, 5368, 5024 EOF
        if (persistSyncRet != 0) {
            Log_Error(m_paraRef.log) << "sync before revert success completion failed (ret=" << persistSyncRet
                                     << "), degrade to revert failed handling.";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kRevertFailed);
            result = false;
        }

        if (result) {
            // request enter normal mode
            Log_Info(m_paraRef.log) << "UCMMRequester request system mode change --> normal";
            m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kNormal));
            Log_Info(m_paraRef.log) << "set system mode to 1 - normal mode.";

            // For OTA, should request reboot system by ourself
            const Bool shouldReboot = !OtaPersistence::getRebootIndependentlyAfterUpdateFlag(m_paraRef.persistence, false);
            if (shouldReboot) {
                Log_Info(m_paraRef.log) << "reboot system for OTA";
                m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
            }
        }
        // coco end
    }
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(100));
    notifyProgress();
    stsId = finishResult(false, !result, msg.getSeqId());

    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseRevert::getActiveBootChainRes(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncGetActiveBootChainRes* const rmsg = dynamic_cast<FuncGetActiveBootChainRes*>(&msg);
    if (nullptr == rmsg) {
        return failAndIdle("CampaignPhaseRevert::getActiveBootChainRes");
    }
    m_activeBootChain = rmsg->getActiveBootChain();
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncCancelAsRevertReq>());
    return getPhaseId();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
