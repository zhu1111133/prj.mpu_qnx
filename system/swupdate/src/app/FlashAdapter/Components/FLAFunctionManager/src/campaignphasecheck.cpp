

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/src/campaignphasecheck.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasecheck.hpp"
#include "logcontextcapturer.hpp"
#include "event.hpp"
#include "message_fun.hpp"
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
CampaignPhaseCheck::CampaignPhaseCheck(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kCheck, event)
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseCheck";
}

PhaseId CampaignPhaseCheck::changeSts(const CampaignPhaseCheck::StsId stsId)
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

PhaseId CampaignPhaseCheck::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseCheck::proc : " << msgId << " sts:" << static_cast<Int32>(m_stsId);
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}

PhaseId CampaignPhaseCheck::ucmTransferStart(const Message& msg)
{
    STUB;

    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferStartReq>());

    constexpr StsId stsId{StsId::kTransfer};
    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::ucmActivate(const Message& msg)
{
    STUB;
    // TODO: UcmPersistence::getUcmState if wait for activation, then go on, or return error

    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmActivateReq>());

    constexpr StsId stsId{StsId::kActivating};
    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::ucmFinish(const Message& msg)
{
    STUB;

    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmFinishReq>());

    constexpr StsId stsId{StsId::kFinishing};
    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::ucmRevert(const Message& msg)
{
    STUB;

    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmRevertProcessedSwPackagesReq>());

    constexpr StsId stsId{StsId::kReverting};
    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::ucmRollBack(const Message& msg)
{
    STUB;

    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmRollbackReq>());

    constexpr StsId stsId{StsId::kRollback};
    return changeSts(stsId);
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
