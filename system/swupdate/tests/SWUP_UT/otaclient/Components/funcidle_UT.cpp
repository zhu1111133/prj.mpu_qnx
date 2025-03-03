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

/// @file         tests/SWUP_UT/otaclient/funcidle_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       ULU4sgh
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
#include "errorcode.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "functionmanager.hpp"
#include "message_fun.hpp"
#include "monkey.hpp"
#include "message_security.hpp"
#include "message_da.hpp"
#include "message_ucmm.hpp"
#include "commonconst.hpp"
#include "upgradehistory.hpp"
#include "campaignphasebase.hpp"
#include "funcidle.hpp"
#include "upgradehistory.hpp"
#include "message_diag.hpp"
#include "pkgInfoTar.hpp"
#include "commonpath.hpp"
#include "jsonpersistence.hpp"
#include <fstream>
#include <future>
#include <string>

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

class FuncId_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;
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
        parameterRefPtr = new ComponentParameterRef(logger, persistence, dataMgr);
        pkgMgr = std::make_shared<PkgMgr>(*parameterRefPtr);

        eventPtr = std::make_shared<EventService>(std::make_unique<Event>(EventId::EventFunctionManager));
        funcIdle = std::make_shared<FuncIdle>(*parameterRefPtr, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    FuncIdle::Ptr funcIdle{nullptr};
    EventService::Ptr eventPtr{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    ComponentParameterRef* parameterRefPtr{nullptr};
};

TEST_F(FuncId_Test, diagRequestFile)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcIdle->diagRequestFile(*msgPtr);
}

TEST_F(FuncId_Test, updateFinish)
{
    funcIdle->updateFinish();
}

TEST_F(FuncId_Test, ucmmReset)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcIdle->ucmmReset(*msgPtr);
}

TEST_F(FuncId_Test, clearDtcRes)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcIdle->clearDtcRes(*msgPtr);
    OtaPersistence::setEnableOTAAutoReset(persistence, true);
    funcIdle->clearDtcRes(*msgPtr);
    OtaPersistence::setEnableOTAAutoReset(persistence, false);
    funcIdle->clearDtcRes(*msgPtr);
}

TEST_F(FuncId_Test, daNotifyFinish)
{
    ActionVectorType actionList;
    auto msgPtr = std::make_unique<DaNotifyFinishReq>(actionList);
    funcIdle->daNotifyFinish(*msgPtr);

    actionList.push_back(FinishAction::kCleanDTC);
    actionList.push_back(static_cast<FinishAction>(0x0002));
    auto msgPtr_1 = std::make_unique<DaNotifyFinishReq>(actionList);
    funcIdle->daNotifyFinish(*msgPtr_1);
}

TEST_F(FuncId_Test, daUpgradeStart)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcIdle->daUpgradeStart(*msgPtr);

    system("rm -rf /tmp/update/bsw/.*");
    system("echo \"0x01 0x02\" > /tmp/update/bsw/test.rsa");
    system("touch /tmp/update/bsw/test.zip");
    String command = "mkdir -p " + ota_paths::BASE_DIR;
    system(command.c_str());
    command = "mv /tmp/update/bsw/test.rsa " + ota_paths::BASE_DIR + "/update.rsa";
    system(command.c_str());

    std::string jsonStr = "{\"config\":\"/tmp/update/bsw/test.zip\",\"rsa\":\"/tmp/update/bsw/test.rsa\"}";
    auto msgPtr_1 = std::make_unique<DaUpgradeStartReq>(jsonStr, true, false, false, false, false);

    funcIdle->daUpgradeStart(*msgPtr_1);

    command = "rm " + ota_paths::BASE_DIR + "/update.rsa";
    system(command.c_str());
    funcIdle->daUpgradeStart(*msgPtr_1);
}

TEST_F(FuncId_Test, diagUpgradeStart)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcIdle->diagUpgradeStart(*msgPtr);

    auto msgPtr_1 = std::make_unique<DiagUpgradeStartReq>(true, true, true, true, true, "");
    funcIdle->diagUpgradeStart(*msgPtr_1);
}

TEST_F(FuncId_Test, stmEnterUpdateMode)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    msgPtr->m_errFlag = true;
    funcIdle->stmEnterUpdateMode(*msgPtr);

    auto msgPtr_1 = std::make_unique<StmEnterUpdateModeReq>(StmSystemMode::kIdle);
    OtaPersistence::setStartUpdateFlag(persistence, false);
    OtaPersistence::setStartRevertFlag(persistence, true);
    funcIdle->stmEnterUpdateMode(*msgPtr_1);
    persistence->StoreValue("SkipUpdateModeCheckForTestField", static_cast<UInt16>(true));
    std::cout << "getSkipUpdateModeCheckForTestFlag : " << OtaPersistence::getSkipUpdateModeCheckForTestFlag(persistence, false) << std::endl;
    OtaPersistence::setStartUpdateFlag(persistence, true);
    OtaPersistence::setStartRevertFlag(persistence, false);
    auto MsgPtr_2 = std::make_unique<StmEnterUpdateModeReq>(StmSystemMode::kNormal);
    funcIdle->stmEnterUpdateMode(*MsgPtr_2);
}

TEST_F(FuncId_Test, stmExitUpdateMode)
{
    OtaPersistence::setDoingCampaignFlag(persistence, false);
    OtaPersistence::setReportFinalSucceedFlag(persistence, true);

    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcIdle->stmExitUpdateMode(*msgPtr);

    OtaPersistence::setReportFinalSucceedFlag(persistence, false);
    funcIdle->stmExitUpdateMode(*msgPtr);

    OtaPersistence::setDoingCampaignFlag(persistence, true);
    persistence->StoreValue("SkipUpdateModeCheckForTestField", static_cast<UInt16>(true));
    auto msgPtr_1 = std::make_unique<StmExitUpdateModeReq>(StmSystemMode::kError);
    funcIdle->stmExitUpdateMode(*msgPtr_1);

    persistence->StoreValue("SkipUpdateModeCheckForTestField", static_cast<UInt16>(false));
    funcIdle->stmExitUpdateMode(*msgPtr_1);
}

TEST_F(FuncId_Test, diagVerifyCheck)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcIdle->diagVerifyCheck(*msgPtr);
}

TEST_F(FuncId_Test, proc)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcIdle->proc(*msgPtr);
}
}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch