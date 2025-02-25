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

/// @file         tests/SWUP_UT/otaclient/campaignphaseactivate_UT.cpp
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
#include "message_ucmm.hpp"
#include "commonconst.hpp"
#include "upgradehistory.hpp"
#include "campaignphaseupdating.hpp"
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

class CampaignPhaseUpdating_Test : public ::testing::Test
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
        camUpdating = std::make_unique<CampaignPhaseUpdating>(*parameterRefPtr, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    CampaignPhaseUpdating::Ptr camUpdating{nullptr};
    EventService::Ptr eventPtr{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    ComponentParameterRef* parameterRefPtr{nullptr};
};

TEST_F(CampaignPhaseUpdating_Test, startUpdating)
{
    // invalid msg
    OtaPersistence::setDoingCampaignFlag(persistence, false);
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camUpdating->startUpdating(*msgPtr);

    OtaPersistence::setDoingCampaignFlag(persistence, true);
    camUpdating->startUpdating(*msgPtr);
}

TEST_F(CampaignPhaseUpdating_Test, updateFailed)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camUpdating->updateFailed(*msgPtr);
}

TEST_F(CampaignPhaseUpdating_Test, updateFinish)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camUpdating->updateFinish(*msgPtr);

    auto msgPtr_1 = std::make_unique<UcmmUpdateFinishReq>(true);
    camUpdating->updateFinish(*msgPtr_1);
}

TEST_F(CampaignPhaseUpdating_Test, updateFinish_need_get_error_code)
{
    UcmmUpdateFinishReq msg(false, true);
    PhaseId phase = camUpdating->updateFinish(msg);
    ASSERT_EQ(phase, PhaseId::kUpdating);
}

TEST_F(CampaignPhaseUpdating_Test, cancelAsRevert)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camUpdating->cancelAsRevert(*msgPtr);
}

TEST_F(CampaignPhaseUpdating_Test, proc)
{
    // invalid msg
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camUpdating->proc(*msgPtr);
    camUpdating->m_stsId = CampaignPhaseUpdating::StsId::kUpdating;
    auto msgPtr_1 = std::make_unique<UcmmUpdateFinishReq>(true);
    camUpdating->proc(*msgPtr_1);
}

TEST_F(CampaignPhaseUpdating_Test, CampaignPhaseBase_getCampaignHistoryRes_error_code)
{
    OTAGetHistoryType ucm1History;
    ucm1History.FailureError = static_cast<UInt16>(swupdate::com::ErrorCode::Ok);
    OTAGetHistoryType ucm2History;
    ucm2History.FailureError = static_cast<UInt16>(swupdate::com::ErrorCode::ActivationFailed);
    OTAGetHistoryType ucm3History;
    ucm3History.FailureError = static_cast<UInt16>(swupdate::com::ErrorCode::DeployFailed);

    swupdate::com::OTACampaignHistoryType history;
    history.HistoryVector.HistoryVector.push_back(ucm1History);
    history.HistoryVector.HistoryVector.push_back(ucm2History);
    history.HistoryVector.HistoryVector.push_back(ucm3History);

    FuncGetCampaignHistoryRes msg(std::move(history));
    PhaseId phase = camUpdating->getCampaignHistoryRes(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    ASSERT_EQ(dataMgr->getUpgradeErrorCode(), swupdate::com::ErrorCode::ActivationFailed);
}

TEST_F(CampaignPhaseUpdating_Test, CampaignPhaseBase_getCampaignHistoryRes_ok)
{
    OTAGetHistoryType ucm1History;
    ucm1History.FailureError = static_cast<UInt16>(swupdate::com::ErrorCode::Ok);
    OTAGetHistoryType ucm2History;
    ucm2History.FailureError = static_cast<UInt16>(swupdate::com::ErrorCode::Ok);
    OTAGetHistoryType ucm3History;
    ucm3History.FailureError = static_cast<UInt16>(swupdate::com::ErrorCode::Ok);

    swupdate::com::OTACampaignHistoryType history;
    history.HistoryVector.HistoryVector.push_back(ucm1History);
    history.HistoryVector.HistoryVector.push_back(ucm2History);
    history.HistoryVector.HistoryVector.push_back(ucm3History);

    FuncGetCampaignHistoryRes msg(std::move(history));
    PhaseId phase = camUpdating->getCampaignHistoryRes(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    ASSERT_EQ(dataMgr->getUpgradeErrorCode(), swupdate::com::ErrorCode::Ok);
}

TEST_F(CampaignPhaseUpdating_Test, CampaignPhaseBase_getCampaignHistoryRes_message_error)
{
    swupdate::com::OTACampaignHistoryType history;
    FuncGetCampaignHistoryRes msg(std::move(history));
    msg.setErrCode(swupdate::com::ErrorCode::ActivationFailed);
    PhaseId phase = camUpdating->getCampaignHistoryRes(msg);
    ASSERT_EQ(phase, PhaseId::kIdle);
    ASSERT_EQ(dataMgr->getUpgradeErrorCode(), swupdate::com::ErrorCode::Ok);
}

TEST_F(CampaignPhaseUpdating_Test, CampaignPhaseBase_getCampaignHistoryRes_wrong_msg_type)
{
    SecurityLifeCycleRes msg{true};
    PhaseId phase = camUpdating->getCampaignHistoryRes(msg);
    ASSERT_EQ(phase, PhaseId::kUpdating);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch