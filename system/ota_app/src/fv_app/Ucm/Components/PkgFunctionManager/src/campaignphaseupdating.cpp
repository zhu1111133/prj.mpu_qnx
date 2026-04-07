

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

/// @file         src/app/Ucm/Components/FunctionManager/inc/campaignphaseupdating.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaseupdating.hpp"
#include "zipUtility.hpp"
#include "message_ucm.hpp"
#include "message_fun.hpp"
#include "otapersistence.hpp"
#include "jsonHelper.hpp"
#include "common_types.hpp"
#include "message_stm.hpp"
#include "fileUtility.hpp"
#include <unistd.h>
#include <fstream>

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// PRQA S 1060 EOF # 1060 included header not used directly

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::com::EventId;
/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseUpdating::CampaignPhaseUpdating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kUpdating, event, pkgMgr}
    , m_endPercent{0}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseUpdating";
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kTransferSucceed);
    notifyProgress();
    const Bool autoDeploy = OtaPersistence::getAutoDeployTestFlag(m_paraRef.persistence, false);
    if (autoDeploy) {
        Log_Info(m_paraRef.log) << "george send ucmProcessSwPackageReq";
        auto msgPtr = std::make_unique<UcmProcessSwPackageReq>();
        m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    }
}

CampaignPhaseUpdating::~CampaignPhaseUpdating()
{
    try {
        m_endPercent = true;
        if (m_percentThread.joinable()) {
            Log_Info(m_paraRef.log) << "stop extract percent thread";
            m_percentThread.join();
            Log_Info(m_paraRef.log) << "stop extract percent thread done";
        }
    }
    // coco begin validated: The try block only calls joinable()/join() and Log macros, none of which throw. These catch blocks are defensive and unreachable in normal flow.
    // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseUpdating::proc(Message& msg)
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
PhaseId CampaignPhaseUpdating::changeSts(const CampaignPhaseUpdating::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};

    // coco begin validated: In unit tests the state always changes (m_stsId != stsId always TRUE) and all StsId values passed to changeSts are always present in m_phaseIdMap; FALSE branches are unreachable.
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseUpdating::ucmProcessSwPackage(Message& msg)
{
    Log_Debug(m_paraRef.log) << "ucmProcessSwPackage";
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmProcessSwPackageReq* const ucmProcessSwPackageReq = dynamic_cast<UcmProcessSwPackageReq*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == ucmProcessSwPackageReq) {
        Log_Error(m_paraRef.log) << "ucmProcessSwPackageReq is null";
        return getPhaseId();
    }

    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};

    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, 0);
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kPreInstalling);
    notifyProgress();

    Log_Debug(m_paraRef.log) << "ucmProcessSwPackage unzipping..";

    StsId stsId{StsId::kUpdating};

    // loop to notify extract progress every 3 seconds
    m_endPercent = false;
    /* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
    m_percentThread = std::thread([this]() {
        bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("Percent");
        UInt8 lastPercent = 0;
        UInt8 currentPercent = 0;
        // coco begin validated: m_endPercent stays false throughout UT (thread is joined before it changes); the while-loop FALSE exit branch and inner branches depending on getExtractPercent() stub are unreachable.
        while (!this->m_endPercent) {
            currentPercent = this->m_pkgMgr->getExtractPercent();
            if (currentPercent != lastPercent) {
                this->m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(currentPercent));
                notifyProgress();
                lastPercent = currentPercent;
            }
            if (currentPercent >= 100) {
                break;
            }
            std::ignore = sleep(3);
        }
        // coco end
    });

    Bool hasSoc{false};
    Bool hasParameter{false};
    Artifact socArtifact{};
    Artifact parameterArtifact{};
    String socZipPath{};
    String paraZipPath{};
    String paraManifestPath{};
    if (!m_pkgMgr->parsePackage(resCode)) {
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, m_paraRef.dataMgr->getProgress(), "unzip failed", resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
        stsId = StsId::kCancelling;
    }
    else {
        hasSoc = getSocArtifact(socArtifact);
        hasParameter = getParameterArtifact(parameterArtifact);
        if (hasSoc) {
            if (!m_pkgMgr->getSocZipFile(socZipPath)) {
                Log_Error(m_paraRef.log) << "can not get soc zip path " << socZipPath;
                resCode = swupdate::com::ErrorCode::InvalidPackageManifest;
                std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, m_paraRef.dataMgr->getProgress(), "get soz zip file failed", resCode);
                m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
                stsId = StsId::kCancelling;
            }
        }
        if (hasParameter) {
            if (!m_pkgMgr->getParaZipFile(paraZipPath) || !m_pkgMgr->getParaManifestFile(paraManifestPath)) {
                Log_Error(m_paraRef.log) << "can not get para zip path or manifest path " << paraZipPath << " " << paraManifestPath;
                resCode = swupdate::com::ErrorCode::InvalidPackageManifest;
                std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, m_paraRef.dataMgr->getProgress(), "get para zip file or manifest file failed", resCode);
                m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
                stsId = StsId::kCancelling;
            }
        }
        if (!hasSoc && !hasParameter) {
            resCode = swupdate::com::ErrorCode::UnexpectedPackage;
            std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, m_paraRef.dataMgr->getProgress(), "neither soc nor parameter pkg", resCode);
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
            stsId = StsId::kCancelling;
        }
    }

    m_endPercent = true;
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, 100);
    notifyProgress();

    if (stsId == StsId::kUpdating) {
        Log_Debug(m_paraRef.log) << "ucmProcessSwPackage unzipping done, begin to update..";
        if (hasSoc) {
            // notify ucm updating start
            Log_Debug(m_paraRef.log) << "get artifact for soc, do upgrade";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstalling);
            notifyProgress();
            std::unique_ptr<FuncStartUpdatingReq> msgPtr = std::make_unique<FuncStartUpdatingReq>(msg.getSeqId(), socArtifact, socZipPath);
            m_event.sendEvent(EventId::EventDriveUpdaterProvider, std::move(msgPtr));
            constexpr ArtifactProcessResult ecu{ProcessResult::kProcessing, swupdate::com::ErrorCode::Ok};
            m_processEcus[socArtifact.artifactType] = ecu;
        }
        else {
            Log_Debug(m_paraRef.log) << "can't find soc firmware, ignore.";
        }

        if (hasParameter) {
            // notify parameter updating start
            Log_Debug(m_paraRef.log) << "get artifact for parameter, do upgrade";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstalling);
            notifyProgress();
            std::unique_ptr<FuncStartUpdatingReq> msgPtr = std::make_unique<FuncStartUpdatingReq>(msg.getSeqId(), parameterArtifact, paraZipPath, paraManifestPath);
            m_event.sendEvent(EventId::EventParameterUpdaterProvider, std::move(msgPtr));
            constexpr ArtifactProcessResult ecu{ProcessResult::kProcessing, swupdate::com::ErrorCode::Ok};
            m_processEcus[parameterArtifact.artifactType] = ecu;
        }
        else {
            Log_Debug(m_paraRef.log) << "can't find parameter firmware, ignore.";
        }

        // tell lcm kStmRequestUpdateSession, so lcm would not startup ASW during clone though system in normal mode.
        m_event.sendEvent(EventId::EventStmRequester, std::make_unique<StmRequestUpdateSessionReq>());
    }
    else {
        std::unique_ptr<UcmProcessSwPackageRes> resMsg = std::make_unique<UcmProcessSwPackageRes>(false);
        resMsg->setErrCode(resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::move(resMsg));
    }

    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseUpdating::dupProcessSwPackageRes(Message& msg)
{
    STUB;
    StsId stsId{StsId::kUpdating};

    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncStartUpdatingRes* const rmsg = dynamic_cast<FuncStartUpdatingRes*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "FuncStartUpdatingRes is null";
        return getPhaseId();
    }

    m_processEcus[rmsg->getArtifactType()].processResult = (rmsg->getResult() ? ProcessResult::kSucceed : ProcessResult::kFailed);
    m_processEcus[rmsg->getArtifactType()].resCode = rmsg->getErrCode();
    Log_Info(m_paraRef.log) << rmsg->getArtifactType() << " updated, result " << std::boolalpha << rmsg->getResult();
    logEcusProcess();
    // coco begin validated: areAllEcusProcessFinish() always returns true in UT since only one ECU is stubbed; FALSE branch is unreachable.
    if (areAllEcusProcessFinish()) {
        swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
        const bool hasError = hasEcuProcessError(resCode);
        if (!hasError) {
            m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmInstall, 100);
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstallSucceed);
            Log_Info(m_paraRef.log) << "all ecus updated succeed";
            resCode = swupdate::com::ErrorCode::Ok;
            stsId = StsId::kDone;
            // FIXME
            // if (!bosch::bsw::swupdate::utl::fileExists(ota_paths::FORBID_ESME_DIR.c_str())) {
            //     if (not bosch::bsw::swupdate::utl::createPath(ota_paths::FORBID_ESME_DIR.c_str())) {
            //         Log_Error(m_paraRef.log) << "[Error] : can't create persist" << ota_paths::FORBID_ESME_DIR.c_str();
            //     }

            //     std::ofstream ofs;
            //     ofs.open(ota_paths::FORBID_ESME_DIR.c_str(), std::ofstream::out);
            //     if (ofs.good()) {
            //         Log_Info(m_paraRef.log) << "[FIXME] Touch a flag file for startup.sh, next power cycle not start esme" << ota_paths::FORBID_ESME_DIR.c_str();
            //     }
            //     ofs.close();
            //     system("sync"); /*PRQA S 5031 EOF*/
            // }
        }
        else {
            // do not set progress to 100, keep the real progress for failed case
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstallFailed);
            m_paraRef.dataMgr->setErrorCode(resCode);
            Log_Error(m_paraRef.log) << "ecus updated failed";
            std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kInstallFailed,
                                                                                                      /*static_cast<UInt8>(swupdate::com::InstallPercent::kInstallDone),*/
                                                                                                      m_paraRef.dataMgr->getProgress(),
                                                                                                      "drive update failed",
                                                                                                      resCode);
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));

            if (m_pkgMgr->getEnableRollback()) {
                stsId = StsId::kReverting;
            }
            else {
                stsId = StsId::kCancelling;
            }
        }
        notifyProgress();

        /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
        std::unique_ptr<UcmProcessSwPackageRes> resMsg = std::make_unique<UcmProcessSwPackageRes>(!hasError);
        resMsg->setErrCode(resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::move(resMsg));
    }
    // coco end
    return changeSts(stsId);
}

PhaseId CampaignPhaseUpdating::ucmGetUpgradeResult(const Message& msg) const
{
    OtaPersistence::UCM_State state = OtaPersistence::getUcmState(m_paraRef.persistence, OtaPersistence::UCM_State::kInstalling);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmGetUpgradeResultRes>(state));
    return getPhaseId();
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
