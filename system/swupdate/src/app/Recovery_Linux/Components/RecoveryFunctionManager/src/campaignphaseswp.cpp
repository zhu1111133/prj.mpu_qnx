/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Recovery_Linux/Components/RecoveryFunctionManager/src/campaignphaseswp.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#include "campaignphaseswp.hpp"
#include "logcontextcapturer.hpp"
#include "message_fun.hpp"
#include "message_ucm.hpp"
#include "message_power.hpp"
#include <unistd.h>

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::EventId;

CampaignPhaseSwp::CampaignPhaseSwp(ComponentParameterRef& paraRef, Event& event, SwPkgMgr::Ptr& swPkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kSwp, event)
    , m_swPkgMgr{swPkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseSwp";
    //m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstalling);
    //notifyProgress();
}

CampaignPhaseSwp::~CampaignPhaseSwp()
{
    //Log_Trace(m_paraRef.log) << "cleaning up upgrading files ...";
    //m_swPkgMgr->cleanup();
    m_endPercent = true;
    if (m_percentThread.joinable()) {
        Log_Info(m_paraRef.log) << "stop extract percent thread";
        m_percentThread.join();
        Log_Info(m_paraRef.log) << "stop extract percent thread done";
    }
}
PhaseId CampaignPhaseSwp::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::proc : " << msgId << " " << m_stsId;
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}

PhaseId CampaignPhaseSwp::changeSts(const CampaignPhaseSwp::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseSwp::changeSts " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }
    return phaseid;
}

PhaseId CampaignPhaseSwp::ucmProcessSwPackage(Message& msg)
{
    Log_Debug(m_paraRef.log) << "ucmProcessSwPackage";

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

    StsId stsId{StsId::kWorking};

    // loop to notify extract progress every 10 seconds
    m_endPercent = false;
    m_percentThread = std::thread([&]() {
        bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("Percent");
        UInt8 lastPercent = 0;
        UInt8 currentPercent = 0;
        while (!m_endPercent) {
            //if (m_needSpace == 0) break;
            currentPercent = m_swPkgMgr->getExtractPercent();
            if (currentPercent != lastPercent) {
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, (Percent)currentPercent);
                notifyProgress();
                lastPercent = currentPercent;
            }
            if (currentPercent >= 100) break;
            sleep(10);
        }
    });

    // in recovery mode, we don't handle parameter pkg as there is no parameter service, only handle soc pkg
    Bool hasSoc{false};
    Artifact socArtifact{};
    String socZipPath{};
    if (!m_swPkgMgr->parsePackage(resCode)) {
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, m_paraRef.dataMgr->getProgress(), "unzip failed", resCode);
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
        stsId = StsId::kCancelling;
    }
    else {
        hasSoc = getSocArtifact(socArtifact);
        if (hasSoc) {
            if (!m_swPkgMgr->getSocZipFile(socZipPath)) {
                Log_Error(m_paraRef.log) << "can not get soc zip path " << socZipPath;
                resCode = swupdate::com::ErrorCode::InvalidPackageManifest;
                std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, m_paraRef.dataMgr->getProgress(), "get soz zip file failed", resCode);
                getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
                stsId = StsId::kCancelling;
            }
        }
        else {
            resCode = swupdate::com::ErrorCode::UnexpectedPackage;
            std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, m_paraRef.dataMgr->getProgress(), "neither soc nor parameter pkg", resCode);
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
            stsId = StsId::kCancelling;
        }
    }

    m_endPercent = true;
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, 100);
    notifyProgress();

    if (stsId == StsId::kWorking) {
        Log_Debug(m_paraRef.log) << "ucmProcessSwPackage unzipping done, begin to update..";
        if (hasSoc) {
            // notify ucm updating start
            Log_Debug(m_paraRef.log) << "get artifact for soc, do upgrade";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstalling);
            notifyProgress();
            std::unique_ptr<FuncStartUpdatingReq> msgPtr = std::make_unique<FuncStartUpdatingReq>(msg.getSeqId(), socArtifact, socZipPath);
            getEvent().sendEvent(EventId::EventDriveUpdaterProvider, std::move(msgPtr));
        }
        else {
            Log_Debug(m_paraRef.log) << "can't find soc firmware, ignore.";
        }
    }
    else {
        std::unique_ptr<UcmProcessSwPackageRes> resMsg = std::make_unique<UcmProcessSwPackageRes>(false);
        resMsg->setErrCode(resCode);
        getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::move(resMsg));
    }

    return changeSts(stsId);
}

PhaseId CampaignPhaseSwp::dupProcessSwPackageRes(Message& msg)
{
    STUB;

    const FuncStartUpdatingRes* const funcStartUpdatingRes = dynamic_cast<FuncStartUpdatingRes*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == funcStartUpdatingRes) {
        Log_Error(m_paraRef.log) << "funcStartUpdatingRes is null";
        return getPhaseId();
    }

    StsId stsId{StsId::kDone};

    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmInstall, 100);
    bool result = funcStartUpdatingRes->getResult();
    if (result) {
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstallSucceed);

        Log_Info(m_paraRef.log) << "kInstallSucceed";
        Log_Warn(m_paraRef.log) << "System Reset";
        getEvent().sendEvent(swupdate::com::kNewSeqId, EventId::EventPowerRequester, std::make_unique<PowerResetReq>());
    }
    else {
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstallFailed);
        Log_Error(m_paraRef.log) << "kInstallFailed";

        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kInstallFailed, (UInt8)swupdate::com::InstallPercent::kInstallDone, "drive update failed", funcStartUpdatingRes->getErrCode());
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
        stsId = StsId::kCancelling;
    }
    notifyProgress();

    return changeSts(stsId);
}

PhaseId CampaignPhaseSwp::updateFailed(Message& msg)
{
    std::ignore = msg;
    StsId stsId{StsId::kCancelling};
    Log_Error(m_paraRef.log) << "[Error] updateFailed";
    return changeSts(stsId);
}

Bool CampaignPhaseSwp::getSocArtifact(Artifact& artifact) const
{
    Bool hasSoc = m_swPkgMgr->getArtifact(ArtifactType::kMasterSoc, artifact);
    if (!hasSoc) {
        hasSoc = m_swPkgMgr->getArtifact(ArtifactType::kSlaveSoc, artifact);
    }
    return hasSoc;
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
