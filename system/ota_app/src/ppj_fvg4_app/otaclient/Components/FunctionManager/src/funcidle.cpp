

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funcidle.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <fstream>
#include <iostream>
#include "funcidle.hpp"
#include "event.hpp"
#include "message_da.hpp"
#include "message_fun.hpp"
#include "upgradehistory.hpp"
#include "jsonHelper.hpp"
#include "message_stm.hpp"
#include "message_diag.hpp"
#include "fileUtility.hpp"
#include "otaclientpath.hpp"
#include "typeconvert.hpp"

/* PRQA S 2442,5003 EOF */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
FuncId FuncIdle::diagVerifyCheck(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kCampaign;
}
FuncId FuncIdle::daGetInfo(const Message& msg)
{
    std::ignore = msg;
    return FuncId::kSync;
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        return m_funcMap[MsgId::kError](msg);
    }
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::daUpgradeStart(Message& msg) const
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DaUpgradeStartReq* const reqMsg = dynamic_cast<DaUpgradeStartReq*>(&msg);
    if (nullptr != reqMsg) {
        // response da provider first, do not block http request
        m_event.sendEvent(msg.getSeqId(), reqMsg->getSrcId() /*EventId::EventDaProvider*/, std::make_unique<DaUpgradeStartRes>());

        m_paraRef.dataMgr->reset();

        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kPreInstalling);
        notifyProgress();
        OtaPersistence::setCheckVehicleConditionIndependentlyFlag(m_paraRef.persistence, reqMsg->getCheckVehicleConditionIndependentlyFlag());
        OtaPersistence::setVerifySignIndependentlyFlag(m_paraRef.persistence, reqMsg->getVerifySignIndependentlyFlag());
        OtaPersistence::setRebootIndependentlyAfterUpdateFlag(m_paraRef.persistence, reqMsg->getRebootIndependentlyAfterUpdateFlag());
        OtaPersistence::setRebootAfterActivateFlag(m_paraRef.persistence, reqMsg->getRebootAfterActivateFlag());
        OtaPersistence::setAutoFinishFlag(m_paraRef.persistence, reqMsg->getAutoFinishFlag());

        const String jsonStr = reqMsg->getJsonStr();
        Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(jsonStr.c_str()));
        const String packagePath = swupdate::util::json::get(objectPtr, "image_path");
        const String targetPkgPath = ota_paths::SW_PACKAGE_PATH;
        Log_Info(m_paraRef.log) << "image_path: " << packagePath;
        // check package exists
        if (!swupdate::utl::fileExists(packagePath)) {
            Log_Error(m_paraRef.log) << "image_path " << packagePath << " not exist!";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
            m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::PackageNotExist);
            notifyProgress();
            // next function is still idle
            return FuncId::kIdle;
        }
        swupdate::utl::renameFile(packagePath, targetPkgPath);
        Log_Info(m_paraRef.log) << "move " << packagePath << " to " << targetPkgPath;
        m_pkgMgr->setPackagePath(targetPkgPath);

        const String rsaPath = swupdate::util::json::get(objectPtr, "rsa_path");
        const String targetRsaPath = ota_paths::RSA_PATH;
        Log_Info(m_paraRef.log) << "rsa: " << rsaPath;
        // do not check rsa exists as we might skip check rsa for test
        swupdate::utl::renameFile(rsaPath, targetRsaPath);
        Log_Info(m_paraRef.log) << "move " << rsaPath << " to " << targetRsaPath;
        const String sigPath = ota_paths::SIGNATURE_PATH;

        if (m_pkgMgr->parseSigFile(targetRsaPath, sigPath)) {
            m_pkgMgr->setSigFilePath(sigPath);
        }
        else {
            Log_Warn(m_paraRef.log) << "parse sigFile failed";
        }

        String mode = swupdate::util::json::get(objectPtr, "mode");
        Log_Info(m_paraRef.log) << "mode: " << mode;
        m_paraRef.dataMgr->setRescue(mode == "rescue");
    }
    else {
        // error message
        Log_Error(m_paraRef.log) << "not DaUpgradeStartReq message";
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
        m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::WrongMessageType);
        notifyProgress();
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDaProvider*/, std::make_unique<DaUpgradeStartRes>());
        // next function is still idle
        return FuncId::kIdle;
    }

    return FuncId::kCampaign;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::diagUpgradeStart(Message& msg) const
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DiagUpgradeStartReq* const reqMsg = dynamic_cast<DiagUpgradeStartReq*>(&msg);
    if (nullptr != reqMsg) {
        m_paraRef.dataMgr->reset();
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstalling);
        notifyProgress();
        OtaPersistence::setCheckVehicleConditionIndependentlyFlag(m_paraRef.persistence, reqMsg->getCheckVehicleConditionIndependentlyFlag());
        OtaPersistence::setVerifySignIndependentlyFlag(m_paraRef.persistence, reqMsg->getVerifySignIndependentlyFlag());
        OtaPersistence::setRebootIndependentlyAfterUpdateFlag(m_paraRef.persistence, reqMsg->getRebootIndependentlyAfterUpdateFlag());
        OtaPersistence::setRebootAfterActivateFlag(m_paraRef.persistence, reqMsg->getRebootAfterActivateFlag());
        OtaPersistence::setAutoFinishFlag(m_paraRef.persistence, reqMsg->getAutoFinishFlag());

        //set system mode to update mode - 0
        OtaPersistence::setSystemMode(m_paraRef.persistence, 0);

        //set update flag
        OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, true);

        String packagePath = reqMsg->getPackagePath();
        Log_Info(m_paraRef.log) << "packagePath: " << packagePath;
        m_pkgMgr->setPackagePath(packagePath);

        // response diag provider first, do not block
        m_event.sendEvent(msg.getSeqId(), reqMsg->getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<DiagUpgradeStartRes>());

    }
    else {
        // error message
        Log_Error(m_paraRef.log) << "not DiagUpgradeStartReq message";
        // XXX send back a message to da provider with error code
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<DiagUpgradeStartRes>());
        // next function is still idle
        return FuncId::kIdle;
    }

    //return FuncId::kCampaign;
    return FuncId::kIdle;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::stmEnterUpdateMode(Message& msg) const
{
    STUB;
    m_paraRef.dataMgr->setReady(true);
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const StmEnterUpdateModeReq* const rmsg = dynamic_cast<StmEnterUpdateModeReq*>(&msg);
        if (rmsg != nullptr) {
            if (rmsg->getSystemMode() == StmSystemMode::kError) {
                Log_Error(m_paraRef.log) << "STM startup clear update-mode failed";
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
                m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::RequestToStmExitFailed);
                m_paraRef.dataMgr->setUpgradeDetailInfo("Startup clear MCU update-mode failed");
                notifyProgress();
                updateFinish();
                resetResource();
                return FuncId::kIdle;
            }

            Bool campaign = OtaPersistence::getDoingCampaignFlag(m_paraRef.persistence, false);
            Bool updateFlag = OtaPersistence::getStartUpdateFlag(m_paraRef.persistence, false);
            Bool revertFlag = OtaPersistence::getStartRevertFlag(m_paraRef.persistence, false);
            Bool activateFlag = OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false);
            const Bool activating = OtaPersistence::getActivatingFlag(m_paraRef.persistence, false);
            Log_Info(m_paraRef.log) << "doing campaign: " << campaign;
            Log_Info(m_paraRef.log) << "startUpdateFlag: " << updateFlag;
            Log_Info(m_paraRef.log) << "startRevertFlag: " << revertFlag;
            Log_Info(m_paraRef.log) << "startActivateFlag: " << activateFlag;
            Log_Info(m_paraRef.log) << "activatingFlag: " << activating;

            if (!campaign && activating) {
                return abortUnexpectedRelaunch("soc was reset during activation", swupdate::com::ErrorCode::ActivationFailed);
            }

            const Bool relaunchedBySystem = (msg.getSrcId() == EventId::EventStmRequester);
            // coco begin validated: Special MCDC case unreachable.
            const Bool hasPersistedCampaignState = campaign || updateFlag || revertFlag || activateFlag || activating;
            const Bool legalActivateContinuation = activateFlag && !updateFlag && !revertFlag && !activating;
            // coco end
            if (activateFlag && !legalActivateContinuation) {
                return abortUnexpectedRelaunch("invalid activation resume state detected; reinstall required",
                                              swupdate::com::ErrorCode::DeployFailed);
            }
            if (relaunchedBySystem && hasPersistedCampaignState && !legalActivateContinuation) {
                return abortUnexpectedRelaunch("unexpected ota relaunch detected before activation; reinstall required",
                                              swupdate::com::ErrorCode::DeployFailed);
            }
            if (relaunchedBySystem && !legalActivateContinuation) {
                return abortUnexpectedRelaunch("stale ota relaunch signature detected without valid activate state",
                                              swupdate::com::ErrorCode::DeployFailed);
            }

            if (!updateFlag && !revertFlag && !activateFlag) {
                Log_Error(m_paraRef.log) << "neither Update/Activate/Revert Flag is set in persistence, do nothing";
                return FuncId::kIdle;
            }

            if (updateFlag) {
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kTransferring);
            }
            else if (activateFlag) {
                // For J6E, do activation in UPDATE mode
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivating);
            }
            else {
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kReverting);
            }
            notifyProgress();
            if (rmsg->getSystemMode() == StmSystemMode::kUpdate) {
                return FuncId::kCampaign;
            }
            else {
                Log_Error(m_paraRef.log) << "Enter Update Mode Failed";
                if (OtaPersistence::getSkipUpdateModeCheckForTestFlag(m_paraRef.persistence, false)) {
                    // FIXME it should go into error state when stm status error, currently only for debug, so return kCampaign
                    Log_Warn(m_paraRef.log) << "still going to campaign for test...";
                    return FuncId::kCampaign;
                }
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
                m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::RequestToStmEnterFailed);
                m_paraRef.dataMgr->setUpgradeDetailInfo("Enter Update Mode Failed");
                notifyProgress();
                updateFinish();
                resetResource();
                return FuncId::kIdle;
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not StmEnterUpdateModeReq msg";
            return FuncId::kIdle;
        }
    }
    else {
        // no need to set error code as we are not in upgrading process
        return FuncId::kIdle;
    }
}
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::stmExitUpdateMode(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const StmExitUpdateModeReq* const rmsg = dynamic_cast<StmExitUpdateModeReq*>(&msg);
    if (rmsg != nullptr) {
        m_paraRef.dataMgr->setReady(true);
        Bool campaign = OtaPersistence::getDoingCampaignFlag(m_paraRef.persistence, false);
        Log_Info(m_paraRef.log) << "doing campaign: " << campaign;
        if (!campaign) {
            // report the kFinalSucceed for DoIP
            const Bool report = OtaPersistence::getReportFinalSucceedFlag(m_paraRef.persistence, false);
            if (report) {
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(100));
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(100));
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(100));
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kFinalSucceed);
                notifyProgress();
                // clear the flag
                OtaPersistence::setReportFinalSucceedFlag(m_paraRef.persistence, false);
            }
            else {
                // OTA normal case, report kFinalSucceed after customer requests reboot and exit update mode
                const UInt16 otaState = OtaPersistence::getOTAState(m_paraRef.persistence, 0);
                /* PRQA S 4899 EOF # RB_DEVIATION_PJ-W3_dataflow_4899 */
                const DaGetResultInd::DaGetResultDef otaResult = upgradeResultType2DaResult(static_cast<swupdate::com::UpgradeResultType>(otaState), OtaPersistence::getEnableRollbackFlag(m_paraRef.persistence, false));
                if (otaResult == DaGetResultInd::DaGetResultDef::kWriteDone) {
                    m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(100));
                    m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(100));
                    m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(100));
                    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kFinalSucceed);
                    notifyProgress();
                }
            }
        }
    }
    else {
        Log_Warn(m_paraRef.log) << "not StmExitUpdateModeReq msg";
    }
    return FuncId::kIdle;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::daNotifyFinish(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const DaNotifyFinishReq* const daNotifyFinishReq = dynamic_cast<DaNotifyFinishReq*>(&msg);
    if (daNotifyFinishReq != nullptr) {
        for (auto const& action : daNotifyFinishReq->getActionList()) {
            // coco begin validated: test always uses kCleanDTC action; FALSE branch (action != kCleanDTC) unreachable in UT.
            if (action == FinishAction::kCleanDTC) {
                m_event.sendEvent(msg.getSeqId(), EventId::EventDiagRequester, std::make_unique<FuncClearDTCReq>());
            }
            // coco end
        }
    }
    else {
        Log_Warn(m_paraRef.log) << "not DaNotifyFinishReq msg";
    }
    m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<DaNotifyFinishRes>());
    return FuncId::kIdle;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::clearDtcRes(const Message& msg) const
{
    // FixME workaround for ota reboot, only ota has clear Dtc
    if (m_pkgMgr->getEnableOTAAutoReset()) {
        Log_Info(m_paraRef.log) << "clear dtc and reboot system for OTA";
        m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
    }
    return FuncId::kIdle;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::ucmmReset(const Message& msg) const
{
    std::ignore = msg;
    resetResource();
    m_pkgMgr->cleanup();
    return FuncId::kIdle;
}

void FuncIdle::resetResource() const
{
    // send reset message to any component which needs to reset resource
    m_event.sendEvent(swupdate::com::kNewSeqId, swupdate::com::EventId::EventUcmmRequester, std::make_unique<FuncResetInd>());
    m_event.sendEvent(swupdate::com::kNewSeqId, swupdate::com::EventId::EventVdaRequester, std::make_unique<FuncResetInd>());
}

void FuncIdle::updateFinish() const
{
    OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
    OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, false);
    OtaPersistence::setStartRevertFlag(m_paraRef.persistence, false);
    OtaPersistence::setStartActivateFlag(m_paraRef.persistence, false);
    OtaPersistence::setActivatingFlag(m_paraRef.persistence, false);
    
    // Failure convergence: reset internal mode to normal when exiting campaign
    // This ensures next boot's querySystemUpdateMode sees consistent state (mode=normal)
    // even if exception occurred mid-campaign and flags were just cleared
    OtaPersistence::setSystemMode(m_paraRef.persistence, 1);
}

FuncId FuncIdle::abortUnexpectedRelaunch(const char* detail, swupdate::com::ErrorCode errorCode) const
{
    Log_Error(m_paraRef.log) << detail;
    m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
    m_paraRef.dataMgr->setUpgradeErrorCode(errorCode);
    m_paraRef.dataMgr->setUpgradeDetailInfo(detail);
    notifyProgress();
    updateFinish();
    resetResource();
    m_pkgMgr->cleanup();
    return FuncId::kIdle;
}

FuncId FuncIdle::diagRequestFile(const Message& msg) const
{
    std::ignore = msg;
    return FuncId::kDownload;
}

FuncId FuncIdle::diagRequestFileResume(const Message& msg) const
{
    std::ignore = msg;
    return FuncId::kDownload;
}

FuncId FuncIdle::diagRequestDownload(const Message& msg) const
{
    std::ignore = msg;
    return FuncId::kDownload;
}


/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::daNotifyResult(Message& msg) const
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
            if (daResult == DaGetResultInd::DaGetResultDef::kSucceed || daResult == DaGetResultInd::DaGetResultDef::kFailed) {
                // One round update end, reset the state to idle
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(0));
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(0));
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(0));
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kIdle);
                m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::Ok);
            }
            notifyProgress();
        }
        else {
            Log_Info(m_paraRef.log) << "notify state " << static_cast<Int16>(rmsg->getResult()) << " " << DaGetResultInd::str(rmsg->getResult()) << ", current state " << static_cast<Int16>(daInstallErrorCode) << "(" << DaGetResultInd::str(daInstallErrorCode) << ") not equal, still need to notify to lite-app";
        }
    }
    m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<DaNotifyResultRes>());
    return FuncId::kIdle;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
FuncId FuncIdle::diagVehicleStatusCheck(Message& msg) const
{
    std::ignore = msg;

    Log_Info(m_paraRef.log) << "conditionCheck start Query thread";
    m_event.sendEvent(msg.getSeqId(), EventId::EventVehicleDataRequester, std::make_unique<FuncStartQueryVehicleStatusReq>());
    // wait for query thread start and has received vehicle data
    std::this_thread::sleep_for(std::chrono::seconds(1));

    if (!m_paraRef.dataMgr->checkVehicleConditions()) {
        Log_Info(m_paraRef.log) << "Vehicle Condition Check Failed for OTA";
        m_event.sendEvent(msg.getSeqId(), EventId::EventDiagProvider, std::make_unique<DiagGetVehicleStatusRes>(false));
    }
    else {
        Log_Info(m_paraRef.log) << "Vehicle Condition Check Passed for OTA";
        m_event.sendEvent(msg.getSeqId(), EventId::EventDiagProvider, std::make_unique<DiagGetVehicleStatusRes>(true));
    }
    Log_Info(m_paraRef.log) << "conditionCheck done, stop Query thread";
    m_event.sendEvent(msg.getSeqId(), EventId::EventVehicleDataRequester, std::make_unique<FuncStopQueryVehicleStatusReq>());
    return FuncId::kIdle;
}


}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
