/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/otaclient/Components/campaignphasefinish_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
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
#include "campaignphasefinish.hpp"
#include "campaignphasebase.hpp"
#include "upgradehistory.hpp"
#include "message_diag.hpp"
//#include "ucmmrequester.hpp"
#include "jsonpersistence.hpp"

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

class UcmmReqTester : public EventService
{
public:
    using Ptr = std::unique_ptr<UcmmReqTester>;

    UcmmReqTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncGetCampaignHistory,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
        registerEventCallback(MsgId::kFuncCancelAsRollback,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
        registerEventCallback(MsgId::kFuncCancelAsRevert,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
        registerEventCallback(MsgId::kFuncFinish,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    Bool m_recRes{false};
};

class BootChainTester : public EventService
{
public:
    using Ptr = std::unique_ptr<BootChainTester>;

    BootChainTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncGetActiveBootChain,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    Bool m_recRes{false};
};

class StmTester : public EventService
{
public:
    using Ptr = std::unique_ptr<StmTester>;

    StmTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kFuncChangeSystemMode,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });

        registerEventCallback(MsgId::kFuncSystemReboot,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    Bool m_recRes{false};
};

class DaTester : public EventService
{
public:
    using Ptr = std::unique_ptr<DaTester>;

    DaTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kDaFinishAndReboot,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
        registerEventCallback(MsgId::kDaGetActiveBootChain,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    Bool m_recRes{false};
};

class DiagTester : public EventService
{
public:
    using Ptr = std::unique_ptr<DiagTester>;

    DiagTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kDiagGetActiveBootChain,
                              [this](Message& msg) {
                                  m_recRes = true;
                              });
    }

private:
    ComponentParameterRef& m_paraRef;
    Bool m_recRes{false};
};

class CampaignFinish_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;
        ucmmReqTester->stop();
        ucmmReqTester.reset();

        bootChainTester->stop();
        bootChainTester.reset();

        stmTester->stop();
        stmTester.reset();

        daTester->stop();
        daTester.reset();

        diagTester->stop();
        diagTester.reset();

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

        ucmmReqTester = std::make_unique<UcmmReqTester>(*parameterRef, std::make_unique<Event>(EventId::EventUcmmRequester));
        ucmmReqTester->start();

        bootChainTester = std::make_unique<BootChainTester>(*parameterRef, std::make_unique<Event>(EventId::EventBootChainProvider));
        bootChainTester->start();

        stmTester = std::make_unique<StmTester>(*parameterRef, std::make_unique<Event>(EventId::EventStmRequester));
        stmTester->start();

        daTester = std::make_unique<DaTester>(*parameterRef, std::make_unique<Event>(EventId::EventDaProvider));
        daTester->start();

        diagTester = std::make_unique<DiagTester>(*parameterRef, std::make_unique<Event>(EventId::EventDiagProvider));
        diagTester->start();

        eventPtr = std::make_shared<EventService>(std::make_unique<Event>(EventId::EventFunctionManager));
        camFinish = std::make_unique<CampaignPhaseFinish>(*parameterRef, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
    CampaignPhaseFinish::Ptr camFinish{nullptr};
    UcmmReqTester::Ptr ucmmReqTester{nullptr};
    BootChainTester::Ptr bootChainTester{nullptr};
    StmTester::Ptr stmTester{nullptr};
    DaTester::Ptr daTester{nullptr};
    DiagTester::Ptr diagTester{nullptr};
    EventService::Ptr eventPtr{nullptr};
};

TEST_F(CampaignFinish_Test, proc)
{
    auto msgPtr = std::make_unique<FuncStartFinishingReq>();
    PhaseId phaseId = camFinish->proc(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kFinishing);

    auto msgPtr_1 = std::make_unique<FuncStartRevertingReq>();
    phaseId = camFinish->proc(*msgPtr_1);
    EXPECT_EQ(phaseId, PhaseId::kError);
}

TEST_F(CampaignFinish_Test, changeSts)
{
    EXPECT_EQ(camFinish->changeSts(CampaignPhaseFinish::StsId::kIdle), PhaseId::kIdle);
    EXPECT_EQ(camFinish->changeSts(CampaignPhaseFinish::StsId::kDone), PhaseId::kIdle);
    EXPECT_EQ(camFinish->changeSts(CampaignPhaseFinish::StsId::kWorking), PhaseId::kFinishing);
    EXPECT_EQ(camFinish->changeSts(CampaignPhaseFinish::StsId::kCancelling), PhaseId::kCancelling);
    EXPECT_EQ(camFinish->changeSts(CampaignPhaseFinish::StsId::kReverting), PhaseId::kReverting);
}

TEST_F(CampaignFinish_Test, updateFinish_wrong_msg)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    PhaseId phaseId = camFinish->updateFinish(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kFinishing);
}

TEST_F(CampaignFinish_Test, updateFinish_true_result)
{
    auto msgPtr = std::make_unique<UcmmUpdateFinishReq>(true, false);
    PhaseId phaseId = camFinish->updateFinish(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kIdle);
}

TEST_F(CampaignFinish_Test, updateFinish_need_get_error_code)
{
    auto msgPtr = std::make_unique<UcmmUpdateFinishReq>(false, true);
    PhaseId phase = camFinish->updateFinish(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

TEST_F(CampaignFinish_Test, finishResult_need_get_error_code)
{
    OtaPersistence::setStartActivateFlag(persistence, true);
    CampaignPhaseFinish::StsId stsId = camFinish->finishResult(false, true, 0);
    ASSERT_EQ(stsId, CampaignPhaseFinish::StsId::kWorking);
    ASSERT_FALSE(OtaPersistence::getStartActivateFlag(persistence, true));
    sleep(1);
    ASSERT_TRUE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignFinish_Test, finishResult_not_get_error_code)
{
    OtaPersistence::setStartActivateFlag(persistence, true);
    CampaignPhaseFinish::StsId stsId = camFinish->finishResult(true, false, 0);
    ASSERT_EQ(stsId, CampaignPhaseFinish::StsId::kDone);
    ASSERT_FALSE(OtaPersistence::getStartActivateFlag(persistence, false));
    sleep(1);
    ASSERT_FALSE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignFinish_Test, startFinishing_auto)
{
    auto msgPtr = std::make_unique<FuncStartFinishingReq>();
    OtaPersistence::setAutoFinishFlag(persistence, true);
    PhaseId phase = camFinish->startFinishing(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    sleep(1);
    ASSERT_TRUE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignFinish_Test, startFinishing_non_auto)
{
    auto msgPtr = std::make_unique<FuncStartFinishingReq>();
    OtaPersistence::setAutoFinishFlag(persistence, false);
    PhaseId phase = camFinish->startFinishing(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    sleep(1);
    ASSERT_FALSE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignFinish_Test, finishAndReboot)
{
    auto msgPtr = std::make_unique<DaFinishAndRebootReq>();
    PhaseId phase = camFinish->finishAndReboot(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    sleep(1);
    ASSERT_TRUE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignFinish_Test, changeBootChainAndRollback)
{
    auto msgPtr = std::make_unique<DaChangeBootChainReq>();
    PhaseId phase = camFinish->changeBootChainAndRollback(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kReverting);
}

TEST_F(CampaignFinish_Test, finishRes_succeed)
{
    auto msgPtr = std::make_unique<FuncFinishRes>(FuncFinishRes::FinishResult::kSucceed);
    PhaseId phase = camFinish->finishRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(stmTester->m_recRes);
}

TEST_F(CampaignFinish_Test, finishRes_succeed_doip)
{
    OtaPersistence::setRebootAfterActivateFlag(persistence, true);
    auto msgPtr = std::make_unique<FuncFinishRes>(FuncFinishRes::FinishResult::kSucceed);
    PhaseId phase = camFinish->finishRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(stmTester->m_recRes);
    ASSERT_FALSE(daTester->m_recRes);
}

TEST_F(CampaignFinish_Test, finishRes_succeed_ota)
{
    OtaPersistence::setRebootAfterActivateFlag(persistence, false);
    camFinish->m_rebootByDa = true;
    auto msgPtr = std::make_unique<FuncFinishRes>(FuncFinishRes::FinishResult::kSucceed);
    PhaseId phase = camFinish->finishRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_TRUE(stmTester->m_recRes);
    ASSERT_TRUE(daTester->m_recRes);
}

TEST_F(CampaignFinish_Test, finishRes_failed)
{
    OtaPersistence::setEnableRollbackFlag(persistence, true);
    auto msgPtr = std::make_unique<FuncFinishRes>(FuncFinishRes::FinishResult::kFailed);
    PhaseId phase = camFinish->finishRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kIdle);
    sleep(1);
    ASSERT_FALSE(stmTester->m_recRes);
}

TEST_F(CampaignFinish_Test, finishRes_wrong_msg_type)
{
    auto msgPtr = std::make_unique<FuncCancelAsRollbackRes>(false);
    PhaseId phase = camFinish->finishRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kFinishing);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch