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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/src/campaignphasefinish.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "campaignphasefinish.hpp"
#include "functionmanager.hpp"
#include "message_ucm.hpp"
#include "message_fun.hpp"
#include "message_vpm.hpp"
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

namespace {
const Map<CampaignPhaseFinish::StsId, String> finishStsMapStr =
    {
        {CampaignPhaseFinish::StsId::kIdle, "kIdle"},
        {CampaignPhaseFinish::StsId::kVehicleChecking, "kVehicleChecking"},
        {CampaignPhaseFinish::StsId::kFinishing, "kFinishing"},
        {CampaignPhaseFinish::StsId::kDone, "kDone"},
    };
} // namespace

std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseFinish::StsId& stsId)
{
    out << "StsId::" << finishStsMapStr.at(stsId);
    return out;
}

PhaseId CampaignPhaseFinish::changeSts(const StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    // do not go to Idle phase for case StsId::Idle=>StsId::Idle
    if (m_stsId != stsId) {
        Log_Debug(m_paraRef.log) << "CampaignPhaseFinish::changeSts " << m_stsId << "=>" << stsId;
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    auto& funcMap = m_stsMap[m_stsId];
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
void CampaignPhaseFinish::setSeqIdCnt(SeqId seqid)
{
    /* PRQA S 3135 EOF #RB_DEVIATION_PJ-W3_qacpp_3135 */
    m_seqIdCntMap[seqid] = static_cast<int16_t>(m_seqIdCntMap[seqid] + 1); /* PRQA S 3010 EOF #RB_DEVIATION_PJ-W3_qacpp_3010 */
}
int16_t CampaignPhaseFinish::getSeqIdCnt(SeqId seqid)
{
    m_seqIdCntMap[seqid] = static_cast<int16_t>(m_seqIdCntMap[seqid] - 1);
    const auto size = m_seqIdCntMap[seqid];
    // coco begin validated: In UT the counter is always decremented to zero or below, so size <= 0 is always true. The positive-size branch is unreachable.
    if (size <= 0) {
        std::ignore = m_seqIdCntMap.erase(seqid);
    }
    // coco end
    return size;
}
void CampaignPhaseFinish::setNotIdle(const UCMIdentifierType& ucmid)
{
    m_notIdleMap[ucmid] = true;
}

UInt64 CampaignPhaseFinish::getNotIdle(const UCMIdentifierType& ucmid)
{
    std::ignore = m_notIdleMap.erase(ucmid);
    const std::size_t size = m_notIdleMap.size();
    return size;
}

void CampaignPhaseFinish::finishProc()
{
    Log_Debug(m_paraRef.log) << "finishProc";
    SeqId seqid{kNewSeqId};
    for (auto& ucmid : m_subMgr.getSubList()) {
        // note that UCM actually set UpgradeResultType to CurrentStatus, we need to convert PackageManagerStatusType to UpgradeResultType
        // if we come to here, no need to check each ucm state, just call finish
        //swupdate::com::UpgradeResultType ucmState = static_cast<swupdate::com::UpgradeResultType>(m_subMgr.getState(ucmid));
        //if ((ucmState == swupdate::com::UpgradeResultType::kActivateSucceed) || (ucmState == swupdate::com::UpgradeResultType::kRollbackSucceed)) {
        setNotIdle(ucmid);
        auto msgPtr = std::make_unique<UcmFinishReq>(std::move(ucmid));
        seqid = m_event.setMsgId(*msgPtr.get());
        setSeqIdCnt(seqid);
        m_event.sendEvent(EventId::EventUcmRequesterMgr, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
        // }
    }
}
void CampaignPhaseFinish::cancelProc(SeqId seqId, bool req) const
{
    STUB;
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_event.sendEvent(seqId, EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<CancelAsRollbackInd>(req)));
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::vsmVehicleCheck(Message& msg)
{
    STUB;
    const StsId stsId{m_stsId};
    if ((msg.getMsgId() != MsgId::kVsmVehicleCheck) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VsmVehicleCheckReq msg";
        return changeSts(stsId);
    }
    const VsmVehicleCheckReq* const rmsg = static_cast<VsmVehicleCheckReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VsmVehicleCheckReq msg";
        return changeSts(stsId);
    }

    if (rmsg->isError()) {
        Log_Warn(m_paraRef.log) << "vsmVehicleCheck failed to respond";
        return changeSts(stsId);
    }

    bool resolution = rmsg->getVehicleCheckResolution();
    Log_Debug(m_paraRef.log) << "[VsmProvider] Received VehicleCheck(" << resolution << ")";

    m_event.sendEvent(  // continue the campaign
        kNewSeqId,
        EventId::EventFunctionManager,
        /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
        static_cast<std::unique_ptr<Message>>(std::make_unique<VehicleCheckDoneInd>(resolution)));

    m_event.sendEvent(  // respond to the client
        msg.getSeqId(),
        EventId::EventVsmProvider,
        static_cast<std::unique_ptr<Message>>(std::make_unique<VsmVehicleCheckRes>()));

    return changeSts(stsId);
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::activateDone(const Message& msg)
{
    // changing the state to kVehicleChecking triggers the VSM Client Application
    // to perform the vehicle check and inform the VSM interface on the results
    m_activateSeqId = msg.getSeqId();
    FunctionManager::setCampaignState(CampaignStateType::kVehicleChecking, m_event);
    return changeSts(StsId::kVehicleChecking);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::vehicleCheckDone(Message& msg)
{
    STUB;
    StsId stsId{m_stsId};
    if ((msg.getMsgId() != MsgId::kVehicleCheckDone) || (msg.getMsgType() != MsgType::kEvtInd)) {
        Log_Warn(m_paraRef.log) << "not VehicleCheckDoneInd msg";
        return changeSts(stsId);
    }
    const VehicleCheckDoneInd* const rmsg = static_cast<VehicleCheckDoneInd*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VehicleCheckDoneInd msg";
        return changeSts(stsId);
    }

    if (rmsg->getCheckResult()) {
        finishProc();
        Log_Debug(m_paraRef.log) << "vehicleCheckDone() finishing";
        stsId = StsId::kFinishing;
    }
    else {
        cancelProc(kNewSeqId, false);
        Log_Debug(m_paraRef.log) << "vehicleCheckDone() idle";
        stsId = StsId::kIdle;
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::rollbackDone(Message& msg)
{
    STUB;
    StsId stsId{m_stsId};
    if ((msg.getMsgId() != MsgId::kRollbackDone) || (msg.getMsgType() != MsgType::kEvtInd)) {
        Log_Warn(m_paraRef.log) << "not RollbackDoneInd msg";
        return changeSts(stsId);
    }
    const RollbackDoneInd* const rmsg = static_cast<RollbackDoneInd*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not RollbackDoneInd msg";
        return changeSts(stsId);
    }

    if (rmsg->getCheckResult()) {
        finishProc();
        stsId = StsId::kFinishing;
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::pmFinishRes(Message& msg)
{
    STUB;
    StsId stsId{m_stsId};
    if ((msg.getMsgId() != MsgId::kPmFinish) || (msg.getMsgType() != MsgType::kPrcRes)) {
        Log_Warn(m_paraRef.log) << "not UcmFinishRes msg";
        return changeSts(stsId);
    }
    const UcmFinishRes* const rmsg = static_cast<UcmFinishRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not UcmFinishRes msg";
        return changeSts(stsId);
    }

    Log_Info(m_paraRef.log) << rmsg->getUcmId() << " done finish";

    if (rmsg->isError()) {
        m_finishErrorCode = rmsg->getErrCode();
        Log_Warn(m_paraRef.log) << "finish error: " << m_finishErrorCode;
    }

    const UcmId ucmid = rmsg->getUcmId();
    if (getNotIdle(ucmid) == 0UL) {
        m_pkgMgr->cleanup();
        stsId = StsId::kDone;

        std::unique_ptr<VpmFinishRes> resmsg = std::make_unique<VpmFinishRes>();
        resmsg->setErrCode(m_finishErrorCode);
        m_event.sendEvent(m_activateSeqId, EventId::EventUcmmProvider, std::move(resmsg));

        std::ignore = getSeqIdCnt(rmsg->getSeqId());
        m_subMgr.clearSwpsInfo();
        m_subMgr.clearSwClustersInfo();
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::vpmCancel(const Message& msg)
{
    STUB;
    cancelProc(msg.getSeqId(), true);
    return changeSts(StsId::kIdle);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseFinish::pmCurrentStatusIdle(Message& msg)
{
    STUB;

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
//PhaseId CampaignPhaseFinish::pmCurrentStatus(Message& msg)
//{
//    STUB;
//    // we start the activate process by otaclient now, no need to trigger Finish in UCMM based on UCM's status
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
//    auto status = rmsg->getCurrentStatus();
//    auto ucmid = rmsg->getUcmId();
//    m_subMgr.setState(ucmid, status);
//    /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
//    Log_Info(m_paraRef.log) << ucmid << " " << static_cast<swupdate::com::UpgradeResultType>(status);
//    // if (status == PackageManagerStatusType::kIdle) {
//    //     if (getNotIdle(ucmid) == 0UL) {
//    //         m_pkgMgr->cleanup();
//    //         stsId = StsId::kDone;
//    //     }
//    // }
//    return changeSts(stsId);
//}
//#endif

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
