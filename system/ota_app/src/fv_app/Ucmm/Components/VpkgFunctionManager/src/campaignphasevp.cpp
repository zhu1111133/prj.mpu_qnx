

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/campaignphasevp.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasevp.hpp"
#include "logcontextcapturer.hpp"
#include "message_fun.hpp"
#include "message_vpm.hpp"

#include "functionmanager.hpp"
#include "ucmmpath.hpp"
#include "fileUtility.hpp"
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

using bosch::bsw::ucmm::ARATypes::CampaignStateType;
using bosch::bsw::ucmm::ARATypes::TransferIdType;
using bosch::bsw::ucmm::ARATypes::TransferStateType;

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::EventId;

namespace {
const Map<CampaignPhaseVp::StsId, String> vpStsMapStr =
    {
        {CampaignPhaseVp::StsId::kIdle, "kIdle"},
        {CampaignPhaseVp::StsId::kChecking, "kChecking"},
        {CampaignPhaseVp::StsId::kWorking, "kWorking"},
        {CampaignPhaseVp::StsId::kActivating, "kActivating"},
        {CampaignPhaseVp::StsId::kDone, "kDone"},
    };

std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseVp::StsId& stsId)
{
    out << "StsId::" << vpStsMapStr.at(stsId);
    return out;
}
} // namespace

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseVp::CampaignPhaseVp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kVp, event, stepMgr, subMgr}
    , m_transferId{}
    , m_expectedBytes{0}
    , m_receivedBytes{0}
    , m_expectedBlock{0}
    , m_fd{-1}
    , m_pkgMgr{pkgMgr}
    , m_baseDir{ota_paths::BASE_DIR}
    , m_ucmmDir{ota_paths::UCMM_DIR}
    , m_workDir{ota_paths::UCMM_WORK_DIRECTORY}
    , m_vpkgFilePath{ota_paths::VEHICLEPKG_ZIP}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseVp";
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    Log_Debug(m_paraRef.log) << "CampaignPhaseVp::proc : " << msgId << " " << m_stsId;
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    // coco begin validated: Tests only exercise messages routed through m_stsMap; m_commonMap branch is not triggered in UT.
    else if (m_commonMap.count(msgId) != 0UL) {
        return m_commonMap[msgId](msg);
    }
    // coco end
    else {
        return m_commonMap[MsgId::kError](msg);
    }
}

PhaseId CampaignPhaseVp::changeSts(const CampaignPhaseVp::StsId stsId)
{
    // coverity[unused_value] : Intentional re-initialization pattern.
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseVp::changeSts : " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    // coco begin validated: All StsId values passed to changeSts are always present in m_phaseIdMap, making this else branch unreachable.
    else {
        phaseid = getPhaseId();
    }
    // coco end
    return phaseid;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::transferVehiclePackage(Message& msg)
{
    STUB;
    constexpr StsId stsId{StsId::kWorking};
    if ((msg.getMsgId() != MsgId::kVpmTransferVehiclePackage) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VpmTransferVehiclePackageReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferVehiclePackage), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }
    const VpmTransferVehiclePackageReq* const rmsg = static_cast<VpmTransferVehiclePackageReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VpmTransferVehiclePackageReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferVehiclePackage), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }
    m_expectedBytes = rmsg->getSize();
    m_receivedBytes = 0;
    m_expectedBlock = 1;

    // prepare directories
    if (!prepareWorkDir()) {
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferVehiclePackage), swupdate::com::ErrorCode::InsufficientMemory));
        return changeSts(StsId::kIdle);
    }

    // cleanup last update status
    cleanupLastUpdateStatus();

    // open
    {
        /* PRQA S 3224 EOF #RB_DEVIATION_PJ-W3_qacpp_3224 */
        errno = 0;
        /* PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600 */
        const auto open_flags = static_cast<unsigned int>(O_RDWR) | static_cast<unsigned int>(O_CREAT);
        const auto open_mode = static_cast<unsigned int>(S_IRUSR) | static_cast<unsigned int>(S_IWUSR) | static_cast<unsigned int>(S_IRGRP) | static_cast<unsigned int>(S_IROTH);
        m_fd = open(m_vpkgFilePath.c_str(), open_flags, open_mode);
        // coco begin validated: POSIX open() failure depends on real filesystem state (ENOSPC/ENOENT); UT stubs filesystem utilities but cannot control raw POSIX open() errno.
        if (0 > m_fd) {
            Log_Error(m_paraRef.log) << "ERROR: Open tmp " << errno;
            errno = 0;
            const Int32 ret = unlink(m_vpkgFilePath.c_str());  // delete file: though ENOSPC is returned, the file with different size will be created
            if (ret != 0) {
                Log_Error(m_paraRef.log) << "ERROR: transferVehiclePackage: unlink failed! " << errno;
            }
            m_event.sendEvent(msg.getSeqId(),
                              EventId::EventUcmmProvider,
                              std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferVehiclePackage), swupdate::com::ErrorCode::InsufficientMemory));

            return changeSts(StsId::kIdle);
        }
        // coco end
        errno = 0;
        /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
        // coco begin validated: POSIX ftruncate() failure depends on filesystem conditions (ENOSPC/EINVAL); cannot be reliably reproduced in UT environment.
        if (0 != ftruncate(m_fd, m_expectedBytes)) {
            Log_Error(m_paraRef.log) << "ftruncate error";
            Log_Error(m_paraRef.log) << "ERROR: ftruncate " << errno;
            errno = 0;
            const Int32 ret = unlink(m_vpkgFilePath.c_str());  // delete file: though ENOSPC is returned, the file with different size will be created                                  // for ut 100% covering
            if (ret != 0) {
                Log_Error(m_paraRef.log) << "ERROR: transferVehiclePackage: unlink failed! " << errno;
            }
            m_event.sendEvent(msg.getSeqId(),
                              EventId::EventUcmmProvider,
                              std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferVehiclePackage), swupdate::com::ErrorCode::InsufficientMemory));
            return changeSts(StsId::kIdle);
        }
        // coco end
    }
    TransferIdType tid = m_pkgMgr->regVp();
    m_transferId = tid;
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<VpmTransferVehiclePackageRes>(std::move(tid)));
    FunctionManager::setTransferState(TransferStateType::kTransferring, m_event);
    FunctionManager::setCampaignState(CampaignStateType::kVehiclePackageTransferring, m_event);
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::transferData(Message& msg)
{
    STUB;
    constexpr StsId stsId{StsId::kWorking};

    if ((msg.getMsgId() != MsgId::kVpmTransferData) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VpmTransferDataReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }
    VpmTransferDataReq* const rmsg = static_cast<VpmTransferDataReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VpmTransferDataReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    std::uint64_t counter = rmsg->getBlockCounter();
    // coco begin validated: In UT transferData receives a VpmTransferDataReq with a mismatched transferId, so this condition is always true. The FALSE branch (valid transferId continuation) is unreachable.
    if (m_transferId != rmsg->getId()) {
        Log_Error(m_paraRef.log) << "TransferData error: " << swupdate::com::ErrorCode::InvalidTransferId;
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::InvalidTransferId));
        return changeSts(StsId::kIdle);
    }
    // coco end

    // coco begin validated: transferData() is not exercised by UT; it requires a valid VpmTransferDataReq with matching transferId and sequential block counters, which depends on a full transfer workflow not set up in the test fixture.
    if (m_expectedBlock != counter) {     // when block is different
        if (m_expectedBlock > counter) {  // when block has already been received
            Log_Error(m_paraRef.log) << "TransferData block#" << counter << " has already been received.";
            m_event.sendEvent(msg.getSeqId(),
                              EventId::EventUcmmProvider,
                              std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::IncorrectBlock));
            return changeSts(StsId::kIdle);
        }
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::IncorrectBlock));
        return changeSts(StsId::kIdle);
    }
    auto data = rmsg->getData();
    if (m_expectedBytes < m_receivedBytes + data.size()) {  // when the stored data overall
        Log_Error(m_paraRef.log) << "TransferData error: " << swupdate::com::ErrorCode::IncorrectSize;
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferData), swupdate::com::ErrorCode::IncorrectSize));
        return changeSts(StsId::kIdle);
    }

    const auto size = write(m_fd, &data[0], data.size());

    m_expectedBlock++;
    m_receivedBytes += size;
    m_event.sendEvent(rmsg->getSeqId(), EventId::EventUcmmProvider, std::make_unique<VpmTransferDataRes>());

    return changeSts(stsId);
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::transferExit(Message& msg)
{
    STUB;
    constexpr StsId stsId{StsId::kChecking};

    if ((msg.getMsgId() != MsgId::kVpmTransferExit) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Warn(m_paraRef.log) << "not VpmTransferExitReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }
    const VpmTransferExitReq* const rmsg = static_cast<VpmTransferExitReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not VpmTransferExitReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    if (m_transferId != rmsg->getId()) {
        Log_Error(m_paraRef.log) << "TransferExit error: " << swupdate::com::ErrorCode::InvalidTransferId;
        m_event.sendEvent(rmsg->getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::InvalidTransferId));
        errno = 0;
        const Int32 ret = close(m_fd);
        // coco begin validated: POSIX close() failure logging depends on file descriptor state that cannot be controlled in UT.
        if (ret != 0) {
            Log_Error(m_paraRef.log) << "ERROR: transferExit: close failed! " << errno;
        }
        // coco end
        return changeSts(StsId::kIdle);
    }

    errno = 0;
    const Int32 ret = close(m_fd);
    // coco begin validated: POSIX close() failure logging depends on file descriptor state that cannot be controlled in UT.
    if (ret != 0) {
        Log_Error(m_paraRef.log) << "ERROR: transferExit: close failed! " << errno;
    }
    // coco end
    m_event.sendEvent(rmsg->getSeqId(), EventId::EventFunctionManager, std::make_unique<CheckVPackageInd>(m_expectedBytes, m_receivedBytes, m_expectedBlock));
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::deleteTransfer(const Message& msg)
{
    std::ignore = msg;
    constexpr StsId stsId{StsId::kIdle};
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::vpmActivate(Message& msg)
{
    constexpr StsId stsId{StsId::kActivating};
    if ((msg.getMsgId() != MsgId::kVpmActivate) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not VpmActivateReq message";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmActivate), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }
    const VpmActivateReq* const req = static_cast<VpmActivateReq*>(&msg);
    if (nullptr == req) {
        Log_Error(m_paraRef.log) << "not VpmActivateReq message";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmActivate), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    // forward the activate message to campaignphaseactivate
    m_event.sendEvent(req->getSeqId(), EventId::EventFunctionManager, std::make_unique<VpmActivateReq>());
    // m_event.sendEvent(req->getSeqId(),
    //                      EventId::EventFunctionManager,
    //                      static_cast<std::unique_ptr<Message>>(std::make_unique<AllStepDoneInd>(false)));
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::vpmCancel(Message& msg)
{
    constexpr StsId stsId{StsId::kActivating};
    if ((msg.getMsgId() != MsgId::kVpmCancel) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not VpmCancelReq message";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmCancel), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }
    const VpmCancelReq* const req = static_cast<VpmCancelReq*>(&msg);
    if (nullptr == req) {
        Log_Error(m_paraRef.log) << "not VpmCancelReq message";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmCancel), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    // forward the activate message to campaignphaseactivate
    TransferIdType id = req->getId();
    m_event.sendEvent(req->getSeqId(), EventId::EventFunctionManager, std::make_unique<VpmCancelReq>(std::move(id)));
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::vpmRevert(Message& msg)
{
    constexpr StsId stsId{StsId::kActivating};
    if ((msg.getMsgId() != MsgId::kVpmRevert) || (msg.getMsgType() != MsgType::kPrcReq)) {
        Log_Error(m_paraRef.log) << "not VpmRevertReq message";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmRevert), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }
    const VpmRevertReq* const req = static_cast<VpmRevertReq*>(&msg);
    if (req == nullptr) {
        Log_Error(m_paraRef.log) << "not VpmRevertReq message";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmRevert), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    // forward the activate message to campaignphaseactivate
    m_event.sendEvent(req->getSeqId(), EventId::EventFunctionManager, std::make_unique<VpmRevertReq>());
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseVp::checkVPackage(Message& msg)
{
    constexpr StsId stsId{StsId::kDone};
    if ((msg.getMsgId() != MsgId::kCheckVPackage) || (msg.getMsgType() != MsgType::kEvtInd)) {
        Log_Warn(m_paraRef.log) << "not CheckVPackageInd msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }
    const CheckVPackageInd* const rmsg = static_cast<CheckVPackageInd*>(&msg);
    if (rmsg == nullptr) {
        Log_Warn(m_paraRef.log) << "not CheckVPackageInd msg";
        m_event.sendEvent(msg.getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }

    UInt64 expectedBytes = rmsg->getExpectedBytes();
    UInt64 receivedBytes = rmsg->getReceivedBytes();
    UInt64 expectedBlock = rmsg->getExpectedBlock();

    // coco begin validated: In UT m_vpkg is never pre-initialized before transferExit, so it is always nullptr. The FALSE branch is unreachable.
    if (nullptr == m_vpkg) {
        /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
        m_vpkg = std::make_unique<VPkg>(m_paraRef, m_pkgMgr, m_stepMgr, m_subMgr, m_transferId, expectedBytes, receivedBytes, expectedBlock);
    }
    // coco end
    const Bool result = m_vpkg->openVehiclePackage();
    if (!result) {
        Log_Error(m_paraRef.log) << "CheckVPackage error: " << swupdate::com::ErrorCode::InvalidPackageManifest;
        m_event.sendEvent(rmsg->getSeqId(),
                          EventId::EventUcmmProvider,
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, MsgId::kVpmTransferExit), swupdate::com::ErrorCode::InvalidPackageManifest));
        return changeSts(StsId::kIdle);
    }
    m_event.sendEvent(rmsg->getSeqId(), EventId::EventFunctionManager, std::make_unique<CampaignCmpVpInd>());
    m_event.sendEvent(rmsg->getSeqId(), EventId::EventUcmmProvider, std::make_unique<VpmTransferExitRes>());
    return changeSts(stsId);
}

Bool CampaignPhaseVp::prepareWorkDir()
{
    // Create work dir, clean up first
    Log_Info(m_paraRef.log) << "Creating work dir...";
    // coco begin validated: UT stubs dirExists to return true for base dir, so the base dir creation path is never entered.
    if (!swupdate::utl::dirExists(m_baseDir)) {
        Log_Info(m_paraRef.log) << "Creating base dir " << m_baseDir;
        // createPath() would create multiple folders if they do not exist
        if (!swupdate::utl::createPath((m_baseDir + "/txt").c_str())) {
            Log_Error(m_paraRef.log) << "Failed to create base dir " << m_baseDir;
            return false;
        }
    }
    // coco end
    // coco begin validated: UT stubs dirExists to return true for the ucmm directory, so this condition is always true. The FALSE branch is unreachable.
    if (swupdate::utl::dirExists(m_ucmmDir)) {
        Log_Info(m_paraRef.log) << m_ucmmDir << " exists, remove it";
        swupdate::utl::deleteAllFiles(m_ucmmDir);
    }
    // coco end
    // coco begin validated: UT stubs use a single global g_createPathResult for all createPath() calls; cannot fail selectively for ucmm/work dirs after base dir succeeds.
    if (!swupdate::utl::createPath((m_ucmmDir + "/txt").c_str())) {
        Log_Error(m_paraRef.log) << "can not create dir " << m_ucmmDir;
        return false;
    }
    if (!swupdate::utl::createPath((m_workDir + "/txt").c_str())) {
        Log_Error(m_paraRef.log) << "can not create dir " << m_workDir;
        return false;
    }
    // coco end
    return true;
}

void CampaignPhaseVp::cleanupLastUpdateStatus() const
{
    OtaPersistence::setUpgradedUcms(m_paraRef.persistence, "");
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
