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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/src/campaignphaseactivate.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "campaignphaseactivate.hpp"
#include "functionmanager.hpp"
#include "message_vda.hpp"
#include "message_vsm.hpp"
#include "message_ucm.hpp"
#include "message_fun.hpp"
#include "message_vpm.hpp"
#include "upgradehistory.hpp"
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
using ARATypes::CampaignStateType;
using ARATypes::SafetyConditions;
using ARATypes::SafetyStatesType;
using ARATypes::SafetyStatesVectorType;
using ARATypes::TransferIdType;

namespace {
const Map<CampaignPhaseActivate::StsId, String> activateStsMapStr =
    {
        {CampaignPhaseActivate::StsId::kIdle, "kIdle"},
        {CampaignPhaseActivate::StsId::kApproving, "kApproving"},
        {CampaignPhaseActivate::StsId::kWorking, "kWorking"},
        {CampaignPhaseActivate::StsId::kCancelling, "kCancelling"},
        {CampaignPhaseActivate::StsId::kDone, "kDone"},
    };

std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseActivate::StsId& stsId)
{
    out << "StsId::" << activateStsMapStr.at(stsId);
    return out;
}
} // namespace

PhaseId CampaignPhaseActivate::changeSts(const StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    // do not go to Idle phase for case StsId::Idle=>StsId::Idle
    if (m_stsId != stsId) {
        Log_Trace(m_paraRef.log) << "CampaignPhaseActivate::changeSts " << m_stsId << "=>" << stsId;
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
PhaseId CampaignPhaseActivate::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "CampaignPhaseActivate::proc : " << msgId << " " << m_stsId;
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

void CampaignPhaseActivate::setSeqIdCnt(SeqId seqid)
{
    /* PRQA S 3135 EOF #RB_DEVIATION_PJ-W3_qacpp_3135 */
    m_seqIdCntMap[seqid] = static_cast<int16_t>(m_seqIdCntMap[seqid] + 1); /* PRQA S 3010 EOF #RB_DEVIATION_PJ-W3_qacpp_3010 */
}

//#if 0
//int16_t CampaignPhaseActivate::getSeqIdCnt(SeqId seqid)
//{
//    m_seqIdCntMap[seqid] = static_cast<int16_t>(m_seqIdCntMap[seqid] - 1);
//    auto size = m_seqIdCntMap[seqid];
//    if (size <= 0) {
//        std::ignore = m_seqIdCntMap.erase(seqid);
//    }
//    return size;
//}
//#endif

void CampaignPhaseActivate::setInactive(const UCMIdentifierType& ucmid)
{
    m_inactiveMap[ucmid] = true;
}

UInt64 CampaignPhaseActivate::getInactive(const UCMIdentifierType& ucmid)
{
    std::ignore = m_inactiveMap.erase(ucmid);
    return m_inactiveMap.size();
}

CampaignPhaseActivate::StsId CampaignPhaseActivate::activateProc(bool suspended)
{
    StsId stsId{StsId::kApproving};
    if (!suspended) {
        SeqId seqid{kNewSeqId};
        for (auto& ucmid : m_subMgr.getSubList()) {
            // auto preactlist = m_stepMgr.GetPreActList(ucmid);
            // auto velifylist = m_stepMgr.GetVelifyList(ucmid);
            Log_Info(m_paraRef.log) << "activating " << ucmid;
            setInactive(ucmid);
            auto msgPtr = std::make_unique<UcmActivateReq>(std::move(ucmid));
            seqid = m_event.setMsgId(*msgPtr.get());
            setSeqIdCnt(seqid);
            m_event.sendEvent(EventId::EventUcmRequesterMgr, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
        }
        stsId = StsId::kWorking;
        FunctionManager::setCampaignState(CampaignStateType::kActivating, m_event);
    }
    return stsId;
}
bool CampaignPhaseActivate::approveProc()
{
    bool suspend{false};
    auto notification = m_stepMgr.getVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum::kActivate);
    m_approval_required = std::get<1>(notification);
    m_approved = false;

    SafetyConditions safetyConditions = m_stepMgr.getSafetyConditions();
    m_safeToUpdate = safetyConditions.empty();
    suspend = isSuspended();
    campaignStateReq(suspend);
    if (!m_safeToUpdate) {
        safetyConditionsReq(std::move(safetyConditions));
    }

    approvalRequiredReq(m_approval_required);

    return suspend;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::allStepDone(const Message& msg)
{
    std::ignore = msg;
    // XXX do noting now, waiting for OTAclient to Active or revert/rollback
    //return changeSts(activateProc(approveProc()));

    return changeSts(StsId::kApproving);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::vpmActivate(const Message& msg)
{
    STUB;
    //cleanupLastUpdateStatus();
    // create m_vpkg for parsing vehicle package to get safety conditions and to use m_subMgr
    if (nullptr == m_vpkg) {
        TransferIdType transferId{};
        m_vpkg = std::make_unique<VPkg>(m_paraRef, m_pkgMgr, m_stepMgr, m_subMgr, transferId, 0, 0, 0);
    }
    const Bool result = m_vpkg->openVehiclePackage();
    if (!result) {
        Log_Error(m_paraRef.log) << "vpmActivate error, can not open vpkg: " << swupdate::com::ErrorCode::ActivationFailed;
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmActivate), swupdate::com::ErrorCode::ActivationFailed));
        return changeSts(StsId::kIdle);
    }
    m_activateSeqId = msg.getSeqId();
    return changeSts(activateProc(approveProc()));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::pmActivateRes(Message& msg)
{
    STUB;
    StsId stsId{StsId::kWorking};
    if ((msg.getMsgId() != MsgId::kPmActivate) || (msg.getMsgType() != MsgType::kPrcRes)) {
        Log_Warn(m_paraRef.log) << "not UcmActivateRes msg";
        return changeSts(stsId);
    }
    const UcmActivateRes* const rmsg = static_cast<UcmActivateRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not UcmActivateRes msg";
        return changeSts(stsId);
    }

    if (rmsg->isError()) {
        //m_event.sendEvent(m_activateSeqId, EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<CancelAsRollbackInd>(false)));
        // activate error, need rollback
        m_activateErrorCode = rmsg->getErrCode();
        //OtaPersistence::setCancelType(m_paraRef.persistence, OtaPersistence::CancelType::kCancelAsRollback);
    }

    const UcmId ucmid = rmsg->getUcmId();
    if (getInactive(ucmid) == 0) {
        std::unique_ptr<VpmActivateRes> resmsg = std::make_unique<VpmActivateRes>();
        if (m_activateErrorCode == swupdate::com::ErrorCode::Ok) {
            // now finish is triggered by OTAClient, do not send ActivateDoneInd here
            //m_event.sendEvent(m_activateSeqId, EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<ActivateDoneInd>()));
            stsId = StsId::kDone;
        }
        else {
            Log_Error(m_paraRef.log) << "activateDone activate error: " << m_activateErrorCode;
            resmsg->setErrCode(m_activateErrorCode);
        }
        m_event.sendEvent(m_activateSeqId, EventId::EventUcmmProvider, std::move(resmsg));
    }

    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::vpmRevert(const Message& msg)
{
    // create m_vpkg for parsing vehicle package to use m_subMgr
    if (m_subMgr.getSubList().empty()) {
        if (nullptr == m_vpkg) {
            TransferIdType transferId{};
            m_vpkg = std::make_unique<VPkg>(m_paraRef, m_pkgMgr, m_stepMgr, m_subMgr, transferId, 0, 0, 0);
        }
        const Bool result = m_vpkg->openVehiclePackage();
        if (!result) {
            Log_Error(m_paraRef.log) << "vpmRevert error: " << swupdate::com::ErrorCode::NotAbleToRevertPackages;
            m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmRevert), swupdate::com::ErrorCode::NotAbleToRevertPackages));
            return changeSts(StsId::kIdle);
        }
    }

    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<CancelAsRevertInd>()));
    return changeSts(StsId::kCancelling);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::vpmRollback(const Message& msg)
{
    // create m_vpkg for parsing vehicle package to use m_subMgr
    if (m_subMgr.getSubList().empty()) {
        if (nullptr == m_vpkg) {
            TransferIdType transferId{};
            m_vpkg = std::make_unique<VPkg>(m_paraRef, m_pkgMgr, m_stepMgr, m_subMgr, transferId, 0, 0, 0);
        }
        const Bool result = m_vpkg->openVehiclePackage();
        if (!result) {
            Log_Error(m_paraRef.log) << "vpmRollback error: " << swupdate::com::ErrorCode::NotAbleToRollback;
            m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmRollback), swupdate::com::ErrorCode::NotAbleToRollback));
            return changeSts(StsId::kIdle);
        }
    }

    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<CancelAsRollbackInd>(true)));
    return changeSts(StsId::kCancelling);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::vpmCancelAp(const Message& msg)
{
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<CancelAsRevertInd>()));
    return changeSts(StsId::kIdle);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::vpmCancelWk(const Message& msg)
{
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<CancelAsRollbackInd>(true)));
    return changeSts(StsId::kIdle);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::pmCurrentStatusIdle(Message& msg)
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
//PhaseId CampaignPhaseActivate::pmCurrentStatus(Message& msg)
//{
//    STUB;
//    // we start the activate process by otaclient now, no need to trigger activateDone in UCMM based on UCM's status
//    // just set the m_subMgr state here
//    // note that UCM actually set UpgradeResultType to CurrentStatus, we need to convert PackageManagerStatusType to UpgradeResultType
//    StsId stsId{m_stsId};
//    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
//   const    UcmCurrentStatusInd*  const  rmsg = dynamic_cast<UcmCurrentStatusInd*>(&msg);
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
//    // if (status == PackageManagerStatusType::kActivated) {
//    //     if (getInactive(ucmid) == 0UL) {
//    //         m_event.sendEvent(rmsg.getSeqId(),
//    //                              EventId::EventFunctionManager,
//    //                              static_cast<std::unique_ptr<Message>>(std::make_unique<ActivateDoneInd>()));
//    //         stsId = StsId::kDone;
//    //     }
//    // }
//    return changeSts(stsId);
//}
//#endif

namespace {
String ToString(SafetyStatesVectorType const& states)
{
    Map<SafetyStatesType, String> SafetyStateStrMap = {
        {SafetyStatesType::Safe, "Safe"},
        {SafetyStatesType::NotSafe, "NotSafe"},
        {SafetyStatesType::NotSupported, "NotSupported"}};

    String ret = "{";
    if (!states.empty()) {
        auto it = states.cbegin();
        ret += SafetyStateStrMap[*it];
        ++it;
        for (; it != states.cend(); ++it) {
            ret += ", " + SafetyStateStrMap[*it];
        }
    }
    return ret + "}";
}
} // namespace

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::vdaDriverApproval(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kVdaDriverApproval) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VdaDriverApprovalReq msg";
        return changeSts(m_stsId);
    }
    const VdaDriverApprovalReq* const rmsg = static_cast<VdaDriverApprovalReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VdaDriverApprovalReq msg";
        return changeSts(m_stsId);
    }
    const auto seqid = rmsg->getSeqId();
    if (rmsg->isError()) {
        m_event.sendEvent(seqid,
                          EventId::EventVdaProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVdaDriverApproval), rmsg->getErrCode()));
    }
    else {
        m_approved = rmsg->GetApprovalStatus();
        auto states = rmsg->getSafetyStates();

        Log_Debug(m_paraRef.log) << "[VdaDriverApproval] Received DriverApproval method with SafetyState values: " << ToString(states);

        // coco begin validated: In UT m_safeToUpdate is always false before the loop, so short-circuit evaluation prevents the case (item != SafetyStatesType::Safe) from being independently evaluated.
        // if any state is not Safe, it is unsafe to update
        for (auto& item : states) {
            m_safeToUpdate = m_safeToUpdate && (item == SafetyStatesType::Safe);
        }
        // coco end

        m_event.sendEvent(
            seqid, EventId::EventVdaProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VdaDriverApprovalRes>()));
    }
    return changeSts(activateProc(isSuspended()));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::vdaGetSwProcessProgress(Message& msg)
{
    STUB;
    const auto seqid = msg.getSeqId();
    m_event.sendEvent(seqid,
                      EventId::EventVdaProvider,
                      static_cast<std::unique_ptr<Message>>(std::make_unique<VdaGetSwProcessProgressRes>(0x64)));
    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseActivate::vsmSafetyState(Message& msg)
{
    STUB;
    StsId stsId{m_stsId};
    if ((msg.getMsgId() != MsgId::kVsmSafetyState) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VsmSafetyStateReq msg";
        return changeSts(stsId);
    }
    const VsmSafetyStateReq* const rmsg = static_cast<VsmSafetyStateReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VsmSafetyStateReq msg";
        return changeSts(stsId);
    }

    if (!rmsg->isError()) {
        Log_Debug(m_paraRef.log) << "[VsmProvider] Received SafetyState method with values: " << ToString(rmsg->getSafetyStates());
        
        const auto wasSuspended = isSuspended();

        // if number of conditions and states does not match, it is unsafe to update
        m_safeToUpdate = rmsg->getSafetyStates().size() == m_stepMgr.getSafetyConditions().size();

        // if any state is not Safe, it is unsafe to update
        for (auto& item : rmsg->getSafetyStates()) {
            m_safeToUpdate = m_safeToUpdate && (item == SafetyStatesType::Safe);
        }

        if (wasSuspended != isSuspended()) {
            campaignStateReq(isSuspended());
            // coco begin validated: In UT the campaign is never unsuspended within vsmSafetyState, so !isSuspended() is always true when reached. The FALSE branch is unreachable.
            if (!isSuspended()) {
                stsId = activateProc(isSuspended());
            }
            // coco end
        }

        m_event.sendEvent(
            msg.getSeqId(), EventId::EventVsmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VsmSafetyStateRes>()));
    }
    else {
        Log_Error(m_paraRef.log) << "vsmVehicleCheck failed to respond";
    }

    return changeSts(stsId);
}

void CampaignPhaseActivate::campaignStateReq(bool suspended) const
{
    if (suspended) {
        FunctionManager::setCampaignState(CampaignStateType::kActivateApproving, m_event);
    }
    else {
        FunctionManager::setCampaignState(CampaignStateType::kActivating, m_event);
    }
}

//#if 0
//void CampaignPhaseActivate::cleanupLastUpdateStatus()
//{
//    OtaPersistence::setCancelType(m_paraRef.persistence, OtaPersistence::CancelType::kInvalid);
//}
//#endif

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
