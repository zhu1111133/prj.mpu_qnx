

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphasevp.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasevp.hpp"

#include <unistd.h>

#include "logcontextcapturer.hpp"
#include "message_fun.hpp"
#include "message_ucm.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::EventId;

CampaignPhaseVp::CampaignPhaseVp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kVp, event)
    , m_pkgMgr{pkgMgr}
    , m_endPercent{false}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseVp";
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kPreInstalling);
    notifyProgress();
}

CampaignPhaseVp::~CampaignPhaseVp()
{
    m_endPercent = true;
    if (m_percentThread.joinable()) {
        Log_Info(m_paraRef.log) << "stop extract percent thread";
        m_percentThread.join();
        Log_Info(m_paraRef.log) << "stop extract percent thread done";
    }
}
PhaseId CampaignPhaseVp::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "CampaignPhaseVp::proc : " << msgId << " " << m_stsId;
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}

PhaseId CampaignPhaseVp::changeSts(const CampaignPhaseVp::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseVp::changeSts " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }
    return phaseid;
}
PhaseId CampaignPhaseVp::startVehiclePackageReq(Message& msg)
{
    std::ignore = msg;
    Log_Trace(m_paraRef.log) << "startVehiclePackageReq";
    StsId stsId{StsId::kDone};

    // loop to notify extract progress every 10 seconds
    m_endPercent = false;
    m_percentThread = std::thread([this]() {
        bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("VehiclePackage");
        UInt8 lastPercent = 0;
        UInt8 currentPercent = 0;
        while (!m_endPercent) {
            currentPercent = m_pkgMgr->getExtractPercent();
            if (currentPercent != lastPercent) {
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, (Percent)currentPercent);
                notifyProgress();
                lastPercent = currentPercent;
            }
            if (currentPercent >= 100) break;
            sleep(10);
        }
    });

    if (m_pkgMgr->parsePackage()) {
        PkgInfo::Ptr vpkgPtr = m_pkgMgr->getVehiclePackageInfo();
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmProcessSwPackageReq>());
    }
    else {
        // vehicle package error
        Log_Error(m_paraRef.log) << "[Error] parse vehicle package error";
        stsId = StsId::kCancelling;
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kPreInstallFailed);
        m_paraRef.dataMgr->setDetailInfo("[Error] parse vehicle package error");
    }
    m_endPercent = true;
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, 100);
    notifyProgress();

    return changeSts(stsId);
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
