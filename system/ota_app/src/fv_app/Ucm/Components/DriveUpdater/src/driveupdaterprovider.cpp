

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

/// @file         src/app/Ucm/Components/DriveUpdater/driveupdaterprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <fstream>
#include "driveupdaterprovider.hpp"
#include "message_ucm.hpp"
#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "fileUtility.hpp"

#include "ucmpath.hpp"
#include "jsonHelper.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// PRQA S 2323, 3400, 3722 EOF # 2323 overriding virtual function; 3400 use of potentially null pointer; 3722 implicit type conversion

namespace bosch
{
namespace bsw
{
namespace ucm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

DriveUpdaterProvider::DriveUpdaterProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr), "DuProvider")
    , std::enable_shared_from_this<DriveUpdaterProvider>{}
    , m_paraRef{paraRef}
    , m_driveUpdate{paraRef}
    , m_endPercent{false}
{
    Log_Debug(m_paraRef.log) << "create DriveUpdaterProvider";
    registerEventCallback(MsgId::kFuncStartUpdating, std::bind(&DriveUpdaterProvider::fmProcessSwPackage, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncStartActivating, std::bind(&DriveUpdaterProvider::fmStartActivating, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncStartFinishing, std::bind(&DriveUpdaterProvider::fmStartFinishing, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncCancelAsRevert, std::bind(&DriveUpdaterProvider::fmRevert, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncCancelAsRollback, std::bind(&DriveUpdaterProvider::fmRollback, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kVmStateInit, std::bind(&DriveUpdaterProvider::vmStateInit, this, std::placeholders::_1));
    // registerEventCallback(MsgId::kVmStateDeinit, std::bind(&DriveUpdaterProvider::vmStateDeinit, this, std::placeholders::_1));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DriveUpdaterProvider::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DriveUpdaterProvider::stop()
{
    stopUpgradeThread();
    EventService::stop();
    m_endPercent = true;
    Log_Debug(m_paraRef.log) << "stop";
}

void DriveUpdaterProvider::stopUpgradeThread()
{
    if (m_upgrading.joinable()) {
        Log_Info(m_paraRef.log) << "stop m_upgrading";
        m_upgrading.join();
        Log_Info(m_paraRef.log) << "stop m_upgrading done";
    }
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DriveUpdaterProvider::fmProcessSwPackage(Message& msg)
{
    if (msg.getMsgId() != MsgId::kFuncStartUpdating) {
        Log_Error(m_paraRef.log) << "not FuncStartUpdatingReq message";
        return;
    }

    const FuncStartUpdatingReq* const rmsg = static_cast<FuncStartUpdatingReq*>(&msg);
    {
        const ArtifactType artifactType = rmsg->getArtifact().artifactType;
        const String zipPath = rmsg->getParaZipPath();  // use the m_paraZipPath to pass soc zip path
        // loop to notify install progress every 10 seconds
        m_endPercent = false;
        // coco begin validated: detached progress-polling thread with 10s sleep; cannot be deterministically controlled in UT due to asynchronous lifecycle
        Thread([this]() {
            bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("DUProcess");
            UInt8 lastPercent = 0;
            UInt8 currentPercent = 0;
            while (!m_endPercent) {
                currentPercent = static_cast<UInt8>(m_driveUpdate.getProgress());
                if (currentPercent != lastPercent) {
                    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmInstall, currentPercent);
                    notifyProgress();
                    lastPercent = currentPercent;
                }
                if (currentPercent >= 100) {
                    break;
                }
                std::this_thread::sleep_for(std::chrono::seconds(10));
            }
        }).detach();
        // coco end
        stopUpgradeThread();
        const auto seqId = rmsg->getSeqId();
        // coco begin validated: deploy thread calls DriveUpdate::deploy, setNextBootChain, storeDeployChain with real boot chain operations; thread lifecycle depends on deployment duration incompatible with UT timing
        m_upgrading = std::thread([this, artifactType, zipPath, seqId]() {
            Bool ret = true;
            swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
            bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("deploy");
            // for test easily
            if (OtaPersistence::getDeployFailedForTestFlag(m_paraRef.persistence, 0)) {
                Log_Warn(m_paraRef.log) << "return deploy false for revert test ...";
                createInactiveBootChainUnavailableFile();
                ret = false;
                resCode = swupdate::com::ErrorCode::DeployFailed;
            }
            else {
                removeInactiveBootChainUnavailableFileIfExists();
                ret = m_driveUpdate.deploy(zipPath);
                if (ret) {
                    Log_Info(m_paraRef.log) << "deploy succeed";
                    // for test easily
                    if (OtaPersistence::getSetNextBootChainFailedForTestFlag(m_paraRef.persistence, 0)) {
                        Log_Warn(m_paraRef.log) << "return setNextBootChain false for revert test ...";
                        ret = false;
                        resCode = swupdate::com::ErrorCode::SetNextBootChainFailed;
                    }
                    else {
                        ret = m_driveUpdate.setNextBootChain(DriveUpdate::BootChainType::kSetInactive);
                        if (ret) {
                            Log_Info(m_paraRef.log) << "set next boot chain succeed";
                            m_driveUpdate.storeDeployChain();
                        }
                        else {
                            Log_Error(m_paraRef.log) << "set next boot chain failed";
                            resCode = swupdate::com::ErrorCode::SetNextBootChainFailed;
                        }
                    }
                }
                else {
                    Log_Error(m_paraRef.log) << "deploy failed";
                    resCode = swupdate::com::ErrorCode::DeployFailed;
                    // create flag file when deploy failed
                    createInactiveBootChainUnavailableFile();
                }
            }
            std::unique_ptr<FuncStartUpdatingRes> resMsg = std::make_unique<FuncStartUpdatingRes>(seqId, artifactType, ret); // PRQA S 4126 # ret is checked after each assignment above
            resMsg->setErrCode(resCode);
            m_event.sendEvent(EventId::EventFunctionManager, std::move(resMsg));
            m_endPercent = true;
        });
        // coco end
    }
}

bool DriveUpdaterProvider::isCloneRequired() const
{
    UInt16 enableClone = 0;
    enableClone = OtaPersistence::getEnableClone(m_paraRef.persistence, 0);
    return static_cast<bool>(enableClone);
}

bool DriveUpdaterProvider::isRollbackEnable() const
{
    UInt16 enableRollback = 0;
    enableRollback = OtaPersistence::getEnableRollback(m_paraRef.persistence, 0);
#ifdef TEST_ENABLE_ROLLBACK
    Log_Warn(m_paraRef.log) << "return enable rollback true for revert test ...";
    enableRollback = 1;
#endif
    return static_cast<bool>(enableRollback);
}

void DriveUpdaterProvider::notifyProgress()
{
    UInt8 progress = m_paraRef.dataMgr->getProgress();
    swupdate::com::UpgradeResultType result = m_paraRef.dataMgr->getUpgradeResult();
    swupdate::com::ErrorCode errorCode = m_paraRef.dataMgr->getErrorCode();
    Log_Trace(m_paraRef.log) << "progress:" << static_cast<UInt32>(progress) << " result:" << static_cast<UInt32>(result) << " code: " << static_cast<UInt32>(errorCode);

    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    getEvent().sendEvent(swupdate::com::kNewSeqId, EventId::EventUcmProvider, std::make_unique<UcmUpgradeResultNotify>(result, errorCode, progress));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DriveUpdaterProvider::fmStartActivating(Message& msg)
{
    STUB;
    if (msg.getMsgId() != MsgId::kFuncStartActivating) {
        Log_Error(m_paraRef.log) << "not FuncStartActivatingReq message";
        return;
    }
    const FuncStartActivatingReq* const rmsg = static_cast<FuncStartActivatingReq*>(&msg);

    Bool ret = true;
    swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
    // for test easily
    if (OtaPersistence::getActivateFailedForTestFlag(m_paraRef.persistence, 0)) {
        Log_Warn(m_paraRef.log) << "return activate false for rollback test ...";
        ret = false;
    }
    else {
        ret = m_driveUpdate.checkDeploy();
        if (ret) {
            Log_Info(m_paraRef.log) << "last deploy succeed";
            // for test easily
            if (OtaPersistence::getSetDefaultBootChainFailedForTestFlag(m_paraRef.persistence, 0)) {
                Log_Warn(m_paraRef.log) << "return setDefaultBootChain false for rollback test ...";
                ret = false;
                resCode = swupdate::com::ErrorCode::SetDefaultBootChainFailed;
            }
            else {
                // only set default boot chain in activating process
                // ret = m_driveUpdate.setDefaultBootChain(DriveUpdate::BootChainType::kSetActive);
                // if (!ret) {
                //     resCode = swupdate::com::ErrorCode::SetDefaultBootChainFailed;
                // }
            }
        }
        else {
            Log_Error(m_paraRef.log) << "boot chain error";
            resCode = swupdate::com::ErrorCode::ExchangeBootChainFailed;
        }
    }
    std::unique_ptr<FuncStartActivatingRes> resMsg = std::make_unique<FuncStartActivatingRes>(rmsg->getArtifact().artifactType, ret);
    resMsg->setErrCode(resCode);
    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DriveUpdaterProvider::fmStartFinishing(Message& msg)
{
    STUB;
    if (msg.getMsgId() != MsgId::kFuncStartFinishing) {
        Log_Error(m_paraRef.log) << "not FuncStartFinishingReq message";
        return;
    }
    const FuncStartFinishingReq* const rmsg = static_cast<FuncStartFinishingReq*>(&msg);
    const ArtifactType artifactType = rmsg->getArtifact().artifactType;
    // for test easily
    if (OtaPersistence::getCloneFailedForTestFlag(m_paraRef.persistence, 0)) {
        Log_Warn(m_paraRef.log) << "return clone failed for rollback test ...";
        createInactiveBootChainUnavailableFile();
        const SeqId seqId = rmsg->getSeqId();
        this->getEvent().sendEvent(seqId, EventId::EventFunctionManager, std::make_unique<FuncStartFinishingRes>(artifactType, false));
        return;
    }
    Bool isClone = isCloneRequired();
    Log_Debug(m_paraRef.log) << "isClone: " << isClone;

    stopUpgradeThread();
    const SeqId seqId = rmsg->getSeqId();
    // coco begin validated: clone thread calls DriveUpdate::clone with real boot chain A/B operations; thread lifecycle depends on clone duration incompatible with UT timing
    m_upgrading = std::thread([this, seqId, artifactType, isClone]() {
        swupdate::com::ErrorCode resCode{swupdate::com::ErrorCode::Ok};
        bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("clone");
        // should not have flag file, just in case.
        removeInactiveBootChainUnavailableFileIfExists();
        Bool ret = true;
        if (isClone) {
            // clone() update A/B bootChain
            ret = this->m_driveUpdate.clone();
        }
        // For J6B, confirmed with Horizon, no need perform back up for back partitions
        // if (ret) {
        //     // we need to update norflash bak
        //     Log_Info(m_paraRef.log) << "updating nor flash back partitions";
        //     ret = this->m_driveUpdate.updateNorFlashBak();
        // }

        if (!ret) {
            resCode = swupdate::com::ErrorCode::CloneFailed;
            // create flag file when clone failed
            createInactiveBootChainUnavailableFile();
        }
        std::unique_ptr<FuncStartFinishingRes> resMsg = std::make_unique<FuncStartFinishingRes>(artifactType, ret);
        resMsg->setErrCode(resCode);
        this->getEvent().sendEvent(seqId, EventId::EventFunctionManager, std::move(resMsg));
    });
    // coco end
}

// revert the processing of software package by cloning active software to inactive software
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DriveUpdaterProvider::fmRevert(Message& msg)
{
    STUB;
    if (msg.getMsgId() != MsgId::kFuncCancelAsRevert) {
        Log_Error(m_paraRef.log) << "not FuncCancelAsRevertReq message";
        return;
    }
    const FuncCancelAsRevertReq* const rmsg = static_cast<FuncCancelAsRevertReq*>(&msg);

    Log_Info(m_paraRef.log) << "revert next boot chain to current active bootchain";
    bool ret = m_driveUpdate.setNextBootChain(DriveUpdate::BootChainType::kSetActive);

    // for test easily
    if (OtaPersistence::getRevertFailedForTestFlag(m_paraRef.persistence, 0)) {
        Log_Warn(m_paraRef.log) << "return revert false for revert test ...";
        createInactiveBootChainUnavailableFile();
        ret = false;
    }

    const ArtifactType artifactType = rmsg->getArtifact().artifactType;
    if (ret) {
        if (isRollbackEnable()) {
            Log_Info(m_paraRef.log) << "revert software by cloning current image ...";
            const SeqId seqId = rmsg->getSeqId();
            // coco begin validated: detached revert thread with 2s sleep and DriveUpdate::revert boot chain operations; cannot be deterministically controlled in UT
            Thread([this, seqId, artifactType]() {
                bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("revert");
                // add this delay for slog2 finish logging
                std::this_thread::sleep_for(std::chrono::seconds(2));
                Log_Info(m_paraRef.log) << "wait 2s, start revert";
                removeInactiveBootChainUnavailableFileIfExists();
                const Bool rs = m_driveUpdate.revert();
                if (!rs) {
                    Log_Error(m_paraRef.log) << "revert failed " << static_cast<Int32>(FuncCancelAsRevertRes::RevertResultType::kCloneError);
                    // create flag file when revert failed
                    createInactiveBootChainUnavailableFile();
                    this->getEvent().sendEvent(seqId, EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(artifactType, FuncCancelAsRevertRes::RevertResultType::kCloneError));
                }
                else {
                    Log_Info(m_paraRef.log) << "revert succeed";
                    this->getEvent().sendEvent(seqId, EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(artifactType, FuncCancelAsRevertRes::RevertResultType::kSucceed));
                }
            }).detach();
            // coco end
        }
        else {
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(artifactType, FuncCancelAsRevertRes::RevertResultType::kSucceed));
        }
    }
    else {
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertRes>(artifactType, FuncCancelAsRevertRes::RevertResultType::kSetNextBootChainError));
    }
}

// rollback the action of activating boot chain(fmStartActivating)
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void DriveUpdaterProvider::fmRollback(Message& msg)
{
    STUB;
    if (msg.getMsgId() != MsgId::kFuncCancelAsRollback) {
        Log_Error(m_paraRef.log) << "not FuncCancelAsRollbackReq message";
        return;
    }
    const FuncCancelAsRollbackReq* const rmsg = static_cast<FuncCancelAsRollbackReq*>(&msg);
    FuncCancelAsRollbackRes::RollbackResultType rollbackRs{FuncCancelAsRollbackRes::RollbackResultType::kSucceed};
    const ArtifactType artifactType = rmsg->getArtifact().artifactType;
    // for test easily
    if (OtaPersistence::getRollbackFailedForTestFlag(m_paraRef.persistence, 0)) {
        Log_Warn(m_paraRef.log) << "return rollback false for rollback test ...";
        rollbackRs = FuncCancelAsRollbackRes::RollbackResultType::kSetNextBootChainError;
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRollbackRes>(artifactType, rollbackRs));
        return;
    }

    if (isRollbackEnable()) {
        // (1) set next boot chain to non installed chain
        // (2) copy back to main for nor flash partitions
        // though m_driveUpdate.revert() also copy back to main, that is OK for copying twice, for the case that we activate succeed, but Lion triggers Rollback, we need to copy back to main before we starts up from old chain.
        const OtaPersistence::UCM_State state = rmsg->getLastUcmState();
        const DriveUpdate::BootChainType bootChainType = (state == OtaPersistence::UCM_State::kActivateSucceed) ? DriveUpdate::BootChainType::kSetInactive : DriveUpdate::BootChainType::kSetActive;
        Bool ret = m_driveUpdate.setNextBootChain(bootChainType);
        if (ret) {
            Log_Info(m_paraRef.log) << "rollback boot chain succeed";
            ret = m_driveUpdate.updateNorFlashMain();
            if (ret) {
                Log_Info(m_paraRef.log) << "rollback nor flash main partitions succeed";
            }
            else {
                Log_Info(m_paraRef.log) << "rollback nor flash main partitions failed";
                rollbackRs = FuncCancelAsRollbackRes::RollbackResultType::kRollbackNorFlashError;
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "rollback boot chain failed";
            rollbackRs = FuncCancelAsRollbackRes::RollbackResultType::kSetNextBootChainError;
        }
    }
    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRollbackRes>(artifactType, rollbackRs));
}

// void DriveUpdaterProvider::vmStateInit(Message& msg)
// {
//     STUB;
//     const VmStateInitReq* const rmsg = dynamic_cast<VmStateInitReq*>(&msg);
//     if (!rmsg) {
//         Log_Error(m_paraRef.log) << "not VmStateInitReq message";
//         return;
//     }
//     m_driveUpdate.initConn();
//     // always send back true;
//     getEvent().sendEvent(msg.getSeqId(), EventId::EventVmStateRequester, std::make_unique<VmStateInitRes>(ota_const::INIT_COMPONENT_DRIVEUPDATE, true));
// }

// void DriveUpdaterProvider::vmStateDeinit(Message& msg)
// {
//     STUB;
//     const VmStateDeinitReq* const rmsg = dynamic_cast<VmStateDeinitReq*>(&msg);
//     if (!rmsg) {
//         Log_Error(m_paraRef.log) << "not VmStateDeinitReq message";
//         return;
//     }
//     m_driveUpdate.cleanUpConn();
//     // always send back true;
//     getEvent().sendEvent(msg.getSeqId(), EventId::EventVmStateRequester, std::make_unique<VmStateDeinitRes>(ota_const::INIT_COMPONENT_DRIVEUPDATE, true));
// }

void DriveUpdaterProvider::createInactiveBootChainUnavailableFile() const
{
    // create a flag file to tell the calibrationDataFiller process(which takes charge of synchronizing calibration data) that inactive boot chain is damaged
    UInt8 active{};
    String inactiveBootChain{"unknown bootchain"};
    String flagFile = ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE;
    if (m_driveUpdate.getActivateBootChain(static_cast<UInt8&>(active))) {
        inactiveBootChain = (active == 0x00 ? "B" : "A"); // PRQA S 3840 # String literal array-to-pointer decay
    }
    Log_Error(m_paraRef.log) << "bootchain " << inactiveBootChain << " is damaged! Create bootchain unavailable file: " << flagFile;
    // coco begin validated: createPath for /tmp-based flag file path never fails in UT; open failure cannot be triggered on writable /tmp
    if (!swupdate::utl::createPath(flagFile.c_str())) {
        Log_Warn(m_paraRef.log) << "failed to create path for " << flagFile;
        return;
    }
    std::ofstream fs;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    fs.open(flagFile.c_str(), std::ofstream::out | std::ofstream::trunc);
    if(!fs.is_open()){
        Log_Error(m_paraRef.log) << "Failed to open flag file";
        return;
    }
    // coco end
    fs << inactiveBootChain;
    fs.close();
}

void DriveUpdaterProvider::removeInactiveBootChainUnavailableFileIfExists() const
{
    String flagFile = ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE;
    if (swupdate::utl::fileExists(flagFile)) {
        Log_Debug(m_paraRef.log) << "Remove bootchain unavailable file: " << flagFile;
        swupdate::utl::deleteFile(flagFile);
    }
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
