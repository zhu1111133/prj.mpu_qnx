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
#include "campaignphasecancel.hpp"
#include "campaignphasebase.hpp"
#include "upgradehistory.hpp"
#include "message_diag.hpp"
//#include "ucmmrequester.hpp"
#include "jsonpersistence.hpp"
#include "message_da.hpp"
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

class CampaignPhaseCancel_Test : public ::testing::Test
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
        camCancel = std::make_unique<CampaignPhaseCancel>(*parameterRef, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
    CampaignPhaseCancel::Ptr camCancel{nullptr};
    EventService::Ptr eventPtr{nullptr};
};

TEST_F(CampaignPhaseCancel_Test, changeSts)
{
    std::uint16_t orign_ver = 3;
    CampaignPhaseCancel::StsId ver = static_cast<CampaignPhaseCancel::StsId>(orign_ver);
    camCancel->changeSts(ver);
}

TEST_F(CampaignPhaseCancel_Test, proc)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    camCancel->proc(*msgPtr);
}

TEST_F(CampaignPhaseCancel_Test, updateFinish)
{
    UcmmUpdateFinishReq msg{true};
    PhaseId phase = camCancel->updateFinish(msg);
    ASSERT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kActivateFailed);
    ASSERT_EQ(phase, PhaseId::kIdle);
}

TEST_F(CampaignPhaseCancel_Test, updateFinish_wrong_msg_type)
{
    // wrong message type
    FuncGetVariantInfoReq msg{(UInt16)DID_BOOT_SOFTWARE_IDENTIFIER};
    PhaseId phase = camCancel->updateFinish(msg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

TEST_F(CampaignPhaseCancel_Test, updateResult)
{
    FuncUpdateResultInd msg{UpgradeResultType::kTransferSucceed, "transfer OK", ErrorCode::Ok};
    PhaseId phase = camCancel->updateResult(msg);
    ASSERT_EQ(dataMgr->getUpgradeResult(), UpgradeResultType::kTransferSucceed);
    ASSERT_EQ(dataMgr->getUpgradeDetailInfo(), "transfer OK");
    ASSERT_EQ(dataMgr->getUpgradeErrorCode(), ErrorCode::Ok);
    ASSERT_EQ(phase, PhaseId::kIdle);
}

TEST_F(CampaignPhaseCancel_Test, updateResult_wrong_msg_type)
{
    // wrong message type
    FuncGetVariantInfoReq msg{(UInt16)DID_BOOT_SOFTWARE_IDENTIFIER};
    PhaseId phase = camCancel->updateResult(msg);
    ASSERT_EQ(phase, PhaseId::kCancelling);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch