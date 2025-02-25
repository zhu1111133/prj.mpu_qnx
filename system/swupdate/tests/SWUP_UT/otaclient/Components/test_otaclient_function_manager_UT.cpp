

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
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include <thread>
#include <chrono>
#include "typesdefine.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "functionmanager.hpp"
#include "message_fun.hpp"
#include "monkey.hpp"
#include "message_security.hpp"
#include "message_ucmm.hpp"
//#include "ucmmrequester.hpp"
#include "jsonpersistence.hpp"
#include "message_da.hpp"
#include "otaclient_const.hpp"
#include <filesystem>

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

class DaTester : public EventService
{
public:
    using Ptr = std::unique_ptr<DaTester>;

    DaTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kDaGetReady,
                              [this](Message& msg) {
                                  WarnL << "kDaGetReady";
                                  m_ready = m_paraRef.dataMgr->getReady();
                                  recvRes = true;
                              });

        registerEventCallback(MsgId::kDaGetInfo,
                              [this](Message& msg) {
                                  WarnL << "kDaGetInfo";
                                  DaGetInfoRes* daGetInfoRes = dynamic_cast<DaGetInfoRes*>(&msg);
                                  if (daGetInfoRes != nullptr) {
                                      m_softwareVersionNumber = daGetInfoRes->getSoftwareVersionNumber();
                                  }
                                  recvRes = true;
                              });

        registerEventCallback(MsgId::kDaGetResultInd,
                              [this](Message& msg) {
                                  WarnL << "kDaGetResultInd";
                                  DaGetResultInd* upgradeResult = dynamic_cast<DaGetResultInd*>(&msg);
                                  info = upgradeResult->getDetailInfo();
                              });
    }

    String m_softwareVersionNumber{""};
    bool recvRes{false};
    String info = "";

private:
    ComponentParameterRef& m_paraRef;
    Bool m_ready{false};
};

class StmTester : public EventService
{
public:
    using Ptr = std::unique_ptr<StmTester>;

    StmTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncCheckMode,
                              [this](Message& msg) {
                                  WarnL << "FuncCheckModeRes : " << checkResult;
                                  getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<FuncCheckModeRes>(checkResult));
                              });

        registerEventCallback(MsgId::kFuncChangeSystemMode,
                              [this](Message& msg) {
                                  WarnL << "kFuncChangeSystemMode : " << checkResult;
                                  getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<FuncSystemModeChangeRes>());
                              });

        registerEventCallback(MsgId::kFuncSystemReboot,
                              [this](Message& msg) {
                                  WarnL << "kFuncSystemReboot : " << checkResult;
                              });
    }

    bool checkResult{true};

private:
    ComponentParameterRef& m_paraRef;
};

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
                                  WarnL << "kFuncGetVariantInfo";
                                  getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<FuncGetVariantInfoRes>(m_didKey, m_softwareVersionNumber, m_hardwareNumber, m_bootSoftwareIdentification, m_serialNumber, m_sparePartNumber, m_supplierIdentifier, m_logisticSoftwarePartNumber, m_vinDataIdentifier));
                              });
    }

    UInt16 m_didKey;
    String m_hardwareNumber;              // DID: 0xF089 board id Mapping
    String m_bootSoftwareIdentification;  // DID:0xF180 MCU
    String m_softwareVersionNumber;       // DID: 0xF189 Variant service
    String m_supplierIdentifier;          // DID: 0xF18A Variant service
    String m_sparePartNumber;             // DID:0xF187 persistency
    String m_serialNumber;                // DID:0xF18C Persistency
    String m_logisticSoftwarePartNumber;  // DID: 0xF013 logistic software part number
    String m_vinDataIdentifier;           // DID: 0xF190 vin
private:
    ComponentParameterRef& m_paraRef;
};

class ParameterTester : public EventService
{
public:
    using Ptr = std::unique_ptr<ParameterTester>;

    ParameterTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncGetParameterVersionNumber,
                              std::bind(&ParameterTester::handleMsg, this, std::placeholders::_1));
    }

    void handleMsg(Message& msg)
    {
        if (action == 0) {
            std::unique_ptr<FuncGetParameterVersionNumberRes> resMsg = std::make_unique<FuncGetParameterVersionNumberRes>(m_parameterVersionNumber);
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
        }
        else if (action == 1) {
            std::unique_ptr<FuncGetParameterVersionNumberRes> resMsg = std::make_unique<FuncGetParameterVersionNumberRes>(m_parameterVersionNumber);
            resMsg->setErrCode(swupdate::com::ErrorCode::RequestToParamMFailed);
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
        }
        else if (action == 2) {
            std::unique_ptr<SecurityLifeCycleRes> resMsg = std::make_unique<SecurityLifeCycleRes>(false);
            getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::move(resMsg));
        }
        else {
            WarnL << "wrong action";
        }
    }

    String m_parameterVersionNumber;
    UInt8 action{0};  // 0-normal, 1-error 2-not response message

private:
    ComponentParameterRef& m_paraRef;
};

class MCUInfoTester : public EventService
{
public:
    using Ptr = std::unique_ptr<MCUInfoTester>;

    MCUInfoTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncGetMCUInfo,
                              [this](Message& msg) {
                                  WarnL << "kFuncGetMCUInfo";
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncGetMCUInfoRes>());
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
};

class VehicleDataRequesterTester : public EventService
{
public:
    using Ptr = std::unique_ptr<VehicleDataRequesterTester>;

    VehicleDataRequesterTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncGetVehicleStatus,
                              [this](Message& msg) {
                                  WarnL << "kFuncGetVehicleStatus";
                                  VectorVehicleData vectorVehicleData{{"Gear", "P"}, {"Speed", "2"}};
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncGetVehicleStatusRes>(vectorVehicleData));
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
};

class SecurityRequesterTester : public EventService
{
public:
    using Ptr = std::unique_ptr<SecurityRequesterTester>;
    SecurityRequesterTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kSecurityCheck,
                              [this](Message& msg) {
                                  WarnL << "kSecurityCheck";
                                  SecurityCheckReq* reqMsg = dynamic_cast<SecurityCheckReq*>(&msg);
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<SecurityCheckRes>(true, reqMsg->getType(), "FFFF"));
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
};

class UcmmRequesterTester : public EventService
{
public:
    using Ptr = std::unique_ptr<UcmmRequesterTester>;
    UcmmRequesterTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncTransferVehiclePackage,
                              [this](Message& msg) {
                                  WarnL << "kFuncTransferVehiclePackage";
                                  Array<UInt8, 16> vehiclePackageId;
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncTransferVehiclePackageRes>(vehiclePackageId));
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmmVehiclePackageTransferReq>());
                              });
        registerEventCallback(MsgId::kFuncTransferVehiclePackageData,
                              [this](Message& msg) {
                                  WarnL << "kFuncTransferVehiclePackageData";
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncTransferVehiclePackageDataRes>());
                                  sleep(1);
                                  WarnL << "kUcmmSoftwarePackageTransfer";
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmmSoftwarePackageTransferReq>("app_3"));
                              });
        registerEventCallback(MsgId::kFuncTransferSoftwarePackageData,
                              [this](Message& msg) {
                                  WarnL << "kFuncTransferSoftwarePackageData";
                                  FuncTransferSoftwarePackageDataReq* spkgReq = dynamic_cast<FuncTransferSoftwarePackageDataReq*>(&msg);
                                  PkgInfo::Ptr pkgPtr = spkgReq->getPkgInfoPtr();
                                  getEvent().sendEvent(spkgReq->getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncTransferSoftwarePackageDataRes>(pkgPtr));
                                  getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmStartUpdatingReq>());
                              });

        registerEventCallback(MsgId::kFuncStartActivating,
                              [this](Message& msg) {
                                  WarnL << "kFuncStartActivating";
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmmUpdateFinishReq>(true));
                              });
        registerEventCallback(MsgId::kFuncResetInd,
                              [this](Message& msg) {
                                  WarnL << "kFuncResetInd";
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
};

class BootChainProviderTester : public EventService
{
public:
    using Ptr = std::unique_ptr<BootChainProviderTester>;
    BootChainProviderTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncGetActiveBootChain,
                              [this](Message& msg) {
                                  WarnL << "kFuncGetActiveBootChain";
                                  FuncGetActiveBootChainReq* msgReq = dynamic_cast<FuncGetActiveBootChainReq*>(&msg);
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncGetActiveBootChainRes>("A"));
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
};

class FunctionManager_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;

        functionManager->stop();
        functionManager.reset();

        datester->stop();
        datester.reset();

        stmteser->stop();
        stmteser.reset();

        varianttester->stop();
        varianttester.reset();

        paratester->stop();
        paratester.reset();

        mcuinfo->stop();
        mcuinfo.reset();

        vehicleDataRequesterTester->stop();
        vehicleDataRequesterTester.reset();

        securityRequesterTester->stop();
        securityRequesterTester.reset();

        ucmmRequesterTester->stop();
        ucmmRequesterTester.reset();

        bootChainProviderTester->stop();
        bootChainProviderTester.reset();

        delete parameterRef;
    }

    virtual void SetUp()
    {
        STUB;
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        const std::string dbFilePath = "./ota.db";
        if (std::filesystem::exists(dbFilePath)) {
            std::filesystem::remove(dbFilePath);
        }
        persistence = std::make_shared<JsonPersistence>(String("./ota.db"));
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        parameterRef = new ComponentParameterRef{logger, persistence, dataMgr};

        stmteser = std::make_unique<StmTester>(*parameterRef, std::make_unique<Event>(EventId::EventStmRequester));
        stmteser->start();

        varianttester = std::make_unique<VariantTester>(*parameterRef, std::make_unique<Event>(EventId::EventVariantRequester));
        varianttester->start();

        paratester = std::make_unique<ParameterTester>(*parameterRef, std::make_unique<Event>(EventId::EventParameterRequester));
        paratester->start();

        datester = std::make_unique<DaTester>(*parameterRef, std::make_unique<Event>(EventId::EventDaProvider));
        datester->start();

        mcuinfo = std::make_unique<MCUInfoTester>(*parameterRef, std::make_unique<Event>(EventId::EventMCUInfoRequester));
        mcuinfo->start();

        vehicleDataRequesterTester = std::make_unique<VehicleDataRequesterTester>(*parameterRef, std::make_unique<Event>(EventId::EventVehicleDataRequester));
        vehicleDataRequesterTester->start();

        securityRequesterTester = std::make_unique<SecurityRequesterTester>(*parameterRef, std::make_unique<Event>(EventId::EventSecurityRequester));
        securityRequesterTester->start();

        ucmmRequesterTester = std::make_unique<UcmmRequesterTester>(*parameterRef, std::make_unique<Event>(EventId::EventUcmmRequester));
        ucmmRequesterTester->start();

        bootChainProviderTester = std::make_unique<BootChainProviderTester>(*parameterRef, std::make_unique<Event>(EventId::EventBootChainProvider));
        bootChainProviderTester->start();

        functionManager = std::make_unique<FunctionManager>(*parameterRef, std::make_unique<Event>(EventId::EventFunctionManager));
        functionManager->start();
    }
    ComponentParameterRef* parameterRef{nullptr};
    Logger::Ptr logger{nullptr};
    FunctionManager::Ptr functionManager{nullptr};

    DaTester::Ptr datester{nullptr};
    StmTester::Ptr stmteser{nullptr};
    VariantTester::Ptr varianttester{nullptr};
    ParameterTester::Ptr paratester{nullptr};
    MCUInfoTester::Ptr mcuinfo{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    VehicleDataRequesterTester::Ptr vehicleDataRequesterTester{nullptr};
    SecurityRequesterTester::Ptr securityRequesterTester{nullptr};
    UcmmRequesterTester::Ptr ucmmRequesterTester{nullptr};
    BootChainProviderTester::Ptr bootChainProviderTester{nullptr};
    Persistence::Ptr persistence;
};

TEST_F(FunctionManager_Test, getReady_test_case_ready)
{
    STUB;
    // DA->FUN->STM->FUN -> DA
    datester->m_paraRef.dataMgr->setReady(true);
    auto msgPtr = std::make_unique<DaGetReadyRes>(true);
    functionManager->getEvent().sendEvent(kNewSeqId, EventId::EventDaProvider, std::move(msgPtr));
    UInt16 i = 0;
    while (!datester->recvRes && i < 3) {
        i++;
        sleep(1);
    }
    ASSERT_TRUE(datester->m_ready);
}

TEST_F(FunctionManager_Test, getReady_test_case_notready)
{
    STUB;
    // DA->FUN->STM->FUN -> DA
    datester->m_paraRef.dataMgr->setReady(false);
    auto msgPtr = std::make_unique<DaGetReadyRes>(false);

    stmteser->checkResult = false;
    functionManager->getEvent().sendEvent(kNewSeqId, EventId::EventDaProvider, std::move(msgPtr));
    UInt16 i = 0;
    while (!datester->recvRes && i < 3) {
        i++;
        sleep(1);
    }
    ASSERT_TRUE(datester->m_ready);
}

TEST_F(FunctionManager_Test, getInfo_test_case)
{
    STUB;
    // DA->FUN->VARIANT->FUN -> DA
    auto msgPtr = std::make_unique<DaGetInfoReq>(DID_BOOT_SOFTWARE_IDENTIFIER);

    varianttester->m_softwareVersionNumber = "1111";
    // paratester->m_parameterVersionNumber = "para0000";
    // String expectedVer = varianttester->m_softwareVersionNumber + "_" + paratester->m_parameterVersionNumber;
    String expectedVer = varianttester->m_softwareVersionNumber;
    datester->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr));
    UInt16 i = 0;
    while (!datester->recvRes && i < 3) {
        i++;
        sleep(1);
    }

    ASSERT_STREQ(expectedVer.c_str(), datester->m_softwareVersionNumber.c_str());
}

TEST_F(FunctionManager_Test, getInfo_param_empty)
{
    STUB;
    // DA->FUN->VARIANT->FUN -> DA
    auto msgPtr = std::make_unique<DaGetInfoReq>(DID_BOOT_SOFTWARE_IDENTIFIER);

    varianttester->m_softwareVersionNumber = "1111";
    String expectedVer = varianttester->m_softwareVersionNumber;
    datester->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr));
    UInt16 i = 0;
    while (!datester->recvRes && i < 3) {
        i++;
        sleep(1);
    }

    ASSERT_STREQ(expectedVer.c_str(), datester->m_softwareVersionNumber.c_str());
}

TEST_F(FunctionManager_Test, getInfo_param_error)
{
    STUB;
    // DA->FUN->VARIANT->FUN -> DA
    auto msgPtr = std::make_unique<DaGetInfoReq>(DID_BOOT_SOFTWARE_IDENTIFIER);

    varianttester->m_softwareVersionNumber = "1111";
    paratester->m_parameterVersionNumber = "para0000";
    paratester->action = 1;  // response message has error
    String expectedVer = varianttester->m_softwareVersionNumber;
    datester->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr));
    UInt16 i = 0;
    while (!datester->recvRes && i < 3) {
        i++;
        sleep(1);
    }
    std::cout << "datester->m_softwareVersionNumber: " << datester->m_softwareVersionNumber << std::endl;
    ASSERT_TRUE(expectedVer == datester->m_softwareVersionNumber);
    ASSERT_FALSE(datester->m_softwareVersionNumber.empty());
}

TEST_F(FunctionManager_Test, upgrade_before_reboot_test_case)
{
    auto msgPtr = std::make_unique<DaUpgradeStartReq>("", true, false, false, false, false);
    // SeqId id = functionManager->getEvent().setMsgId(*msgPtr.get());
    // daProvider->safeMapEmplace(id, std::move(p));
    datester->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));

    std::this_thread::sleep_for(std::chrono::seconds(1));
}

TEST_F(FunctionManager_Test, upgrade_after_reboot_package_transfer_test_case)
{
    // STM -> FUNC : enterupdatemode
    // updateflag : false
    auto msgPtr = std::make_unique<StmEnterUpdateModeReq>();
    datester->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr));
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // STM -> FUNC : enterupdatemode
    // updateflag  : true
    // PackagePath : empty
    // OtaPersistence::setStartUpdateFlag(persistence, true);
    // auto msgPtr1 = std::make_unique<StmEnterUpdateModeReq>();
    // datester->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr1));
    // std::this_thread::sleep_for(std::chrono::seconds(1));

    // STM -> FUNC : enterupdatemode
    // updateflag  : true
    // PackagePath : /tmp/images/update.zip
    system("mkdir -p /tmp/update/bsw");
    OtaPersistence::setStartUpdateFlag(persistence, true);
    OtaPersistence::setPackagePath(persistence, "/tmp/images/update.zip");

    auto msgPtr2 = std::make_unique<StmEnterUpdateModeReq>();
    datester->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr2));
    std::this_thread::sleep_for(std::chrono::seconds(20));
}

TEST_F(FunctionManager_Test, upgrade_after_reboot_install_finish_sucess_test_case)
{
    // STM -> FUNC : exitupdatemode
    // DoingCampaignFlagField : true
    OtaPersistence::setDoingCampaignFlag(persistence, true);
    auto msgPtr = std::make_unique<StmExitUpdateModeReq>();
    WarnL << "STM req: StmExitUpdateModeReq";
    datester->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr));
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // // UCMM -> FUNC : idel
    // auto msgPtr2 = std::make_unique<UcmmUpdateFinishReq>();
    // WarnL << "UCMM req: UcmmUpdateFinishReq Recv: TransferStateType::kIdle";
    // functionManager->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr2));
    // std::this_thread::sleep_for(std::chrono::seconds(1));
}

TEST_F(FunctionManager_Test, Safe_Condition_Check_successful)
{
    auto msgPtr = std::make_unique<DaUpgradeStartReq>("", false, false, false, false, false);
    datester->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    std::this_thread::sleep_for(std::chrono::seconds(1));
}

TEST_F(FunctionManager_Test, upgrade_after_reboot_install_failed_test_case)
{
    // // STM -> FUNC : enterupdatemode
    // auto msgPtr = std::make_unique<StmExitUpdateModeReq>();
    // WarnL << "STM req: StmExitUpdateModeReq";
    // functionManager->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr));
    // std::this_thread::sleep_for(std::chrono::seconds(1));

    // UCMM -> FUNC : cancelling
    // auto msgPtr2 = std::make_unique<UcmmCancellingUpdateReq>();
    // WarnL << "UCMM req: UcmmCancellingUpdateReq Recv: TransferStateType::kCancelling";
    // functionManager->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr2));
    // std::this_thread::sleep_for(std::chrono::seconds(1));

    // // UCMM -> FUNC : idel
    // auto msgPtr3 = std::make_unique<UcmmUpdateFinishReq>();
    // WarnL << "UCMM req: UcmmUpdateFinishReq Recv: TransferStateType::kIdle";
    // functionManager->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr3));
    // std::this_thread::sleep_for(std::chrono::seconds(1));
}

TEST_F(FunctionManager_Test, upgrade_get_result_success_test_case)
{
    // WarnL << "success";
    // Promise<GetResultOutput> p;
    // Future<GetResultOutput> f = p.get_future();
    // auto msgPtr = std::make_unique<DaGetResultReq>();
    // SeqId id = functionManager->getEvent().setMsgId(*msgPtr.get());
    // daProvider->safeMapEmplace(id, std::move(p));
    // functionManager->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    // // if function can not replay in 500ms.
    // f.wait();
    // InfoL << f.get();
}

TEST_F(FunctionManager_Test, upgrade_get_result_upgrading_test_case)
{
    WarnL << "upgrading ";

    // // STM -> FUNC : enterupdatemode
    // auto msgPtr1 = std::make_unique<StmEnterUpdateModeReq>();
    // functionManager->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr1));
    // std::this_thread::sleep_for(std::chrono::seconds(1));

    // // UCMM -> FUNC : TransferState: kTransferring
    // auto msgPtr2 = std::make_unique<UcmmVehiclePackageTransferReq>();
    // WarnL << "UCMM req: UcmmVehiclePackageTransferReq Recv: TransferState: kTransferring";
    // functionManager->getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::move(msgPtr2));
    // std::this_thread::sleep_for(std::chrono::seconds(1));

    // Promise<GetResultOutput> p1;
    // Future<GetResultOutput> f1 = p1.get_future();
    // auto msgPtr3 = std::make_unique<DaGetResultReq>();
    // SeqId id1 = functionManager->getEvent().setMsgId(*msgPtr3.get());
    // daProvider->safeMapEmplace(id1, std::move(p1));
    // functionManager->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr3));
    // // if function can not replay in 500ms.
    // f1.wait();
    // InfoL << f1.get();
}

TEST_F(FunctionManager_Test, buildFunc)
{
    functionManager->stop();
    functionManager->buildFunc(FuncId::kinit);
    functionManager->buildFunc(FuncId::kError);
    functionManager->buildFunc(FuncId::kDownload);
    functionManager->buildFunc(FuncId::kDelPkg);
    functionManager->start();
}
}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
