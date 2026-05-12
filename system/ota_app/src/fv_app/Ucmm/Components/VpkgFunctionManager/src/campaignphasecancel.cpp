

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/campaignphasecancel.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasecancel.hpp"
#include "message_ucm.hpp"
#include "message_fun.hpp"
#include "message_vpm.hpp"
#include "functionmanager.hpp"
#include "upgradehistory.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using ARATypes::CampaignStateType;
using ARATypes::PackageManagerStatusType;

namespace {
const Map<CampaignPhaseCancel::StsId, String> cancelStsMapStr =
    {
        {CampaignPhaseCancel::StsId::kIdle, "kIdle"},
        {CampaignPhaseCancel::StsId::kRevert, "kRevert"},
        {CampaignPhaseCancel::StsId::kRollback, "kRollback"},
        {CampaignPhaseCancel::StsId::kDone, "kDone"},
    };

std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseCancel::StsId& stsId)
{
    out << "StsId::" << cancelStsMapStr.at(stsId);
    return out;
}
} // namespace

/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseCancel::CampaignPhaseCancel(ComponentParameterRef& paraRef, Event& event, StepMgr& steMgr, SubMgr& subMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kCancelling, event, steMgr, subMgr}
    , m_stsId{StsId::kIdle}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseCancel";
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCancel::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    //Log_Debug(m_paraRef.log) << "CampaignPhaseCancel::proc : " << msgId << " " << m_stsId;
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else if (m_commonMap.count(msgId) != 0UL) {
        return m_commonMap[msgId](msg);
    }
    else {
        return m_commonMap[MsgId::kError](msg);
    }
}
PhaseId CampaignPhaseCancel::changeSts(const CampaignPhaseCancel::StsId stsId)
{
    // coverity[unused_value] : Intentional re-initialization pattern.
    PhaseId phaseid{getPhaseId()};

    Log_Trace(m_paraRef.log) << "CampaignPhaseCancel::changeSts : " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }

    return phaseid;
}
void CampaignPhaseCancel::setNotIdle(const UCMIdentifierType& ucmid)
{
    m_notIdleMap[ucmid] = true;
}

UInt64 CampaignPhaseCancel::getNotIdle(const UCMIdentifierType& ucmid)
{
    std::ignore = m_notIdleMap.erase(ucmid);
    const std::size_t size = m_notIdleMap.size();
    return size;
}

PackageManagerStatusType CampaignPhaseCancel::revertProc(const UCMIdentifierType& ucmid) const
{
    // now OTAClient trigger the Cancel() sequence, UCMM no need to consider the PackageManagerStatusType

    // PackageManagerStatusType status{m_subMgr.getState(ucmid)};
    // switch (status) {
    // case PackageManagerStatusType::kBusy:
    // case PackageManagerStatusType::kReady: {
    //     UCMIdentifierType id = ucmid;
    //     m_event.sendEvent(kNewSeqId, EventId::EventUcmRequesterMgr, static_cast<std::unique_ptr<Message>>(std::make_unique<UcmRevertProcessedSwPackagesReq>(std::move(id))));
    //     break;
    // }
    // case PackageManagerStatusType::kIdle:
    // case PackageManagerStatusType::kActivating:
    // case PackageManagerStatusType::kActivated:
    // case PackageManagerStatusType::kRollingBack:
    // case PackageManagerStatusType::kRolledBack:
    // case PackageManagerStatusType::kCleaningUp:
    // case PackageManagerStatusType::kVerifying:
    // default:
    //     break;
    // }

    // return status;
    UCMIdentifierType id = ucmid;
    m_event.sendEvent(kNewSeqId, EventId::EventUcmRequesterMgr, static_cast<std::unique_ptr<Message>>(std::make_unique<UcmRevertProcessedSwPackagesReq>(std::move(id))));
    return PackageManagerStatusType::kReady;
}
PackageManagerStatusType CampaignPhaseCancel::rollbackProc(const UCMIdentifierType& ucmid) const
{
    // now OTAClient trigger the Cancel() sequence, UCMM no need to consider the PackageManagerStatusType

    // PackageManagerStatusType status{m_subMgr.getState(ucmid)};
    // switch (status) {
    // case PackageManagerStatusType::kReady: {
    //     UCMIdentifierType id = ucmid;
    //     m_event.sendEvent(kNewSeqId, EventId::EventUcmRequesterMgr, static_cast<std::unique_ptr<Message>>(std::make_unique<UcmRevertProcessedSwPackagesReq>(std::move(id))));
    //     break;
    // }
    // case PackageManagerStatusType::kVerifying:
    // case PackageManagerStatusType::kActivated: {
    //     UCMIdentifierType id = ucmid;
    //     m_event.sendEvent(kNewSeqId, EventId::EventUcmRequesterMgr, static_cast<std::unique_ptr<Message>>(std::make_unique<UcmRollbackReq>(std::move(id))));
    //     break;
    // }
    // case PackageManagerStatusType::kBusy:
    // case PackageManagerStatusType::kRolledBack:
    // case PackageManagerStatusType::kIdle:
    // case PackageManagerStatusType::kActivating:
    // case PackageManagerStatusType::kRollingBack:
    // case PackageManagerStatusType::kCleaningUp:
    // default:
    //     break;
    // }
    // return status;
    UCMIdentifierType id = ucmid;
    m_event.sendEvent(kNewSeqId, EventId::EventUcmRequesterMgr, static_cast<std::unique_ptr<Message>>(std::make_unique<UcmRollbackReq>(std::move(id))));
    return PackageManagerStatusType::kReady;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCancel::cancelAsRevert(const Message& msg)
{
    m_seqid = msg.getSeqId();
    for (auto& ucmid : m_subMgr.getSubList()) {
        Log_Info(m_paraRef.log) << "reverting " << ucmid;
        // coco begin validated: revertProc() always returns non-kIdle in UT because the stub never returns kIdle. The FALSE branch is unreachable.
        if (revertProc(ucmid) != PackageManagerStatusType::kIdle) {
            setNotIdle(ucmid);
        }
        // coco end
    }
    // if (cancelProc(UCMIdentifierType())) {
    //     return changeSts(StsId::kDone);
    // }
    // else {
    //     return changeSts(StsId::kRevert);
    // }
    return changeSts(StsId::kRevert);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCancel::cancelAsRollback(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kCancelAsRollback) || (msg.getMsgType() != MsgType::kEvtInd)) {
        Log_Warn(m_paraRef.log) << "not CancelAsRollbackInd msg";
        return changeSts(StsId::kRollback);
    }
    const CancelAsRollbackInd* const rmsg = static_cast<CancelAsRollbackInd*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not CancelAsRollbackInd msg";
        return changeSts(StsId::kRollback);
    }

    FunctionManager::setCampaignState(CampaignStateType::kRollingBack, m_event);
    m_seqid = (rmsg->GetCancelRequired()) ? msg.getSeqId() : kNewSeqId;
    for (auto& ucmid : m_subMgr.getSubList()) {
        Log_Info(m_paraRef.log) << "rollbacking " << ucmid;
        // coco begin validated: rollbackProc() always returns non-kIdle in UT because the stub never returns kIdle. The FALSE branch is unreachable.
        if (rollbackProc(ucmid) != PackageManagerStatusType::kIdle) {
            setNotIdle(ucmid);
        }
        // coco end
    }
    return changeSts(StsId::kRollback);
}

//#if 0
//bool CampaignPhaseCancel::cancelProc(const UCMIdentifierType& ucmid)
//{
//    bool done{false};
//    if (getNotIdle(ucmid) == 0UL) {
//        if (m_seqid != kNewSeqId) {
//            m_event.sendEvent(m_seqid, EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VpmCancelRes>()));
//        }
//        done = true;
//    }
//    m_subMgr.clearSwpsInfo();
//    m_subMgr.clearSwClustersInfo();
//    return done;
//}
//#endif

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCancel::pmRevertRes(Message& msg)
{
    StsId stsId{m_stsId};
    if ((msg.getMsgId() != MsgId::kPmRevertProcessedSwPackages) || (msg.getMsgType() != MsgType::kPrcRes)) {
        Log_Error(m_paraRef.log) << "not UcmRevertProcessedSwPackagesRes msg";
        return changeSts(stsId);
    }
    const UcmRevertProcessedSwPackagesRes* const rmsg = static_cast<UcmRevertProcessedSwPackagesRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Error(m_paraRef.log) << "not UcmRevertProcessedSwPackagesRes msg";
        return changeSts(stsId);
    }

    if (rmsg->isError()) {
        m_errorCode = rmsg->getErrCode();
    }

    const UcmId ucmid = rmsg->getUcmId();
    if (getNotIdle(ucmid) == 0) {
        std::unique_ptr<VpmRevertRes> resmsg = std::make_unique<VpmRevertRes>();
        resmsg->setErrCode(m_errorCode);
        m_event.sendEvent(m_seqid, EventId::EventUcmmProvider, std::move(resmsg));
        stsId = StsId::kDone;
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCancel::pmRollbackRes(Message& msg)
{
    StsId stsId{m_stsId};
    if ((msg.getMsgId() != MsgId::kPmRollback) || (msg.getMsgType() != MsgType::kPrcRes)) {
        Log_Error(m_paraRef.log) << "not UcmRollbackRes msg";
        return changeSts(stsId);
    }
    const UcmRollbackRes* const rmsg = static_cast<UcmRollbackRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Error(m_paraRef.log) << "not UcmRollbackRes msg";
        return changeSts(stsId);
    }
    if (rmsg->isError()) {
        m_errorCode = rmsg->getErrCode();
    }

    const UcmId ucmid = rmsg->getUcmId();
    if (getNotIdle(ucmid) == 0) {
        std::unique_ptr<VpmRollbackRes> resmsg = std::make_unique<VpmRollbackRes>();
        resmsg->setErrCode(m_errorCode);
        m_event.sendEvent(m_seqid, EventId::EventUcmmProvider, std::move(resmsg));
        stsId = StsId::kDone;
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCancel::pmFinishRes(const Message& msg)
{
    std::ignore = msg;
    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseCancel::pmCurrentStatusIdle(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kPmCurrentStatus) || (msg.getMsgType() != MsgType::kEvtInd)) {
        Log_Warn(m_paraRef.log) << "not UcmCurrentStatusInd msg";
        return changeSts(m_stsId);
    }
    const UcmCurrentStatusInd* const rmsg = static_cast<UcmCurrentStatusInd*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not UcmCurrentStatusInd msg";
        return changeSts(m_stsId);
    }

    m_subMgr.setState(rmsg->getUcmId(), rmsg->getCurrentStatus());
    return changeSts(m_stsId);
}

//#if 0
//PhaseId CampaignPhaseCancel::pmCurrentStatusRv(Message& msg)
//{
//    // we start the revert process by otaclient now, no need to trigger revertProc in UCMM based on UCM's status
//    // just set the m_subMgr state here
//    // note that UCM actually set UpgradeResultType to CurrentStatus, we need to convert PackageManagerStatusType to UpgradeResultType
//    StsId stsId{m_stsId};
//    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
//    const UcmCurrentStatusInd* const rmsg = dynamic_cast<UcmCurrentStatusInd*>(&msg);
//    if (rmsg == nullptr) {
//        Log_Warn(m_paraRef.log) << "not UcmCurrentStatusInd msg";
//        return changeSts(stsId);
//    }
//
//    m_subMgr.setState(rmsg->getUcmId(), rmsg->getCurrentStatus());
//    /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
//    Log_Info(m_paraRef.log) << "updateUcmResult() " << rmsg->getUcmId() << " " << static_cast<swupdate::com::UpgradeResultType>(rmsg->getCurrentStatus());
//    // auto status = rmsg.getCurrentStatus();
//    // auto& ucmid = rmsg.getUcmId();
//    // auto change = (m_subMgr.getState(ucmid) != status);
//    // if (change) {
//    //     m_subMgr.setState(ucmid, status);
//    //     UCMIdentifierType ucmid_temp = ucmid;
//    //     if (revertProc(ucmid_temp) == PackageManagerStatusType::kIdle) {
//    //         if (cancelProc(ucmid)) {
//    //             stsId = StsId::kDone;
//    //         }
//    //     }
//    //     else {
//    //         setNotIdle(ucmid);
//    //     }
//    // }
//    return changeSts(stsId);
//}
//
//PhaseId CampaignPhaseCancel::pmCurrentStatusRb(Message& msg)
//{
//    // we start the revert process by otaclient now, no need to trigger cancelProc in UCMM based on UCM's status
//    // just set the m_subMgr state here
//    // note that UCM actually set UpgradeResultType to CurrentStatus, we need to convert PackageManagerStatusType to UpgradeResultType
//    StsId stsId{m_stsId};
//    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
//    const   UcmCurrentStatusInd*  const  rmsg = dynamic_cast<UcmCurrentStatusInd*>(&msg);
//    if (rmsg == nullptr) {
//        Log_Warn(m_paraRef.log) << "not UcmCurrentStatusInd msg";
//        return changeSts(stsId);
//    }
//    m_subMgr.setState(rmsg->getUcmId(), rmsg->getCurrentStatus());
//    Log_Info(m_paraRef.log) << "updateRollbackResult() " << rmsg->getUcmId() << " " << static_cast<swupdate::com::UpgradeResultType>(rmsg->getCurrentStatus());
//    // auto status = rmsg.getCurrentStatus();
//    // auto& ucmid = rmsg.getUcmId();
//    // m_subMgr.setState(ucmid, status);
//    // if (status == PackageManagerStatusType::kRolledBack) {
//    //     if (cancelProc(ucmid)) {
//    //         m_event.sendEvent(  // continue the campaign
//    //             kNewSeqId,
//    //             EventId::EventFunctionManager,
//    //             static_cast<std::unique_ptr<Message>>(std::make_unique<RollbackDoneInd>(true)));
//    //         stsId = StsId::kIdle;
//    //     }
//    // }
//    return changeSts(stsId);
//}
//#endif

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
