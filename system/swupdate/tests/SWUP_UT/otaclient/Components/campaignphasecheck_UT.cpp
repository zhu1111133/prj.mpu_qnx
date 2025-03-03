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

/// @file         tests/SWUP_IT/otaclient/Components/test_otaclient_function_manager_IT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <cstring>
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "functionmanager.hpp"
#include "message_fun.hpp"
#include "monkey.hpp"
#include "message_security.hpp"
#include "message_ucmm.hpp"
#include "commonconst.hpp"
#include "upgradehistory.hpp"
#include "campaignphasecheck.hpp"
#include "campaignphasebase.hpp"
#include "upgradehistory.hpp"
#include "message_diag.hpp"
#include "timehelper.hpp"
//#include "ucmmrequester.hpp"
#include "jsonpersistence.hpp"
#include "otaclient_const.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::swupdate::per;

class VariantTester : public EventService
{
public:
    using Ptr = std::unique_ptr<VariantTester>;

    VariantTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncGetVariantInfo,
                              [this](Message& msg) {
                                  FuncGetVariantInfoReq* rmsg = dynamic_cast<FuncGetVariantInfoReq*>(&msg);
                                  WarnL << "FuncGetVariantInfoReq seq id : " << rmsg->getSeqId();
                                  m_recRes = true;
                                  m_didKey = rmsg->getDidKey();
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    Bool m_recRes{false};
    UInt16 m_didKey{0};
};

class CampaignCheck_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;

        variantTester->stop();
        variantTester.reset();

        delete parameterRef;
        parameterRef = nullptr;
    }

    virtual void SetUp()
    {
        STUB;
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ota.db"));
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        parameterRef = new ComponentParameterRef{logger, persistence, dataMgr};
        PkgMgr::Ptr pkgMgr = std::make_shared<PkgMgr>(*parameterRef);
        variantTester = std::make_unique<VariantTester>(*parameterRef, std::make_unique<Event>(EventId::EventVariantRequester));
        variantTester->start();

        eventPtr = std::make_shared<EventService>(std::make_unique<Event>(EventId::EventFunctionManager));
        camCheck = std::make_unique<CampaignPhaseCheck>(*parameterRef, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
    CampaignPhaseCheck::Ptr camCheck{nullptr};
    EventService::Ptr eventPtr{nullptr};
    VariantTester::Ptr variantTester{nullptr};
};

TEST_F(CampaignCheck_Test, updateVehicleStatus)
{
    STUB;
    EXPECT_EQ(camCheck->changeSts(CampaignPhaseCheck::StsId::kIdle), PhaseId::kIdle);
}

TEST_F(CampaignCheck_Test, proc)
{
    STUB;
    auto msgPtr = std::make_unique<DaUpgradeStartReq>("", true, false, false, false, false);
    EXPECT_EQ(camCheck->proc(*msgPtr), PhaseId::kCheck);

    auto msgPtr1 = std::make_unique<DaUpgradeStartReq>("", true, false, false, false, false);
    EXPECT_EQ(camCheck->proc(*msgPtr1), PhaseId::kError);
}

TEST_F(CampaignCheck_Test, daUpgradeStart_check_version)
{
    OtaPersistence::setVersionCheckSwitchFlag(persistence, true);
    auto msgPtr = std::make_unique<DaUpgradeStartReq>("", true, false, false, false, false);
    auto phaseId = camCheck->daUpgradeStart(*msgPtr);
    sleep(1);
    EXPECT_TRUE(variantTester->m_recRes);
    EXPECT_EQ(variantTester->m_didKey, DID_ECU_SOFTWARE_VERION_NUMBER);
    EXPECT_EQ(phaseId, PhaseId::kCheck);
}

TEST_F(CampaignCheck_Test, daUpgradeStart_not_check_version)
{
    OtaPersistence::setVersionCheckSwitchFlag(persistence, false);
    auto msgPtr = std::make_unique<DaUpgradeStartReq>("", true, false, false, false, false);
    auto phaseId = camCheck->daUpgradeStart(*msgPtr);
    sleep(1);
    EXPECT_FALSE(variantTester->m_recRes);
    EXPECT_NE(variantTester->m_didKey, DID_ECU_SOFTWARE_VERION_NUMBER);
    EXPECT_EQ(phaseId, PhaseId::kCheck);
}

TEST_F(CampaignCheck_Test, diagUpgradeStart)
{
    auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, "");
    auto phaseId = camCheck->diagUpgradeStart(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kCheck);
}

TEST_F(CampaignCheck_Test, getVariantInfoRes_software_version_pass)
{
    camCheck->m_pkgMgr->m_config.ecuSoftwareVer = "00.00.03";
    auto msgPtr = std::make_unique<FuncGetVariantInfoRes>(DID_BOOT_SOFTWARE_IDENTIFIER, "00.00.02", "1.1.0", "boot_1.1", "serial_1.1", "spare_0.0.1", "bosch", "partnumber", "aabbccdd");
    auto phaseId = camCheck->getVariantInfoRes(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kCheck);
}

TEST_F(CampaignCheck_Test, getVariantInfoRes_software_version_not_pass)
{
    camCheck->m_pkgMgr->m_config.ecuSoftwareVer = "00.00.01";
    auto msgPtr = std::make_unique<FuncGetVariantInfoRes>(DID_BOOT_SOFTWARE_IDENTIFIER, "00.00.02", "1.1.0", "boot_1.1", "serial_1.1", "spare_0.0.1", "bosch", "partnumber", "aabbccdd");
    auto phaseId = camCheck->getVariantInfoRes(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST_F(CampaignCheck_Test, getVariantInfoRes_msg_error)
{
    camCheck->m_pkgMgr->m_config.ecuSoftwareVer = "00.00.01";
    auto msgPtr = std::make_unique<FuncGetVariantInfoRes>(DID_BOOT_SOFTWARE_IDENTIFIER, "00.00.02", "1.1.0", "boot_1.1", "serial_1.1", "spare_0.0.1", "bosch", "partnumber", "aabbccdd");
    msgPtr->setErrCode(ErrorCode::InsufficientMemory);
    auto phaseId = camCheck->getVariantInfoRes(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST_F(CampaignCheck_Test, getVariantInfoRes_wrong_msg)
{
    camCheck->m_pkgMgr->m_config.ecuSoftwareVer = "00.00.01";
    auto msgPtr = std::make_unique<FuncStartRevertingReq>();
    auto phaseId = camCheck->getVariantInfoRes(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kCancelling);
}

TEST_F(CampaignCheck_Test, vehicleStatusCheckRes)
{
    STUB;
    OtaPersistence::setCheckVehicleConditionIndependentlyFlag(persistence, true);
    OtaPersistence::setVerifySignIndependentlyFlag(persistence, true);
    VectorVehicleData vectorVehicleData{{"Gear", "P"}, {"Speed", "2"}};
    auto vehicleStatusRes = std::make_unique<FuncGetVehicleStatusRes>(vectorVehicleData);
    EXPECT_EQ(camCheck->vehicleStatusCheckRes(*vehicleStatusRes), PhaseId::kCheck);

    OtaPersistence::setVerifySignIndependentlyFlag(persistence, false);
    EXPECT_EQ(camCheck->vehicleStatusCheckRes(*vehicleStatusRes), PhaseId::kCheck);

    OtaPersistence::setCheckVehicleConditionIndependentlyFlag(persistence, false);
    dataMgr->setRescue(false);
    EXPECT_EQ(camCheck->vehicleStatusCheckRes(*vehicleStatusRes), PhaseId::kCheck);

    VectorVehicleData vectorVehicleData_unsafe{{"Gear", "P"}, {"Speed", "6"}};
    auto vehicleStatusUnsafeRes = std::make_unique<FuncGetVehicleStatusRes>(vectorVehicleData_unsafe);
    EXPECT_EQ(camCheck->vehicleStatusCheckRes(*vehicleStatusUnsafeRes), PhaseId::kCancelling);

    persistence->StoreValue("SkipCheckVehicleConditionForTestField", static_cast<UInt16>(true));
    EXPECT_EQ(camCheck->vehicleStatusCheckRes(*vehicleStatusRes), PhaseId::kCheck);

    dataMgr->setRescue(true);
    EXPECT_EQ(camCheck->vehicleStatusCheckRes(*vehicleStatusRes), PhaseId::kCheck);

    persistence->StoreValue("SkipCheckVehicleConditionForTestField", static_cast<UInt16>(false));
    EXPECT_EQ(camCheck->vehicleStatusCheckRes(*vehicleStatusRes), PhaseId::kCheck);
}

TEST_F(CampaignCheck_Test, vehicleStatusCheckRes_wrong_msg)
{
    // not FuncGetVehicleStatusRes message
    auto msgPtr = std::make_unique<FuncCancelAsRevertReq>();
    OtaPersistence::setVerifySignIndependentlyFlag(persistence, true);
    EXPECT_EQ(camCheck->vehicleStatusCheckRes(*msgPtr), PhaseId::kCancelling);
}

TEST_F(CampaignCheck_Test, vehicleStatusCheckRes_message_error)
{
    // not FuncGetVehicleStatusRes message, and set error code
    auto msgPtr = std::make_unique<FuncCancelAsRevertReq>();
    msgPtr->setErrCode(swupdate::com::ErrorCode::ActivationFailed);
    EXPECT_EQ(camCheck->vehicleStatusCheckRes(*msgPtr), PhaseId::kCancelling);
}

TEST_F(CampaignCheck_Test, systemModeChangeRes)
{
    auto msg = std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kSWUpdate);
    msg->m_errFlag = false;
    EXPECT_EQ(camCheck->systemModeChangeRes(*msg), PhaseId::kVp);
    EXPECT_EQ(OtaPersistence::getStartUpdateFlag(persistence, false), true);

    msg->m_errFlag = true;
    OtaPersistence::setStartUpdateFlag(persistence, false);
    EXPECT_EQ(camCheck->systemModeChangeRes(*msg), PhaseId::kCancelling);
    EXPECT_EQ(OtaPersistence::getStartUpdateFlag(persistence, false), false);
}

TEST_F(CampaignCheck_Test, postStatusCheckReq)
{
    auto msgPtr = std::make_unique<StmEnterUpdateModeReq>();
    OtaPersistence::setStartUpdateFlag(persistence, true);
    EXPECT_EQ(camCheck->postStatusCheckReq(*msgPtr), PhaseId::kVp);

    OtaPersistence::setStartUpdateFlag(persistence, false);
    OtaPersistence::setStartRevertFlag(persistence, true);
    EXPECT_EQ(camCheck->postStatusCheckReq(*msgPtr), PhaseId::kReverting);

    OtaPersistence::setStartRevertFlag(persistence, false);
    OtaPersistence::setStartActivateFlag(persistence, true);
    EXPECT_EQ(camCheck->postStatusCheckReq(*msgPtr), PhaseId::kActivating);

    OtaPersistence::setStartActivateFlag(persistence, false);
    EXPECT_EQ(camCheck->postStatusCheckReq(*msgPtr), PhaseId::kCancelling);
}

TEST_F(CampaignCheck_Test, restoreUpdateCampaign)
{
    auto msgPtr = std::make_unique<StmExitUpdateModeReq>();
    EXPECT_EQ(camCheck->restoreUpdateCampaign(*msgPtr), PhaseId::kVp);
}

TEST_F(CampaignCheck_Test, verifyCheckReq)
{
    Vector<UInt8> securitySignatureValue = {123, 12, 1};
    auto msgPtr = std::make_unique<DiagVerifyReq>(securitySignatureValue);
    EXPECT_EQ(camCheck->verifyCheckReq(*msgPtr), PhaseId::kCheck);

    auto invalidMsgPtr = std::make_unique<StmExitUpdateModeReq>();
    EXPECT_EQ(camCheck->verifyCheckReq(*invalidMsgPtr), PhaseId::kIdle);
}

TEST_F(CampaignCheck_Test, verifyCheckRes)
{
    auto invalidMsgPtr = std::make_unique<StmExitUpdateModeReq>();
    EXPECT_EQ(camCheck->verifyCheckRes(*invalidMsgPtr), PhaseId::kCancelling);

    auto msgOtaFailPtr = std::make_unique<SecurityCheckRes>(false, SecurityUpdateType::kOTA, "FFFF");
    EXPECT_EQ(camCheck->verifyCheckRes(*msgOtaFailPtr), PhaseId::kCancelling);

    auto msgOtaSuccessPtr = std::make_unique<SecurityCheckRes>(true, SecurityUpdateType::kOTA, "FFFF");
    EXPECT_EQ(camCheck->verifyCheckRes(*msgOtaSuccessPtr), PhaseId::kCheck);

    auto msgDoipPtr = std::make_unique<SecurityCheckRes>(true, SecurityUpdateType::kDOIP, "FFFF");
    EXPECT_EQ(camCheck->verifyCheckRes(*msgDoipPtr), PhaseId::kIdle);
}

TEST_F(CampaignCheck_Test, verifyCheckRes_message_error)
{
    SecurityCheckRes msg{true, SecurityUpdateType::kOTA, "FFFFFF"};
    msg.setErrCode(swupdate::com::ErrorCode::ActivationFailed);
    PhaseId phase = camCheck->verifyCheckRes(msg);
    EXPECT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignCheck_Test, securityLifeCycleRes)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    OtaPersistence::setVerifySignIndependentlyFlag(persistence, true);
    EXPECT_EQ(camCheck->securityLifeCycleRes(*msgPtr), PhaseId::kCancelling);

    dataMgr->updateVehicleStatus("Gear", "P");
    dataMgr->updateVehicleStatus("Speed", "2");
    EXPECT_EQ(camCheck->securityLifeCycleRes(*msgPtr), PhaseId::kCheck);

    auto MsgPtr1 = std::make_unique<SecurityLifeCycleRes>(false);
    EXPECT_EQ(camCheck->securityLifeCycleRes(*MsgPtr1), PhaseId::kCheck);

    OtaPersistence::setVerifySignIndependentlyFlag(persistence, false);
    EXPECT_EQ(camCheck->securityLifeCycleRes(*MsgPtr1), PhaseId::kCheck);
}

TEST_F(CampaignCheck_Test, securityLifeCycleRes_wrong_msg)
{
    // not SecurityLifeCycleRes message
    auto msgPtr = std::make_unique<FuncCancelAsRevertReq>();
    OtaPersistence::setVerifySignIndependentlyFlag(persistence, true);
    EXPECT_EQ(camCheck->securityLifeCycleRes(*msgPtr), PhaseId::kCancelling);
}

TEST_F(CampaignCheck_Test, securityLifeCycleRes_message_error)
{
    // not SecurityLifeCycleRes message
    SecurityLifeCycleRes msg(true);
    msg.setErrCode(swupdate::com::ErrorCode::ActivationFailed);
    PhaseId phase = camCheck->securityLifeCycleRes(msg);
    EXPECT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignCheck_Test, setFingerInfo)
{
    camCheck->setFingerInfo();
    String yearStr = swupdate::utl::TimeHelper::Instance().getYearOffsetString();
    String monthStr = swupdate::utl::TimeHelper::Instance().getTimeStr("%m");
    String dayStr = swupdate::utl::TimeHelper::Instance().getTimeStr("%d");

    UInt8 year = OtaPersistence::getFingerPrintYear(persistence, 0);
    UInt8 month = OtaPersistence::getFingerPrintMonth(persistence, 0);
    UInt8 day = OtaPersistence::getFingerPrintDay(persistence, 0);
    String data = OtaPersistence::getFingerprintData(persistence, "");

    EXPECT_EQ(std::stoi(yearStr), year);
    EXPECT_EQ(std::stoi(monthStr), month);
    EXPECT_EQ(std::stoi(dayStr), day);
    EXPECT_EQ(data, "OTA001          ");
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch