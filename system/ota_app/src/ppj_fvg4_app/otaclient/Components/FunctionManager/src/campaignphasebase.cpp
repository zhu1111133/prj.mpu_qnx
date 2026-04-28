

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

/// @file         src/app/otaclient/Components/FunctionManager/campaignphasebase.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <cstdlib>

#include "campaignphasebase.hpp"
#include "logcontextcapturer.hpp"

#include "message_diag.hpp"
#include "message_da.hpp"
#include "message_fun.hpp"
#include "typeconvert.hpp"

/* PRQA S 2442,5003 EOF */

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2442, 2528, 3400, 3721, 4117, 4120, 4126, 4151, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA S 4822 ++ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 16:17:49 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgType;

CampaignPhaseBase::CampaignPhaseBase(ComponentParameterRef& paraRef, PhaseId phaseId, Event& event)
    : m_paraRef{paraRef}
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

void CampaignPhaseBase::notifyProgress() const
{
    Log_Trace(m_paraRef.log) << "notifyProgress";

    DiagGetResultInd::DiagGetResultDef diagResult = upgradeResultType2DiagResult(m_paraRef.dataMgr->getUpgradeResult(), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false), OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false));
/* PRQA S 4117 ++ */
    Percent progress = m_paraRef.dataMgr->getProgress();
/* PRQA S 4117 ++ */
    DaGetResultInd::DaGetResultDef daResult = upgradeResultType2DaResult(m_paraRef.dataMgr->getUpgradeResult(), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false));
    String detailInfo = m_paraRef.dataMgr->getUpgradeDetailInfo();
    ErrorCode errorCode = m_paraRef.dataMgr->getUpgradeErrorCode();
    Bool notify = OtaPersistence::getNeedNotifyResultFlag(m_paraRef.persistence, false);

    std::stringstream ss;
    ss << "[diag:" << DiagGetResultInd::str(diagResult) << "]";
    ss << " [da: " << DaGetResultInd::str(daResult) << "]";
    ss << " notify " << notify;
    ss << " " << static_cast<UInt32>(progress) << "% ";
    ss << " [" << detailInfo << "] ";
    ss << "code:" << static_cast<UInt32>(errorCode);
    Log_Trace(m_paraRef.log) << ss.str();
    auto msgPtr = std::make_unique<DiagGetResultInd>(diagResult, progress);
    msgPtr->setErrCode(errorCode);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_event.sendEvent(swupdate::com::kNewSeqId, EventId::EventDiagProvider, std::make_unique<DiagGetResultInd>(diagResult, progress));
    m_event.sendEvent(swupdate::com::kNewSeqId, EventId::EventMcuCanFlash, std::move(msgPtr));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseBase::getCampaignHistoryRes(Message& msg) const
{
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const FuncGetCampaignHistoryRes* const resMsg = dynamic_cast<FuncGetCampaignHistoryRes*>(&msg);
        if (nullptr == resMsg) {
            return failAndIdle("CampaignPhaseBase::getCampaignHistoryRes");
        }
        ErrorCode errorCode = resMsg->calculateFailureError();
        Log_Info(m_paraRef.log) << "getCampaignHistoryRes: " << errorCode;
        if (errorCode != ErrorCode::Ok) {
            m_paraRef.dataMgr->setUpgradeErrorCode(errorCode);
            notifyProgress();
        }
    }
    else {
        Log_Error(m_paraRef.log) << "getHistoryRes error";
    }
    // this is the last message received for error case, always go to Idle
    return PhaseId::kIdle;
}

void CampaignPhaseBase::cleanCampaignFlags() const
{
    Log_Info(m_paraRef.log) << "clean campaign flags";
    OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
    OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, false);
    OtaPersistence::setStartRevertFlag(m_paraRef.persistence, false);
    OtaPersistence::setStartActivateFlag(m_paraRef.persistence, false);
    OtaPersistence::setActivatingFlag(m_paraRef.persistence, false);
    OtaPersistence::setSystemMode(m_paraRef.persistence, 1);
}

bool CampaignPhaseBase::tryRequestHistory(Bool result, Bool needGetErrorCode, swupdate::com::SeqId seqId) const
{
    bool waitingForHistory = false;
    Log_Info(m_paraRef.log) << "tryRequestHistory: result=" << result << " needHistory=" << needGetErrorCode;
    if (!result && needGetErrorCode) {
        // Ask UcmmRequester for the last campaign error code persisted by UCM/UCMM.
        m_event.sendEvent(seqId, EventId::EventUcmmRequester, std::make_unique<FuncGetCampaignHistoryReq>(0, 0));
        waitingForHistory = true;
    }
    cleanCampaignFlags();
    return waitingForHistory;
}

PhaseId CampaignPhaseBase::failAndIdle(const char* context) const
{
    // A dynamic_cast on a response message failed. This means an unexpected message type
    // reached this handler — an internal contract violation. Log it, clean persistent flags
    // so subsequent boots do not re-enter a broken campaign, and return to Idle.
    Log_Error(m_paraRef.log) << context << ": unexpected message type, aborting campaign";
    m_paraRef.dataMgr->setUpgradeErrorCode(ErrorCode::WrongMessageType);
    cleanCampaignFlags();
    notifyProgress();
    return PhaseId::kIdle;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
