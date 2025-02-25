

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

/// @file         src/app/otaclient/Components/FunctionManager/campaignphasecheck.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasecheck.hpp"
#include "logcontextcapturer.hpp"
#include "event.hpp"
#include "message_fun.hpp"
#include "message_web.hpp"
#include "message_security.hpp"
#include "recoverypath.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::EventId;

CampaignPhaseCheck::CampaignPhaseCheck(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kCheck, event)
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseCheck";
}

PhaseId CampaignPhaseCheck::changeSts(const CampaignPhaseCheck::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseCheck::changeSts " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }
    return phaseid;
}

PhaseId CampaignPhaseCheck::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseCheck::proc : " << msgId << " " << m_stsId;
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseCheck::verifyCheckReq(Message& msg)
{
    StsId stsId{StsId::kChecking};

    notifyProgress();
    // Security Check
    if (!OtaPersistence::getVerifySignIndependentlyFlag(m_paraRef.persistence, false)) {
        Log_Info(m_paraRef.log) << "Start Security Check for Recovery..";
        getEvent().sendEvent(msg.getSeqId(), EventId::EventSecurityRequester, std::make_unique<SecurityCheckReq>(m_pkgMgr->getPackagePath(), m_pkgMgr->getSigVec(), SecurityUpdateType::kOTA));
    }
    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::verifyCheckRes(Message& msg)
{
    STUB;
    StsId stsId{StsId::kIdle};
    const SecurityCheckRes* const securityCheckRes = dynamic_cast<SecurityCheckRes*>(&msg);

    if (securityCheckRes) {
        if (securityCheckRes->result()) {
            // XXX update m_dataMgr vehicle status and compare the status with m_dataMgr condition
            Log_Info(m_paraRef.log) << "Start Decompress package";
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartVehiclePackageReq>());
            stsId = StsId::kDone;
        }
        else {
            Log_Error(m_paraRef.log) << "Security Check Failed for Recovery";
            stsId = StsId::kCancelling;
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kVerifyFailed, 0, "Security Check error", ErrorCode::AuthenticationFailed));
        }
    }
    else {
        stsId = StsId::kCancelling;
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kVerifyFailed, 0, "System change error", ErrorCode::CancelFailed));
    }

    return changeSts(stsId);
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
