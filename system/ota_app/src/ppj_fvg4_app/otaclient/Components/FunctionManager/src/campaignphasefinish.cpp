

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphasefinish.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "campaignphasefinish.hpp"
#include "message_fun.hpp"
#include "message_ucmm.hpp"
#include "message_da.hpp"
#include "message_diag.hpp"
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

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseFinish::CampaignPhaseFinish(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kFinishing, event}
    , m_pkgMgr{pkgMgr}
    , m_rebootByDa{false}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseFinish";
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kCloning);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(100));
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(100));
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(50));
    notifyProgress();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "CampaignPhaseFinish::proc : " << msgId << " " << m_stsId;
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseFinish::changeSts(const CampaignPhaseFinish::StsId stsId)
{
    // coverity[unused_value] : Intentional re-initialization pattern.
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseFinish::changeSts " << m_stsId << "=>" << stsId;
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
PhaseId CampaignPhaseFinish::updateFinish(Message& msg)
{
    if (msg.getMsgId() != MsgId::kUcmmUpdateFinish) {
        return failAndIdle("CampaignPhaseFinish::updateFinish");
    }
    const UcmmUpdateFinishReq* const rmsg = static_cast<const UcmmUpdateFinishReq*>(&msg);
    const StsId stsId = finishResult(rmsg->getResult(), rmsg->needGetErrorCode(), msg.getSeqId());
    return changeSts(stsId);
}

CampaignPhaseFinish::StsId CampaignPhaseFinish::finishResult(Bool result, Bool needGetErrorCode, swupdate::com::SeqId seqId) const
{
    Log_Info(m_paraRef.log) << "update finish, result: " << result;
    return tryRequestHistory(result, needGetErrorCode, seqId) ? StsId::kWorking : StsId::kDone;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::startFinishing(const Message& msg)
{
    constexpr StsId stsId{StsId::kWorking};
    // For DoIP: auto finish
    // For OTA: finish and reboot are triggered by Lion's lionOtaUpdateAndReboot interface, so stay in Finish state and wait for Lion's finishAndReboot request
    const Bool autoFinish = OtaPersistence::getAutoFinishFlag(m_paraRef.persistence, false);
    if (autoFinish) {
        Log_Debug(m_paraRef.log) << "startFinishing";
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncFinishReq>());
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::finishAndReboot(const Message& msg)
{
    constexpr StsId stsId{StsId::kWorking};
    Log_Debug(m_paraRef.log) << "finishAndReboot";
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncFinishReq>());
    m_rebootByDa = true;
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::changeBootChainAndRollback(const Message& msg)
{
    Log_Debug(m_paraRef.log) << "changeBootChainAndRollback";
    constexpr StsId stsId{StsId::kReverting};
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartRollbackingReq>());
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::finishRes(Message& msg)
{
    STUB;
    constexpr StsId stsId{StsId::kDone};
    if (msg.getMsgId() != MsgId::kFuncFinish) {
        return failAndIdle("CampaignPhaseFinish::finishRes");
    }
    const FuncFinishRes* const rmsg = static_cast<const FuncFinishRes*>(&msg);
    if (rmsg->getFinishResult() == FuncFinishRes::FinishResult::kSucceed) {
        // Durability barrier: ensure finish/clone related filesystem changes are flushed
        // before reporting clone success and before potential mode switch/reboot.
        const Int32 persistSyncRet = syncRootFilesystem();
        if (persistSyncRet != 0) {
            Log_Error(m_paraRef.log) << "sync before reporting clone success failed (ret=" << persistSyncRet
                                     << "), degrade to clone failed handling.";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kCloneFailed);
            std::ignore = finishResult(false, true, rmsg->getSeqId());
            notifyProgress();
            return changeSts(stsId);
        }

        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kCloneSucceed);
        m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(100));
        notifyProgress();
        std::ignore = finishResult(true, false, rmsg->getSeqId());

        // Keep original package until finishing is confirmed successful, then clean it.
        m_pkgMgr->cleanupOriginalPackage();

        const Bool blockPartitionSwitch = OtaPersistence::getBlockPartitionSwitchFlag(m_paraRef.persistence, false);
        // coco begin validated: Suppressing coverage for blockPartitionSwitch branch. This path depends on the persistent storage state (OtaPersistence), which is difficult to mock in the current unit test environment.
        if (blockPartitionSwitch) {
            Log_Info(m_paraRef.log) << "BlockPartitionSwitchFlag set, request boot chain toggle";
            auto msgPtr = std::make_unique<FuncChangeBootChainReq>();
            const swupdate::com::SeqId seq = m_event.setMsgId(*msgPtr.get());
            m_event.sendEvent(seq, EventId::EventBootChainProvider, std::move(msgPtr));
            OtaPersistence::setBlockPartitionSwitchFlag(m_paraRef.persistence, false);
        }
        // coco end

        // request enter normal mode
        Log_Info(m_paraRef.log) << "CampaignPhaseFinish request system mode change --> normal";
        m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kNormal));

        // For DoIP, need request one more reboot after activation, and report final succeed after reboot
        // For J6E, OTA case: Finish is triggered by Lion's lionOtaUpdateAndReboot, not automatically, should also reboot system
        const Bool shouldReboot = OtaPersistence::getRebootAfterActivateFlag(m_paraRef.persistence, false);
        if (shouldReboot) {
            OtaPersistence::setReportFinalSucceedFlag(m_paraRef.persistence, true);
            // sleep for notify has enough time before reboot, if only switch update, it should have enough time to connect tester.
            Log_Info(m_paraRef.log) << "set system mode to 1 - normal mode and reboot system for Doip";
            m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
        }
        else if (m_rebootByDa) {
            Log_Info(m_paraRef.log) << "reboot system for OTA";
            m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<DaFinishAndRebootRes>());
            std::this_thread::sleep_for(std::chrono::seconds(1));
            m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
        }
        else {
            // Wait $11 from tester
            Log_Info(m_paraRef.log) << "no reboot after finish";
        }
    }
    else {
           m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kCloneFailed);
           std::ignore = finishResult(false, true, rmsg->getSeqId());
    }
    notifyProgress();

    return changeSts(stsId);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
