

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/campaignphaseactivating.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaseactivating.hpp"
#include "message_ucm.hpp"
#include "message_fun.hpp"
#include "otapersistence.hpp"
#include "ucmpath.hpp"
#include "fileUtility.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseActivating::CampaignPhaseActivating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kActivating, event)
    , m_pkgMgr{pkgMgr}
{
    notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kInstallDone), swupdate::com::UpgradeResultType::kInstallSucceed, swupdate::com::ErrorCode::Ok);
}
PhaseId CampaignPhaseActivating::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseActivating::proc : " << msgId << " sts:" << static_cast<Int32>(m_stsId);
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
PhaseId CampaignPhaseActivating::ucmGetUpgradeResult(const Message& msg) const
{
    std::ignore = msg;
    return getPhaseId();
}

PhaseId CampaignPhaseActivating::ucmActivate(const Message& msg)
{
    STUB;
    std::ignore = msg;

    // do nothing for activating
    //std::ignore = cleanDir();
    // m_event.sendEvent(msg.getSeqId(), EventId::EventDriveUpdaterProvider, std::make_unique<FuncStartActivatingReq>());

    constexpr StsId stsId{StsId::kDone};

    auto msgPtr = std::make_unique<UcmActivateRes>(true);
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::move(msgPtr));
    notifyProgress(static_cast<UInt8>(swupdate::com::InstallPercent::kAllDone), swupdate::com::UpgradeResultType::kActivateSucceed, swupdate::com::ErrorCode::Ok);
    return changeSts(stsId);
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
