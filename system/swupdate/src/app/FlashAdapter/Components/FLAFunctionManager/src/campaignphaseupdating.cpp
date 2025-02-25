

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/campaignphaseupdating.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaseupdating.hpp"
#include "message_fun.hpp"
#include "otapersistence.hpp"
#include "zipUtility.hpp"
#include "message_ucm.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseUpdating::CampaignPhaseUpdating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kUpdating, event)
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseUpdating";
    notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kIdle), swupdate::com::UpgradeResultType::kTransferSucceed, swupdate::com::ErrorCode::Ok);
}

PhaseId CampaignPhaseUpdating::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "proc : " << msgId << " sts:" << static_cast<Int32>(m_stsId);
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

PhaseId CampaignPhaseUpdating::ucmProcessSwPackage(Message& msg)
{
    STUB;
    std::ignore = msg;
    Log_Debug(m_paraRef.log) << "startUpdating";
    StsId stsId{StsId::kUpdating};
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmProcessSwPackageReq* const ucmProcessSwPackageReq = dynamic_cast<UcmProcessSwPackageReq*>(&msg);
    if (nullptr == ucmProcessSwPackageReq) {
        Log_Error(m_paraRef.log) << "ucmProcessSwPackageReq is null";
        return changeSts(stsId);
    }

    if (!m_pkgMgr->parsePackage(UpdaterPkgType::Normal, resCode)) {
        Log_Error(m_paraRef.log) << "parse package error, cancel upgrade";
        /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(
            swupdate::com::UpgradeResultType::kPreInstallFailed, static_cast<UInt8>(swupdate::com::InstallPercent::kExtracting), "unzip failed", resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));

        // response to ProcessSwPackage
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmProcessSwPackageRes>(false));
        return changeSts(StsId::kCancelling);
    }
    Log_Debug(m_paraRef.log) << "unzip update package successfully.";

    // notify ucm updating start
    notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kExtracting), swupdate::com::UpgradeResultType::kPreInstalling, swupdate::com::ErrorCode::Ok);
    m_event.sendEvent(msg.getSeqId(), EventId::EventETHUpdaterProvider, std::make_unique<FuncEthFuseStatusReadReq>());
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kExtractDone), swupdate::com::UpgradeResultType::kPreInstallSucceed, swupdate::com::ErrorCode::Ok);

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
    Log_Debug(m_paraRef.log) << "found ecu update pkg number: " << findUpdatePkgNum << ", artifact_number: " << static_cast<UInt32>(updatePkgNum);
    if (findUpdatePkgNum != updatePkgNum || findUpdatePkgNum == 0 || updatePkgNum == 0) {
        Log_Error(m_paraRef.log) << "found ecu update pkg is not equal to artifact_number or any of them is zero! upgrade failed!";
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(
            swupdate::com::UpgradeResultType::kPreInstallFailed, static_cast<UInt8>(swupdate::com::InstallPercent::kExtractDone), "fla manifest error", swupdate::com::ErrorCode::InvalidPackageManifest);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));

        // response to ProcessSwPackage
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmProcessSwPackageRes>(false));
        stsId = StsId::kCancelling;
        return changeSts(stsId);
    }

    if (hasEth) {
        Log_Debug(m_paraRef.log) << "get update pkg for ethnet, do upgrade";
        logVectorMapFiles(ethPkgPath, "Eth");
        m_event.sendEvent(msg.getSeqId(), EventId::EventETHUpdaterProvider, std::make_unique<FuncStartUpdatingReq>(ArtifactType::Ethnet, ethPkgPath));
        m_mapUpdaterResult[ArtifactType::Ethnet] = FuncStartUpdatingRes::Result::Updating;
        notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kInstalling), swupdate::com::UpgradeResultType::kInstalling, swupdate::com::ErrorCode::Ok);
    }
    else {
        Log_Debug(m_paraRef.log) << "can't find ethnet firmware, ignore.";
    }

    if (hasMasterMcu) {
        Log_Debug(m_paraRef.log) << "get update pkg for master mcu, do upgrade";
        logVectorMapFiles(masterMcuPkgPath, "MasterMcu");
        m_event.sendEvent(msg.getSeqId(), EventId::EventMasterMCUUpdaterProvider, std::make_unique<FuncStartUpdatingReq>(ArtifactType::MasterMcu, masterMcuPkgPath));
        m_mapUpdaterResult[ArtifactType::MasterMcu] = FuncStartUpdatingRes::Result::Updating;
        notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kInstalling), swupdate::com::UpgradeResultType::kInstalling, swupdate::com::ErrorCode::Ok);
    }
    else {
        Log_Debug(m_paraRef.log) << "can't find master mcu firmware, ignore.";
    }

    if (hasSlaveMcu) {
        Log_Debug(m_paraRef.log) << "get update pkg for slave mcu, do upgrade";
        logVectorMapFiles(slaveMcuPkgPath, "SlaveMcu");
        m_event.sendEvent(msg.getSeqId(), EventId::EventSlaveMCUUpdaterProvider, std::make_unique<FuncStartUpdatingReq>(ArtifactType::SlaveMcu, slaveMcuPkgPath));
        m_mapUpdaterResult[ArtifactType::SlaveMcu] = FuncStartUpdatingRes::Result::Updating;
        notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kInstalling), swupdate::com::UpgradeResultType::kInstalling, swupdate::com::ErrorCode::Ok);
    }
    else {
        Log_Debug(m_paraRef.log) << "can't find slave mcu firmware, ignore.";
    }

    return changeSts(stsId);
}

PhaseId CampaignPhaseUpdating::updateFailed(const Message& msg)
{
    std::ignore = msg;
    constexpr StsId stsId{StsId::kCancelling};
    Log_Debug(m_paraRef.log) << "updateFailed";
    return changeSts(stsId);
}

PhaseId CampaignPhaseUpdating::updateSuccess(const Message& msg)
{
    std::ignore = msg;
    constexpr StsId stsId{StsId::kDone};
    Log_Debug(m_paraRef.log) << "updateSuccess";
    return changeSts(stsId);
}

#if 0
Bool CampaignPhaseUpdating::updateMcu()
{
    return true;
}
#endif

PhaseId CampaignPhaseUpdating::updateResult(Message& msg)
{
    STUB;
    StsId stsId{StsId::kDone};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncStartUpdatingRes* const funcStartUpdatingRes = dynamic_cast<FuncStartUpdatingRes*>(&msg);

    if (nullptr != funcStartUpdatingRes) {
        m_mapUpdaterResult[funcStartUpdatingRes->getType()] = funcStartUpdatingRes->getResult();
    }

    UInt8 updateCounter{0};
    UInt8 updateSucceedCounter{0};
    for (const auto& item : m_mapUpdaterResult) {
        if (item.second == FuncStartUpdatingRes::Result::Updating) {
            stsId = StsId::kUpdating;
            Log_Info(m_paraRef.log) << static_cast<UInt32>(item.first) << " Still in updating..";
            continue;
        }
        else if (item.second == FuncStartUpdatingRes::Result::Success) {
            updateSucceedCounter++;
        }
        else {
        }
        updateCounter++;
    }

    if (stsId == StsId::kDone) {
        Log_Warn(m_paraRef.log) << static_cast<Int32>(updateCounter) << " Ecus updated, " << static_cast<Int32>(updateSucceedCounter) << " Ecus updated successfully.";
        Log_Warn(m_paraRef.log) << "All Ecus update finish.";
        if (updateCounter == updateSucceedCounter) {
            Log_Warn(m_paraRef.log) << "All Ecus update status: succeed";
            // need notify to update ucmprovider errorcode before sending UcmProcessSwPackageRes
            notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kInstallDone), swupdate::com::UpgradeResultType::kInstallSucceed, swupdate::com::ErrorCode::Ok);
            m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmProcessSwPackageRes>(true));
        }
        else {
            Log_Warn(m_paraRef.log) << "All Ecus update status: failed";
            // need notify to update ucmprovider errorcode before sending UcmProcessSwPackageRes
            notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kInstallDone), swupdate::com::UpgradeResultType::kInstallFailed, swupdate::com::ErrorCode::DeployFailed);
            m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmProcessSwPackageRes>(false));
        }
    }
    return changeSts(stsId);
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
