

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/Ucmm/Components/funcidle_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "aratypes.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "monkey.hpp"
#include "componentParameterRef.hpp"
#include "commonconst.hpp"
#include "funcidle.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "functionmanager.hpp"
#include "message_vpm.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::ucmm::ARATypes;
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::per;

// Test fixture for FuncIdle class
class FuncIdleTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        STUB;
        // Set up any necessary objects or variables
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ucmm.db"));
        paraRef = new ComponentParameterRef{logger, persistence, dataMgr};

        functionManager = std::make_unique<FunctionManager>(*paraRef, std::make_unique<Event>(EventId::EventFunctionManager));
        functionManager->start();

        funcIdle = std::make_shared<FuncIdle>(*paraRef, functionManager->getEvent(), functionManager->m_pkgMgr);
    }

    void TearDown() override
    {
        STUB;
        functionManager->stop();
        delete paraRef;
    }

    ComponentParameterRef* paraRef;
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    Persistence::Ptr persistence{nullptr};
    FunctionManager::Ptr functionManager{nullptr};

    FuncIdle::Ptr funcIdle;
};

TEST_F(FuncIdleTest, vpmSwPackageInventory)
{
    ARATypes::SwNameVersionVectorType swpkg{};
    VpmSwPackageInventoryReq msg(std::move(swpkg));
    FuncId funcId = funcIdle->vpmSwPackageInventory(msg);
    ASSERT_EQ(funcId, FuncId::kSync);
}

TEST_F(FuncIdleTest, vpmGetSwClusterInfo)
{
    VpmGetSwClusterInfoReq msg;
    FuncId funcId = funcIdle->vpmGetSwClusterInfo(msg);
    ASSERT_EQ(funcId, FuncId::kSync);
}

TEST_F(FuncIdleTest, vpmTransferVehiclePackage)
{
    VpmTransferVehiclePackageReq msg(1024);
    FuncId funcId = funcIdle->vpmTransferVehiclePackage(msg);
    ASSERT_EQ(funcId, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, vpmDeleteTransfer)
{
    TransferIdType transferid{{0}};
    VpmDeleteTransferReq msg(std::move(transferid));
    FuncId funcId = funcIdle->vpmDeleteTransfer(msg);
    ASSERT_EQ(funcId, FuncId::kDelPkg);
}

TEST_F(FuncIdleTest, vpmGetCampaignHistory)
{
    VpmGetCampaignHistoryReq msg(0, 10);
    FuncId funcId = funcIdle->vpmGetCampaignHistory(msg);
    ASSERT_EQ(funcId, FuncId::kHistory);
}

TEST_F(FuncIdleTest, vpmActivate)
{
    VpmActivateReq msg;
    FuncId funcId = funcIdle->vpmActivate(msg);
    ASSERT_EQ(funcId, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, vpmRevert)
{
    VpmRevertReq msg;
    FuncId funcId = funcIdle->vpmRevert(msg);
    ASSERT_EQ(funcId, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, vpmCancel)
{
    ARATypes::TransferIdType transferid{{0}};
    VpmCancelReq msg(std::move(transferid));
    FuncId funcId = funcIdle->vpmCancel(msg);
    ASSERT_EQ(funcId, FuncId::kCampaign);
}

TEST_F(FuncIdleTest, proc)
{
    ARATypes::TransferIdType transferid{{0}};
    VpmCancelReq msg(std::move(transferid));
    FuncId funcId = funcIdle->proc(msg);
    ASSERT_EQ(funcId, FuncId::kCampaign);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch