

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
#include "monkey.hpp"
#include "jsonpersistence.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/SWUP_UT/Ucmm/mocks/requesterprovider/requesterprovider.hpp

///home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/system/swupdate/src/app
//#include "FunctionManager_UT.hpp"
#include "otaclient/Common/componentParameterRef.hpp"
//#include "Ucmm/Common/componentParameterRef.hpp"
#include "system/swupdate/src/app/otaclient/Components/FunctionManager/inc/functionmanager.hpp"
#include "system/swupdate/src/app/otaclient/Components/UcmmRequester/inc/ucmmrequester.hpp"
#include "system/swupdate/src/app/otaclient/Components/StmRequester/inc/stmrequester.hpp"

#include "system/swupdate/src/app/otaclient/Common/message_fun.hpp"
#include "system/swupdate/src/app/otaclient/Common/message_security.hpp"
#include "system/swupdate/src/app/otaclient/Common/message_ucmm.hpp"
#include "system/swupdate/src/app/otaclient/Common/message_da.hpp"
#include "system/swupdate/src/app/otaclient/Common/message_diag.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/VpkgFunctionManager/inc/functionmanager.hpp
//src/app/Ucmm/Components/VpkgFunctionManager/inc/functionmanager.hpp
#include "system/swupdate/src/app/Ucmm/Components/VpkgFunctionManager/inc/functionmanager.hpp"

#include "system/swupdate/src/app/Ucm/Components/PkgFunctionManager/inc/functionmanager.hpp"

///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmRequester/inc/ucmrequestermanager.hpp
#include "system/swupdate/src/app/Ucmm/Components/UcmRequester/inc/ucmrequestermanager.hpp"

///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmmProvider/inc/ucmmprovider.hpp
#include "system/swupdate/src/app/Ucmm/Components/UcmmProvider/inc/ucmmprovider.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucm/Components/UcmProvider/inc/ucmprovider.hpp
#include "system/swupdate/src/app/Ucm/Components/UcmProvider/inc/ucmprovider.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucm/Components/UcmProvider/inc/ucmprovider.hpp
//#include "src/app/Ucm/Components/UcmProvider/inc/ucmprovider.hpp"

///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmRequester/inc/ucmrequester.hpp

//#include "src/app/Ucmm/Components/UcmRequester/inc/proxymanager.hpp"
//#include "src/app/Ucmm/Components/UcmRequester/inc/ucmrequester.hpp"

///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmmProvider/inc/ucmmprovider.hpp
//#include "src/app/Ucmm/Components/UcmmProvider/inc/ucmmprovider.hpp"

#include "system/swupdate/test_mpc4/SWUP_UT/Ucmm/mocks/requesterprovider/requesterprovider.hpp"
//#include "eventbus.hpp"
#include "system/swupdate/test_mpc4/SWUP_UT/Ucmm/mocks/requesterprovider/ucmrequesterprovider.hpp"

namespace Executable
{
std::atomic<bool> stopMain{false};
extern "C" {
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    Executable::stopMain = true;
}
}
}  // namespace Executable

static const char* mockGetEnvResult = nullptr;

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
/*
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::swupdate::per;
using namespace bosch::bsw::ucmm;
*/
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::swupdate::per;
using namespace bosch::bsw::ucm;
using namespace bosch::bsw::ucmm;


class DaTester : public EventService
{
public:
    using Ptr = std::unique_ptr<DaTester>;

    DaTester(otaclient::ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr),"DaTester")
        , m_paraRef{paraRef}
    {

        #ifdef ENABLE_NO_UPDATE_MODE
            Log_Debug(m_paraRef.log) << "xbxb create Da tester ENABLE_NO_UPDATE_MODE";
        #else
            Log_Debug(m_paraRef.log) << "xbxb create Da tester DISABLE_NO_UPDATE_MODE";
        #endif
        Log_Debug(m_paraRef.log) << "xbxb create Da tester";
        registerEventCallback(MsgId::kDaGetReady,
                              [this](Message& msg) {
                                  DaGetReadyReq* daGetReadyReq = dynamic_cast<DaGetReadyReq*>(&msg);
                                //   bool ready = daGetReadyRes->getReady();
                                //   WarnL << "kDaGetReady " << ready;
                                //   m_paraRef.dataMgr->setReady(daGetReadyRes.getReady());
                                  m_paraRef.dataMgr->setReady(true);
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
                                  //WarnL << "kDaGetResultInd";
                                  DaGetResultInd* upgradeResult = dynamic_cast<DaGetResultInd*>(&msg);
                                  info = upgradeResult->getDetailInfo();
                              });
    }

    String m_softwareVersionNumber{""};
    bool recvRes{false};
    String info = "";

private:
    otaclient::ComponentParameterRef& m_paraRef;
};


class StmTester : public EventService
{
public:
    using Ptr = std::unique_ptr<StmTester>;

    StmTester(otaclient::ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr),"StmReqTester")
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
    otaclient::ComponentParameterRef& m_paraRef;
};


class VehicleDataRequesterTester : public EventService
{
public:
    using Ptr = std::unique_ptr<VehicleDataRequesterTester>;

    VehicleDataRequesterTester(otaclient::ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr), "VDaRequester")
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
    otaclient::ComponentParameterRef& m_paraRef;
};

class UcmmRequesterTester : public EventService
{
public:
    using Ptr = std::unique_ptr<UcmmRequesterTester>;
    UcmmRequesterTester(otaclient::ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr),"UCMMRequester")
        , m_paraRef{paraRef}
    {
        Log_Debug(m_paraRef.log) << "xbxb create UcmmRequesterMgrTester";
        registerEventCallback(MsgId::kFuncTransferVehiclePackage,
                              [this](Message& msg) {
                                WarnL << "ucmm req receive kFuncTransferVehiclePackage, send to ucmm provider";                               
                                // in func: transferVehiclePackageHeaderReq
                                  //1.simulate the proxy call to ucmm provider
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<FuncTransferVehiclePackageReqProxy>());
                                  Array<UInt8, 16> vehiclePackageId;
                                  sleep(1);
                                // 2.send FuncTransferVehiclePackageRes to otaclient FM
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncTransferVehiclePackageRes>(vehiclePackageId));
                                // new thread -> monitor the install status -> send evenet 
                                  startCheckCampaignFinishedThread(std::chrono::steady_clock::now(), 3600);

                                //getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmmVehiclePackageTransferReq>());
                              });
        registerEventCallback(MsgId::kFuncTransferVehiclePackageData,
                              [this](Message& msg) {

                                //1. transfer data, call proxy  TransferData and TransferExit
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<FuncTransferVehiclePackageDataReqProxy>());
                                  sleep(1);
                                //2. Transfer exit, call proxy 

                                //3. send event FuncTransferVehiclePackageDataRes
                                  WarnL << "kFuncTransferVehiclePackageData";
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncTransferVehiclePackageDataRes>());
                                  //sleep(1);

                                  //WarnL << "kUcmmSoftwarePackageTransfer";
                                  //getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmmSoftwarePackageTransferReq>("app_1"));
                              });
        registerEventCallback(MsgId::kFuncTransferSoftwarePackageData,
                              [this](Message& msg) {
                                  WarnL << "kFuncTransferSoftwarePackageData";
                                  FuncTransferSoftwarePackageDataReq* spkgReq = dynamic_cast<FuncTransferSoftwarePackageDataReq*>(&msg);
                                  PkgInfo::Ptr pkgPtr = spkgReq->getPkgInfoPtr();

                                //new thread to transfer sw package data
                                Log_Info(m_paraRef.log) << "----- UCMM Req SW TransferStart to UCMM provider -----";
                                getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<FuncTransferSoftwarePackageDataReqProxy>());

                                sleep(1);
                                // tryTransferData
                                Log_Info(m_paraRef.log) << "----- Use ServiceInterface TransferData().----- ";
                                getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<FuncTransferSoftwarePackageDataProxy>());

                                sleep(1);
                                /* TransferExit */
                                Log_Info(m_paraRef.log) << "----- Use ServiceInterface TransferExit().----- ";
                                getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<FuncTransferSoftwarePackageExitProxy>());

                                getEvent().sendEvent(spkgReq->getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncTransferSoftwarePackageDataRes>(pkgPtr));
                              });

        registerEventCallback(MsgId::kFuncStartActivating,
                              [this](Message& msg) {
                                  WarnL << "UCMM Requester received kFuncStartActivating";

                                // 1. call proxy to UCMM provider
                                Log_Info(m_paraRef.log) << "----- Use ServiceInterface Activate().----- ";
                                getEvent().sendEvent(msg.getSeqId(), EventId::EventUcmmProvider, std::make_unique<FuncActiveProxy>());                

                                //update activating flag
                                Log_Info(m_paraRef.log) << "----- set Activate falg to false.----- ";
                                otaclient::OtaPersistence::setStartActivateFlag(m_paraRef.persistence, false);

                                sleep(2);
                                // 2. if successed, update result/percent, 
                                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kActivateSucceed);
                                //m_paraRef.dataMgr->setProgress(DataMgr::Step::kUcmmProcess, static_cast<Percent>(100));
                                // 3. request enter normal mode
                                getEvent().sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<FuncSystemModeChangeReq>(FuncSystemModeChangeReq::SystemModeType::kNormal));


                                // notify finish
                                  getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<UcmmUpdateFinishReq>(true));
                              
                                  // request reboot
                                  getEvent().sendEvent(kNewSeqId, EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
                              
                                });
    }

private:
    otaclient::ComponentParameterRef& m_paraRef;
    void startCheckCampaignFinishedThread(const std::chrono::steady_clock::time_point& startTimestamp, Int64 timeoutSeconds);
    void checkCampaignFinished(const std::chrono::steady_clock::time_point& startTimestamp, Int64 timeoutSeconds);
    //void transferSoftwarePackageData(FuncTransferSoftwarePackageDataReq::Ptr spkgReq);
};



void UcmmRequesterTester::startCheckCampaignFinishedThread(const std::chrono::steady_clock::time_point& startTimestamp, Int64 timeoutSeconds)
{
    // end running thread first

    Log_Info(m_paraRef.log) << "starting CheckCampaignFinishedThread";
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    Thread(&UcmmRequesterTester::checkCampaignFinished, this, startTimestamp, timeoutSeconds).detach();
}

void UcmmRequesterTester::checkCampaignFinished(const std::chrono::steady_clock::time_point& startTimestamp, Int64 timeoutSeconds)
{
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("checkFinished");

    bool m_endCheckCampaignFlag = false;
    bool m_checktransferstateFlag = false;
    bool m_checkrequestedpackageFlag = false;
    UInt8 transferstate = 0x00;
    
    bool m_checktransferstatusFlag = false;

    using UCM_State = swupdate::com::UpgradeResultType;
    UCM_State upgraderesult_default;
    UCM_State upgraderesult;
    //String swname; 
    swupdate::com::UpgradeResultType lastUpgradeRs = swupdate::com::UpgradeResultType::kIdle;
    swupdate::com::UpgradeResultVectorType lastUpgradeVec;
    std::chrono::steady_clock::time_point lastTimestamp = std::chrono::steady_clock::now();
    while (!m_endCheckCampaignFlag) {
        std::chrono::steady_clock::time_point endTimestamp = std::chrono::steady_clock::now();
        Int64 elapsedTime = std::chrono::duration_cast<std::chrono::seconds>(endTimestamp - startTimestamp).count();
        if (elapsedTime > timeoutSeconds) {
            Log_Error(m_paraRef.log) << "UPGRADE timeout";
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kOtherFailures);
            m_paraRef.dataMgr->setUpgradeErrorCode(swupdate::com::ErrorCode::UpgradeTimeout);
            break;
        }
        //check transfer state
        if(m_checktransferstateFlag == false)
        {
            transferstate = otaclient::OtaPersistence::getTransStateFlag(m_paraRef.persistence, 0);
            upgraderesult = ucm::OtaPersistence::getUcmState(m_paraRef.persistence, upgraderesult_default);
        }

        if(transferstate == 0x02)
        {
            Log_Info(m_paraRef.log) << "transfer state == 2, need send event to UCMM requester -----------------------------";
            //m_checktransferstateFlag = true;
            transferstate = 0x00;
            otaclient::OtaPersistence::setTransStateFlag(m_paraRef.persistence, transferstate);
            
            getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmVehiclePackageTransferReq>());
        }
        else if(transferstate == 0x03)
        {
            Log_Info(m_paraRef.log) << "transfer state == 3, need send event to UCMM requester -----------------------------";
            //m_checktransferstateFlag = true;
            transferstate = 0x00;
            otaclient::OtaPersistence::setTransStateFlag(m_paraRef.persistence, transferstate);
            getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmStartUpdatingReq>());
        }
        else
        {
            //do nothing
        }

        //ota client check finished thread get update status kInstallSucceed
        if(upgraderesult == swupdate::com::UpgradeResultType::kInstallSucceed)
        {

            #ifdef ENABLE_NO_UPDATE_MODE

            Log_Info(m_paraRef.log) << "get kInstallSucceed, directly go to activating state -----------------------------";
            otaclient::OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
            otaclient::OtaPersistence::setStartActivateFlag(m_paraRef.persistence, true);
            ucm::OtaPersistence::setUcmState(m_paraRef.persistence, upgraderesult_default);
            
            Log_Info(m_paraRef.log) << "request stm to change system mode to update to make ECU go to enter update mode req in next power cycle";
            otaclient::OtaPersistence::setSystemModeFlag(m_paraRef.persistence, true);

            UCM_State upgraderesult_default = swupdate::com::UpgradeResultType::kIdle;
            
            getEvent().sendEvent(kNewSeqId, EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
            //getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<StmEnterUpdateModeReq>());
            #else

            Log_Info(m_paraRef.log) << "get kInstallSucceed, need trigger ecu reset -----------------------------";
            otaclient::OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
            otaclient::OtaPersistence::setStartActivateFlag(m_paraRef.persistence, true);
            getEvent().sendEvent(kNewSeqId, EventId::EventStmRequester, std::make_unique<FuncSystemRebootReq>());
            UCM_State upgraderesult_default = swupdate::com::UpgradeResultType::kIdle;
            ucm::OtaPersistence::setUcmState(m_paraRef.persistence, upgraderesult_default);

            #endif

            

        }

        String swname;
        //check requested package
        if(m_checkrequestedpackageFlag == false)
        {
            //char* swnamedefault;
            swname = otaclient::OtaPersistence::getRequestedPackage(m_paraRef.persistence, "default_package");
        }
        //if (!swname.empty())
        if(swname == "app_1")
        {
            m_checkrequestedpackageFlag = true;
            Log_Info(m_paraRef.log) << "requested package name: " << swname;
            getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager, std::make_unique<UcmmSoftwarePackageTransferReq>(swname));
            swname = "null";
        }


        Log_Info(m_paraRef.log) << "checkCampaignFinishedThread -----------------------------";
        std::ignore = sleep(3);
    }


    Log_Info(m_paraRef.log) << "checkCampaignFinishedThread exit";
}

class OTA_C_FunctionManager_Test : public ::testing::Test
{
public:

    virtual void TearDown()
    {
        //STUB;
        if(functionManager)
        {
            functionManager->stop();
            functionManager.reset();
        }


        datester->stop();
        datester.reset();

        ucmmProvider->stop();
        ucmmProvider.reset();

        functionManager_ucmm->stop();   
        functionManager_ucmm.reset();   

        functionManager_ucm->stop();   
        functionManager_ucm.reset();   

        ucmRequesterMgr->stop();
        ucmRequesterMgr.reset();

        ucmmRequesterTester->stop();
        ucmmRequesterTester.reset();

        VehiDataRequesterTester->stop();
        VehiDataRequesterTester.reset();

        stmRequesterTester->stop();
        stmRequesterTester.reset();

        ucmProvider->stop();
        ucmProvider.reset();

        driveUpdatertester->stop();
        driveUpdatertester.reset();
        //ucmmprovidersocket->stop();
        //ucmmprovidersocket.reset();
        // 清理其他资源...
    }
    virtual void SetUp()
    {
        //STUB;
        Int32 payloadSize = 0;
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);
   
        #if 0
        ConsoleChannel::Ptr ucmm_log = std::make_unique<ConsoleChannel>(String("ucmm_log"), LogLevel::LInfo);
        logger_ucmm = Logger::get();
        logger_ucmm->add(ucmm_log);
        logger_ucmm->setLevel(LogLevel::LTrace);
        #endif 

        ///home/xbe3szh/Desktop/test/UT_SWupdate/SWUP_UT/dummy/images/update.zip
        //persistence = std::make_shared<JsonPersistence>(String("./ota.db"));

        //const char* base_1 = getenv("DEST_DB_FILE");
        //String dbpath = String(base_1); 
        String dbpath = String(getenv("DEST_DB_FILE") ?: "./dummy/ota.db");
        //persistence = std::make_shared<JsonPersistence>(String("/home/xbe3szh/Desktop/test/UT_SWupdate/SWUP_UT/dummy/ota.db"));
        persistence = std::make_shared<JsonPersistence>(dbpath);

        dataMgr = std::make_shared<otaclient::DataMgr>(logger, persistence);
        parameterRef = new otaclient::ComponentParameterRef{logger, persistence, dataMgr};

        dataMgr_ucm = std::make_shared<ucm::DataMgr>(logger, persistence);
        parameterRef_ucm = new ucm::ComponentParameterRef(logger, persistence, dataMgr_ucm);

        //dataMgr_ucmm = std::make_shared<ucmm::DataMgr>(logger_ucmm);
        //parameterRef_ucmm = new ucmm::ComponentParameterRef(logger_ucmm, persistence, dataMgr_ucmm);
        dataMgr_ucmm = std::make_shared<ucmm::DataMgr>(logger);
        parameterRef_ucmm = new ucmm::ComponentParameterRef(logger, persistence, dataMgr_ucmm);

        // 现在可以安全使用 *parameterRef
        datester = std::make_unique<DaTester>(*parameterRef, std::make_unique<Event>(EventId::EventDaProvider));
        datester->start();

        functionManager = std::make_unique<otaclient::FunctionManager>(*parameterRef, std::make_unique<Event>(EventId::EventFunctionManager));
        functionManager->start();
        WarnL << "xbxbx start UCMM FuncM";
        functionManager_ucmm = std::make_unique<ucmm::FunctionManager>(*parameterRef_ucmm, std::make_unique<Event>(EventId::EventFunctionManager_UCMM));
        functionManager_ucmm->start();       
        WarnL << "xbxbx start UCM FuncM";
        functionManager_ucm = std::make_unique<ucm::FunctionManager>(*parameterRef_ucm, std::make_unique<Event>(EventId::EventFunctionManager_UCM));
        functionManager_ucm->start();     

        VehiDataRequesterTester = std::make_unique<VehicleDataRequesterTester>(*parameterRef, std::make_unique<Event>(EventId::EventVehicleDataRequester));
        VehiDataRequesterTester->start();

        #if 1
        // test for UCMM requester
        ucmmRequesterTester = std::make_unique<UcmmRequesterTester>(*parameterRef, std::make_unique<Event>(EventId::EventUcmmRequester));
        ucmmRequesterTester->start();

        //ucmmRequesterTester = std::make_unique<UCMMRequester>(*parameterRef, std::make_unique<Event>(EventId::EventUcmmRequester),payloadSize);
        //ucmmRequesterTester->start();
        
        //ucmmprovidersocket = std::make_unique<UcmmProviderSocketServer>(*parameterRef_ucmm, std::make_unique<Event>(EventId::EventUcmmProvider));
        //ucmmprovidersocket->start();

        // test for UCMM provider
        ucmmProvider = std::make_unique<UcmmProviderTester>(*parameterRef_ucmm, std::make_unique<Event>(EventId::EventUcmmProvider));
        ucmmProvider->start();

        ucmRequesterMgr = std::make_unique<UcmRequesterMgrTester>(*parameterRef_ucmm, std::make_unique<Event>(EventId::EventUcmRequesterMgr));
        ucmRequesterMgr->start();

        ucmProvider = std::make_unique<UcmProviderTester>(*parameterRef_ucm, std::make_unique<Event>(EventId::EventUcmProvider));
        ucmProvider->start();

        #endif
        //stmRequesterTester = std::make_unique<StmTester>(*parameterRef, std::make_unique<Event>(EventId::EventStmRequester));       
        stmRequesterTester = std::make_unique<StmRequester>(*parameterRef, std::make_unique<Event>(EventId::EventStmRequester));
        stmRequesterTester->start();

        driveUpdatertester = std::make_unique<DriveUpdaterTester>(*parameterRef_ucm, std::make_unique<Event>(EventId::EventDriveUpdaterProvider));
        driveUpdatertester->start();


    }
    otaclient::ComponentParameterRef* parameterRef{nullptr};
    Logger::Ptr logger{nullptr};
    otaclient::FunctionManager::Ptr functionManager{nullptr};

    ucm::ComponentParameterRef* parameterRef_ucm{nullptr};
    ucm::FunctionManager::Ptr functionManager_ucm{nullptr};

    Logger::Ptr logger_ucmm{nullptr};
    ucmm::FunctionManager::Ptr functionManager_ucmm{nullptr};
    ucmm::ComponentParameterRef* parameterRef_ucmm{nullptr};

    DaTester::Ptr datester{nullptr};

    Persistence::Ptr persistence;
    otaclient::DataMgr::Ptr dataMgr{nullptr};
    ucm::DataMgr::Ptr dataMgr_ucm{nullptr};
    ucmm::DataMgr::Ptr dataMgr_ucmm{nullptr};
    UcmmProviderTester::Ptr ucmmProvider{nullptr};
    //UcmmProviderSocketServer::Ptr ucmmprovidersocket{nullptr};
    UcmRequesterMgrTester::Ptr ucmRequesterMgr{nullptr};

    //UCMMRequester::Ptr ucmmRequesterTester{nullptr};
    UcmmRequesterTester::Ptr ucmmRequesterTester{nullptr};
    
    VehicleDataRequesterTester::Ptr VehiDataRequesterTester{nullptr};
    //StmTester::Ptr stmRequesterTester{nullptr};
    StmRequester::Ptr stmRequesterTester{nullptr};
    UcmProviderTester::Ptr ucmProvider{nullptr};
    std::thread m_thread;


    DriveUpdaterTester::Ptr driveUpdatertester{nullptr};

};
/*
TEST_F(OTA_C_FunctionManager_Test, buildFunc)
{
    //functionManager->stop();
    functionManager->buildFunc(FuncId::kinit);
    functionManager->buildFunc(FuncId::kError);
    functionManager->buildFunc(FuncId::kDownload);
    functionManager->buildFunc(FuncId::kDelPkg);
    //functionManager->start();
}
*/

#ifdef ENABLE_NO_UPDATE_MODE




TEST_F(OTA_C_FunctionManager_Test, diag_trigger_update_0)
{
    WarnL << "------------------------------------------ normal state trigger OTA update start ------------------------------------------";

    //char* base_1 = getenv("OTA_UT_DEST_FILE");
    //String pkg_path = String(base_1.c_str()); 
    String pkg_path = String(getenv("OTA_UT_DEST_FILE") ?: "./images/update.zip");
    WarnL << "xbxb send DiagUpgradeStartReq with package path" << getenv("OTA_UT_DEST_FILE");
    //auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, false, false, false,"/home/xbe3szh/Desktop/test/UT_SWupdate/SWUP_UT/dummy/images/update.zip");
    auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, false, false, false,pkg_path);

    // SeqId id = functionManager->getEvent().setMsgId(*msgPtr.get());
    // daProvider->safeMapEmplace(id, std::move(p));
    //Log_Debug(m_paraRef.log) << "xbxb send DiagUpgradeStartReq";
    WarnL << "xbxb send DiagUpgradeStartReq";
    datester->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));

    std::this_thread::sleep_for(std::chrono::seconds(30));
    WarnL << "------------------------------------------ normal state trigger OTA update end ------------------------------------------";
}

TEST_F(OTA_C_FunctionManager_Test, diag_trigger_update_1)
{
    WarnL << "------------------------------------------ Back to Normal mode Start ------------------------------------------";
    std::this_thread::sleep_for(std::chrono::seconds(10));
    WarnL << "------------------------------------------ Back to Normal mode End ------------------------------------------";
}




#else



TEST_F(OTA_C_FunctionManager_Test, diag_trigger_update_0)
{
    WarnL << "------------------------------------------ normal state start ------------------------------------------";

    //char* base_1 = getenv("OTA_UT_DEST_FILE");
    //String pkg_path = String(base_1.c_str()); 
    String pkg_path = String(getenv("OTA_UT_DEST_FILE") ?: "./images/update.zip");
    WarnL << "xbxb send DiagUpgradeStartReq with package path" << getenv("OTA_UT_DEST_FILE");
    //auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, false, false, false,"/home/xbe3szh/Desktop/test/UT_SWupdate/SWUP_UT/dummy/images/update.zip");
    auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, false, false, false,pkg_path);

    // SeqId id = functionManager->getEvent().setMsgId(*msgPtr.get());
    // daProvider->safeMapEmplace(id, std::move(p));
    //Log_Debug(m_paraRef.log) << "xbxb send DiagUpgradeStartReq";
    WarnL << "xbxb send DiagUpgradeStartReq";
    datester->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));

    std::this_thread::sleep_for(std::chrono::seconds(5));
    WarnL << "------------------------------------------ normal state end ------------------------------------------";
}

TEST_F(OTA_C_FunctionManager_Test, diag_trigger_update_1)
{
    WarnL << "------------------------------------------ update state transfer start ------------------------------------------";
    std::this_thread::sleep_for(std::chrono::seconds(20));
    WarnL << "------------------------------------------ update state transfer end ------------------------------------------";
}


TEST_F(OTA_C_FunctionManager_Test, diag_trigger_update_2)
{
    WarnL << "------------------------------------------ update state activating start ------------------------------------------";
    std::this_thread::sleep_for(std::chrono::seconds(10));
    WarnL << "------------------------------------------ update state activating end ------------------------------------------";
}
TEST_F(OTA_C_FunctionManager_Test, diag_trigger_update_3)
{
    WarnL << "------------------------------------------ back to normal mode start ------------------------------------------";
    std::this_thread::sleep_for(std::chrono::seconds(10));
    WarnL << "------------------------------------------ back to normal mode end ------------------------------------------";
}

#endif




}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
