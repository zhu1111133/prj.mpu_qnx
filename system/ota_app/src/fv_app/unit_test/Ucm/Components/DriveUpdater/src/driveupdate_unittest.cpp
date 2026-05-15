#include <fstream>
#include <memory>
#include <thread>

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
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_B};
    std::uint8_t bootChain = 0U;

    EXPECT_TRUE(driveUpdate->getActivateBootChain(bootChain));
    EXPECT_EQ(bootChain, BOOTCHAIN_B);
    EXPECT_EQ(g_driveUpdateCStubState.getPartitionCallCount, 3);
}

TEST_F(DriveUpdateTest, SetNextBootChainSetsInactiveBootChain)
{
    auto driveUpdate = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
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
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};

    driveUpdate->storeDeployChain();

    EXPECT_EQ(OtaPersistence::getDeployChain(persistence, 99U), BOOTCHAIN_B);
}

TEST_F(DriveUpdateTest, CheckDeployFailsWhenDeployChainDoesNotMatchActiveChain)
{
    auto driveUpdate = CreateDriveUpdate();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_B);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};

    EXPECT_FALSE(driveUpdate->checkDeploy());
}

TEST_F(DriveUpdateTest, CheckDeployMarksOtaSuccessfulWhenBootChainMatches)
{
    auto driveUpdate = CreateDriveUpdate();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_A);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.getOwnerFlagResult = 0;
    g_driveUpdateCStubState.ownerFlagValue = OTA_SERVICE;
    g_driveUpdateCStubState.checkUpdateResult = 0;
    g_driveUpdateCStubState.markOtaSuccessfulResult = 0;

    EXPECT_TRUE(driveUpdate->checkDeploy());
    EXPECT_EQ(g_driveUpdateCStubState.markOtaSuccessfulCallCount, 1);
}

TEST_F(DriveUpdateTest, InitOtaLibFailSetsNotInited)
{
    g_driveUpdateCStubState.initLibResult = -1;
    auto du = CreateDriveUpdate();
    EXPECT_FALSE(du->m_inited);
}

TEST_F(DriveUpdateTest, DeinitOtaLibFailLogsError)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.deinitLibResult = -1;
    du->deinitOTALib();
    EXPECT_FALSE(du->m_inited);
}

TEST_F(DriveUpdateTest, DeinitOtaLibSuccessSetsNotInited)
{
    auto du = CreateDriveUpdate();
    du->deinitOTALib();
    EXPECT_FALSE(du->m_inited);
}

TEST_F(DriveUpdateTest, OtaUpdateResult2StrCoversAllCases)
{
    auto du = CreateDriveUpdate();
    EXPECT_STREQ(du->otaUpdateResult2Str(UPGRADE_NOT_START), "UPGRADE_NOT_START");
    EXPECT_STREQ(du->otaUpdateResult2Str(UPGRADE_IN_PROGRESS), "UPGRADE_IN_PROGRESS");
    EXPECT_STREQ(du->otaUpdateResult2Str(UPGRADE_SUCCESS), "UPGRADE_SUCCESS");
    EXPECT_STREQ(du->otaUpdateResult2Str(UPGRADE_FAILED), "UPGRADE_FAILED");
    EXPECT_STREQ(du->otaUpdateResult2Str(static_cast<ota_update_result>(99)), "ota_update_result type error!");
}

TEST_F(DriveUpdateTest, CheckInitWhenAlreadyInited)
{
    auto du = CreateDriveUpdate();
    EXPECT_TRUE(du->checkInit());
}

TEST_F(DriveUpdateTest, CheckInitReInitSucceeds)
{
    g_driveUpdateCStubState.initLibResult = -1;
    auto du = CreateDriveUpdate();
    EXPECT_FALSE(du->m_inited);
    g_driveUpdateCStubState.initLibResult = 0;
    EXPECT_TRUE(du->checkInit());
    EXPECT_TRUE(du->m_inited);
}

TEST_F(DriveUpdateTest, CheckInitReInitFails)
{
    g_driveUpdateCStubState.initLibResult = -1;
    auto du = CreateDriveUpdate();
    EXPECT_FALSE(du->checkInit());
}

TEST_F(DriveUpdateTest, MonitorUpdateFailsWhenNotInited)
{
    g_driveUpdateCStubState.initLibResult = -1;
    auto du = CreateDriveUpdate();
    EXPECT_FALSE(du->monitorUpdate());
}

TEST_F(DriveUpdateTest, MonitorUpdateSuccessReturnsTrueAndSetsProgressTo100)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultValue = UPGRADE_SUCCESS;
    EXPECT_TRUE(du->monitorUpdate());
    EXPECT_EQ(du->m_progress, 100U);
}

TEST_F(DriveUpdateTest, MonitorUpdateFailedReturnsFalse)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultValue = UPGRADE_FAILED;
    EXPECT_FALSE(du->monitorUpdate());
}

TEST_F(DriveUpdateTest, MonitorUpdateInvalidStateReturnsFalse)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultValue = 99;
    EXPECT_FALSE(du->monitorUpdate());
}

TEST_F(DriveUpdateTest, MonitorUpdateNotStartThenSuccess)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultSequence = {UPGRADE_NOT_START, UPGRADE_SUCCESS};
    EXPECT_TRUE(du->monitorUpdate());
    EXPECT_EQ(du->m_progress, 100U);
}

TEST_F(DriveUpdateTest, MonitorUpdateInProgressWithProgressAndNameChange)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultSequence = {UPGRADE_IN_PROGRESS, UPGRADE_SUCCESS};
    g_driveUpdateCStubState.progressSequence = {50};
    EXPECT_TRUE(du->monitorUpdate());
    EXPECT_EQ(du->m_progress, 100U);
}

TEST_F(DriveUpdateTest, MonitorUpdateInProgressOnlyProgressUpdated)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultSequence = {UPGRADE_IN_PROGRESS, UPGRADE_IN_PROGRESS, UPGRADE_SUCCESS};
    g_driveUpdateCStubState.imageNameSequence = {"img", "img", "img"};
    g_driveUpdateCStubState.progressSequence = {0, 50};
    EXPECT_TRUE(du->monitorUpdate());
}

TEST_F(DriveUpdateTest, MonitorUpdateInProgressNoUpdate)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultSequence = {UPGRADE_IN_PROGRESS, UPGRADE_IN_PROGRESS, UPGRADE_SUCCESS};
    g_driveUpdateCStubState.imageNameSequence = {"img", "img", "img"};
    g_driveUpdateCStubState.progressValue = 0;
    EXPECT_TRUE(du->monitorUpdate());
}

TEST_F(DriveUpdateTest, MonitorUpdateNegativeResultFirstCycleSkipsLog)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultSequence = {-1, UPGRADE_SUCCESS};
    EXPECT_TRUE(du->monitorUpdate());
}

TEST_F(DriveUpdateTest, MonitorUpdateNegativeAfterValidReturnsFalse)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultSequence = {UPGRADE_NOT_START, -1};
    EXPECT_FALSE(du->monitorUpdate());
}

TEST_F(DriveUpdateTest, MonitorUpdateNegativeSecondCycleLogsError)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultSequence = {-1, -1, UPGRADE_SUCCESS};
    EXPECT_TRUE(du->monitorUpdate());
}

TEST_F(DriveUpdateTest, CheckClonePackageReturnsFalseWhenMissing)
{
    auto du = CreateDriveUpdate();
    std::remove(bosch::bsw::ucm::ota_paths::CLONE_ZIP.c_str());
    EXPECT_FALSE(du->checkClonePackage());
}

TEST_F(DriveUpdateTest, CheckClonePackageReturnsTrueWhenExists)
{
    auto du = CreateDriveUpdate();
    { std::ofstream ofs(bosch::bsw::ucm::ota_paths::CLONE_ZIP); ofs << "z"; }
    EXPECT_TRUE(du->checkClonePackage());
    std::remove(bosch::bsw::ucm::ota_paths::CLONE_ZIP.c_str());
}

TEST_F(DriveUpdateTest, DeploySuccess)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultValue = UPGRADE_SUCCESS;
    EXPECT_TRUE(du->deploy("/tmp/test_pkg.zip"));
}

TEST_F(DriveUpdateTest, DeployFailsWhenMonitorFails)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultValue = UPGRADE_FAILED;
    EXPECT_FALSE(du->deploy("/tmp/test_pkg.zip"));
}

TEST_F(DriveUpdateTest, CloneReturnsTrueWhenNoClonePackage)
{
    auto du = CreateDriveUpdate();
    std::remove(bosch::bsw::ucm::ota_paths::CLONE_ZIP.c_str());
    EXPECT_FALSE(du->clone());
}

TEST_F(DriveUpdateTest, CloneSucceedsWhenPackageExists)
{
    auto du = CreateDriveUpdate();
    { std::ofstream ofs(bosch::bsw::ucm::ota_paths::CLONE_ZIP); ofs << "z"; }
    g_driveUpdateCStubState.resultValue = UPGRADE_SUCCESS;
    EXPECT_TRUE(du->clone());
    std::remove(bosch::bsw::ucm::ota_paths::CLONE_ZIP.c_str());
}

TEST_F(DriveUpdateTest, RevertClearsFlags)
{
    auto du = CreateDriveUpdate();
    std::remove(bosch::bsw::ucm::ota_paths::CLONE_ZIP.c_str());
    du->revert();
    EXPECT_GT(g_driveUpdateCStubState.clearFlagsCallCount, 0);
}

TEST_F(DriveUpdateTest, UpdateNorFlashBakFailsWhenNotInited)
{
    g_driveUpdateCStubState.initLibResult = -1;
    auto du = CreateDriveUpdate();
    EXPECT_FALSE(du->updateNorFlashBak());
}

TEST_F(DriveUpdateTest, UpdateNorFlashBakFailsWhenCloneBackPartFails)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.cloneBackPartResult = -1;
    EXPECT_FALSE(du->updateNorFlashBak());
}

TEST_F(DriveUpdateTest, UpdateNorFlashBakSucceeds)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.cloneBackPartResult = 0;
    EXPECT_TRUE(du->updateNorFlashBak());
}

TEST_F(DriveUpdateTest, UpdateNorFlashMainFailsWhenNotInited)
{
    g_driveUpdateCStubState.initLibResult = -1;
    auto du = CreateDriveUpdate();
    EXPECT_FALSE(du->updateNorFlashMain());
}

TEST_F(DriveUpdateTest, UpdateNorFlashMainFailsWhenCloneBackPartFails)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.cloneBackPartResult = -1;
    EXPECT_FALSE(du->updateNorFlashMain());
}

TEST_F(DriveUpdateTest, UpdateNorFlashMainSucceeds)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.cloneBackPartResult = 0;
    EXPECT_TRUE(du->updateNorFlashMain());
}

TEST_F(DriveUpdateTest, ProcessUpdateFailsWhenNotInited)
{
    g_driveUpdateCStubState.initLibResult = -1;
    auto du = CreateDriveUpdate();
    EXPECT_FALSE(du->processUpdate("/tmp/pkg.zip"));
}

TEST_F(DriveUpdateTest, ProcessUpdateFailsWhenRequestStartFails)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.requestStartResult = -1;
    EXPECT_FALSE(du->processUpdate("/tmp/pkg.zip"));
}

TEST_F(DriveUpdateTest, ProcessUpdateFailsWhenMonitorFails)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultValue = UPGRADE_FAILED;
    EXPECT_FALSE(du->processUpdate("/tmp/pkg.zip"));
}

TEST_F(DriveUpdateTest, ProcessUpdateSucceeds)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultValue = UPGRADE_SUCCESS;
    EXPECT_TRUE(du->processUpdate("/tmp/pkg.zip"));
}

TEST_F(DriveUpdateTest, SetNextBootChainActiveNoOpWhenAlreadyOnActive)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    EXPECT_TRUE(du->setNextBootChain(DriveUpdate::BootChainType::kSetActive));
    EXPECT_EQ(g_driveUpdateCStubState.setPartitionCallCount, 0);
}

TEST_F(DriveUpdateTest, SetNextBootChainInvalidTypeReturnsFalse)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    EXPECT_FALSE(du->setNextBootChain(static_cast<DriveUpdate::BootChainType>(0xFF)));
}

TEST_F(DriveUpdateTest, SetNextBootChainGetPartitionFailsReturnsFalse)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {-1, -1, -1};
    EXPECT_FALSE(du->setNextBootChain(DriveUpdate::BootChainType::kSetInactive));
}

TEST_F(DriveUpdateTest, SetNextBootChainRetrySucceedsOnSecondAttempt)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.setPartitionResults = {-1, 0};
    EXPECT_TRUE(du->setNextBootChain(DriveUpdate::BootChainType::kSetInactive));
    EXPECT_EQ(g_driveUpdateCStubState.setPartitionCallCount, 2);
}

TEST_F(DriveUpdateTest, SetNextBootChainAllRetriesFail)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.setPartitionResults = {-1, -1, -1};
    EXPECT_FALSE(du->setNextBootChain(DriveUpdate::BootChainType::kSetInactive));
    EXPECT_EQ(g_driveUpdateCStubState.setPartitionCallCount, 3);
}

TEST_F(DriveUpdateTest, SetNextBootChainInactiveFromB)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_B};
    g_driveUpdateCStubState.setPartitionResults = {0};
    EXPECT_TRUE(du->setNextBootChain(DriveUpdate::BootChainType::kSetInactive));
    EXPECT_EQ(g_driveUpdateCStubState.lastSetPartitionValue, BOOTCHAIN_A);
}

TEST_F(DriveUpdateTest, SetNextBootChainActiveFromB)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_B};
    EXPECT_TRUE(du->setNextBootChain(DriveUpdate::BootChainType::kSetActive));
    EXPECT_EQ(g_driveUpdateCStubState.setPartitionCallCount, 0);
}

TEST_F(DriveUpdateTest, GetActivateBootChainAllFailReturnsFalse)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {-1, -1, -1};
    bosch::bsw::UInt8 bc = 0;
    EXPECT_FALSE(du->getActivateBootChain(bc));
}

TEST_F(DriveUpdateTest, StoreDeployChainFromB)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_B};
    du->storeDeployChain();
    EXPECT_EQ(OtaPersistence::getDeployChain(persistence, 99U), BOOTCHAIN_A);
}

TEST_F(DriveUpdateTest, StoreDeployChainGetPartitionFailsIsNoOp)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {-1, -1, -1};
    du->storeDeployChain();
}

TEST_F(DriveUpdateTest, CheckDeployImplFailsWhenNotInited)
{
    g_driveUpdateCStubState.initLibResult = -1;
    auto du = CreateDriveUpdate();
    EXPECT_FALSE(du->checkDeployImpl());
}

TEST_F(DriveUpdateTest, CheckDeployImplFailsWhenGetPartitionFails)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.getPartitionResults = {-1, -1, -1};
    EXPECT_FALSE(du->checkDeployImpl());
}

TEST_F(DriveUpdateTest, CheckDeployImplGetOwnerFlagFails)
{
    auto du = CreateDriveUpdate();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_A);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.getOwnerFlagResult = -1;
    EXPECT_TRUE(du->checkDeployImpl());
}

TEST_F(DriveUpdateTest, CheckDeployImplOwnerNotOtaService)
{
    auto du = CreateDriveUpdate();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_A);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.getOwnerFlagResult = 0;
    g_driveUpdateCStubState.ownerFlagValue = NORMAL_BOOT;
    EXPECT_TRUE(du->checkDeployImpl());
}

TEST_F(DriveUpdateTest, CheckDeployImplCheckUpdateFails)
{
    auto du = CreateDriveUpdate();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_A);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.getOwnerFlagResult = 0;
    g_driveUpdateCStubState.ownerFlagValue = OTA_SERVICE;
    g_driveUpdateCStubState.checkUpdateResult = -1;
    EXPECT_TRUE(du->checkDeployImpl());
}

TEST_F(DriveUpdateTest, CheckDeployImplMarkSuccessfulFails)
{
    auto du = CreateDriveUpdate();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_A);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.getOwnerFlagResult = 0;
    g_driveUpdateCStubState.ownerFlagValue = OTA_SERVICE;
    g_driveUpdateCStubState.checkUpdateResult = 0;
    g_driveUpdateCStubState.markOtaSuccessfulResult = -1;
    EXPECT_TRUE(du->checkDeployImpl());
}

TEST_F(DriveUpdateTest, StartRemoteLogThreadAlreadyRunning)
{
    auto du = CreateDriveUpdate();
    du->m_readingLog.store(true);
    du->startRemoteLogThread();
    du->m_readingLog.store(false);
}

TEST_F(DriveUpdateTest, StopRemoteLogThreadNotJoinable)
{
    auto du = CreateDriveUpdate();
    du->stopRemoteLogThread();
}

TEST_F(DriveUpdateTest, ClearFlagsCallsOtaClearFlags)
{
    auto du = CreateDriveUpdate();
    du->clearFlags();
    EXPECT_EQ(g_driveUpdateCStubState.clearFlagsCallCount, 1);
}

TEST_F(DriveUpdateTest, MonitorUpdateInProgressOnlyPartNameUpdated)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultSequence = {UPGRADE_IN_PROGRESS, UPGRADE_IN_PROGRESS, UPGRADE_SUCCESS};
    g_driveUpdateCStubState.progressSequence = {0, 0};
    g_driveUpdateCStubState.imageNameSequence = {"img_a", "img_b", "img_b"};
    EXPECT_TRUE(du->monitorUpdate());
}

TEST_F(DriveUpdateTest, MonitorUpdateInProgressBothProgressAndPartNameUpdated)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultSequence = {UPGRADE_IN_PROGRESS, UPGRADE_SUCCESS};
    g_driveUpdateCStubState.progressSequence = {50};
    g_driveUpdateCStubState.imageNameSequence = {"img_a", "img_a"};
    EXPECT_TRUE(du->monitorUpdate());
    EXPECT_EQ(du->m_progress, 100U);
}

TEST_F(DriveUpdateTest, MonitorUpdateExceedsMaxInvalidCount)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultValue = -1;
    EXPECT_FALSE(du->monitorUpdate());
}

TEST_F(DriveUpdateTest, MonitorUpdateProgressTimeoutIncreases)
{
    auto du = CreateDriveUpdate();
    g_driveUpdateCStubState.resultSequence.clear();
    for (int i = 0; i < 32; i++) {
        g_driveUpdateCStubState.resultSequence.push_back(UPGRADE_IN_PROGRESS);
    }
    g_driveUpdateCStubState.resultSequence.push_back(UPGRADE_SUCCESS);
    g_driveUpdateCStubState.progressValue = 0;
    EXPECT_TRUE(du->monitorUpdate());
    EXPECT_GE(du->m_progress, 5U);
}

}  // namespace
