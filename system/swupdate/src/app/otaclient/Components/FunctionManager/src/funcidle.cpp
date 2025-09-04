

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
    static_cast<void>(msg);
    return FuncId::kCampaign;
}
FuncId FuncIdle::daGetInfo(const Message& msg)
{
    static_cast<void>(msg);
    return FuncId::kSync;
}
FuncId FuncIdle::proc(Message& msg)
{
    auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        return m_funcMap[MsgId::kError](msg);
    }
}
FuncId FuncIdle::daUpgradeStart(Message& msg) const
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    DaUpgradeStartReq* reqMsg = dynamic_cast<DaUpgradeStartReq*>(&msg);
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

        String jsonStr = reqMsg->getJsonStr();
        Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(jsonStr.c_str()));
        String packagePath = swupdate::util::json::get(objectPtr, "image_path");
        String targetPkgPath = ota_paths::SW_PACKAGE_PATH;
        Log_Info(m_paraRef.log) << "image_path: " << packagePath;
        // check package exists
        if (!swupdate::utl::fileExists(packagePath)) {
            Log_Error(m_paraRef.log) << "image_path " << packagePath << " not exist!";
            m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::PackageNotExist);
            notifyProgress();
            // next function is still idle
            return FuncId::kIdle;
        }
        swupdate::utl::renameFile(packagePath, targetPkgPath);
        Log_Info(m_paraRef.log) << "move " << packagePath << " to " << targetPkgPath;
        m_pkgMgr->setPackagePath(targetPkgPath);

        String rsaPath = swupdate::util::json::get(objectPtr, "rsa_path");
        String targetRsaPath = ota_paths::RSA_PATH;
        Log_Info(m_paraRef.log) << "rsa: " << rsaPath;
        // do not check rsa exists as we might skip check rsa for test
        swupdate::utl::renameFile(rsaPath, targetRsaPath);
        Log_Info(m_paraRef.log) << "move " << rsaPath << " to " << targetRsaPath;
        String sigPath = ota_paths::SIGNATURE_PATH;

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
        m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::WrongMessageType);
        notifyProgress();
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDaProvider*/, std::make_unique<DaUpgradeStartRes>());
        // next function is still idle
        return FuncId::kIdle;
    }

    return FuncId::kCampaign;
}

FuncId FuncIdle::diagUpgradeStart(Message& msg) const
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    DiagUpgradeStartReq* reqMsg = dynamic_cast<DiagUpgradeStartReq*>(&msg);
    if (nullptr != reqMsg) {
        // response diag provider first, do not block
        m_event.sendEvent(msg.getSeqId(), reqMsg->getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<DiagUpgradeStartRes>());

        m_paraRef.dataMgr->reset();
        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstalling);
        notifyProgress();
        OtaPersistence::setCheckVehicleConditionIndependentlyFlag(m_paraRef.persistence, reqMsg->getCheckVehicleConditionIndependentlyFlag());
        OtaPersistence::setVerifySignIndependentlyFlag(m_paraRef.persistence, reqMsg->getVerifySignIndependentlyFlag());
        OtaPersistence::setRebootIndependentlyAfterUpdateFlag(m_paraRef.persistence, reqMsg->getRebootIndependentlyAfterUpdateFlag());
        OtaPersistence::setRebootAfterActivateFlag(m_paraRef.persistence, reqMsg->getRebootAfterActivateFlag());

        String packagePath = reqMsg->getPackagePath();
        Log_Info(m_paraRef.log) << "packagePath: " << packagePath;
        m_pkgMgr->setPackagePath(packagePath);
    }
    else {
        // error message
        Log_Error(m_paraRef.log) << "not DiagUpgradeStartReq message";
        // XXX send back a message to da provider with error code
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<DiagUpgradeStartRes>());
        // next function is still idle
        return FuncId::kIdle;
    }

    return FuncId::kCampaign;
}

FuncId FuncIdle::stmEnterUpdateMode(Message& msg) const
{
    STUB;
    m_paraRef.dataMgr->setReady(true);
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        StmEnterUpdateModeReq* rmsg = dynamic_cast<StmEnterUpdateModeReq*>(&msg);
        if (rmsg != nullptr) {
            Bool updateFlag = OtaPersistence::getStartUpdateFlag(m_paraRef.persistence, false);
            Bool revertFlag = OtaPersistence::getStartRevertFlag(m_paraRef.persistence, false);
            Bool activateFlag = OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false);
            Log_Info(m_paraRef.log) << "startUpdateFlag: " << updateFlag;
            Log_Info(m_paraRef.log) << "startRevertFlag: " << revertFlag;
            Log_Info(m_paraRef.log) << "startActivateFlag: " << activateFlag;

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
FuncId FuncIdle::stmExitUpdateMode(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    StmExitUpdateModeReq* rmsg = dynamic_cast<StmExitUpdateModeReq*>(&msg);
    if (rmsg != nullptr) {
        m_paraRef.dataMgr->setReady(true);
        Bool campaign = OtaPersistence::getDoingCampaignFlag(m_paraRef.persistence, false);
        Log_Info(m_paraRef.log) << "doing campaign: " << campaign;
        if (!campaign) 
        {
            // if we are not in a campaign, but activate flag is true, that means soc was reset during activating last time, should return failure to user
            // XXX this would not happen for OTA since we do activate in Update mode
            Bool activate = OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false);
            if (activate) {
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(100));
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(100));
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(90));
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
                m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::ActivationFailed);
                m_paraRef.dataMgr->setUpgradeDetailInfo("soc was reset during activation");
                notifyProgress();
                updateFinish();
            }
            else {
                // report the kFinalSucceed for DoIP
                Bool report = OtaPersistence::getReportFinalSucceedFlag(m_paraRef.persistence, false);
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
                    UInt16 otaState = OtaPersistence::getOTAState(m_paraRef.persistence, 0);
                    DaGetResultInd::DaGetResultDef otaResult = upgradeResultType2DaResult(static_cast<swupdate::com::UpgradeResultType>(otaState));
                    if (otaResult == DaGetResultInd::DaGetResultDef::kWriteDone) {
                        m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(100));
                        m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(100));
                        m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(100));
                        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kFinalSucceed);
                        notifyProgress();
                    }
                }
            }
            return FuncId::kIdle;
        }
        else 
        {
            // looks like should never come to here as we do activation in UPDATE mode now
            if (rmsg->getSystemMode() == StmSystemMode::kNormal) {
                return FuncId::kCampaign;
            }
            else {
                Log_Error(m_paraRef.log) << "Exit Update Mode Failed";
                if (OtaPersistence::getSkipUpdateModeCheckForTestFlag(m_paraRef.persistence, false)) {
                    // FIXME it should go into error state when stm status error, currently only for debug, so return kCampaign
                    Log_Warn(m_paraRef.log)
                        << "still going to campaign for test...";
                    return FuncId::kCampaign;
                }
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
                m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::RequestToStmExitFailed);
                m_paraRef.dataMgr->setUpgradeDetailInfo("exit update mode failed");
                notifyProgress();
                updateFinish();
                resetResource();
                return FuncId::kIdle;
            }
        }
    }
    else {
        Log_Warn(m_paraRef.log) << "not StmExitUpdateModeReq msg";
        return FuncId::kIdle;
    }
}

FuncId FuncIdle::daNotifyFinish(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    DaNotifyFinishReq* daNotifyFinishReq = dynamic_cast<DaNotifyFinishReq*>(&msg);
    if (daNotifyFinishReq != nullptr) {
        for (auto const& action : daNotifyFinishReq->getActionList()) {
            if (action == FinishAction::kCleanDTC) {
                m_event.sendEvent(msg.getSeqId(), EventId::EventDiagRequester, std::make_unique<FuncClearDTCReq>());
            }
        }
    }
    else {
        Log_Warn(m_paraRef.log) << "not DaNotifyFinishReq msg";
    }
    m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<DaNotifyFinishRes>());
    return FuncId::kIdle;
}

FuncId FuncIdle::clearDtcRes(const Message& msg) const
{
    // FixME workaround for ota reboot ,only ota there is clear Dtc
    if (m_pkgMgr->getEnableOTAAutoReset()) {
        m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
    }
    return FuncId::kIdle;
}

FuncId FuncIdle::ucmmReset(const Message& msg) const
{
    static_cast<void>(msg);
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
}

FuncId FuncIdle::diagRequestFile(const Message& msg) const
{
    static_cast<void>(msg);
    return FuncId::kDownload;
}

FuncId FuncIdle::diagGetActiveBootChain(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    DiagGetActiveBootChainReq* msgReq = dynamic_cast<DiagGetActiveBootChainReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not DiagGetActiveBootChainReq message";
    }
    else {
        m_event.sendEvent(msg.getSeqId(), EventId::EventBootChainProvider,
                          std::make_unique<FuncGetActiveBootChainReq>(ModuleGetActiveBootChainType::kDiagProvider));
    }
    return FuncId::kIdle;
}

FuncId FuncIdle::daGetActiveBootChain(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    DaGetActiveBootChainReq* msgReq = dynamic_cast<DaGetActiveBootChainReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not DaGetActiveBootChainReq message";
    }
    else {
        m_event.sendEvent(msg.getSeqId(), EventId::EventBootChainProvider,
                          std::make_unique<FuncGetActiveBootChainReq>(ModuleGetActiveBootChainType::kDaProvider));
    }
    return FuncId::kIdle;
}

FuncId FuncIdle::daChangeBootChain(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    DaChangeBootChainReq* msgReq = dynamic_cast<DaChangeBootChainReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not DaChangeBootChainReq message";
    }
    else {
        m_event.sendEvent(msg.getSeqId(), EventId::EventBootChainProvider, std::make_unique<FuncChangeBootChainReq>());
    }
    return FuncId::kIdle;
}

FuncId FuncIdle::daRebootSystem(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    DaRebootReq* msgReq = dynamic_cast<DaRebootReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not DaRebootReq message";
    }
    else {
        Log_Info(m_paraRef.log) << "Da request reboot";
        m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
        m_event.sendEvent(msg.getSeqId(), EventId::EventDaProvider, std::make_unique<DaRebootRes>());
    }
    return FuncId::kIdle;
}

FuncId FuncIdle::daNotifyResult(Message& msg) const
{
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    DaNotifyResultReq* rmsg = dynamic_cast<DaNotifyResultReq*>(&msg);
    if (rmsg == nullptr) {
        Log_Error(m_paraRef.log) << "not DaNotifyResultReq message";
    }
    else {
        /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
        UInt16 otaState = OtaPersistence::getOTAState(m_paraRef.persistence, 0);
        UInt16 otaErrorCode = OtaPersistence::getOTAErrorCode(m_paraRef.persistence, 0);
        DaGetResultInd::DaGetResultDef daResult = upgradeResultType2DaResult(static_cast<swupdate::com::UpgradeResultType>(otaState));
        DaGetResultInd::DaInstallErrorCode daInstallErrorCode = daResult2InstallErrorCode(daResult, static_cast<swupdate::com::ErrorCode>(otaErrorCode));
        if (rmsg->getResult() == daInstallErrorCode) {
            // this result has been notified to lite-app, clean notify flag
            Log_Info(m_paraRef.log) << "result " << static_cast<Int16>(rmsg->getResult()) << "(" << DaGetResultInd::str(rmsg->getResult()) << ") has been notified, clean notifyresult flag";
            OtaPersistence::setNeedNotifyResultFlag(m_paraRef.persistence, false);
            if (daResult == DaGetResultInd::DaGetResultDef::kSucceed) {
                // One round update end, reset the state to idle
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kExtract, static_cast<Percent>(0));
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kTransfer, static_cast<Percent>(0));
                m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(0));
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kIdle);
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

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
