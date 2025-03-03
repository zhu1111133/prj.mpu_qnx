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

/// @file         tests/SWUP_UT/otaclient/Components/campaignphaseactivate_UT.cpp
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
#include "campaignphaseactivate.hpp"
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
        registerEventCallback(MsgId::kFuncActivate,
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

class CampaignActive_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;
        ucmmReqTester->stop();
        ucmmReqTester.reset();

        bootChainTester->stop();
        bootChainTester.reset();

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

        eventPtr = std::make_shared<EventService>(std::make_unique<Event>(EventId::EventFunctionManager));
        camActivate = std::make_unique<CampaignPhaseActivate>(*parameterRef, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
    CampaignPhaseActivate::Ptr camActivate{nullptr};
    UcmmReqTester::Ptr ucmmReqTester{nullptr};
    BootChainTester::Ptr bootChainTester{nullptr};
    EventService::Ptr eventPtr{nullptr};
};

TEST_F(CampaignActive_Test, proc)
{
    auto msgPtr = std::make_unique<FuncStartActivatingReq>();
    PhaseId phaseId = camActivate->proc(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kActivating);

    auto msgPtr_1 = std::make_unique<FuncStartRevertingReq>();
    phaseId = camActivate->proc(*msgPtr_1);
    EXPECT_EQ(phaseId, PhaseId::kError);
}

TEST_F(CampaignActive_Test, changeSts)
{
    EXPECT_EQ(camActivate->changeSts(CampaignPhaseActivate::StsId::kIdle), PhaseId::kIdle);
    EXPECT_EQ(camActivate->changeSts(CampaignPhaseActivate::StsId::kDone), PhaseId::kFinishing);
    EXPECT_EQ(camActivate->changeSts(CampaignPhaseActivate::StsId::kCancelling), PhaseId::kCancelling);
    EXPECT_EQ(camActivate->changeSts(CampaignPhaseActivate::StsId::kWorking), PhaseId::kActivating);
    EXPECT_EQ(camActivate->changeSts(CampaignPhaseActivate::StsId::kReverting), PhaseId::kReverting);
}

TEST_F(CampaignActive_Test, updateFinish_wrong_msg)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    PhaseId phaseId = camActivate->updateFinish(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kActivating);
}

TEST_F(CampaignActive_Test, updateFinish_true_result)
{
    auto msgPtr = std::make_unique<UcmmUpdateFinishReq>(true, false);
    PhaseId phaseId = camActivate->updateFinish(*msgPtr);
    EXPECT_EQ(phaseId, PhaseId::kFinishing);
}

TEST_F(CampaignActive_Test, updateFinish_need_get_error_code)
{
    auto msgPtr = std::make_unique<UcmmUpdateFinishReq>(false, true);
    PhaseId phase = camActivate->updateFinish(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kActivating);
}

TEST_F(CampaignActive_Test, finishResult_need_get_error_code)
{
    OtaPersistence::setStartActivateFlag(persistence, true);
    CampaignPhaseActivate::StsId stsId = camActivate->finishResult(false, true, 0);
    ASSERT_EQ(stsId, CampaignPhaseActivate::StsId::kWorking);
    ASSERT_FALSE(OtaPersistence::getStartActivateFlag(persistence, true));
    sleep(1);
    ASSERT_TRUE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignActive_Test, finishResult_not_get_error_code)
{
    OtaPersistence::setStartActivateFlag(persistence, true);
    CampaignPhaseActivate::StsId stsId = camActivate->finishResult(true, false, 0);
    ASSERT_EQ(stsId, CampaignPhaseActivate::StsId::kDone);
    ASSERT_FALSE(OtaPersistence::getStartActivateFlag(persistence, false));
    sleep(1);
    ASSERT_FALSE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignActive_Test, startActivating)
{
    auto msgPtr = std::make_unique<FuncStartActivatingReq>();
    OtaPersistence::setDoingCampaignFlag(persistence, true);
    PhaseId phase = camActivate->startActivating(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kActivating);
    ASSERT_TRUE(OtaPersistence::getActivatingFlag(persistence, false));
    sleep(1);
    ASSERT_TRUE(bootChainTester->m_recRes);
}

TEST_F(CampaignActive_Test, activateRes_succeed_A)
{
    camActivate->m_activeBootChain = "A";
    OtaPersistence::setPackageHashTemp(persistence, "00AABB");
    auto msgPtr = std::make_unique<FuncActivateRes>(FuncActivateRes::ActivateResult::kSucceed);
    PhaseId phase = camActivate->activateRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(OtaPersistence::getPackageHashA(persistence, ""), "00AABB");
}

TEST_F(CampaignActive_Test, activateRes_succeed_B)
{
    camActivate->m_activeBootChain = "B";
    OtaPersistence::setPackageHashTemp(persistence, "00CCCC");
    auto msgPtr = std::make_unique<FuncActivateRes>(FuncActivateRes::ActivateResult::kSucceed);
    PhaseId phase = camActivate->activateRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kFinishing);
    ASSERT_EQ(OtaPersistence::getPackageHashB(persistence, ""), "00CCCC");
}

TEST_F(CampaignActive_Test, activateRes_failed_rollback)
{
    OtaPersistence::setEnableRollbackFlag(persistence, true);
    auto msgPtr = std::make_unique<FuncActivateRes>(FuncActivateRes::ActivateResult::kFailed);
    PhaseId phase = camActivate->activateRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kReverting);
}

TEST_F(CampaignActive_Test, activateRes_failed_not_rollback)
{
    OtaPersistence::setStartActivateFlag(persistence, true);
    OtaPersistence::setEnableRollbackFlag(persistence, false);
    auto msgPtr = std::make_unique<FuncActivateRes>(FuncActivateRes::ActivateResult::kFailed);
    PhaseId phase = camActivate->activateRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kActivating);
    ASSERT_FALSE(OtaPersistence::getStartActivateFlag(persistence, true));
}

TEST_F(CampaignActive_Test, activateRes_wrong_msg_type)
{
    OtaPersistence::setStartActivateFlag(persistence, true);
    auto msgPtr = std::make_unique<FuncCancelAsRollbackRes>(false);
    PhaseId phase = camActivate->activateRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kActivating);
    ASSERT_TRUE(OtaPersistence::getStartActivateFlag(persistence, false));
}

TEST_F(CampaignActive_Test, getActiveBootChainRes)
{
    auto msgPtr = std::make_unique<FuncGetActiveBootChainRes>("A");
    PhaseId phase = camActivate->getActiveBootChainRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kActivating);
    ASSERT_EQ(camActivate->m_activeBootChain, "A");
    sleep(1);
    ASSERT_TRUE(ucmmReqTester->m_recRes);
}

TEST_F(CampaignActive_Test, getActiveBootChainRes_wrong_msg_type)
{
    auto msgPtr = std::make_unique<FuncCancelAsRollbackRes>(false);
    PhaseId phase = camActivate->getActiveBootChainRes(*msgPtr);
    ASSERT_EQ(phase, PhaseId::kActivating);
    sleep(1);
    ASSERT_FALSE(ucmmReqTester->m_recRes);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch