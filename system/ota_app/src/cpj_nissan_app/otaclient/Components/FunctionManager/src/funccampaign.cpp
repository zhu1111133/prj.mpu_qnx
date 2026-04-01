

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funccampaign.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funccampaign.hpp"
#include "campaignphasecheck.hpp"
#include "campaignphasevp.hpp"
#include "campaignphaseswp.hpp"
#include "campaignphaseupdating.hpp"
#include "campaignphasecancel.hpp"
#include "campaignphaseactivate.hpp"
#include "campaignphaserevert.hpp"
#include "campaignphasefinish.hpp"
#include "message_da.hpp"
#include "message_fun.hpp"
#include "message_diag.hpp"
#include "eventinfo.hpp"
#include "typeconvert.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;

FuncId FuncCampaign::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        Log_Trace(m_paraRef.log) << "FuncCampaign::proc";
        return changePhase(m_phase->proc(msg));
    }
}
void FuncCampaign::Init()
{
    std::ignore = changePhase(PhaseId::kCheck);
}

FuncId FuncCampaign::changePhase(const PhaseId phaseId)
{
    const bool changed = (phaseId != PhaseId::kError && m_phaseId != phaseId);
    if (changed) {
        Log_Info(m_paraRef.log) << "FuncCampaign::changePhase " << m_phaseId << "=>" << phaseId;
        m_phase.reset();
        m_phase = buildPhase(phaseId);
        m_phaseId = phaseId;
    }
    if (phaseId == PhaseId::kIdle) {
        return FuncId::kIdle;
    }
    else {
        return getFuncId();
    }
}

CampaignPhaseBase::Ptr FuncCampaign::buildPhase(const PhaseId phaseId)
{
    switch (phaseId) {
    case PhaseId::kCheck: {
        return std::make_unique<CampaignPhaseCheck>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kVp: {
        return std::make_unique<CampaignPhaseVp>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kSwp: {
        return std::make_unique<CampaignPhaseSwp>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kUpdating: {
        return std::make_unique<CampaignPhaseUpdating>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kCancelling: {
        return std::make_unique<CampaignPhaseCancel>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kActivating: {
        return std::make_unique<CampaignPhaseActivate>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kReverting: {
        return std::make_unique<CampaignPhaseRevert>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kFinishing: {
        return std::make_unique<CampaignPhaseFinish>(m_paraRef, m_event, m_pkgMgr);
    }
    case PhaseId::kIdle:
    case PhaseId::kError:
    default: {
        return nullptr;
    }
    }
}

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
FuncId FuncCampaign::ucmmReset(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kIdle;
}

FuncId FuncCampaign::daNotifyResult(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DaNotifyResultReq* const rmsg = dynamic_cast<DaNotifyResultReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Error(m_paraRef.log) << "not DaNotifyResultReq message";
    }
    else {
        /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
        const UInt16 otaState = OtaPersistence::getOTAState(m_paraRef.persistence, 0);
        const UInt16 otaErrorCode = OtaPersistence::getOTAErrorCode(m_paraRef.persistence, 0);
        const DaGetResultInd::DaGetResultDef daResult = upgradeResultType2DaResult(static_cast<swupdate::com::UpgradeResultType>(otaState), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false));
        const DaGetResultInd::DaInstallErrorCode daInstallErrorCode = daResult2InstallErrorCode(daResult, static_cast<swupdate::com::ErrorCode>(otaErrorCode));
        if (rmsg->getResult() == daInstallErrorCode) {
            // this result has been notified to lite-app, clean notify flag
            Log_Info(m_paraRef.log) << "result " << static_cast<Int16>(rmsg->getResult()) << "(" << DaGetResultInd::str(rmsg->getResult()) << ") has been notified, clean notifyresult flag";
            OtaPersistence::setNeedNotifyResultFlag(m_paraRef.persistence, false);
            notifyProgress();
        }
        else {
            Log_Info(m_paraRef.log) << "notify state " << static_cast<Int16>(rmsg->getResult()) << " (" << DaGetResultInd::str(rmsg->getResult()) << "), current state " << static_cast<Int16>(daInstallErrorCode) << " (" << DaGetResultInd::str(daInstallErrorCode) << ") not equal, still need to notify to lite-app";
        }
    }

    m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<DaNotifyResultRes>());
    return getFuncId();
}

FuncId FuncCampaign::cancelAsRevert(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncCancelAsRevertReq* const reqMsg = dynamic_cast<FuncCancelAsRevertReq*>(&msg);
    if (reqMsg != nullptr) {
        // Ack DiagProvider immediately so it can respond to the tester
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagUpgradeStartRes>());
        Log_Info(m_paraRef.log) << "cancelAsRevert: ack DiagProvider, forwarding FuncCancelAsRevertReq to UcmmRequester";
        // Forward the actual cancel/revert request to UcmmRequester
        m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmRequester, std::make_unique<FuncCancelAsRevertReq>());
    } else {
        // Response from UcmmRequester (cancel/revert completed)
        const FuncCancelAsRevertRes* const resMsg = dynamic_cast<FuncCancelAsRevertRes*>(&msg);
        if (resMsg != nullptr) {
            Log_Info(m_paraRef.log) << "cancelAsRevert: revert completed, result: " << resMsg->getRevertResult();
        } else {
            Log_Error(m_paraRef.log) << "cancelAsRevert: unexpected message type";
        }
    }
    return getFuncId();
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
