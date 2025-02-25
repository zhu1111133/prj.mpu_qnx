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

/// @file         tests/SWUP_UT/otaclient/Components/FuncCampaign_UT.cpp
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
#include "funccampaign.hpp"
#include "campaignphasebase.hpp"
#include "upgradehistory.hpp"
#include "message_diag.hpp"
#include "jsonpersistence.hpp"
#include "campaignphaseactivate.hpp"
#include "campaignphasecheck.hpp"
#include "campaignphasefinish.hpp"
#include "campaignphasevp.hpp"
#include "campaignphaseswp.hpp"
#include "campaignphaserevert.hpp"
#include "campaignphaseupdating.hpp"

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

class FuncCampaign_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;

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

        eventPtr = std::make_shared<EventService>(std::make_unique<Event>(EventId::EventFunctionManager));
        funcCampaign = std::make_unique<FuncCampaign>(*parameterRef, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
    FuncCampaign::Ptr funcCampaign{nullptr};
    EventService::Ptr eventPtr{nullptr};
};

TEST_F(FuncCampaign_Test, proc)
{
    auto msgPtr = std::make_unique<DaNotifyResultReq>(DaGetResultInd::DaInstallErrorCode::kSucceed);
    FuncId funcId = funcCampaign->proc(*msgPtr);
    EXPECT_EQ(funcId, FuncId::kCampaign);

    auto msgPtr_1 = std::make_unique<FuncStartRevertingReq>();
    funcId = funcCampaign->proc(*msgPtr_1);
    EXPECT_EQ(funcId, FuncId::kCampaign);
}

TEST_F(FuncCampaign_Test, changePhase)
{
    EXPECT_EQ(funcCampaign->m_phaseId, PhaseId::kCheck);
    FuncId funcId = funcCampaign->changePhase(PhaseId::kSwp);
    EXPECT_EQ(funcId, FuncId::kCampaign);
    EXPECT_EQ(funcCampaign->m_phaseId, PhaseId::kSwp);

    funcId = funcCampaign->changePhase(PhaseId::kVp);
    EXPECT_EQ(funcId, FuncId::kCampaign);
    EXPECT_EQ(funcCampaign->m_phaseId, PhaseId::kVp);

    funcId = funcCampaign->changePhase(PhaseId::kIdle);
    EXPECT_EQ(funcId, FuncId::kIdle);
    EXPECT_EQ(funcCampaign->m_phaseId, PhaseId::kIdle);

    funcId = funcCampaign->changePhase(PhaseId::kError);
    EXPECT_EQ(funcId, FuncId::kCampaign);
    EXPECT_EQ(funcCampaign->m_phaseId, PhaseId::kIdle);
}

TEST_F(FuncCampaign_Test, buildPhase)
{
    CampaignPhaseBase::Ptr campaign = funcCampaign->buildPhase(PhaseId::kCheck);
    ASSERT_NE(campaign, nullptr);
    ASSERT_EQ(typeid(*campaign), typeid(CampaignPhaseCheck));

    campaign = funcCampaign->buildPhase(PhaseId::kVp);
    ASSERT_NE(campaign, nullptr);
    ASSERT_EQ(typeid(*campaign), typeid(CampaignPhaseVp));

    campaign = funcCampaign->buildPhase(PhaseId::kSwp);
    ASSERT_NE(campaign, nullptr);
    ASSERT_EQ(typeid(*campaign), typeid(CampaignPhaseSwp));

    campaign = funcCampaign->buildPhase(PhaseId::kUpdating);
    ASSERT_NE(campaign, nullptr);
    EXPECT_EQ(typeid(*campaign), typeid(CampaignPhaseUpdating));

    campaign = funcCampaign->buildPhase(PhaseId::kActivating);
    ASSERT_NE(campaign, nullptr);
    EXPECT_EQ(typeid(*campaign), typeid(CampaignPhaseActivate));

    campaign = funcCampaign->buildPhase(PhaseId::kReverting);
    ASSERT_NE(campaign, nullptr);
    EXPECT_EQ(typeid(*campaign), typeid(CampaignPhaseRevert));

    campaign = funcCampaign->buildPhase(PhaseId::kFinishing);
    ASSERT_NE(campaign, nullptr);
    EXPECT_EQ(typeid(*campaign), typeid(CampaignPhaseFinish));

    campaign = funcCampaign->buildPhase(PhaseId::kIdle);
    EXPECT_EQ(campaign, nullptr);

    campaign = funcCampaign->buildPhase(PhaseId::kError);
    EXPECT_EQ(campaign, nullptr);
}

TEST_F(FuncCampaign_Test, ucmmReset)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    ASSERT_EQ(funcCampaign->ucmmReset(*msgPtr), FuncId::kIdle);
}

TEST_F(FuncCampaign_Test, daNotifyResult_notify_flag_change)
{
    OtaPersistence::setNeedNotifyResultFlag(persistence, true);
    OtaPersistence::setOTAState(persistence, static_cast<UInt16>(swupdate::com::UpgradeResultType::kCloneSucceed));
    OtaPersistence::getOTAErrorCode(persistence, static_cast<UInt16>(swupdate::com::ErrorCode::Ok));
    auto msgPtr = std::make_unique<DaNotifyResultReq>(DaGetResultInd::DaInstallErrorCode::kWriteDone);
    FuncId funcId = funcCampaign->daNotifyResult(*msgPtr);
    ASSERT_EQ(funcId, FuncId::kCampaign);
    ASSERT_FALSE(OtaPersistence::getNeedNotifyResultFlag(persistence, true));
}

TEST_F(FuncCampaign_Test, daNotifyResult_notify_flag_not_change)
{
    OtaPersistence::setNeedNotifyResultFlag(persistence, true);
    OtaPersistence::setOTAState(persistence, static_cast<UInt16>(swupdate::com::UpgradeResultType::kCloneSucceed));
    OtaPersistence::getOTAErrorCode(persistence, static_cast<UInt16>(swupdate::com::ErrorCode::Ok));
    auto msgPtr = std::make_unique<DaNotifyResultReq>(DaGetResultInd::DaInstallErrorCode::kUpgrading);
    FuncId funcId = funcCampaign->daNotifyResult(*msgPtr);
    ASSERT_EQ(funcId, FuncId::kCampaign);
    ASSERT_TRUE(OtaPersistence::getNeedNotifyResultFlag(persistence, true));
}

TEST_F(FuncCampaign_Test, daNotifyResult_wrong_msg_type)
{
    OtaPersistence::setNeedNotifyResultFlag(persistence, true);
    OtaPersistence::setOTAState(persistence, static_cast<UInt16>(swupdate::com::UpgradeResultType::kCloneSucceed));
    OtaPersistence::getOTAErrorCode(persistence, static_cast<UInt16>(swupdate::com::ErrorCode::Ok));
    auto msgPtr = std::make_unique<FuncStartRevertingReq>();
    FuncId funcId = funcCampaign->daNotifyResult(*msgPtr);
    ASSERT_EQ(funcId, FuncId::kCampaign);
    ASSERT_TRUE(OtaPersistence::getNeedNotifyResultFlag(persistence, true));
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch