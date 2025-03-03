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

/// @file         tests/SWUP_UT/otaclient/Components/campaignphaserevert_UT.cpp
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
#include "errorcode.hpp"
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
#include "campaignphaserevert.hpp"
#include "campaignphasebase.hpp"
#include "upgradehistory.hpp"
#include "message_diag.hpp"
#include "pkgInfoTar.hpp"
#include "jsonpersistence.hpp"
#include <fstream>
#include <future>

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

class CampaignPhaseRevert_Test : public ::testing::Test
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

        delete parameterRefPtr;
        parameterRefPtr = nullptr;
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

        ucmmReqTester = std::make_unique<UcmmReqTester>(*parameterRefPtr, std::make_unique<Event>(EventId::EventUcmmRequester));
        ucmmReqTester->start();

        bootChainTester = std::make_unique<BootChainTester>(*parameterRefPtr, std::make_unique<Event>(EventId::EventBootChainProvider));
        bootChainTester->start();

        stmTester = std::make_unique<StmTester>(*parameterRefPtr, std::make_unique<Event>(EventId::EventStmRequester));
        stmTester->start();

        eventPtr = std::make_shared<EventService>(std::make_unique<Event>(EventId::EventFunctionManager));
        camRevert = std::make_unique<CampaignPhaseRevert>(*parameterRefPtr, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    CampaignPhaseRevert::Ptr camRevert{nullptr};
    EventService::Ptr eventPtr{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    UcmmReqTester::Ptr ucmmReqTester{nullptr};
    BootChainTester::Ptr bootChainTester{nullptr};
    StmTester::Ptr stmTester{nullptr};
    ComponentParameterRef* parameterRefPtr{nullptr};
};

TEST_F(CampaignPhaseRevert_Test, proc)
{
    auto msgPtr = std::make_unique<FuncStartRollbackingReq>();
    PhaseId phaseId = camRevert->proc(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kReverting);

    auto msgPtr_1 = std::make_unique<FuncStartRevertingReq>();
    phaseId = camRevert->proc(*msgPtr_1);
    EXPECT_EQ(phaseId, PhaseId::kError);
}

TEST_F(CampaignPhaseRevert_Test, changeSts)
{
    EXPECT_EQ(camRevert->changeSts(CampaignPhaseRevert::StsId::kIdle), PhaseId::kIdle);
    EXPECT_EQ(camRevert->changeSts(CampaignPhaseRevert::StsId::kDone), PhaseId::kIdle);
    EXPECT_EQ(camRevert->changeSts(CampaignPhaseRevert::StsId::kCancelling), PhaseId::kCancelling);
    EXPECT_EQ(camRevert->changeSts(CampaignPhaseRevert::StsId::kWorking), PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevert_Test, updateFinish_wrong_msg)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    PhaseId phaseId = camRevert->updateFinish(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevert_Test, updateFinish_true_result)
{
    auto msgPtr = std::make_unique<UcmmUpdateFinishReq>(true, false);
    PhaseId phaseId = camRevert->updateFinish(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kIdle);
}

TEST_F(CampaignPhaseRevert_Test, updateFinish_need_get_error_code)
{
    auto msgPtr = std::make_unique<UcmmUpdateFinishReq>(false, true);
    PhaseId phase = camRevert->updateFinish(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kReverting);
}

TEST_F(CampaignPhaseRevert_Test, finishResult_need_get_error_code)
{
    OtaPersistence::setStartActivateFlag(persistence, true);
    CampaignPhaseRevert::StsId stsId = camRevert->finishResult(false, true, 0);
    ASSERT_EQ(stsId, CampaignPhaseRevert::StsId::kWorking);
    ASSERT_FALSE(OtaPersistence::getStartActivateFlag(persistence, true));
    sleep(1);
    ASSERT_TRUE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignPhaseRevert_Test, finishResult_not_get_error_code)
{
    OtaPersistence::setStartActivateFlag(persistence, true);
    CampaignPhaseRevert::StsId stsId = camRevert->finishResult(true, false, 0);
    ASSERT_EQ(stsId, CampaignPhaseRevert::StsId::kDone);
    ASSERT_FALSE(OtaPersistence::getStartActivateFlag(persistence, false));
    sleep(1);
    ASSERT_FALSE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignPhaseRevert_Test, startRollbacking)
{
    auto msgPtr = std::make_unique<FuncStartRollbackingReq>();
    PhaseId phase = camRevert->startRollbacking(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kReverting);
    sleep(1);
    ASSERT_TRUE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignPhaseRevert_Test, startReverting)
{
    auto msgPtr = std::make_unique<FuncStartRevertingReq>();
    PhaseId phase = camRevert->startReverting(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kReverting);
    sleep(1);
    ASSERT_TRUE(bootChainTester->m_recRes);
}

TEST_F(CampaignPhaseRevert_Test, cancelAsRollbackRes_succeed)
{
    OtaPersistence::setStartRevertFlag(persistence, false);
    auto msgPtr = std::make_unique<FuncCancelAsRollbackRes>(true);
    PhaseId phase = camRevert->cancelAsRollbackRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kIdle);
    ASSERT_TRUE(OtaPersistence::getStartRevertFlag(persistence, false));
    sleep(1);
    ASSERT_TRUE(stmTester->m_recRes);
}

TEST_F(CampaignPhaseRevert_Test, cancelAsRollbackRes_failed)
{
    OtaPersistence::setStartRevertFlag(persistence, true);
    auto msgPtr = std::make_unique<FuncCancelAsRollbackRes>(false);
    PhaseId phase = camRevert->cancelAsRollbackRes(*msgPtr);
    sleep(1);
    ASSERT_EQ(phase, PhaseId::kReverting);
    ASSERT_FALSE(OtaPersistence::getStartRevertFlag(persistence, true));
    ASSERT_TRUE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignPhaseRevert_Test, cancelAsRollbackRes_wrong_msg_type)
{
    OtaPersistence::setStartRevertFlag(persistence, true);
    auto msgPtr = std::make_unique<FuncCancelAsRevertRes>(false);
    PhaseId phase = camRevert->cancelAsRollbackRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kReverting);
    ASSERT_TRUE(OtaPersistence::getStartRevertFlag(persistence, false));
}

TEST_F(CampaignPhaseRevert_Test, cancelAsRevertRes_succeed_A)
{
    OtaPersistence::setStartRevertFlag(persistence, true);
    camRevert->m_activeBootChain = "A";
    OtaPersistence::setPackageHashA(persistence, "00AABB");
    auto msgPtr = std::make_unique<FuncCancelAsRevertRes>(true);
    PhaseId phase = camRevert->cancelAsRevertRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kIdle);
    ASSERT_FALSE(OtaPersistence::getStartRevertFlag(persistence, true));
    ASSERT_EQ(OtaPersistence::getPackageHashB(persistence, ""), "00AABB");
    sleep(1);
    ASSERT_TRUE(stmTester->m_recRes);
}

TEST_F(CampaignPhaseRevert_Test, cancelAsRevertRes_succeed_B)
{
    OtaPersistence::setStartRevertFlag(persistence, true);
    camRevert->m_activeBootChain = "B";
    OtaPersistence::setPackageHashB(persistence, "00CCCC");
    auto msgPtr = std::make_unique<FuncCancelAsRevertRes>(true);
    PhaseId phase = camRevert->cancelAsRevertRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kIdle);
    ASSERT_FALSE(OtaPersistence::getStartRevertFlag(persistence, true));
    ASSERT_EQ(OtaPersistence::getPackageHashA(persistence, ""), "00CCCC");
    sleep(1);
    ASSERT_TRUE(stmTester->m_recRes);
}

TEST_F(CampaignPhaseRevert_Test, cancelAsRevertRes_failed)
{
    OtaPersistence::setStartRevertFlag(persistence, true);
    auto msgPtr = std::make_unique<FuncCancelAsRevertRes>(false);
    PhaseId phase = camRevert->cancelAsRevertRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kReverting);
    ASSERT_FALSE(OtaPersistence::getStartRevertFlag(persistence, true));
    sleep(1);
    ASSERT_FALSE(stmTester->m_recRes);
}

TEST_F(CampaignPhaseRevert_Test, cancelAsRevertRes_wrong_msg_type)
{
    OtaPersistence::setStartRevertFlag(persistence, true);
    auto msgPtr = std::make_unique<FuncCancelAsRollbackRes>(false);
    PhaseId phase = camRevert->cancelAsRevertRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kReverting);
    ASSERT_TRUE(OtaPersistence::getStartRevertFlag(persistence, false));
}

TEST_F(CampaignPhaseRevert_Test, getActiveBootChainRes)
{
    auto msgPtr = std::make_unique<FuncGetActiveBootChainRes>("A");
    PhaseId phase = camRevert->getActiveBootChainRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kReverting);
    ASSERT_EQ(camRevert->m_activeBootChain, "A");
    sleep(1);
    ASSERT_TRUE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignPhaseRevert_Test, getActiveBootChainRes_wrong_msg_type)
{
    auto msgPtr = std::make_unique<FuncCancelAsRollbackRes>(false);
    PhaseId phase = camRevert->getActiveBootChainRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kReverting);
    sleep(1);
    ASSERT_FALSE(ucmmReqTester->m_recRes);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch