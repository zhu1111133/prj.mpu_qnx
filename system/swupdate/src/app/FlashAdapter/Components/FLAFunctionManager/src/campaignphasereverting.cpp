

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/campaignphasereverting.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasereverting.hpp"
#include "message_ucm.hpp"
#include "message_fun.hpp"
#include "otapersistence.hpp"
#include "ucmpath.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseReverting::CampaignPhaseReverting(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kReverting, event)
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseReverting";
}

PhaseId CampaignPhaseReverting::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseReverting::proc : " << msgId << " sts:" << static_cast<Int32>(m_stsId);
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
        Log_Trace(m_paraRef.log) << "changeSts : " << static_cast<Int32>(stsId);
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

PhaseId CampaignPhaseReverting::ucmRevert(const Message& msg)
{
    STUB;

    StsId stsId{StsId::kReverting};
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};

    // notify ucm reverting start
    notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kReverting), swupdate::com::UpgradeResultType::kReverting, swupdate::com::ErrorCode::Ok);
    m_event.sendEvent(msg.getSeqId(), EventId::EventETHUpdaterProvider, std::make_unique<FuncEthFuseStatusReadReq>());
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    // clear pkgMgr, so we can re-parse the package again
    m_pkgMgr->clear();
    // remove existing dirs
    //m_pkgMgr->prepareDir();

    // parse backup app_3 first
    if (!m_pkgMgr->parsePackage(UpdaterPkgType::BackUp, resCode)) {
        Log_Debug(m_paraRef.log) << "parse backup package failed";
        stsId = StsId::kCancelling;
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(
            swupdate::com::UpgradeResultType::kRevertFailed, static_cast<UInt8>(swupdate::com::InstallPercent::kReverting), "unzip pkg failed", resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));

        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmRevertProcessedSwPackagesRes>(false));
        return changeSts(stsId);
    }
    Log_Debug(m_paraRef.log) << "unzip update package successfully.";

    UInt64 findUpdatePkgNum = 0;
    Vector<Map<String, String>> ethPkgPath{};
    Vector<Map<String, String>> masterMcuPkgPath{};
    Vector<Map<String, String>> slaveMcuPkgPath{};
    const Bool hasEth = m_pkgMgr->getEcuUpdatePkgPath(ArtifactType::Ethnet, ethPkgPath);
    const Bool hasMasterMcu = m_pkgMgr->getEcuUpdatePkgPath(ArtifactType::MasterMcu, masterMcuPkgPath);
    const Bool hasSlaveMcu = m_pkgMgr->getEcuUpdatePkgPath(ArtifactType::SlaveMcu, slaveMcuPkgPath);
    if (hasEth) {
        findUpdatePkgNum++;
    }
    if (hasMasterMcu) {
        findUpdatePkgNum++;
    }
    if (hasSlaveMcu) {
        findUpdatePkgNum++;
    }

    const UInt64 updatePkgNum = m_pkgMgr->getArtifactNumber();
    Log_Debug(m_paraRef.log) << "found ecu update pkg number: " << static_cast<UInt32>(findUpdatePkgNum) << ", artifact_number: " << static_cast<UInt32>(updatePkgNum);
    if (findUpdatePkgNum != updatePkgNum || findUpdatePkgNum == 0 || updatePkgNum == 0) {
        Log_Error(m_paraRef.log) << "found ecu update pkg is not equal to artifact_number or any of them is zero! revert failed!";
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(
            swupdate::com::UpgradeResultType::kRevertFailed, static_cast<UInt8>(swupdate::com::InstallPercent::kReverting), "fla manifest error", swupdate::com::ErrorCode::InvalidPackageManifest);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));

        // response to ProcessSwPackage
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmRevertProcessedSwPackagesRes>(false));
        stsId = StsId::kCancelling;
        return changeSts(stsId);
    }

    // now get the backup parameter packages
    if (m_pkgMgr->backupParameterPkgExists()) {
        Log_Info(m_paraRef.log) << "going to parse backup parameter pkg";
        // clear pkgMgr, so we can re-parse the package again
        m_pkgMgr->clear();
        // remove existing dirs
        //m_pkgMgr->prepareDir();

        if (!m_pkgMgr->parsePackage(UpdaterPkgType::BackUpParam, resCode)) {
            Log_Debug(m_paraRef.log) << "parse backup parameter package failed";
            stsId = StsId::kCancelling;
            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
            std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(
                swupdate::com::UpgradeResultType::kRevertFailed, static_cast<UInt8>(swupdate::com::InstallPercent::kReverting), "unzip backup parameter pkg failed", resCode);
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));

            m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmRevertProcessedSwPackagesRes>(false));
            return changeSts(stsId);
        }

        // merge parameter pkgs to mcu pkgs
        // there is no parameter pkgs in /cache/firmware/app_3, so just append parameter pkgs to masterMcuPkgPath or slaveMcuPkgPath
        Vector<Map<String, String>> masterMcuParamPkgPath{};
        Vector<Map<String, String>> slaveMcuParamPkgPath{};
        const Bool hasMasterParameter = m_pkgMgr->getBackupParameterPkgPath(ArtifactType::MasterMcu, masterMcuParamPkgPath);
        const Bool hasSlaveParameter = m_pkgMgr->getBackupParameterPkgPath(ArtifactType::SlaveMcu, slaveMcuParamPkgPath);
        if (hasMasterParameter) {
            logVectorMapFiles(masterMcuParamPkgPath, "MasterMcu parameter");
            Log_Debug(m_paraRef.log) << "appending MasterMcu parameter pkgs";
            std::ignore = masterMcuPkgPath.insert(masterMcuPkgPath.cend(), masterMcuParamPkgPath.cbegin(), masterMcuParamPkgPath.cend());
        }
        if (hasSlaveParameter) {
            logVectorMapFiles(slaveMcuParamPkgPath, "SlaveMcu parameter");
            Log_Debug(m_paraRef.log) << "appending SlaveMcu parameter pkgs";
            std::ignore = slaveMcuPkgPath.insert(slaveMcuPkgPath.cend(), slaveMcuParamPkgPath.cbegin(), slaveMcuParamPkgPath.cend());
        }
    }

    if (hasEth) {
        Log_Debug(m_paraRef.log) << "get update pkg for ethnet, do revert";
        logVectorMapFiles(ethPkgPath, "Eth");
        m_event.sendEvent(msg.getSeqId(), EventId::EventETHUpdaterProvider, std::make_unique<FuncCancelAsRevertReq>(ArtifactType::Ethnet, ethPkgPath));
        m_mapUpdaterResult[ArtifactType::Ethnet] = FuncCancelAsRevertRes::Result ::Updating;
    }
    else {
        Log_Debug(m_paraRef.log) << "can't find ethnet firmware, ignore.";
    }

    Log_Debug(m_paraRef.log) << "when upgrade failed, do revert mcu, should wait 2 minutes for doip connection!";
    std::this_thread::sleep_for(std::chrono::seconds(120));
    if (hasMasterMcu) {
        Log_Debug(m_paraRef.log) << "get update pkg for master mcu, do revert";
        logVectorMapFiles(masterMcuPkgPath, "MasterMcu");
        m_event.sendEvent(msg.getSeqId(), EventId::EventMasterMCUUpdaterProvider, std::make_unique<FuncCancelAsRevertReq>(ArtifactType::MasterMcu, masterMcuPkgPath));
        m_mapUpdaterResult[ArtifactType::MasterMcu] = FuncCancelAsRevertRes::Result::Updating;
    }
    else {
        Log_Debug(m_paraRef.log) << "can't find master mcu firmware, ignore.";
    }

    if (hasSlaveMcu) {
        Log_Debug(m_paraRef.log) << "get update pkg for slave mcu, do revert";
        logVectorMapFiles(slaveMcuPkgPath, "SlaveMcu");
        m_event.sendEvent(msg.getSeqId(), EventId::EventSlaveMCUUpdaterProvider, std::make_unique<FuncCancelAsRevertReq>(ArtifactType::SlaveMcu, slaveMcuPkgPath));
        m_mapUpdaterResult[ArtifactType::SlaveMcu] = FuncCancelAsRevertRes::Result::Updating;
    }
    else {
        Log_Debug(m_paraRef.log) << "can't find slave mcu firmware, ignore.";
    }

    return changeSts(stsId);
}

PhaseId CampaignPhaseReverting::revertResult(Message& msg)
{
    STUB;
    StsId stsId{StsId::kDone};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncCancelAsRevertRes* const funcRevertUpdatingRes = dynamic_cast<FuncCancelAsRevertRes*>(&msg);

    if (nullptr != funcRevertUpdatingRes) {
        m_mapUpdaterResult[funcRevertUpdatingRes->getType()] = funcRevertUpdatingRes->getResult();
    }

    UInt8 updateCounter{0};
    UInt8 updateSucceedCounter{0};
    for (const auto& item : m_mapUpdaterResult) {
        if ((item.second != FuncCancelAsRevertRes::Result::Success) && (item.second != FuncCancelAsRevertRes::Result::Failed)) {
            stsId = StsId::kReverting;
            Log_Info(m_paraRef.log) << static_cast<UInt32>(item.first) << " Still in reverting..";
            continue;
        }
        else if (item.second == FuncCancelAsRevertRes::Result::Success) {
            updateSucceedCounter++;
        }
        else {
        }
        updateCounter++;
    }

    if (stsId == StsId::kDone) {
        Log_Warn(m_paraRef.log) << static_cast<Int32>(updateCounter) << " Ecus reverted, " << static_cast<Int32>(updateSucceedCounter) << " Ecus reverted successfully.";
        Log_Warn(m_paraRef.log) << "All Ecus revert finish.";
        if (updateCounter == updateSucceedCounter) {
            Log_Info(m_paraRef.log) << "All Ecus revert status: successed";
            // need notify to update ucmprovider errorcode before sending UcmRevertProcessedSwPackagesRes
            notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kAllDone), swupdate::com::UpgradeResultType::kRevertSucceed, swupdate::com::ErrorCode::Ok);
            m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmRevertProcessedSwPackagesRes>(true));
        }
        else {
            Log_Warn(m_paraRef.log) << "All Ecus revert status: failed";
            // need notify to update ucmprovider errorcode before sending UcmRevertProcessedSwPackagesRes
            notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kAllDone), swupdate::com::UpgradeResultType::kRevertFailed, swupdate::com::ErrorCode::RevertFailed);
            m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmRevertProcessedSwPackagesRes>(false));
        }
        std::ignore = cleanDir();
    }
    return changeSts(stsId);
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
