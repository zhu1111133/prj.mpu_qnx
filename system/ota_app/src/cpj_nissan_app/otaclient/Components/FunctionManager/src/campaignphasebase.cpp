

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

#include "campaignphasebase.hpp"
#include "logcontextcapturer.hpp"

#include "message_diag.hpp"
#include "message_da.hpp"
#include "message_fun.hpp"
#include "typeconvert.hpp"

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
    DiagFOTAStatus::DiagFOTAStatusDef diagFOTAStatusConverted = upgradeResultType2DiagFOTAStatus(m_paraRef.dataMgr->getUpgradeResult(), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false), OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false));
    Percent progress = m_paraRef.dataMgr->getProgress();
    DaGetResultInd::DaGetResultDef daResult = upgradeResultType2DaResult(m_paraRef.dataMgr->getUpgradeResult(), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false));
    String detailInfo = m_paraRef.dataMgr->getUpgradeDetailInfo();
    ErrorCode errorCode = m_paraRef.dataMgr->getUpgradeErrorCode();
    Bool notify = OtaPersistence::getNeedNotifyResultFlag(m_paraRef.persistence, false);

    std::stringstream ss;
    ss << "[diag:" << DiagGetResultInd::str(diagResult) << "]";
    ss << "[CampaignPhaseBase..diagFOTAStatusConverted:" << DiagFOTAStatus::str(diagFOTAStatusConverted) << "]";
    ss << " [da: " << DaGetResultInd::str(daResult) << "]";
    ss << " notify " << notify;
    ss << " " << static_cast<UInt32>(progress) << "% ";
    ss << " [" << detailInfo << "] ";
    ss << "code:" << static_cast<UInt32>(errorCode);
    Log_Trace(m_paraRef.log) << ss.str();

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_event.sendEvent(swupdate::com::kNewSeqId, EventId::EventDiagProvider, std::make_unique<DiagGetResultInd>(diagResult, progress));
    m_event.sendEvent(swupdate::com::kNewSeqId, EventId::EventDiagProvider, std::make_unique<DiagFOTAStatus>(diagFOTAStatusConverted));
    m_event.sendEvent(swupdate::com::kNewSeqId, EventId::EventDaProvider, std::make_unique<DaGetResultInd>(daResult, detailInfo, errorCode, m_paraRef.dataMgr->getUpgradeResult(), progress, notify));
}

PhaseId CampaignPhaseBase::getCampaignHistoryRes(Message& msg) const
{
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const FuncGetCampaignHistoryRes* const resMsg = dynamic_cast<FuncGetCampaignHistoryRes*>(&msg);
        if (nullptr == resMsg) {
            Log_Error(m_paraRef.log) << "not FuncGetCampaignHistoryRes message";
            return getPhaseId();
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
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
