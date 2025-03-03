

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/campaignphaserollback.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaserollback.hpp"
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
CampaignPhaseRollBack::CampaignPhaseRollBack(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kRollback, event)
    , m_pkgMgr{pkgMgr}
{
}

PhaseId CampaignPhaseRollBack::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseRollBack::proc : " << msgId << " sts:" << static_cast<Int32>(m_stsId);
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}

PhaseId CampaignPhaseRollBack::changeSts(const CampaignPhaseRollBack::StsId stsId)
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

PhaseId CampaignPhaseRollBack::ucmGetUpgradeResult(const Message& msg) const
{
    std::ignore = msg;
    return getPhaseId();
}

PhaseId CampaignPhaseRollBack::ucmRollBack(const Message& msg)
{
    STUB;
    std::ignore = msg;

    notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kAllDone), swupdate::com::UpgradeResultType::kRollbackSucceed, swupdate::com::ErrorCode::Ok);

    constexpr StsId stsId{StsId::kDone};
    auto msgPtr = std::make_unique<UcmRollbackRes>(true);
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::move(msgPtr));
    return changeSts(stsId);
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
