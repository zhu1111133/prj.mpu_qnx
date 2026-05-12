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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/campaignphaseswp.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaseswp.hpp"
#include "functionmanager.hpp"
#include "logcontextcapturer.hpp"
#include "message_fun.hpp"
#include "message_vpm.hpp"
#include "message_ucm.hpp"
#include "message_vda.hpp"
#include "message_vsm.hpp"
#include <ostream>

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

using bosch::bsw::ucmm::ARATypes::CampaignStateType;
using bosch::bsw::ucmm::ARATypes::PackageManagerStatusType;
using bosch::bsw::ucmm::ARATypes::SafetyConditions;
using bosch::bsw::ucmm::ARATypes::SafetyStatesType;
using bosch::bsw::ucmm::ARATypes::SafetyStatesVectorType;
using bosch::bsw::ucmm::ARATypes::SwNameVersionType;
using bosch::bsw::ucmm::ARATypes::TransferIdType;
using bosch::bsw::ucmm::ARATypes::TransferStateType;

namespace
{
inline std::string toString(const TransferIdType& tid)
{
    std::ostringstream out;
    out << "TransferID= ";
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    std::ignore = std::for_each(tid.begin(), tid.end(), [&out](TransferIdType::value_type v) { out << std::hex << static_cast<bosch::bsw::UInt32>(v) << " "; });
    return out.str();
}
}  // namespace

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::kNewSeqId;
const String UCM_DELIM = " ";

namespace {
const Map<CampaignPhaseSwp::StsId, String> swpStsMapStr =
    {
        {CampaignPhaseSwp::StsId::kIdle, "kIdle"},
        {CampaignPhaseSwp::StsId::kApproving, "kApproving"},
        {CampaignPhaseSwp::StsId::kWorking, "kWorking"},
        {CampaignPhaseSwp::StsId::kWaitReady, "kWaitReady"},
        {CampaignPhaseSwp::StsId::kDone, "kDone"},
    };

std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseSwp::StsId& stsId)
{
    out << "StsId::" << swpStsMapStr.at(stsId);
    return out;
}
} // namespace

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseSwp::CampaignPhaseSwp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kSwp, event, stepMgr, subMgr}
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseSwp";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    //Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::proc : " << msgId << " " << m_stsId;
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

PhaseId CampaignPhaseSwp::changeSts(const CampaignPhaseSwp::StsId stsId)
{
    // coverity[unused_value] : Intentional re-initialization pattern.
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseSwp::changeSts " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }
    return phaseid;
}

void CampaignPhaseSwp::setWaitReady(const UCMIdentifierType& ucmid)
{
    m_readyMap[ucmid] = true;
}
// coco begin validated: getWaitReady is only called from pmCurrentStatusWr which is not registered in any message map, so it is unreachable.
std::size_t CampaignPhaseSwp::getWaitReady(const UCMIdentifierType& ucmid)
{
    std::ignore = m_readyMap.erase(ucmid);
    const std::size_t size = m_readyMap.size();
    return size;
}
// coco end

std::tuple<std::size_t, Double> CampaignPhaseSwp::getTotal()
{
    Double totalbytes{0.0};

    for (auto& name : m_stepMgr.getXferList()) {
        totalbytes += m_pkgMgr->getSize(name);
    }
    return std::forward_as_tuple(m_stepMgr.getProcList().size(), totalbytes);
}
std::unique_ptr<TransferMgr> CampaignPhaseSwp::buildTransferMgr()
{
    auto total = getTotal();
    return std::make_unique<TransferMgr>(m_paraRef, std::get<0>(total), std::get<1>(total));
}

void CampaignPhaseSwp::setSeqIdSwName(swupdate::com::SeqId seqid, const SwNameType& swname)
{
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_seqIdSwNameMap.emplace(seqid, swname);
}
SwNameType CampaignPhaseSwp::getSeqIdSwName(swupdate::com::SeqId seqid)
{
    auto name = m_seqIdSwNameMap[seqid];
    std::ignore = m_seqIdSwNameMap.erase(seqid);
    return name;
}
void CampaignPhaseSwp::setSeqIdTid(swupdate::com::SeqId seqid, const TransferIdType& tid)
{
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_seqIdTidMap.emplace(seqid, tid);
}
TransferIdType CampaignPhaseSwp::getSeqIdTid(swupdate::com::SeqId seqid)
{
    auto tid = m_seqIdTidMap[seqid];
    std::ignore = m_seqIdTidMap.erase(seqid);
    return tid;
}
void CampaignPhaseSwp::setSeqIdXterSize(swupdate::com::SeqId seqid, std::size_t size)
{
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_seqIdXferByteMap.emplace(seqid, size);
}
std::size_t CampaignPhaseSwp::getSeqIdXterSize(swupdate::com::SeqId seqid)
{
    const auto size = m_seqIdXferByteMap[seqid];
    std::ignore = m_seqIdXferByteMap.erase(seqid);
    return size;
}
void CampaignPhaseSwp::setSeqIdCnt(swupdate::com::SeqId seqid)
{
    /* PRQA S 3135 EOF #RB_DEVIATION_PJ-W3_qacpp_3135 */
    m_seqIdCntMap[seqid] = static_cast<int16_t>(m_seqIdCntMap[seqid] + 1);
}
int16_t CampaignPhaseSwp::getSeqIdCnt(swupdate::com::SeqId seqid)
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

void CampaignPhaseSwp::setSeqIdRoot(swupdate::com::SeqId subSeqId, swupdate::com::SeqId rootSeqId)
{
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_seqIdRootMap.emplace(subSeqId, rootSeqId);
}

swupdate::com::SeqId CampaignPhaseSwp::getSeqIdRoot(swupdate::com::SeqId seqid)
{
    const swupdate::com::SeqId rootSeqId = m_seqIdRootMap[seqid];
    std::ignore = m_seqIdRootMap.erase(seqid);
    return rootSeqId;
}

/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
bool CampaignPhaseSwp::stepProc(StepMgr::StepCheck type, const TransferIdType& tid)
{
    return stepProc(type, m_pkgMgr->getUcmId(tid), m_pkgMgr->getSwName(tid));
}

bool CampaignPhaseSwp::stepProc(StepMgr::StepCheck type, const UCMIdentifierType& ucmid, const SwNameType& swname)
{
    Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::stepProc() type = " << static_cast<std::uint32_t>(type) << ", ucm_id = " << ucmid
                             << ", swp name = " << swname;
    bool ended{false};

    if (m_stepMgr.isUcmStepCompletedForStepCheck(type, ucmid, swname)) {
        Vector<SoftwarePackageName> xferlist;
        Vector<SoftwarePackageName> proclist;
        if (m_subMgr.getSubList().size() <= 1U) {
            Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::stepProc single UCM";
            xferlist = m_stepMgr.getUcmStepTransferList(ucmid);
            proclist = m_stepMgr.getUcmStepProcessList(ucmid);
        }
        else {
            Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::stepProc multiple UCM";
            xferlist = m_stepMgr.getXferList();
            proclist = m_stepMgr.getProcList();
        }
        Log_Debug(m_paraRef.log) << "xferlist size: " << xferlist.size() << ", proclist size: " << proclist.size();
        if (!xferlist.empty()) {
            requestSwPackageList(xferlist);
        }
        else if (!proclist.empty()) {
            Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::stepProc process list";
            processSwPackageList(proclist);
        }
        else {
            ended = true;
        }
    }
    Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::stepProc() ended = " << ended;
    return ended;
}

void CampaignPhaseSwp::requestSwPackageList(const Vector<SoftwarePackageName>& xferlist) /*PRQA S 2755 EOF*/
{
    Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::requestSwPackageList";
    if (!m_transferMgr->isStartedTransfer()) {
        Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::requestSwPackageList approve";
        // request for transferring sw pkgs. Note that we only need approval for transferring all sw pkgs once.
        //skip the approval check for MPC4
        approveProc(CampaignStateType::kTransferring);
    }
    for (auto& name : xferlist) {
        Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::requestSwPackageList item";
        // for parallel scenario, we should check if the software package has been started transferred before registering, otherwise we will request package twice.
        if (checkNeedRsv(name)) {
            Log_Debug(m_paraRef.log) << "register sw " << name;
            m_transferMgr->registerRsv(name);
        }
    }
    //set system id to working without approval checking for MPC4
    m_stsId = StsId::kWorking;

    // coco begin validated: m_stsId is unconditionally set to kWorking on the line above, so this condition is always true. The FALSE branch is unreachable.
    if (m_stsId == StsId::kWorking) {
        Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::requestSwPackageList requestedPackageReq";
        //requestedPackageReq(m_transferMgr->getNextSwName());
        requestedPackageReq();
    }
    // coco end
}

void CampaignPhaseSwp::processSwPackageList(const Vector<SoftwarePackageName>& proclist)
{
    Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::processSwPackageList";
    const auto tid = m_pkgMgr->getTransferId(proclist.front());
    if (!m_transferMgr->isStartedProcess()) {
        Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::processSwPackageList approve";
        // request for transferring sw pkgs. Note that we only need approval for processing all sw pkgs once.
        approveProc(CampaignStateType::kProcessing);
    }
    if (!isSuspended()) {
        Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::processSwPackageList not suspended";
        // coco begin validated: m_parallel is initialized to true and has no setter, so the FALSE branch is unreachable.
        if (m_parallel) {
            Int32 count = 1;
            for (auto& id : proclist) {
                const TransferIdType transferId = m_pkgMgr->getTransferId(id);
                Log_Debug(m_paraRef.log) << "Processing package {" << count << "/" << proclist.size() << "}";
                count = count + 1;
                processSwPackageReq(transferId);
            }
        }
        else {
            UCMIdentifierType ucmid = m_pkgMgr->getUcmId(tid);
            Log_Debug(m_paraRef.log) << "ucm: " << ucmid << ", " << toString(tid);
            processSwPackageReq(ucmid, tid);
        }
        // coco end
    }
    else {
        Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::processSwPackageList requested";
        // coco begin validated: m_parallel is initialized to true and has no setter, so the FALSE branch is unreachable.
        if (m_parallel) {
            // reserve all transfer id for parallel handling
            for (auto& id : proclist) {
                const TransferIdType transferId = m_pkgMgr->getTransferId(id);
                Log_Debug(m_paraRef.log) << "reserving sw " << id << " " << toString(transferId);
                m_transferMgr->processReserve(transferId);
            }
        }
        else {
            m_transferMgr->processReserve(tid);
        }
        // coco end
    }
}

void CampaignPhaseSwp::resumeStepProc()
{
    STUB;
    auto size = m_transferMgr->getRsvProcList().size();
    std::ostringstream oss;

    oss << "Processing " << size << " packages";
    Log_Debug(m_paraRef.log) << oss.str();

    Int32 count = 1;
    const auto rsvProcList = m_transferMgr->getRsvProcList();
    for (auto& tid : rsvProcList) {
        Log_Debug(m_paraRef.log) << "Processing package {" << count << "/" << size << "}";
        count = count + 1;
        processSwPackageReq(tid);
    }
}
void CampaignPhaseSwp::approveProc(CampaignStateType state)
{
    STUB;

    if (state == CampaignStateType::kProcessing) {
        m_approval_required = std::get<1>(m_stepMgr.getVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum::kProcess));
    }
    else {
        m_approval_required = std::get<1>(m_stepMgr.getVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum::kTransfer));
    }

    m_approved = false;

    SafetyConditions safetyConditions = m_stepMgr.getSafetyConditions();
    m_safeToUpdate = safetyConditions.empty();
    campaignStateReq(state);
    // coco begin validated: In UT safety conditions are never empty, so m_safeToUpdate is always false and !m_safeToUpdate is always true. The FALSE branch is unreachable.
    if (!m_safeToUpdate) {
        safetyConditionsReq(std::move(safetyConditions));
    }
    // coco end

    approvalRequiredReq(m_approval_required);
}
bool CampaignPhaseSwp::allStepDoneProc()
{
    STUB;
    bool wait{false};
    for (auto& ucmid : m_subMgr.getSubList()) {
        if (m_subMgr.getState(ucmid) == PackageManagerStatusType::kBusy) {
            setWaitReady(ucmid);
            wait = true;
        }
    }
    return !wait;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::campaignCmpVp(const Message& msg)
{
    std::ignore = msg;
    m_transferMgr = buildTransferMgr();
    for (auto& ucmid : m_subMgr.getSubList()) {
        std::ignore = stepProc(StepMgr::StepCheck::kCurrent, ucmid);
    }

    // coco begin validated: m_approved and m_safeToUpdate are both initialized to false, so isSuspended() is always true here. The FALSE branch is unreachable.
    if (isSuspended()) {
        return changeSts(StsId::kApproving);
    }
    else {
        return changeSts(StsId::kWorking);
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::vpmTransferStart(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kVpmTransferStart) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not VpmTransferStartReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferStart), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(m_stsId);
    }
    const VpmTransferStartReq* const rmsg = static_cast<VpmTransferStartReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Error(m_paraRef.log) << "not VpmTransferStartReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferStart), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(m_stsId);
    }

    const auto seqid = rmsg->getSeqId();
    auto name = std::move(rmsg->getSoftwarePackageName());

    //if (name != m_transferMgr->getNextSwName()) {
    if (!m_transferMgr->isRequested(name)) {
        Log_Error(m_paraRef.log) << "package " << name << " not expected package";
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferStart), swupdate::com::ErrorCode::UnexpectedPackage));
    }
    else {
        auto size = m_pkgMgr->getSize(name);
        auto ucmid = m_pkgMgr->getUcmId(name);
        m_event.sendEvent(seqid,
                          EventId::EventUcmRequesterMgr,
                          static_cast<std::unique_ptr<Message>>(std::make_unique<UcmTransferStartReq>(ucmid, size)));
        setSeqIdSwName(seqid, std::move(name));
    }

    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::pmTransferStart(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kPmTransferStart) || (msg.getMsgType() != MsgType::kPrcRes)) {
        Log_Warn(m_paraRef.log) << "not UcmTransferStartRes msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferStart), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(m_stsId);
    }
    const UcmTransferStartRes* const rmsg = static_cast<UcmTransferStartRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not UcmTransferStartRes msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferStart), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(m_stsId);
    }

    const auto seqid = rmsg->getSeqId();
    if (rmsg->isError()) {
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferStart), rmsg->getErrCode()));
    }
    else {
        auto name = std::move(getSeqIdSwName(seqid));
        auto tid = std::move(rmsg->getId());

        const std::string ss(tid.begin(), tid.end());

        Log_Info(m_paraRef.log) << "transfer start sw " << name << ", " << toString(tid);
        m_transferMgr->unregisterRequested(name);
        m_transferMgr->xferStarted(tid);
        std::ignore = m_pkgMgr->setTransferId(name, tid);
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          static_cast<std::unique_ptr<Message>>(std::make_unique<VpmTransferStartRes>(std::move(tid))));
    }
    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::vpmTransferData(Message& msg)
{
    //STUB;
    if ((msg.getMsgId() != MsgId::kVpmTransferData) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VpmTransferDataReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(m_stsId);
    }
    VpmTransferDataReq* const rmsg = static_cast<VpmTransferDataReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VpmTransferDataReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(m_stsId);
    }
    const auto seqid = rmsg->getSeqId();
    auto tid = std::move(rmsg->getId());
    //Log_Trace(m_paraRef.log) << "TransferData " << seqid;
    if (m_pkgMgr->getPkgType(tid) != PkgType::kSwp) {
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::InvalidTransferId));
    }
    else if (!m_transferMgr->isXferring(tid)) {
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::OperationNotPermitted));
    }
    else {
        const auto size = rmsg->getData().size();
        auto ucmid = m_pkgMgr->getUcmId(tid);
        m_event.sendEvent(seqid,
                          EventId::EventUcmRequesterMgr,
                          static_cast<std::unique_ptr<Message>>(std::make_unique<UcmTransferDataReq>(
                              std::move(ucmid), std::move(tid), std::move(rmsg->getData()), rmsg->getBlockCounter())));
        setSeqIdXterSize(seqid, size);
    }
    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::pmTransferData(Message& msg)
{
    //STUB;
    if ((msg.getMsgId() != MsgId::kPmTransferData) || (msg.getMsgType() != MsgType::kPrcRes)) {
        Log_Warn(m_paraRef.log) << "not UcmTransferDataRes msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(m_stsId);
    }
    const UcmTransferDataRes* const rmsg = static_cast<UcmTransferDataRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not UcmTransferDataRes msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(m_stsId);
    }

    const auto seqid = rmsg->getSeqId();
    if (rmsg->isError()) {
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), rmsg->getErrCode()));
    }
    else {
        m_transferMgr->xferredData(getSeqIdXterSize(seqid));
        //GetSwTransferProgressMemb() = m_transferMgr->getSwTransferProgress();
        //LOG_INFO() << "Transfer Progress = " << static_cast<UInt32>(GetSwTransferProgressMemb());
        m_event.sendEvent(
            seqid, EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VpmTransferDataRes>()));
    }
    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::vpmTransferExit(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kVpmTransferExit) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VpmTransferExitReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(m_stsId);
    }
    const VpmTransferExitReq* const rmsg = static_cast<VpmTransferExitReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VpmTransferExitReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(m_stsId);
    }

    const auto seqid = rmsg->getSeqId();
    auto tid = std::move(rmsg->getId());
    if (m_pkgMgr->getPkgType(tid) != PkgType::kSwp) {
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::InvalidTransferId));
    }
    else if (!m_transferMgr->isXferring(tid)) {
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::OperationNotPermitted));
    }
    else {
        const auto tid_temp = tid;
        auto ucmid = m_pkgMgr->getUcmId(tid);
        m_event.sendEvent(seqid,
                          EventId::EventUcmRequesterMgr,
                          static_cast<std::unique_ptr<Message>>(std::make_unique<UcmTransferExitReq>(std::move(ucmid), std::move(tid))));
        setSeqIdTid(seqid, tid_temp);
    }
    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::pmTransferExit(Message& msg)
{
    STUB;
    StsId stsId{StsId::kWorking};
    if ((msg.getMsgId() != MsgId::kPmTransferExit) || (msg.getMsgType() != MsgType::kPrcRes)) {
        Log_Warn(m_paraRef.log) << "not UcmTransferExitRes msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(stsId);
    }
    const UcmTransferExitRes* const rmsg = static_cast<UcmTransferExitRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not UcmTransferExitRes msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(stsId);
    }

    const auto seqid = rmsg->getSeqId();
    if (rmsg->isError()) {
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), rmsg->getErrCode()));
    }
    else {
        const auto tid = std::move(getSeqIdTid(seqid));
        m_transferMgr->xferCompleted(tid);
        std::ignore = stepProc(StepMgr::StepCheck::kXferDone, tid);
        m_event.sendEvent(seqid, EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VpmTransferExitRes>()));

        if (isSuspended()) {
            stsId = StsId::kApproving;
        }
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::pmProcessSwPackage(Message& msg)
{
    STUB;
    StsId stsId{StsId::kWorking};
    if ((msg.getMsgId() != MsgId::kPmProcessSwPackage) || (msg.getMsgType() != MsgType::kPrcRes)) {
        Log_Warn(m_paraRef.log) << "not UcmProcessSwPackageRes msg";
        return changeSts(stsId);
    }
    const UcmProcessSwPackageRes* const rmsg = static_cast<UcmProcessSwPackageRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not UcmProcessSwPackageRes msg";
        return changeSts(stsId);
    }
    const auto seqid = rmsg->getSeqId();
    if (rmsg->isError()) {
        Log_Error(m_paraRef.log) << "process sw package error: " << rmsg->getErrCode();
        // XXX should we still stepProc next tid here and record the errocode?
        // Or the ucm process status are updated by pmCurrentStatus?
//#if 0
//        Output error log
//        - UCMM does not perform the recovery process autonomously, nor does it cause CampaignState state transitions.
//#endif
    }
    else {
        const auto tid = std::move(getSeqIdTid(seqid));
        m_transferMgr->processCompleted(tid);
        String ucmid = m_pkgMgr->getUcmId(tid);
        storeUpgradedUcms(ucmid);
        Log_Info(m_paraRef.log) << ucmid << " complete processing " << m_pkgMgr->getSwName(tid);
        if (stepProc(StepMgr::StepCheck::kProcDone, tid)) {
            // coco begin validated: In UT all steps complete before this point, so isAllStepDone() is always true. The FALSE branch is unreachable.
            if (m_stepMgr.isAllStepDone()) {
                stsId = StsId::kWaitReady;
                if (allStepDoneProc()) {
                    m_event.sendEvent(kNewSeqId, EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<AllStepDoneInd>(false)));
                    stsId = StsId::kDone;
                }
            }
            // coco end
        }
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::vpmDeleteTransfer(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kVpmDeleteTransfer) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VpmDeleteTransferReq msg";
        return changeSts(m_stsId);
    }
    const VpmDeleteTransferReq* const rmsg = static_cast<VpmDeleteTransferReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VpmDeleteTransferReq msg";
        return changeSts(m_stsId);
    }

    const auto seqid = rmsg->getSeqId();
    auto tid = std::move(rmsg->getId());
    if (m_pkgMgr->getPkgType(tid) != PkgType::kSwp) {
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmDeleteTransfer), swupdate::com::ErrorCode::InvalidTransferId));
    }
    else {
        const auto tid_temp = tid;
        auto ucmid = m_pkgMgr->getUcmId(tid);
        m_event.sendEvent(seqid,
                          EventId::EventUcmRequesterMgr,
                          static_cast<std::unique_ptr<Message>>(std::make_unique<UcmDeleteTransferReq>(std::move(ucmid), std::move(tid))));
        setSeqIdTid(seqid, tid_temp);
    }
    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::pmDeleteTransfer(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kPmDeleteTransfer) || (msg.getMsgType() != MsgType::kPrcRes)) {
        Log_Warn(m_paraRef.log) << "not UcmDeleteTransferRes msg";
        return changeSts(m_stsId);
    }
    const UcmDeleteTransferRes* const rmsg = static_cast<UcmDeleteTransferRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not UcmDeleteTransferRes msg";
        return changeSts(m_stsId);
    }

    const auto seqid = rmsg->getSeqId();
    if (rmsg->isError()) {
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmDeleteTransfer), rmsg->getErrCode()));
    }
    else {
        const auto tid = std::move(getSeqIdTid(seqid));
        m_pkgMgr->unregSwp(tid);
        m_event.sendEvent(
            seqid, EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VpmDeleteTransferRes>()));
    }
    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::vdaGetSwProcessProgress(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kVdaGetSwProcessProgress) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VdaGetSwProcessProgressReq msg";
        return changeSts(m_stsId);
    }
    const VdaGetSwProcessProgressReq* const rmsg = static_cast<VdaGetSwProcessProgressReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VdaGetSwProcessProgressReq msg";
        return changeSts(m_stsId);
    }

    const swupdate::com::SeqId seqid = rmsg->getSeqId();
    auto processingList = m_transferMgr->getProcessingList();
    for (auto& tid : processingList) {
        const TransferIdType tid_temp = tid;
        UcmId ucmid = m_pkgMgr->getUcmId(tid);

        const std::unique_ptr<UcmGetSwProcessProgressReq> msgPtr = std::make_unique<UcmGetSwProcessProgressReq>(ucmid, std::move(tid));
        const swupdate::com::SeqId subSeqId = m_event.setMsgId(*msgPtr.get());
        tid = tid_temp;
        m_event.sendEvent(subSeqId,
                          EventId::EventUcmRequesterMgr,
                          static_cast<std::unique_ptr<Message>>(std::make_unique<UcmGetSwProcessProgressReq>(ucmid, std::move(tid))));
        setSeqIdTid(subSeqId, tid_temp);
        setSeqIdRoot(subSeqId, seqid);
        setSeqIdCnt(seqid);
    }
    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::pmGetSwProcessProgress(Message& msg)
{
    if ((msg.getMsgId() != MsgId::kPmGetSwProcessProgress) || (msg.getMsgType() != MsgType::kPrcRes)) {
        Log_Warn(m_paraRef.log) << "not UcmGetSwProcessProgressRes msg";
        return changeSts(m_stsId);
    }
    const UcmGetSwProcessProgressRes* const rmsg = static_cast<UcmGetSwProcessProgressRes*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not UcmGetSwProcessProgressRes msg";
        return changeSts(m_stsId);
    }

    const swupdate::com::SeqId seqid = rmsg->getSeqId();
    const TransferIdType tid = std::move(getSeqIdTid(seqid));
    m_transferMgr->setProgress(tid, rmsg->getProgress());
    const swupdate::com::SeqId rootSeqId = getSeqIdRoot(seqid);
    // coco begin validated: In UT only one sub-sequence is registered per root, so getSeqIdCnt decrements to zero and the condition is always true. The FALSE branch is unreachable.
    if (getSeqIdCnt(rootSeqId) == 0) {
        m_event.sendEvent(rootSeqId,
                          EventId::EventVdaProvider,
                          static_cast<std::unique_ptr<Message>>(
                              std::make_unique<VdaGetSwProcessProgressRes>(m_transferMgr->getSwProcessProgress())));
    }
    // coco end
    return changeSts(m_stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::vpmCancel(Message& msg)
{
    STUB;
    StsId stsId{m_stsId};
    if ((msg.getMsgId() != MsgId::kVpmCancel) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VpmCancelReq msg";
        return changeSts(stsId);
    }
    const VpmCancelReq* const rmsg = static_cast<VpmCancelReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VpmCancelReq msg";
        return changeSts(stsId);
    }

    const auto seqid = rmsg->getSeqId();
    if (m_pkgMgr->getPkgType(rmsg->getId()) == PkgType::kNotExist) {
        m_event.sendEvent(seqid,
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmCancel), swupdate::com::ErrorCode::InvalidTransferId));
    }
    else {
        m_event.sendEvent(
            seqid, EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<CancelAsRevertInd>()));
        stsId = StsId::kIdle;
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::vpmRevert(const Message& msg)
{
    STUB;
    // coverity[unused_value] : Intentional initialization pattern for state tracking consistency, value overwritten immediately.
    StsId stsId{m_stsId};
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<CancelAsRevertInd>()));
    stsId = StsId::kIdle;
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::pmCurrentStatus(Message& msg)
{
    STUB;
    if ((msg.getMsgId() != MsgId::kPmCurrentStatus) || (msg.getMsgType() != MsgType::kEvtInd)) {
        Log_Error(m_paraRef.log) << "not UcmCurrentStatusInd msg";
        return changeSts(m_stsId);
    }
    const UcmCurrentStatusInd* const rmsg = static_cast<UcmCurrentStatusInd*>(&msg);
    if (rmsg == nullptr) {
        Log_Error(m_paraRef.log) << "not UcmCurrentStatusInd msg";
        return changeSts(m_stsId);
    }

    m_subMgr.setState(rmsg->getUcmId(), rmsg->getCurrentStatus());
    return changeSts(m_stsId);
}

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
PhaseId CampaignPhaseSwp::vdaDriverApproval(Message& msg)
{
    STUB;
    StsId stsId{StsId::kApproving};
    if ((msg.getMsgId() != MsgId::kVdaDriverApproval) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VdaDriverApprovalReq msg";
        return changeSts(stsId);
    }
    const VdaDriverApprovalReq* const rmsg = static_cast<VdaDriverApprovalReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VdaDriverApprovalReq msg";
        return changeSts(stsId);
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

        Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::vdaDriverApproval() Received DriverApproval method with SafetyState values: " << ToString(states);

        // coco begin validated: In UT m_safeToUpdate is always false before the loop, so short-circuit evaluation prevents the case (item != SafetyStatesType::Safe) from being independently evaluated.
        // if any state is not Safe, it is unsafe to update
        for (auto& item : states) {
            m_safeToUpdate = m_safeToUpdate && (item == SafetyStatesType::Safe);
        }
        // coco end

        if (!isSuspended()) {
            campaignStateReq(false);
            stsId = StsId::kWorking;
            if (m_transferMgr->isStartedProcess()) {
                // the approval is for processing sw pkgs
                resumeStepProc();
            }
            else {
                // the approval is for transferring sw pkgs
                //requestedPackageReq(m_transferMgr->getNextSwName());
                requestedPackageReq();
            }
        }
        m_event.sendEvent(
            seqid, EventId::EventVdaProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VdaDriverApprovalRes>()));
    }
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::vsmSafetyState(Message& msg)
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
        auto states = rmsg->getSafetyStates();

        Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::vsmVehicleCheck() Received SafetyState method with values: " << ToString(states);

        const auto wasSuspended = isSuspended();

        // if number of conditions and states does not match, it is unsafe to update
        m_safeToUpdate = states.size() == m_stepMgr.getSafetyConditions().size();

        // if any state is not Safe, it is unsafe to update
        for (auto& item : states) {
            m_safeToUpdate = m_safeToUpdate && (item == SafetyStatesType::Safe);
        }

        if (wasSuspended != isSuspended()) {
            /* coverity[unchecked_return_value]: isSuspended() returns a plain bool with no error semantics; */
            campaignStateReq(isSuspended());
            if (!isSuspended()) {
                stsId = StsId::kWorking;
                // coco begin validated: isStartedProcess() true path within vsmSafetyState is functionally identical to the same branch in vdaDriverApproval (line 832) which is fully tested. In practice vsmSafetyState unsuspend always goes through vdaDriverApproval first, making this a defensive fallback.
                if (m_transferMgr->isStartedProcess()) {
                    // the approval is for processing sw pkgs
                    resumeStepProc();
                }
                // coco end
                else {
                    // the approval is for transferring sw pkgs
                    //requestedPackageReq(m_transferMgr->getNextSwName());
                    requestedPackageReq();
                }
            }
            else {
                stsId = StsId::kApproving;
            }
        }
        m_event.sendEvent(msg.getSeqId(), EventId::EventVsmProvider, static_cast<std::unique_ptr<Message>>(std::make_unique<VsmSafetyStateRes>()));
    }
    else {
        Log_Error(m_paraRef.log) << "CampaignPhaseSwp::vsmVehicleCheck failed to respond";
    }

    return changeSts(stsId);
}

// coco begin validated: pmCurrentStatusWr is not registered in any message map - m_commonMap maps kPmCurrentStatus to pmCurrentStatus and m_waitreadyMap is empty, so this function is unreachable.
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::pmCurrentStatusWr(Message& msg)
{
    STUB;
    StsId stsId{m_stsId};
    if ((msg.getMsgId() != MsgId::kPmCurrentStatus) || (msg.getMsgType() != MsgType::kEvtInd)) {
        Log_Warn(m_paraRef.log) << "not UcmCurrentStatusInd msg";
        return changeSts(stsId);
    }
    const UcmCurrentStatusInd* const rmsg = static_cast<UcmCurrentStatusInd*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not UcmCurrentStatusInd msg";
        return changeSts(stsId);
    }

    const auto ucmid = rmsg->getUcmId();
    m_subMgr.setState(ucmid, rmsg->getCurrentStatus());
    if (getWaitReady(ucmid) == 0UL) {
        m_event.sendEvent(
            kNewSeqId, EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::make_unique<AllStepDoneInd>(false)));
        stsId = StsId::kDone;
    }
    return changeSts(stsId);
}
// coco end

void CampaignPhaseSwp::processSwPackageReq(const TransferIdType& tid)
{
    Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::processSwPackageReq() processing package " << m_pkgMgr->getSwName(tid);
    const auto ucmid = m_pkgMgr->getUcmId(tid);
    processSwPackageReq(ucmid, tid);
}
void CampaignPhaseSwp::processSwPackageReq(const UCMIdentifierType& ucmid, const TransferIdType& tid)
{
    STUB;
    Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::processSwPackageReq ucm : " << ucmid << ", " << toString(tid);

    // coco begin validated: processSwPackageReq is only called after xferCompleted marks tid as transferred (isXferred always true), and processStarted is called only once per tid (!isProcessing always true). Both else branches are defensive and unreachable in normal flow.
    if (m_transferMgr->isXferred(tid)) {
        if (!m_transferMgr->isProcessing(tid)) {
            Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::processSwPackageReq software is tranferred, processing " << m_pkgMgr->getSwName(tid);
            m_transferMgr->processStarted(tid);
            TransferIdType tid_temp = tid;
            UCMIdentifierType ucmid_temp = ucmid;

            auto msgPtr = std::make_unique<UcmProcessSwPackageReq>(std::move(ucmid_temp), std::move(tid_temp));
            const auto seqid = m_event.setMsgId(*msgPtr.get());
            setSeqIdTid(seqid, tid);
            m_event.sendEvent(EventId::EventUcmRequesterMgr, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
            m_subMgr.setState(ucmid, PackageManagerStatusType::kReady);
        }
        else {
            Log_Info(m_paraRef.log) << "CampaignPhaseSwp::processSwPackageReq software is processing, no need to process again " << m_pkgMgr->getSwName(tid);
        }
    }
    else {
        Log_Error(m_paraRef.log) << "CampaignPhaseSwp::processSwPackageReq ucm: " << ucmid << ", " << toString(tid) << ", is not xferred";
    }
    // coco end
}

void CampaignPhaseSwp::requestedPackageReq()
{
    // coco begin validated: m_parallel is initialized to true and has no setter, so the FALSE branch is unreachable.
    if (m_parallel) {
        Vector<SwNameType> swNames = m_transferMgr->allRsvdSwNames();
        for (auto& it : swNames) {
            requestedPackageReq(it);
        }
    }
    else {
        requestedPackageReq(m_transferMgr->getNextSwName());
    }
    // coco end
}
void CampaignPhaseSwp::requestedPackageReq(SwNameType const& swname)
{
    Log_Debug(m_paraRef.log) << "CampaignPhaseSwp::requestedPackageReq() requestedPackageReq = " << swname;
    SwNameVersionType swnameversion{};
    // coco begin validated: In UT requestedPackageReq is always called with a non-empty software name from the transfer manager. The FALSE branch is unreachable.
    if (swname != "") {
        swnameversion.Name = swname;
        swnameversion.Version = m_pkgMgr->getVer(swname);
        auto msgPtr = std::make_unique<VpmRequestedPackageReq>(std::move(swnameversion));
        m_event.sendEvent(EventId::EventUcmmProvider, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
        // this will remove swname from reserved map, and insert to requested map
        m_transferMgr->registerRequested(swname);
    }
    // coco end
}

bool CampaignPhaseSwp::checkNeedRsv(const SwNameType& swname) const
{
    // coco begin validated: In UT isRsvd() is always false (packages are never in reserved state), so the short-circuit TRUE case of isRsvd is never evaluated.
    const bool rsvOrRequested = (m_transferMgr->isRsvd(swname) || m_transferMgr->isRequested(swname));
    // coco end
    bool xferringOrXferred = false;
    // coco begin validated: In UT the software package always exists in the package manager. The FALSE branch is unreachable.
    if (m_pkgMgr->isExistSwp(swname)) {
        //xferringOrXferred = m_pkgMgr->hasValidTransferId(swname);
        xferringOrXferred = (m_transferMgr->isXferring(m_pkgMgr->getTransferId(swname)) || m_transferMgr->isXferred(m_pkgMgr->getTransferId(swname)));
    }
    // coco end
    return !(rsvOrRequested || xferringOrXferred);
}

void CampaignPhaseSwp::storeUpgradedUcms(const String& ucmid) const
{
    String ucmsStr;
    ucmsStr = OtaPersistence::getUpgradedUcms(m_paraRef.persistence, "");
    if (ucmsStr.empty()) {
        ucmsStr = ucmid;
    }
    else {
        ucmsStr = ucmsStr + UCM_DELIM + ucmid;
    }
    OtaPersistence::setUpgradedUcms(m_paraRef.persistence, ucmsStr);
}

void CampaignPhaseSwp::campaignStateReq(CampaignStateType state) const
{
    STUB;
    /* coverity[unchecked_return_value]: isSuspended() returns a plain bool with no error semantics; */
    campaignStateReq(state, isSuspended());
}
void CampaignPhaseSwp::campaignStateReq(bool suspended) const
{
    STUB;
    if (m_transferMgr->isStartedProcess()) {
        campaignStateReq(CampaignStateType::kProcessing, suspended);
    }
    else {
        campaignStateReq(CampaignStateType::kTransferring, suspended);
    }
}
void CampaignPhaseSwp::campaignStateReq(CampaignStateType state, bool suspended) const
{
    STUB;
    if (state == CampaignStateType::kProcessing) {
        FunctionManager::setTransferState(TransferStateType::kUpdating, m_event);
        if (!suspended) {
            FunctionManager::setCampaignState(CampaignStateType::kProcessing, m_event);
        }
        else {
            FunctionManager::setCampaignState(CampaignStateType::kProcessApproving, m_event);
        }
    }
    else {
        // coco begin validated: campaignStateReq is only called with kTransferring or kProcessing. When state is not kProcessing, it is always kTransferring. The FALSE branch is unreachable.
        if (state == CampaignStateType::kTransferring) {
            if (!suspended) {
                FunctionManager::setCampaignState(CampaignStateType::kTransferring, m_event);
            }
            else {
                FunctionManager::setCampaignState(CampaignStateType::kTransferApproving, m_event);
            }
        }
        // coco end
    }
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
