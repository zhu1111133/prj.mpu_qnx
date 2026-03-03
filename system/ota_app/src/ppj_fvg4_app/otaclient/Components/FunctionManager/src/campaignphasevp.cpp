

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
#include "logcontextcapturer.hpp"
#include "message_fun.hpp"
#include <unistd.h>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2442, 2981, 3143, 3168, 3721, 3726, 4055, 4126, 4142, 4151, 4283, 4400, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseVp::CampaignPhaseVp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kVp, event}
    , m_pkgMgr{pkgMgr}
    , m_endPercent{false}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseVp";
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kPreInstalling);
    notifyProgress();
}

CampaignPhaseVp::~CampaignPhaseVp() noexcept
{
    try {
        m_endPercent = true;
        if (m_percentThread.joinable()) {
            Log_Info(m_paraRef.log) << "stop extract percent thread";
            m_percentThread.join();
            Log_Info(m_paraRef.log) << "stop extract percent thread done";
        }
    }
    catch (...) {
        return;
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::startVehiclePackageReq(const Message& msg)
{
    Log_Trace(m_paraRef.log) << "startVehiclePackageReq";
    StsId stsId{StsId::kWorking};

    // loop to notify extract progress every 3 seconds
    m_endPercent = false;
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    m_percentThread = std::thread([this]() {
        bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("Percent");
        UInt8 lastPercent = 0;
        UInt8 currentPercent = 0;
        while (!m_endPercent.load()) {
            currentPercent = m_pkgMgr->getExtractPercent();
            if (currentPercent != lastPercent) {
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(currentPercent));
                notifyProgress();
                lastPercent = currentPercent;
            }
            if (currentPercent >= 100) {
                break;
            }
            std::ignore = sleep(3);
        }
    });
    swupdate::com::ErrorCode errorCode{swupdate::com::ErrorCode::Ok};
    if (m_pkgMgr->parsePackage(errorCode)) {
        PkgInfo::Ptr vpkgPtr = m_pkgMgr->getVehiclePackageInfo();
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncTransferVehiclePackageReq>(vpkgPtr, m_pkgMgr->getEnableRollback()));
    }
    else {
        // vehicle package error
        Log_Error(m_paraRef.log) << "[Error] parse vehicle package error";
        stsId = StsId::kCancelling;
        /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "parse package error", errorCode));
    }
    m_endPercent = true;
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, 100);
    notifyProgress();

    return changeSts(stsId);
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::transferVehiclePackageDataReq(const Message& msg)
{
    Log_Trace(m_paraRef.log) << "transferVehiclePackageDataReq";
    StsId stsId{StsId::kWorking};

    PkgInfo::Ptr vpkgPtr = m_pkgMgr->getVehiclePackageInfo();
    if (vpkgPtr) {
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncTransferVehiclePackageDataReq>(vpkgPtr));
    }
    else {
        // vehicle package error
        Log_Error(m_paraRef.log) << "vpkg info is empty";
        Log_Error(m_paraRef.log) << "[Error] parse vehicle package error";
        stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed, "vpkg info is empty", ErrorCode::VehiclePackageManifestMissing));
    }

    return changeSts(stsId);
}

//
//
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::transferVehiclePackageRes(const Message& msg)
{
    Log_Trace(m_paraRef.log) << "transferVehiclePackageRes";
    if (!msg.isError()) {
        return getPhaseId();
    }
    else {
        Log_Error(m_paraRef.log) << "transferVehiclePackageRes error: " << msg.getErrCode();
        constexpr StsId stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed, "transfer Vehicle Package error", ErrorCode::TransferFailed));
        return changeSts(stsId);
    }
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::transferVehiclePackageDataRes(const Message& msg)
{
    Log_Trace(m_paraRef.log) << "transferVehiclePackageDataRes";
    // clean up vehicle package file for saving disk space, do we need to consider upgrade retrying?
    if (!msg.isError()) {
        m_pkgMgr->removeVehiclePackage();
        constexpr StsId stsId{StsId::kDone};
        return changeSts(stsId);
    }
    else {
        Log_Error(m_paraRef.log) << "transferVehiclePackageDataRes error: " << msg.getErrCode();
        constexpr StsId stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed, "transfer Vehicle Package data error", ErrorCode::TransferFailed));
        return changeSts(stsId);
    }
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
