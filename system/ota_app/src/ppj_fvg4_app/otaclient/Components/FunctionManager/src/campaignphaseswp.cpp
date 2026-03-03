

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphaseswp.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaseswp.hpp"
#include "logcontextcapturer.hpp"
#include "message_fun.hpp"
#include "message_ucmm.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1055, 1074, 2322, 2442, 2981, 3143, 3400, 3721, 4055, 4142, 4151, 4283, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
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
CampaignPhaseSwp::CampaignPhaseSwp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kSwp, event}
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseSwp";
    //m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstalling);
    //notifyProgress();
}

CampaignPhaseSwp::~CampaignPhaseSwp() noexcept
{
#ifndef UNIT_TEST
    try {
#endif
        Log_Trace(m_paraRef.log) << "cleaning up upgrading files ...";
        m_pkgMgr->cleanup();
#ifndef UNIT_TEST
    }
    catch (...) {
        return;
    }
#endif
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::transferSoftwarePackageDataReq(Message& msg)
{
    Log_Trace(m_paraRef.log) << "transferSoftwarePackageDataReq";
    StsId stsId{StsId::kWorking};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmmSoftwarePackageTransferReq* const ucmmSoftwarePackageTransferReq = dynamic_cast<UcmmSoftwarePackageTransferReq*>(&msg);
    if (nullptr == ucmmSoftwarePackageTransferReq) {
        Log_Error(m_paraRef.log) << "not UcmmSoftwarePackageTransferReq message";
        stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed, "Transfer Software Package data error", ErrorCode::WrongMessageType));
        return changeSts(stsId);
    }

    String swName = ucmmSoftwarePackageTransferReq->getSoftwarePackageName();
    PkgInfo::Ptr pkgPtr = m_pkgMgr->getSoftwarePackageInfo(swName);
    if (pkgPtr) {
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncTransferSoftwarePackageDataReq>(pkgPtr, m_pkgMgr->getSwpkgTotalSize()));
    }
    else {
        // vehicle package error
        Log_Error(m_paraRef.log) << swName << "pkg info ptr is empty";
        stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed, "Software Package data error", ErrorCode::UnexpectedPackage));
    }

    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::transferSoftwarePackageDataRes(Message& msg)
{
    Log_Trace(m_paraRef.log) << "transferSoftwarePackageDataRes";
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const FuncTransferSoftwarePackageDataRes* const softwarePackageTransferRes = dynamic_cast<FuncTransferSoftwarePackageDataRes*>(&msg);
        if (nullptr == softwarePackageTransferRes) {
            Log_Error(m_paraRef.log) << "not FuncTransferSoftwarePackageDataRes message";
            constexpr StsId stsId = StsId::kCancelling;
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed, "Transfer Software Package data error", ErrorCode::WrongMessageType));
            return changeSts(stsId);
        }
        const PkgInfo::Ptr pkgPtr = softwarePackageTransferRes->getPkgInfoPtr();
        if (nullptr == pkgPtr) {
            Log_Error(m_paraRef.log) << "software pkg info ptr is empty";
            constexpr StsId stsId = StsId::kCancelling;
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed, "Software Package data error", ErrorCode::UnexpectedPackage));

            return changeSts(stsId);
        }
        // clean up software package file for saving disk space, do we need to consider upgrade retrying?
        m_pkgMgr->removeSoftwarePackage(pkgPtr->getPackageName());
        constexpr StsId stsId{StsId::kWorking};
        return changeSts(stsId);
    }
    else {
        Log_Error(m_paraRef.log) << "transferSoftwarePackageDataRes error: " << msg.getErrCode();
        constexpr StsId stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed, "Transfer Software Package data error", ErrorCode::TransferFailed));

        return changeSts(stsId);
    }
}

/* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::startUpdating(const Message& msg)
{
    std::ignore = msg;
    constexpr StsId stsId{StsId::kDone};
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartUpdatingReq>());
    return changeSts(stsId);
}

#if 0
PhaseId CampaignPhaseSwp::updateFailed(Message& msg)
{
    std::ignore = msg;
    constexpr StsId stsId{StsId::kCancelling};
    Log_Warn(m_paraRef.log) << "[Error] updateFailed";
    return changeSts(stsId);
}
#endif

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
