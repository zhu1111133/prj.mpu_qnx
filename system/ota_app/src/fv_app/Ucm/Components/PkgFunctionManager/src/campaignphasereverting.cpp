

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

/// @file         src/app/Ucm/Components/FunctionManager/inc/campaignphasereverting.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "campaignphasereverting.hpp"
#include "message_ucm.hpp"
#include "message_fun.hpp"
#include "otapersistence.hpp"
#include "message_stm.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::com::EventId;
/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseReverting::CampaignPhaseReverting(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kReverting, event, pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseReverting";
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseReverting::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "proc : " << msgId << " " << m_stsId;
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseReverting::changeSts(const CampaignPhaseReverting::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};

    if (m_stsId != stsId) {
        Log_Trace(m_paraRef.log) << "changeSts : " << m_stsId << "=>" << stsId;
        m_stsId = stsId;
        if (m_phaseIdMap.count(stsId) != 0) {
            phaseid = m_phaseIdMap[stsId];
        }
        else {
            phaseid = getPhaseId();
        }
    }
    return phaseid;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseReverting::revert(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmRevertProcessedSwPackagesReq* const rmsg = dynamic_cast<UcmRevertProcessedSwPackagesReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not UcmRevertProcessedSwPackagesReq message";
        return getPhaseId();
    }

    StsId stsId{StsId::kWorking};
    Artifact socArtifact{};
    Artifact parameterArtifact{};
    Bool hasSoc = getSocArtifact(socArtifact);
    Bool hasParameter = getParameterArtifact(parameterArtifact);
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};

    // notify ucmm reverting start
    // XXX the progress?
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kReverting);
    notifyProgress();

    // case 1: revert after update failed
    // case 2: revert after rollback, and the system has been restarted
    // let's re-parse the manifest
    if (!m_pkgMgr->parseAppManifest()) {
        resCode = swupdate::com::ErrorCode::InvalidPackageManifest;
        /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kRevertFailed, m_paraRef.dataMgr->getProgress(), "parse manifest failed", resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
        stsId = StsId::kCancelling;
    }
    else {
        hasSoc = getSocArtifact(socArtifact);
        hasParameter = getParameterArtifact(parameterArtifact);
    }

    if (stsId == StsId::kWorking) {
        Log_Debug(m_paraRef.log) << "begin to revert..";
        if (hasSoc) {
            Log_Debug(m_paraRef.log) << "revert soc";
            m_event.sendEvent(msg.getSeqId(), EventId::EventDriveUpdaterProvider, std::make_unique<FuncCancelAsRevertReq>(socArtifact));
            constexpr ArtifactProcessResult ecu{ProcessResult::kProcessing, swupdate::com::ErrorCode::Ok};
            m_processEcus[socArtifact.artifactType] = ecu;
        }
        else {
            Log_Debug(m_paraRef.log) << "can't find soc firmware, ignore revert.";
        }
        if (hasParameter) {
            Log_Debug(m_paraRef.log) << "revert parameter";
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterUpdaterProvider, std::make_unique<FuncCancelAsRevertReq>(parameterArtifact));
            constexpr ArtifactProcessResult ecu{ProcessResult::kProcessing, swupdate::com::ErrorCode::Ok};
            m_processEcus[parameterArtifact.artifactType] = ecu;
        }
        else {
            Log_Debug(m_paraRef.log) << "can't find parameter firmware, ignore revert.";
        }
    }
    return changeSts(StsId::kWorking);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseReverting::rollback(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmRollbackReq* const rmsg = dynamic_cast<UcmRollbackReq*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not UcmRollbackReq message";
        return getPhaseId();
    }

    // notify ucmm rollbacking start
    // XXX the progress?
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kRollbacking);
    notifyProgress();

    Artifact socArtifact{};
    Artifact parameterArtifact{};
    const Bool hasSoc = getSocArtifact(socArtifact);
    const Bool hasParameter = getParameterArtifact(parameterArtifact);
    if (hasSoc) {
        Log_Debug(m_paraRef.log) << "rollback soc";
        m_event.sendEvent(msg.getSeqId(), EventId::EventDriveUpdaterProvider, std::make_unique<FuncCancelAsRollbackReq>(socArtifact, m_lastUcmState));
        constexpr ArtifactProcessResult ecu{ProcessResult::kProcessing, swupdate::com::ErrorCode::Ok};
        m_processEcus[socArtifact.artifactType] = ecu;
    }
    else {
        Log_Debug(m_paraRef.log) << "can't find soc firmware, ignore rollback.";
    }
    if (hasParameter) {
        Log_Debug(m_paraRef.log) << "rollback parameter";
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterUpdaterProvider, std::make_unique<FuncCancelAsRollbackReq>(parameterArtifact, m_lastUcmState));
        constexpr ArtifactProcessResult ecu{ProcessResult::kProcessing, swupdate::com::ErrorCode::Ok};
        m_processEcus[parameterArtifact.artifactType] = ecu;
    }
    else {
        Log_Debug(m_paraRef.log) << "can't find parameter firmware, ignore rollback.";
    }

    return changeSts(StsId::kWorking);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseReverting::updateResult(Message& msg)
{
    STUB;
    StsId stsId{StsId::kDone};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncUpdateResultInd* const rmsg = dynamic_cast<FuncUpdateResultInd*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncUpdateResultInd message";
        return changeSts(stsId);
    }

    if (rmsg->getResult() == swupdate::com::UpgradeResultType::kInstallFailed || rmsg->getResult() == swupdate::com::UpgradeResultType::kActivateFailed) {
        stsId = StsId::kWorking;
    }
    return changeSts(stsId);
}

PhaseId CampaignPhaseReverting::ucmGetUpgradeResult(const Message& msg) const
{
    OtaPersistence::UCM_State state = OtaPersistence::getUcmState(m_paraRef.persistence, OtaPersistence::UCM_State::kReverting);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmGetUpgradeResultRes>(state));
    return getPhaseId();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseReverting::revertRes(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncCancelAsRevertRes* const rmsg = dynamic_cast<FuncCancelAsRevertRes*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncCancelAsRevertRes message";
        return getPhaseId();
    }

    // tell lcm kStmStopUpdateSession
    m_event.sendEvent(EventId::EventStmRequester, std::make_unique<StmStopUpdateSessionReq>());

    // notify ucmm revert result
    m_processEcus[rmsg->getArtifactType()].processResult = (rmsg->getResult() == FuncCancelAsRevertRes::RevertResultType::kSucceed ? ProcessResult::kSucceed : ProcessResult::kFailed);
    m_processEcus[rmsg->getArtifactType()].resCode = rmsg->getErrCode();
    Log_Info(m_paraRef.log) << rmsg->getArtifactType() << " revert, result " << rmsg->getResult();
    logEcusProcess();
    // coco begin validated: areAllEcusProcessFinish() always returns true in UT since only one ECU is stubbed; FALSE branch is unreachable.
    if (areAllEcusProcessFinish()) {
        swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
        const bool hasError = hasEcuProcessError(resCode);
        const OtaPersistence::UCM_State state = (hasError ? OtaPersistence::UCM_State::kRevertFailed : OtaPersistence::UCM_State::kRevertSucceed);
        m_paraRef.dataMgr->setUpgradeResult(state);
        if (!hasError) {
            Log_Info(m_paraRef.log) << "all ecus revert succeed";
        }
        else {
            Log_Error(m_paraRef.log) << "ecus revert failed";
            m_paraRef.dataMgr->setErrorCode(swupdate::com::ErrorCode::RevertFailed);
        }
        // need notify to update ucmprovider errorcode before sending UcmRevertProcessedSwPackagesRes
        notifyProgress();
        m_event.sendEvent(rmsg->getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmRevertProcessedSwPackagesRes>(!hasError));
        std::ignore = cleanDir();
    }
    // coco end
    notifyProgress();

    return changeSts(StsId::kDone);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseReverting::rollbackRes(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncCancelAsRollbackRes* const rmsg = dynamic_cast<FuncCancelAsRollbackRes*>(&msg);
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncCancelAsRollbackRes message";
        return getPhaseId();
    }

    // notify ucmm revert result
    m_processEcus[rmsg->getArtifactType()].processResult = (rmsg->getResult() == FuncCancelAsRollbackRes::RollbackResultType::kSucceed ? ProcessResult::kSucceed : ProcessResult::kFailed);
    m_processEcus[rmsg->getArtifactType()].resCode = rmsg->getErrCode();
    Log_Info(m_paraRef.log) << rmsg->getArtifactType() << " rollback, result " << static_cast<UInt32>(rmsg->getResult());

    // coco begin validated: areAllEcusProcessFinish() always returns true in UT since only one ECU is stubbed; FALSE branch is unreachable.
    if (areAllEcusProcessFinish()) {
        swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
        const bool hasError = hasEcuProcessError(resCode);
        const OtaPersistence::UCM_State state = (hasError ? OtaPersistence::UCM_State::kRollbackFailed : OtaPersistence::UCM_State::kRollbackSucceed);
        m_paraRef.dataMgr->setUpgradeResult(state);
        if (!hasError) {
            Log_Info(m_paraRef.log) << "all ecus rollback succeed";
        }
        else {
            Log_Error(m_paraRef.log) << "ecus rollback failed";
            m_paraRef.dataMgr->setErrorCode(swupdate::com::ErrorCode::RollbackFailed);
        }
        m_event.sendEvent(rmsg->getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmRollbackRes>(!hasError));
    }
    // coco end

    notifyProgress();

    return changeSts(StsId::kWorking);
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
