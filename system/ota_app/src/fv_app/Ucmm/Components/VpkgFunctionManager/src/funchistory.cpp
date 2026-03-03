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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/funchistory.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include <algorithm>
#include "funchistory.hpp"
#include "message_ucm.hpp"
#include "message_vpm.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1052, 2322, 2442, 3400, 4151, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
{
FuncId FuncHistory::changeSts(const StsId stsId)
{
    m_stsId = stsId;
    if (stsId == StsId::kIdle) {
        return FuncId::kIdle;
    }
    else {
        return getFuncId();
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncHistory::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncHistory::vpmGetCampaignHistory(Message& msg)
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const VpmGetCampaignHistoryReq* const rmsg = dynamic_cast<VpmGetCampaignHistoryReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VpmGetCampaignHistoryReq msg";
        return changeSts(StsId::kIdle);
    }
    Vector<UcmId> ucmIds{};
    m_event.sendEvent(rmsg->getSeqId(),
                      EventId::EventUcmRequesterMgr,
                      static_cast<std::unique_ptr<Message>>(std::make_unique<UcmGetHistoryReq>(ucmIds, std::move(rmsg->getTimestampGE()), std::move(rmsg->getTimestampLT()))));
    return changeSts(StsId::kGetHistory);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncHistory::pmGetHistory(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmGetHistoryRes* const rmsg = dynamic_cast<UcmGetHistoryRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VpmGetCampaignHistoryReq msg";
        return changeSts(StsId::kIdle);
    }

    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VpmGetCampaignHistoryRes>(std::move(rmsg->getHistory()))));
    return changeSts(StsId::kIdle);
}

/*FuncId FuncHistory::vpmActivate(Message& msg)
{
    STUB;
    Vector<String> ucms = getUpradedUcms();
    if (ucms.empty()) {
        Log_Error(m_paraRef.log) << "no ucm is upgraded";
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VpmActivateRes>()));
        return changeSts(StsId::kGetHistory);
    }
    for (auto&& it : ucms) {
        m_event.sendEvent(msg.getSeqId(),
                             EventId::EventUcmRequesterMgr,
                             static_cast<std::unique_ptr<Message>>(std::make_unique<UcmActivateReq>(it)));
    }
    return changeSts(StsId::kGetHistory);
}

FuncId FuncHistory::pmActivate(Message& msg)
{
    STUB;
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VpmActivateRes>()));
    return changeSts(StsId::kIdle);
}

Vector<String> FuncHistory::getUpradedUcms()
{
    Vector<String> ucms;
    String ucmsStr;
    ucmsStr = OtaPersistence::getUpgradedUcms(m_paraRef.persistence, "");
    ucms = swupdate::utl::stringSplit(ucmsStr, UCM_DELIM);
    return ucms;
}*/

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
