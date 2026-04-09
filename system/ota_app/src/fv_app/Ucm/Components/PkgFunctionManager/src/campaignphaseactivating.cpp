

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

/// @file         src/app/Ucm/Components/PkgFunctionManager/src/campaignphaseactivating.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaseactivating.hpp"
#include "message_ucm.hpp"
#include "message_fun.hpp"
#include "otapersistence.hpp"
#include "fileUtility.hpp"
#include "message_stm.hpp"
#include <fstream>

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive


namespace bosch
{
namespace bsw
{
namespace ucm
{
/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseActivating::CampaignPhaseActivating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kActivating, event, pkgMgr}
{
    // so ucmm can get the percent immediately after reboot
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, 100);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmInstall, 100);
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstallSucceed);
    notifyProgress();

    //FIXME any case success or failed, when ucm in the clone action, it means next power cycle,
    // startup.sh shall read the restore flag, and do restore esme json action .
    // if (!bosch::bsw::swupdate::utl::fileExists(ota_paths::RESTORE_ESME_DIR.c_str())) {
    //     if (not bosch::bsw::swupdate::utl::createPath(ota_paths::RESTORE_ESME_DIR.c_str())) {
    //         Log_Error(m_paraRef.log) << "[Error] : can't create persist" << ota_paths::RESTORE_ESME_DIR.c_str();
    //     }

    //     std::ofstream ofs;
    //     ofs.open(ota_paths::RESTORE_ESME_DIR.c_str(), std::ofstream::out);
    //     if (ofs.good()) {
    //         Log_Info(m_paraRef.log) << "[FIXME] Touch a flag file for startup.sh, next power cycle not start esme" << ota_paths::RESTORE_ESME_DIR.c_str();
    //     }
    //     ofs.close();
    //     system("sync"); /*PRQA S 5031 EOF*/
    // }
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivating::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseActivating::proc : " << msgId << " " << m_stsId;
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseActivating::changeSts(const CampaignPhaseActivating::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};

    // coco begin validated: In unit tests the state always changes, so m_stsId == stsId (FALSE branch) is never reached.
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
    // coco end

    return phaseid;
}
PhaseId CampaignPhaseActivating::ucmGetUpgradeResult(const Message& msg) const
{
    std::ignore = msg;
    OtaPersistence::UCM_State state = OtaPersistence::getUcmState(m_paraRef.persistence, OtaPersistence::UCM_State::kActivating);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmGetUpgradeResultRes>(state));
    return getPhaseId();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivating::ucmActivate(const Message& msg)
{
    STUB;

    // notify ucm activating start
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivating);
    notifyProgress();

    StsId stsId{StsId::kActivating};
    Bool hasSoc{false};
    Bool hasParameter{false};
    Artifact socArtifact{};
    Artifact parameterArtifact{};
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    // reparse the manifest as the system has been restart for activating
    if (!m_pkgMgr->parseAppManifest()) {
        resCode = swupdate::com::ErrorCode::InvalidPackageManifest;
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kActivateFailed, m_paraRef.dataMgr->getProgress(), "parse manifest failed", resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
        stsId = StsId::kCancelling;
    }
    else {
        hasSoc = getSocArtifact(socArtifact);
        hasParameter = getParameterArtifact(parameterArtifact);
    }

    if (stsId == StsId::kActivating) {
        Log_Debug(m_paraRef.log) << "begin to activate..";
        if (hasSoc) {
            // notify ucm activating start
            Log_Debug(m_paraRef.log) << "activate soc";
            m_event.sendEvent(msg.getSeqId(), EventId::EventDriveUpdaterProvider, std::make_unique<FuncStartActivatingReq>(socArtifact));
            constexpr ArtifactProcessResult ecu{ProcessResult::kProcessing, swupdate::com::ErrorCode::Ok};
            m_processEcus[socArtifact.artifactType] = ecu;
        }
        else {
            Log_Debug(m_paraRef.log) << "can't find soc firmware, ignore activate.";
        }

        if (hasParameter) {
            // notify parameter activating start
            Log_Debug(m_paraRef.log) << "activate parameter";
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterUpdaterProvider, std::make_unique<FuncStartActivatingReq>(parameterArtifact));
            constexpr ArtifactProcessResult ecu{ProcessResult::kProcessing, swupdate::com::ErrorCode::Ok};
            m_processEcus[parameterArtifact.artifactType] = ecu;
        }
        else {
            Log_Debug(m_paraRef.log) << "can't find parameter firmware, ignore activate.";
        }
    }

    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivating::ucmFinish(const Message& msg)
{
    STUB;

    // notify ucm cloning start
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kCloning);
    notifyProgress();

    Artifact socArtifact{};
    Artifact parameterArtifact{};
    const Bool hasSoc = getSocArtifact(socArtifact);
    const Bool hasParameter = getParameterArtifact(parameterArtifact);
    if (hasSoc) {
        m_event.sendEvent(msg.getSeqId(), EventId::EventDriveUpdaterProvider, std::make_unique<FuncStartFinishingReq>(socArtifact));
        constexpr ArtifactProcessResult ecu{ProcessResult::kProcessing, swupdate::com::ErrorCode::Ok};
        m_processEcus[socArtifact.artifactType] = ecu;
    }
    else {
        Log_Debug(m_paraRef.log) << "can't find soc firmware, ignore finish.";
    }
    if (hasParameter) {
        m_event.sendEvent(msg.getSeqId(), EventId::EventParameterUpdaterProvider, std::make_unique<FuncStartFinishingReq>(parameterArtifact));
        constexpr ArtifactProcessResult ecu{ProcessResult::kProcessing, swupdate::com::ErrorCode::Ok};
        m_processEcus[parameterArtifact.artifactType] = ecu;
    }
    else {
        Log_Debug(m_paraRef.log) << "can't find parameter firmware, ignore finish.";
    }

    constexpr StsId stsId{StsId::kFinishing};
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivating::rollback(Message& msg)
{
    STUB;
    StsId stsId{StsId::kCancelling};
    if (m_pkgMgr->getEnableRollback()) {
        stsId = StsId::kReverting;
        // make a copy and forward the message to reverting phase
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const UcmRollbackReq* const rmsg = dynamic_cast<UcmRollbackReq*>(&msg);
        if (nullptr == rmsg) {
            Log_Error(m_paraRef.log) << "not UcmRollbackReq message";
            return getPhaseId();
        }
        Log_Info(m_paraRef.log) << "forward rollback msg to CampaignPhaseReverting";
        std::unique_ptr<UcmRollbackReq> msgPtr = std::make_unique<UcmRollbackReq>(*rmsg);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(msgPtr));
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivating::fmStartActivatingRes(Message& msg)
{
    STUB;
    StsId stsId{StsId::kFinishing};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncStartActivatingRes* const rmsg = dynamic_cast<FuncStartActivatingRes*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncStartActivatingRes message";
        return getPhaseId();
    }

    m_processEcus[rmsg->getArtifactType()].processResult = (rmsg->getResult() ? ProcessResult::kSucceed : ProcessResult::kFailed);
    m_processEcus[rmsg->getArtifactType()].resCode = rmsg->getErrCode();
    Log_Info(m_paraRef.log) << rmsg->getArtifactType() << " activated, result " << std::boolalpha << rmsg->getResult();
    // coco begin validated: areAllEcusProcessFinish() always returns true in UT since only one ECU is stubbed; FALSE branch is unreachable.
    if (areAllEcusProcessFinish()) {
        swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
        const bool hasError = hasEcuProcessError(resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmActivateRes>(!hasError));
        if (!hasError) {
            Log_Info(m_paraRef.log) << "all ecus activated succeed";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateSucceed);
        }
        else {
            Log_Error(m_paraRef.log) << "ecus activated failed";
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kActivateFailed, static_cast<UInt8>(swupdate::com::InstallPercent::kAllDone), "activate failed", resCode));
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateFailed);
            if (m_pkgMgr->getEnableRollback()) {
                stsId = StsId::kReverting;
            }
            else {
                stsId = StsId::kCancelling;
            }
        }
    }
    // coco end

    notifyProgress();
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivating::fmStartFinishingRes(Message& msg)
{
    STUB;
    StsId stsId{StsId::kDone};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncStartFinishingRes* const rmsg = dynamic_cast<FuncStartFinishingRes*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "not FuncStartFinishingRes message";
        return getPhaseId();
    }

    // tell lcm kStmStopUpdateSession
    m_event.sendEvent(EventId::EventStmRequester, std::make_unique<StmStopUpdateSessionReq>());

    m_processEcus[rmsg->getArtifactType()].processResult = (rmsg->getResult() ? ProcessResult::kSucceed : ProcessResult::kFailed);
    m_processEcus[rmsg->getArtifactType()].resCode = rmsg->getErrCode();
    Log_Info(m_paraRef.log) << rmsg->getArtifactType() << " finished, result " << std::boolalpha << rmsg->getResult();
    logEcusProcess();
    // coco begin validated: areAllEcusProcessFinish() always returns true in UT since only one ECU is stubbed; FALSE branch is unreachable.
    if (areAllEcusProcessFinish()) {
        swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
        const bool hasError = hasEcuProcessError(resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmFinishRes>(!hasError));
        if (!hasError) {
            Log_Info(m_paraRef.log) << "all ecus finished succeed";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kCloneSucceed);
        }
        else {
            Log_Error(m_paraRef.log) << "ecus finished failed";
            // return swupdate::com::ErrorCode::CloneFailed when fmStartFinishingRes failed, not support rollback for clone failed case
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kCloneFailed, static_cast<UInt8>(swupdate::com::InstallPercent::kAllDone), "clone failed", swupdate::com::ErrorCode::CloneFailed /*rmsg->getErrCode()*/));
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kCloneFailed);
            // do nothing if we clone failed, still go to idle phase
            stsId = StsId::kCancelling;
        }
    }
    // coco end

    notifyProgress();

    std::ignore = cleanDir();
    return changeSts(stsId);
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
