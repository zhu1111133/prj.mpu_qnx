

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/campaignphasebase.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasebase.hpp"
#include "logcontextcapturer.hpp"

#include "message_vda.hpp"
#include "message_vsm.hpp"
#include "message_vpm.hpp"
#include "aratypes.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::kNewSeqId;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgType;
using ARATypes::SafetyConditionsVectorType;

CampaignPhaseBase::CampaignPhaseBase(ComponentParameterRef& paraRef, PhaseId phaseId, Event& event, StepMgr& stepMgr, SubMgr& subMgr)
    : m_paraRef{paraRef}
    , m_stepMgr{stepMgr}
    , m_subMgr{subMgr}
    , m_event{event}
    , m_phaseId{phaseId}
{
}

PhaseId CampaignPhaseBase::Error(const Message& msg) const
{
    const auto msgType = msg.getMsgType();
    const auto seqId = msg.getSeqId();
    const auto srcId = msg.getSrcId();
    const auto msgId = msg.getMsgId();

    if (msgType == MsgType::kPrcReq) {
        m_event.sendEvent(seqId,
                          srcId,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msgId),
                                                    ErrorCode::OperationNotPermitted));
    }
    return PhaseId::kError;
}
PhaseId CampaignPhaseBase::getPhaseId() const
{
    return m_phaseId;
}

void CampaignPhaseBase::approvalRequiredReq(bool approvalRequired) const
{
    m_event.sendEvent(kNewSeqId, EventId::EventVdaProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VdaApprovalRequiredReq>(approvalRequired)));
}

void CampaignPhaseBase::safetyConditionsReq(SafetyConditionsVectorType&& safetyConditions) const
{
    SafetyConditionsVectorType safetyCondVsm = safetyConditions;
    SafetyConditionsVectorType safetyCondVpm = safetyConditions;
    m_event.sendEvent(kNewSeqId, EventId::EventVsmProvider, std::make_unique<VsmSafetyConditionsReq>(std::move(safetyCondVsm)));
    m_event.sendEvent(kNewSeqId, EventId::EventVdaProvider, std::make_unique<VdaSafetyConditionsReq>(std::move(safetyConditions)));
    m_event.sendEvent(kNewSeqId, EventId::EventUcmmProvider, std::make_unique<VpmSafetyConditionsReq>(std::move(safetyCondVpm)));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseBase::vpmGetUpgradeResult(Message& msg)
{
    m_event.sendEvent(msg.getSeqId(),
                      EventId::EventUcmRequesterMgr,
                      std::make_unique<UcmGetUpgradeResultReq>(m_subMgr.getSubList()));
    return m_phaseId;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseBase::pmGetUpgradeResult(Message& msg)
{
    if (!msg.isError()) {
        if ((msg.getMsgId() != MsgId::kPmGetUpgradeResult) || (msg.getMsgType() != MsgType::kPrcRes)) {
            Log_Warn(m_paraRef.log) << "not UcmGetUpgradeResultRes msg";
            return m_phaseId;
        }
        const UcmGetUpgradeResultRes* const rmsg = static_cast<UcmGetUpgradeResultRes*>(&msg);
        if (rmsg == nullptr) {
            Log_Warn(m_paraRef.log) << "not UcmGetUpgradeResultRes msg";
            return m_phaseId;
        }
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<VpmGetUpgradeResultRes>(std::move(rmsg->getResults())));
    }
    else {
        // XXX
    }
    return m_phaseId;
}

/* RULECHECKER_comment(1,1, check_member_function_missing_const, "inherited functions are not const", true_no_defect); */
PhaseId CampaignPhaseBase::vdaGetSwProcessProgress(Message& msg)
{
    m_event.sendEvent(msg.getSeqId(), EventId::EventVdaProvider, std::make_unique<VdaGetSwProcessProgressRes>(0xFF));
    return m_phaseId;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseBase::vpmGetCampaignHistory(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kVpmGetCampaignHistory) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VpmGetCampaignHistoryReq msg";
        return m_phaseId;
    }
    const VpmGetCampaignHistoryReq* const msgReq = static_cast<VpmGetCampaignHistoryReq*>(&msg);
    if (msgReq != nullptr) {
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmRequesterMgr,
                          std::make_unique<UcmGetHistoryReq>(m_subMgr.getSubList(), msgReq->getTimestampGE(), msgReq->getTimestampLT()));
    }
    return m_phaseId;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseBase::pmGetCampaignHistory(Message& msg)
{
    STUB;
    if (!msg.isError()) {
        if ((msg.getMsgId() != MsgId::kPmGetHistory) || (msg.getMsgType() != MsgType::kPrcRes)) {
            Log_Warn(m_paraRef.log) << "not UcmGetHistoryRes msg";
            return m_phaseId;
        }
        const UcmGetHistoryRes* const rmsg = static_cast<UcmGetHistoryRes*>(&msg);
        if (rmsg == nullptr) {
            Log_Warn(m_paraRef.log) << "not UcmGetHistoryRes msg";
            return m_phaseId;
        }
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<VpmGetCampaignHistoryRes>(std::move(rmsg->getHistory())));
    }
    else {
        // XXX
    }
    return m_phaseId;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
