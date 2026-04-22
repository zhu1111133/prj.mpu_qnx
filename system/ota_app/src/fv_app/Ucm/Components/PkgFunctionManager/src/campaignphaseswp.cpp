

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

/// @file         src/app/Ucm/Components/FunctionManager/inc/campaignphaseswp.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphaseswp.hpp"
#include "logcontextcapturer.hpp"
#include "message_ucm.hpp"
#include "message_fun.hpp"
#include "otapersistence.hpp"
#include "ucmpath.hpp"
#include "commonconst.hpp"
#include "hashHelper.hpp"
#include <filesystem>

// PRQA S 2442, 3803, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 3803 # Return value will be used in following code, no need to check in current function;
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseSwp::CampaignPhaseSwp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase{paraRef, PhaseId::kSwp, event, pkgMgr}
    , m_expectedBlockCounter{ota_const::INIT_BLOCK_COUNTER}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseSwp";
    // set last state to persistence and notify ucmm
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, 0);
    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmInstall, 0);
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kIdle);
    notifyProgress();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    if (msgId == MsgId::kPmTransferData) {
    }
    else {
        Log_Debug(m_paraRef.log) << "proc : " << msgId << " " << m_stsId;
    }
    auto funcMap = m_stsMap[m_stsId];
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}

PhaseId CampaignPhaseSwp::changeSts(const CampaignPhaseSwp::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};

    if (m_stsId != stsId) {
        Log_Trace(m_paraRef.log) << "changeSts : " << m_stsId << "=>" << stsId;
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
PhaseId CampaignPhaseSwp::ucmTransferStart(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmTransferStartReq* const ucmTransferStartReq = dynamic_cast<UcmTransferStartReq*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == ucmTransferStartReq) {
        Log_Error(m_paraRef.log) << "ucmTransferStartReq is null";
        return getPhaseId();
    }

    StsId stsId{};

    // prepare dir
    if (!prepareDir()) {
        Log_Error(m_paraRef.log) << "prepareDir failed";
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed,
                                                                                                  static_cast<UInt8>(swupdate::com::InstallPercent::kIdle),
                                                                                                  "create work dir failed",
                                                                                                  ErrorCode::CreateFolderFailed);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
        stsId = StsId::kCancelling;
    }
    else {
        stsId = StsId::kWorking;
    }

    bool result = false;

    if (stsId == StsId::kWorking) {
        m_stream.open(m_pkgMgr->getPackagePath().c_str(), std::ios::out | std::ios::trunc | std::ios::binary);
        if (m_stream.is_open()) {
            result = true;
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kTransferring);
            notifyProgress();
        }
        else {
            Log_Error(m_paraRef.log) << "open file failed, path: " << m_pkgMgr->getPackagePath();
            std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed,
                                                                                                      static_cast<UInt8>(swupdate::com::InstallPercent::kIdle),
                                                                                                      "open file failed",
                                                                                                      ErrorCode::FilePathInvalid);
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
            stsId = StsId::kCancelling;
        }
    }

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmTransferStartRes>(result));
    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::ucmTransferData(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmTransferDataReq* const ucmTransferDataReq = dynamic_cast<UcmTransferDataReq*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == ucmTransferDataReq) {
        Log_Error(m_paraRef.log) << "ucmTransferDataReq is null";
        return getPhaseId();
    }

    StsId stsId{StsId::kWorking};
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};

    auto& vec = ucmTransferDataReq->getData();
    UInt64 blockCounter = ucmTransferDataReq->getBlockCounter();
    // check the block counter
    const BlockCounterCheckedResult counterResult = judgeBlockCounter(blockCounter);
    if (counterResult == BlockCounterCheckedResult::kExpected) {
        incExpectedBlockCounter();
        /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
        std::ignore = m_stream.write(reinterpret_cast<const char*>(vec.data()), static_cast<std::streamsize>(vec.size()));
        if (!m_stream.good()) {
            Log_Error(m_paraRef.log) << "ucmTransferData stream not good";
            resCode = swupdate::com::ErrorCode::TransferFailed;
            stsId = StsId::kCancelling;
        }
    }
    else if (counterResult == BlockCounterCheckedResult::kDuplicated) {
        // it is OK to receive duplicate blockCounter, just skip the data.
        Log_Info(m_paraRef.log) << "duplicated blockCounter " << blockCounter;
    }
    else {
        Log_Error(m_paraRef.log) << "block counter error " << blockCounter;
        resCode = swupdate::com::ErrorCode::TransferFailed;
        stsId = StsId::kCancelling;
    }

    if (stsId == StsId::kCancelling) {
        std::unique_ptr<FuncUpdateResultInd> updateResult = std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kTransferFailed,
                                                                                                  static_cast<UInt8>(swupdate::com::InstallPercent::kIdle),
                                                                                                  "stream write failed",
                                                                                                  resCode);
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(updateResult));
    }

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::unique_ptr<UcmTransferDataRes> resMsg = std::make_unique<UcmTransferDataRes>(stsId == StsId::kWorking);
    resMsg->setErrCode(resCode);
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::move(resMsg));

    return changeSts(stsId);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
PhaseId CampaignPhaseSwp::ucmTransferExit(Message& msg)
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const UcmTransferExitReq* const ucmTransferExitReq = dynamic_cast<UcmTransferExitReq*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == ucmTransferExitReq) {
        Log_Error(m_paraRef.log) << "ucmTransferExitReq is null";
        return getPhaseId();
    }

    // INFO: always success
    m_stream.close();

    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmTransferExitRes>());

    //notifyProgress(10u, swupdate::com::UpgradeResultType::kInstalling);
    constexpr StsId stsId{StsId::kDone};
    return changeSts(stsId);
}

PhaseId CampaignPhaseSwp::ucmGetUpgradeResult(const Message& msg) const
{
    OtaPersistence::UCM_State state = OtaPersistence::getUcmState(m_paraRef.persistence, OtaPersistence::UCM_State::kTransferring);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    m_event.sendEvent(msg.getSeqId(), EventId::EventUcmProvider, std::make_unique<UcmGetUpgradeResultRes>(state));
    return getPhaseId();
}

Bool CampaignPhaseSwp::prepareDir() const
{
    // Create work dir, clean up first
    Log_Info(m_paraRef.log) << "Creating work dir...";

    String baseDir = ota_paths::BASE_DIR;
    String ucmDir = ota_paths::UCM_DIR;
    String workDir = ota_paths::UCM_WORK_DIRECTORY;
    if (!swupdate::utl::dirExists(baseDir)) {
        Log_Info(m_paraRef.log) << "Creating base dir " << baseDir;
        if (!swupdate::utl::createDir(baseDir)) {
            Log_Error(m_paraRef.log) << "Failed to create base dir " << baseDir;
            return false;
        }
    }
    if (swupdate::utl::dirExists(ucmDir)) {
        Log_Info(m_paraRef.log) << ucmDir << " exists, remove it";
        //deleteAllFiles() cannot remove non-empty directory, use std::filesystem::remove_all() instead
        std::error_code ec;
        std::filesystem::remove_all(ucmDir.c_str(), ec);
        // coco begin validated: unit test can not simulate error in filesystem.
        if (ec) {
            Log_Error(m_paraRef.log) << "failed to remove dir: " << ucmDir << ", ec=" << ec.message();
            return false;
        }
        // coco end    
    }
    if (!swupdate::utl::createDir(ucmDir)) {
        Log_Error(m_paraRef.log) << "can not create dir " << ucmDir;
        return false;
    }
    if (!swupdate::utl::createDir(workDir)) {
        Log_Error(m_paraRef.log) << "can not create dir " << workDir;
        return false;
    }
    return true;
}

void CampaignPhaseSwp::incExpectedBlockCounter()
{
    m_expectedBlockCounter++;
}

CampaignPhaseSwp::BlockCounterCheckedResult CampaignPhaseSwp::judgeBlockCounter(UInt64 blockCounter) const
{
    if (blockCounter == m_expectedBlockCounter) {
        return BlockCounterCheckedResult::kExpected;
    }
    else {
        const UInt64 lastBlockCounter = m_expectedBlockCounter - 1;
        if (blockCounter == lastBlockCounter) {
            return BlockCounterCheckedResult::kDuplicated;
        }
    }
    return BlockCounterCheckedResult::kNotContinuous;
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
