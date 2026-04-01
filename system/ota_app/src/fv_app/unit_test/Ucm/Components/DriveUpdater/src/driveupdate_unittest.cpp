#include <memory>

#include "stub/driveupdate.hpp"
#include "stub/driveupdate_c_api_stubs.hpp"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::ucm::BOOTCHAIN_A;
using bosch::bsw::ucm::BOOTCHAIN_B;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DriveUpdate;
using bosch::bsw::ucm::DummyDataMgr;
using bosch::bsw::ucm::DummyPersistence;
using bosch::bsw::ucm::OtaPersistence;
using bosch::bsw::swupdate::log::Logger;

class DriveUpdateTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ResetDriveUpdateCStubState();
    }

    std::unique_ptr<DriveUpdate> CreateDriveUpdate()
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<DummyPersistence>();
        dataMgr = std::make_shared<DummyDataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        return std::make_unique<DriveUpdate>(*paraRef);
    }

    Logger::Ptr logger;
    DummyPersistence::Ptr persistence;
    DummyDataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
};

TEST_F(DriveUpdateTest, ConstructorInitializesOtaLibrary)
{
    auto driveUpdate = CreateDriveUpdate();

    EXPECT_TRUE(driveUpdate->m_inited);
}

TEST_F(DriveUpdateTest, GetActivateBootChainRetriesUntilSuccess)
{
    auto driveUpdate = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {-1, -1, 0};
    g_driveUpdateCStubState.getPartitionValues = {BOOTCHAIN_B};
    std::uint8_t bootChain = 0U;

    EXPECT_TRUE(driveUpdate->getActivateBootChain(bootChain));
    EXPECT_EQ(bootChain, BOOTCHAIN_B);
    EXPECT_EQ(g_driveUpdateCStubState.getPartitionCallCount, 3);
}

TEST_F(DriveUpdateTest, SetNextBootChainSetsInactiveBootChain)
{
    auto driveUpdate = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {BOOTCHAIN_A};
    g_driveUpdateCStubState.setPartitionResults = {0};

    EXPECT_TRUE(driveUpdate->setNextBootChain(DriveUpdate::BootChainType::kSetInactive));
    EXPECT_EQ(g_driveUpdateCStubState.lastSetPartitionValue, BOOTCHAIN_B);
    EXPECT_EQ(g_driveUpdateCStubState.setPartitionCallCount, 1);
}

TEST_F(DriveUpdateTest, SetNextBootChainRejectsInvalidActiveBootChain)
{
    auto driveUpdate = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {2};

    EXPECT_FALSE(driveUpdate->setNextBootChain(DriveUpdate::BootChainType::kSetInactive));
    EXPECT_EQ(g_driveUpdateCStubState.setPartitionCallCount, 0);
}

TEST_F(DriveUpdateTest, StoreDeployChainPersistsOppositeActiveBootChain)
{
    auto driveUpdate = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {BOOTCHAIN_A};

    driveUpdate->storeDeployChain();

    EXPECT_EQ(OtaPersistence::getDeployChain(persistence, 99U), BOOTCHAIN_B);
}

TEST_F(DriveUpdateTest, CheckDeployFailsWhenDeployChainDoesNotMatchActiveChain)
{
    auto driveUpdate = CreateDriveUpdate();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_B);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {BOOTCHAIN_A};

    EXPECT_FALSE(driveUpdate->checkDeploy());
}

TEST_F(DriveUpdateTest, CheckDeployMarksOtaSuccessfulWhenBootChainMatches)
{
    auto driveUpdate = CreateDriveUpdate();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_A);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {BOOTCHAIN_A};
    g_driveUpdateCStubState.getOwnerFlagResult = 0;
    g_driveUpdateCStubState.ownerFlagValue = OTA_SERVICE;
    g_driveUpdateCStubState.checkUpdateResult = 0;
    g_driveUpdateCStubState.markOtaSuccessfulResult = 0;

    EXPECT_TRUE(driveUpdate->checkDeploy());
    EXPECT_EQ(g_driveUpdateCStubState.markOtaSuccessfulCallCount, 1);
}

}  // namespace
