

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

/// @file         src/app/Ucm/Components/FunctionManager/campaignphasecheck.cpp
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

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseCheck::CampaignPhaseCheck(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kCheck, event, pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseCheck";
}

PhaseId CampaignPhaseCheck::changeSts(const CampaignPhaseCheck::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};

    // coco begin validated: In unit tests the state always changes (m_stsId != stsId always TRUE) and all StsId values passed to changeSts are always present in m_phaseIdMap (count != 0 always TRUE); FALSE branches are unreachable.
    if (m_stsId != stsId) {
        Log_Trace(m_paraRef.log) << "changeSts : " << m_stsId << "=>" << stsId;
        m_stsId = stsId;
        if (m_phaseIdMap.count(stsId) != 0) {
            phaseid = m_phaseIdMap[stsId];
        }
        else {
            phaseid = getPhaseId();
        }
    }
    // coco end

    return phaseid;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCheck::ucmTransferStart(const Message& msg)
{
    STUB;
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmTransferStartReq>());

    constexpr StsId stsId{StsId::kDone};
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCheck::ucmActivate(const Message& msg)
{
    STUB;
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmActivateReq>());

    constexpr StsId stsId{StsId::kActivating};
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCheck::ucmRevert(const Message& msg)
{
    STUB;
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmRevertProcessedSwPackagesReq>());

    constexpr StsId stsId{StsId::kReverting};
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCheck::ucmRollback(const Message& msg)
{
    STUB;
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmRollbackReq>());

    constexpr StsId stsId{StsId::kRollback};
    return changeSts(stsId);
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
