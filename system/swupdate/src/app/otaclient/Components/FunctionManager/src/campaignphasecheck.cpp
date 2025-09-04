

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

/// @file         src/app/otaclient/Components/FunctionManager/campaignphasecheck.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "campaignphasecheck.hpp"
#include "logcontextcapturer.hpp"
#include "event.hpp"
#include "message_fun.hpp"
#include "message_diag.hpp"
#include "message_security.hpp"
#include "message_da.hpp"
#include "otaclientpath.hpp"
#include "timehelper.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;

/* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
/* PRQA S 4055 EOF # RB_DEVIATION_PJ-W3_qacpp_4055 */
CampaignPhaseCheck::CampaignPhaseCheck(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
    : CampaignPhaseBase(paraRef, PhaseId::kCheck, event)
    , m_pkgMgr{pkgMgr}
{
    Log_Trace(m_paraRef.log) << "create CampaignPhaseCheck";
    // don't set upgrade result here, it would break the revert case
    //m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kInstalling);
    //notifyProgress();
}

PhaseId CampaignPhaseCheck::changeSts(const CampaignPhaseCheck::StsId stsId)
{
    PhaseId phaseid{getPhaseId()};
    Log_Trace(m_paraRef.log) << "CampaignPhaseCheck::changeSts " << m_stsId << "=>" << stsId;
    m_stsId = stsId;
    if (m_phaseIdMap.count(stsId) != 0) {
        phaseid = m_phaseIdMap[stsId];
    }
    else {
        phaseid = getPhaseId();
    }
    return phaseid;
}

PhaseId CampaignPhaseCheck::proc(Message& msg)
{
    auto msgId = msg.getMsgId();
    auto funcMap = m_stsMap[m_stsId];
    Log_Debug(m_paraRef.log) << "CampaignPhaseCheck::proc : " << msgId << " " << m_stsId;
    if (funcMap.count(msgId) != 0UL) {
        return funcMap[msgId](msg);
    }
    else {
        return funcMap[MsgId::kError](msg);
    }
}

PhaseId CampaignPhaseCheck::daUpgradeStart(const Message& msg)
{
    StsId stsId{StsId::kChecking};
    // check version for OTA: not check by default
    Bool needCheck = OtaPersistence::getVersionCheckSwitchFlag(m_paraRef.persistence, false);
    if (needCheck) {
        Log_Trace(m_paraRef.log) << "version check";
        m_event.sendEvent(msg.getSeqId(), EventId::EventVariantRequester, std::make_unique<FuncGetVariantInfoReq>(DID_ECU_SOFTWARE_VERION_NUMBER));
    }
    else {
        return vehicleStatusCheckReq(msg);
    }
    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::diagUpgradeStart(const Message& msg)
{
    // no need to check version for DOIP: we support downgrade for DOIP
    return vehicleStatusCheckReq(msg);
}

PhaseId CampaignPhaseCheck::vehicleStatusCheckReq(const Message& msg)
{
#if 1
    StsId stsId{StsId::kChecking};

    //notifyProgress();

    Log_Trace(m_paraRef.log) << "conditionCheck - xbxb - skip this step for FM testing";
    //xbxb ignore vehicle data checking
    //m_event.sendEvent(msg.getSeqId(), EventId::EventVehicleDataRequester, std::make_unique<FuncStopQueryVehicleStatusReq>());
    // wait for query thread has received vehicle data and stop thread
    std::this_thread::sleep_for(std::chrono::seconds(2));
    m_event.sendEvent(msg.getSeqId(), EventId::EventVehicleDataRequester, std::make_unique<FuncGetVehicleStatusReq>());

    return changeSts(stsId);

#else

    // xbxb test trigger update without ECU reset
    StsId stsId{StsId::kIdle};

    notifyProgress();

    Log_Trace(m_paraRef.log) << "xbxb send FuncStartVehiclePackageReq";
    m_event.sendEvent(msg.getSeqId(), EventId::EventVehicleDataRequester, std::make_unique<FuncStopQueryVehicleStatusReq>());
    // wait for query thread has received vehicle data and stop thread
    std::this_thread::sleep_for(std::chrono::seconds(2));
    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartVehiclePackageReq>());

    return changeSts(stsId);

#endif


}

PhaseId CampaignPhaseCheck::getVariantInfoRes(Message& msg)
{
    StsId stsId{StsId::kChecking};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        FuncGetVariantInfoRes* rmsg = dynamic_cast<FuncGetVariantInfoRes*>(&msg);
        if (rmsg == nullptr) {
            Log_Warn(m_paraRef.log) << "not FuncGetVariantInfoRes msg";
            stsId = StsId::kCancelling;
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "Version Check error", ErrorCode::VersionCheckFailed));
        }
        else {
            String boardSoftwareVersion = rmsg->getSoftwareVersionNumber();
            if (m_pkgMgr->checkEcuSoftwareVer(boardSoftwareVersion)) {
                Log_Info(m_paraRef.log) << "version check passed";
                // do vehicle status check after version check passed.
                return vehicleStatusCheckReq(msg);
            }
            else {
                stsId = StsId::kCancelling;
                m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "Version Check error", ErrorCode::VersionCheckFailed));
            }
        }
    }
    else {
        Log_Error(m_paraRef.log) << "getVariantInfoRes error: " << msg.getErrCode();
        stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "Version Check error", ErrorCode::VersionCheckFailed));
    }

    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::securityLifeCycleRes(Message& msg)
{
    STUB;
    StsId stsId{StsId::kChecking};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        SecurityLifeCycleRes* rmsg = dynamic_cast<SecurityLifeCycleRes*>(&msg);
        if (rmsg == nullptr) {
            Log_Warn(m_paraRef.log) << "not SecurityLifeCycleRes msg";
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "not SecurityLifeCycleRes msg", ErrorCode::WrongMessageType));
            return changeSts(StsId::kCancelling);
        }

        if (rmsg->isSeriesLifeCycle()) {
            if (!m_paraRef.dataMgr->checkVehicleConditions()) {
                Log_Error(m_paraRef.log) << "Vehicle Condition Check Failed for OTA";
                stsId = StsId::kCancelling;
                m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "Vehicle Condition Check error", ErrorCode::VehicleConditionNotMatch));
                return changeSts(stsId);
            }
            else {
                Log_Info(m_paraRef.log) << "Vehicle Condition Check pass for OTA";
            }
        }

        // Security Check for OTA
        if (!OtaPersistence::getVerifySignIndependentlyFlag(m_paraRef.persistence, false)) {
            // set fingerprint for OTA
            setFingerInfo();
            Log_Info(m_paraRef.log) << "Start Security Check for OTA..";
            m_event.sendEvent(msg.getSeqId(), EventId::EventSecurityRequester, std::make_unique<SecurityCheckReq>(m_pkgMgr->getPackagePath(), m_pkgMgr->getSigVec(), SecurityUpdateType::kOTA));
        }
        // skip Security Check for DOIP as it was done by calling DiagProvider::diagSecuritySignatureVerify
        else {
            stsId = StsId::kModeChange;
            Log_Info(m_paraRef.log) << "CampaignPhaseCheck request system mode change";
            // change system mode
            m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kSWUpdate));
        }
    }
    else {
        Log_Error(m_paraRef.log) << "securityLifeCycleRes error: " << msg.getErrCode();
        stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "Security Check error", ErrorCode::AuthenticationFailed));
    }

    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::vehicleStatusCheckRes(Message& msg)
{
    StsId stsId{StsId::kChecking};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        FuncGetVehicleStatusRes* funcGetVehicleStatusRes = dynamic_cast<FuncGetVehicleStatusRes*>(&msg);
        if (funcGetVehicleStatusRes == nullptr) {
            Log_Warn(m_paraRef.log) << "not FuncGetVehicleStatusRes msg";
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "not FuncGetVehicleStatusRes msg", ErrorCode::WrongMessageType));
            return changeSts(StsId::kCancelling);
        }

        for (auto& item : funcGetVehicleStatusRes->getVehicleDatas()) {
            m_paraRef.dataMgr->updateVehicleStatus(item.key, item.value);
        }

        /**
         * OTA case:
         * 1. Normal case(need check vehicle condition):
         * (1) already received the speed and gear from CAN network.
         * (2) Satisfy: speed < 3km/s && gear == "P"
         * 2. not normal case(no need to check vehicle condition):
         * (1) received config mode = "rescue" from subda
         * (2) SOC in UPDATE mode
         */
        // skip vehicle condition Check for DOIP as it was done by diag independently before
        Bool needCheckCondition = !OtaPersistence::getCheckVehicleConditionIndependentlyFlag(m_paraRef.persistence, false);
        if (needCheckCondition) {
            if (m_paraRef.dataMgr->getRescue()) {
                Log_Info(m_paraRef.log) << "rescue case and system in update mode, skip vehicle condition check";
                needCheckCondition = false;
            }
            // for test easily
            Bool forTest = OtaPersistence::getSkipCheckVehicleConditionForTestFlag(m_paraRef.persistence, false);
            if (forTest) {
                Log_Info(m_paraRef.log) << "SkipCheckVehicleConditionForTestFlag is set to true, skip vehicle condition check if not isSeriesLifeCycle";
                m_event.sendEvent(msg.getSeqId(), EventId::EventSecurityRequester, std::make_unique<SecurityLifeCycleReq>());
                return changeSts(stsId);
            }

            if (needCheckCondition) {
                // XXX should we clear old data first?
                if (!m_paraRef.dataMgr->checkVehicleConditions()) {
                    Log_Error(m_paraRef.log) << "Vehicle Condition Check Failed for OTA";
                    stsId = StsId::kCancelling;
                    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "Vehicle Condition Check error", ErrorCode::VehicleConditionNotMatch));
                    return changeSts(stsId);
                }
                else {
                    Log_Info(m_paraRef.log) << "Vehicle Condition Check by pass for OTA";
                }
            }
        }

#if 0
        // Security Check for OTA
        if (!OtaPersistence::getVerifySignIndependentlyFlag(m_paraRef.persistence, false)) {
            // set fingerprint for OTA
            setFingerInfo();
            Log_Info(m_paraRef.log) << "Start Security Check for OTA..";
            m_event.sendEvent(msg.getSeqId(), EventId::EventSecurityRequester, std::make_unique<SecurityCheckReq>(m_pkgMgr->getPackagePath(), m_pkgMgr->getSigVec(), SecurityUpdateType::kOTA));
        }
        // skip Security Check for DOIP as it was done by calling DiagProvider::diagSecuritySignatureVerify
        else {
            stsId = StsId::kModeChange;
            // XXX update m_dataMgr vehicle status and compare the status with m_dataMgr condition
            Log_Info(m_paraRef.log) << "CampaignPhaseCheck request system mode change";
            // change system mode
            m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kSWUpdate));
        }
#else
        // Security Check for OTA
        //if (!OtaPersistence::getVerifySignIndependentlyFlag(m_paraRef.persistence, false)) {
            // set fingerprint for OTA
        //    setFingerInfo();
        //    Log_Info(m_paraRef.log) << "Start Security Check for OTA..";
        //    m_event.sendEvent(msg.getSeqId(), EventId::EventSecurityRequester, std::make_unique<SecurityCheckReq>(m_pkgMgr->getPackagePath(), m_pkgMgr->getSigVec(), SecurityUpdateType::kOTA));
        //}
        // skip Security Check for DOIP as it was done by calling DiagProvider::diagSecuritySignatureVerify
        //else {


    #ifdef ENABLE_NO_UPDATE_MODE

        //go to phase check idle
        stsId = StsId::kIdle;
        // XXX update m_dataMgr vehicle status and compare the status with m_dataMgr condition
        Log_Info(m_paraRef.log) << "xbxb skip system mode change and go to stm enter update mode";
        // change system mode
        //m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kSWUpdate));
        //}

        //auto msgPtr = std::make_unique<StmEnterUpdateModeReq>();
        //datester->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr));
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
        //set update flag
        OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, true);
    
    #else
            stsId = StsId::kModeChange;
            // XXX update m_dataMgr vehicle status and compare the status with m_dataMgr condition
            Log_Info(m_paraRef.log) << "CampaignPhaseCheck request system mode change!!!!!!!!";
            // change system mode
            m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kSWUpdate));
            //}
    #endif




#endif


    }
    else {
        Log_Error(m_paraRef.log) << "vehicleStatusCheckRes error: " << msg.getErrCode();
        stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "vehicle status check error", msg.getErrCode()));
    }

    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::systemModeChangeRes(const Message& msg)
{
    StsId stsId{StsId::kDone};
    Log_Trace(m_paraRef.log) << "systemModeChangeRes";
    if (!msg.isError()) {
        // set ota flag to ota persistence
        OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, true);
        // set system mode to update mode
        
        
        Log_Info(m_paraRef.log) << "CampaignPhaseCheck request system reboot";
        m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
    }
    else {
        stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "System change error", msg.getErrCode()));
    }
    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::postStatusCheckReq(const Message& msg)
{
    STUB;
    // status already check finish, so pass any check after reboot.
    StsId stsId{StsId::kDone};

    Bool revertFlag = OtaPersistence::getStartRevertFlag(m_paraRef.persistence, false);
    Bool updateFlag = OtaPersistence::getStartUpdateFlag(m_paraRef.persistence, false);
    Bool activateFlag = OtaPersistence::getStartActivateFlag(m_paraRef.persistence, false);
    if (updateFlag) {
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartVehiclePackageReq>());
    }
    else if (revertFlag) {
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncCancelAsRevertReq>());
        stsId = StsId::kReverting;
    }
    else if (activateFlag) {
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartActivatingReq>());
        stsId = StsId::kModeRestore;
    }
    else {
        // this is impossible case
        Log_Error(m_paraRef.log) << "revertFlag/updateFlag/activateFlag all false";
        stsId = StsId::kCancelling;
    }
    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::restoreUpdateCampaign(const Message& msg)
{
    Log_Trace(m_paraRef.log) << "restoreUpdateCampaign";
    //m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncStartActivatingReq>());
    //StsId stsId{StsId::kModeRestore};
    //return changeSts(stsId);
    StsId stsId{StsId::kDone};
    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::verifyCheckReq(Message& msg)
{
    STUB;
    StsId stsId{StsId::kChecking};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    DiagVerifyReq* diagVerifyReq = dynamic_cast<DiagVerifyReq*>(&msg);
    if (nullptr != diagVerifyReq) {
        // ToDo use the securityRequester to verify the signature vaule
        String sigPath = ota_paths::SIGNATURE_PATH;

        std::fstream fs{sigPath.c_str(), std::ofstream::binary | std::ofstream::out};
        /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
        std::ignore = fs.write(reinterpret_cast<char*>(diagVerifyReq->getSecuritySignatureValue().data()), static_cast<std::streamsize>(diagVerifyReq->getSecuritySignatureValue().size()));
        fs.close();

        m_pkgMgr->setSigFilePath(sigPath);
    }
    else {
        Log_Warn(m_paraRef.log) << "not DiagVerifyReq msg";
        m_event.sendEvent(msg.getSeqId(),
                          msg.getSrcId(),
                          std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msg.getMsgId()),
                                                    ErrorCode::WrongMessageType));
        return changeSts(StsId::kIdle);
    }
    /*
     * for doip this package should be set when security check
     * FSM : funcidel -> funcdownload -> funcidel[delete package (package path is emtpy)] -> setPackagePath ->Security Check.
     */
    m_pkgMgr->setPackagePath(ota_paths::SW_PACKAGE_PATH);
    m_event.sendEvent(msg.getSeqId(), EventId::EventSecurityRequester, std::make_unique<SecurityCheckReq>(m_pkgMgr->getPackagePath(), m_pkgMgr->getSigVec(), SecurityUpdateType::kDOIP));
    return changeSts(stsId);
}

PhaseId CampaignPhaseCheck::verifyCheckRes(Message& msg)
{
    STUB;
    StsId stsId{StsId::kIdle};

    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        SecurityCheckRes* securityCheckRes = dynamic_cast<SecurityCheckRes*>(&msg);
        if (nullptr != securityCheckRes) {
            if (securityCheckRes->getType() == SecurityUpdateType::kDOIP) {
                m_event.sendEvent(msg.getSeqId(), EventId::EventDiagProvider, std::make_unique<DiagVerifyRes>(securityCheckRes->result()));
            }
            else {
                if (securityCheckRes->result()) {
                    stsId = StsId::kModeChange;
                    Log_Info(m_paraRef.log) << "CampaignPhaseCheck request system mode change";
                    // change system mode
                    m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kSWUpdate));
                }
                else {
                    Log_Error(m_paraRef.log) << "Security Check Failed for OTA";
                    stsId = StsId::kCancelling;
                    m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "Security Check error", ErrorCode::AuthenticationFailed));
                }
            }
        }
        else {
            Log_Error(m_paraRef.log) << "not SecurityCheckRes message";
            stsId = StsId::kCancelling;
            m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "not SecurityCheckRes msg", ErrorCode::WrongMessageType));
        }
    }
    else {
        Log_Error(m_paraRef.log) << "verifyCheckRes error: " << msg.getErrCode();
        stsId = StsId::kCancelling;
        m_event.sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncUpdateResultInd>(swupdate::com::UpgradeResultType::kPreInstallFailed, "Security Check error", msg.getErrCode()));
    }

    return changeSts(stsId);
}

void CampaignPhaseCheck::setFingerInfo() const
{
    String year = swupdate::utl::TimeHelper::Instance().getYearOffsetString();
    String month = swupdate::utl::TimeHelper::Instance().getTimeStr("%m");
    String day = swupdate::utl::TimeHelper::Instance().getTimeStr("%d");
    Log_Debug(m_paraRef.log) << "set finger info, year: " << year << ", month: " << month << ", day: " << day;

    UInt8 yearUint8{0};
    UInt8 monthUint8{0};
    UInt8 dayUint8{0};
#ifndef UNIT_TEST
    try {
        yearUint8 = static_cast<UInt8>(std::stoi(year.c_str()));
        monthUint8 = static_cast<UInt8>(std::stoi(month.c_str()));
        dayUint8 = static_cast<UInt8>(std::stoi(day.c_str()));
    }
    catch (const std::exception& ex) {
        Log_Error(m_paraRef.log) << "failed to convert year, month or day to UInt8 " << ex.what();
        yearUint8 = 0;
        monthUint8 = 0;
        dayUint8 = 0;
    }
#else
    yearUint8 = static_cast<UInt8>(std::stoi(year.c_str()));
    monthUint8 = static_cast<UInt8>(std::stoi(month.c_str()));
    dayUint8 = static_cast<UInt8>(std::stoi(day.c_str()));
#endif

    String data = "OTA001";
    data.resize(16, static_cast<char>(0x20));  // Resize the string to 16 bytes, filling the remaining bytes with 0x20 (space character)
    OtaPersistence::setFingerPrintYear(m_paraRef.persistence, yearUint8);
    OtaPersistence::setFingerPrintMonth(m_paraRef.persistence, monthUint8);
    OtaPersistence::setFingerPrintDay(m_paraRef.persistence, dayUint8);
    OtaPersistence::setFingerprintData(m_paraRef.persistence, data);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
