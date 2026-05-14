#include <chrono>
#include <cstdio>
#include <fstream>
#include <memory>
#include <string>
#include <sys/stat.h>
#include <thread>
#undef sleep_for

#include "stub/driveupdaterprovider.hpp"
#include "stub/driveupdate_c_api_stubs.hpp"
#include "gtest/gtest.h"

class DetachedThreadGuard : public ::testing::Environment
{
public:
    void TearDown() override
    {
        bosch::bsw::swupdate::utl::Thread::join_all_detached();
    }
};
static auto* const g_guard = ::testing::AddGlobalTestEnvironment(new DetachedThreadGuard);

namespace {

using bosch::bsw::ucm::BOOTCHAIN_A;
using bosch::bsw::ucm::BOOTCHAIN_B;
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DriveUpdaterProvider;
using bosch::bsw::ucm::DummyDataMgr;
using bosch::bsw::ucm::DummyPersistence;
using bosch::bsw::ucm::OtaPersistence;
using bosch::bsw::ucm::UcmUpgradeResultNotify;
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::UpgradeResultType;
using bosch::bsw::swupdate::log::Logger;

class DriveUpdaterProviderTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ResetDriveUpdateCStubState();
        std::remove(bosch::bsw::ucm::ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE.c_str());
    }

    void TearDown() override
    {
        std::remove(bosch::bsw::ucm::ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE.c_str());
    }

    std::unique_ptr<DriveUpdaterProvider> CreateProvider()
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<DummyPersistence>();
        dataMgr = std::make_shared<DummyDataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        event = std::make_shared<Event>();
        return std::make_unique<DriveUpdaterProvider>(*paraRef, event);
    }

    Logger::Ptr logger;
    DummyPersistence::Ptr persistence;
    DummyDataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    Event::Ptr event;
};

TEST_F(DriveUpdaterProviderTest, IsCloneRequiredReadsPersistenceFlag)
{
    auto provider = CreateProvider();
    persistence->enableClone = 1U;

    EXPECT_TRUE(provider->isCloneRequired());
}

TEST_F(DriveUpdaterProviderTest, IsRollbackEnableReadsPersistenceFlag)
{
    auto provider = CreateProvider();
    persistence->enableRollback = 1U;

    EXPECT_TRUE(provider->isRollbackEnable());
}

TEST_F(DriveUpdaterProviderTest, NotifyProgressPublishesUpgradeResultEvent)
{
    auto provider = CreateProvider();
    dataMgr->setProgress(bosch::bsw::ucm::DataMgr::Step::kUcmInstall, 42U);
    dataMgr->setUpgradeResult(UpgradeResultType::kSuccess);
    dataMgr->setErrorCode(ErrorCode::DeployFailed);

    provider->notifyProgress();

    ASSERT_EQ(event->sentEvents.size(), 1U);
    EXPECT_EQ(event->sentEvents.front().eventId, EventId::EventUcmProvider);
    auto* notify = dynamic_cast<UcmUpgradeResultNotify*>(event->sentEvents.front().message.get());
    ASSERT_NE(notify, nullptr);
    EXPECT_EQ(notify->progress, 42U);
    EXPECT_EQ(notify->upgradeResult, UpgradeResultType::kSuccess);
    EXPECT_EQ(notify->errorCode, ErrorCode::DeployFailed);
}

TEST_F(DriveUpdaterProviderTest, CreateInactiveBootChainUnavailableFileWritesInactiveChain)
{
    auto provider = CreateProvider();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};

    provider->createInactiveBootChainUnavailableFile();

    std::ifstream stream(bosch::bsw::ucm::ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE);
    ASSERT_TRUE(stream.is_open());
    std::string content;
    stream >> content;
    EXPECT_EQ(content, "B");
}

TEST_F(DriveUpdaterProviderTest, RemoveInactiveBootChainUnavailableFileIfExistsDeletesFile)
{
    auto provider = CreateProvider();
    std::ofstream stream(bosch::bsw::ucm::ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE);
    ASSERT_TRUE(stream.is_open());
    stream << "A";
    stream.close();

    provider->removeInactiveBootChainUnavailableFileIfExists();

    EXPECT_FALSE(bosch::bsw::swupdate::utl::fileExists(bosch::bsw::ucm::ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE));
}

TEST_F(DriveUpdaterProviderTest, RemoveInactiveBootChainFileWhenNotExists)
{
    auto provider = CreateProvider();
    std::remove(bosch::bsw::ucm::ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE.c_str());
    provider->removeInactiveBootChainUnavailableFileIfExists();
}

TEST_F(DriveUpdaterProviderTest, StartSetsStartedFlag)
{
    auto provider = CreateProvider();
    provider->start();
    EXPECT_TRUE(provider->started);
}

TEST_F(DriveUpdaterProviderTest, StopResetsStartedFlag)
{
    auto provider = CreateProvider();
    provider->start();
    provider->stop();
    EXPECT_FALSE(provider->started);
}

TEST_F(DriveUpdaterProviderTest, StopUpgradeThreadNoOp)
{
    auto provider = CreateProvider();
    provider->stopUpgradeThread();
}

TEST_F(DriveUpdaterProviderTest, IsCloneRequiredReturnsFalseByDefault)
{
    auto provider = CreateProvider();
    EXPECT_FALSE(provider->isCloneRequired());
}

TEST_F(DriveUpdaterProviderTest, IsRollbackEnableReturnsFalseByDefault)
{
    auto provider = CreateProvider();
    EXPECT_FALSE(provider->isRollbackEnable());
}

TEST_F(DriveUpdaterProviderTest, FmProcessSwPackageNullMessageLogsError)
{
    auto provider = CreateProvider();
    bosch::bsw::swupdate::com::Message baseMsg;
    provider->fmProcessSwPackage(baseMsg);
    EXPECT_TRUE(event->sentEvents.empty());
}

TEST_F(DriveUpdaterProviderTest, FmStartActivatingNullMessage)
{
    auto provider = CreateProvider();
    bosch::bsw::swupdate::com::Message baseMsg;
    provider->fmStartActivating(baseMsg);
    EXPECT_TRUE(event->sentEvents.empty());
}

TEST_F(DriveUpdaterProviderTest, FmStartActivatingSucceeds)
{
    auto provider = CreateProvider();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_A);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.getOwnerFlagResult = 0;
    g_driveUpdateCStubState.ownerFlagValue = OTA_SERVICE;
    g_driveUpdateCStubState.checkUpdateResult = 0;
    g_driveUpdateCStubState.markOtaSuccessfulResult = 0;

    bosch::bsw::ucm::FuncStartActivatingReq req(1U, 42U);
    provider->fmStartActivating(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncStartActivatingRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_TRUE(res->success);
}

TEST_F(DriveUpdaterProviderTest, FmStartActivatingActivateFailedForTestFlag)
{
    auto provider = CreateProvider();
    persistence->activateFailedForTestFlag = 1U;

    bosch::bsw::ucm::FuncStartActivatingReq req(1U, 42U);
    provider->fmStartActivating(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncStartActivatingRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_FALSE(res->success);
}

TEST_F(DriveUpdaterProviderTest, FmStartActivatingCheckDeployFails)
{
    auto provider = CreateProvider();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_B);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};

    bosch::bsw::ucm::FuncStartActivatingReq req(1U, 42U);
    provider->fmStartActivating(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncStartActivatingRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_FALSE(res->success);
    EXPECT_EQ(res->errCode, ErrorCode::ExchangeBootChainFailed);
}

TEST_F(DriveUpdaterProviderTest, FmStartActivatingSetDefaultBootChainFailedFlag)
{
    auto provider = CreateProvider();
    OtaPersistence::setDeployChain(persistence, BOOTCHAIN_A);
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.getOwnerFlagResult = 0;
    g_driveUpdateCStubState.ownerFlagValue = OTA_SERVICE;
    g_driveUpdateCStubState.checkUpdateResult = 0;
    g_driveUpdateCStubState.markOtaSuccessfulResult = 0;
    persistence->setDefaultBootChainFailedForTestFlag = 1U;

    bosch::bsw::ucm::FuncStartActivatingReq req(1U, 42U);
    provider->fmStartActivating(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncStartActivatingRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_FALSE(res->success);
    EXPECT_EQ(res->errCode, ErrorCode::SetDefaultBootChainFailed);
}

TEST_F(DriveUpdaterProviderTest, FmStartFinishingNullMessage)
{
    auto provider = CreateProvider();
    bosch::bsw::swupdate::com::Message baseMsg;
    provider->fmStartFinishing(baseMsg);
    EXPECT_TRUE(event->sentEvents.empty());
}

TEST_F(DriveUpdaterProviderTest, FmStartFinishingCloneFailedFlag)
{
    auto provider = CreateProvider();
    persistence->cloneFailedForTestFlag = 1U;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};

    bosch::bsw::ucm::FuncStartFinishingReq req(1U, 42U);
    provider->fmStartFinishing(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncStartFinishingRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_FALSE(res->success);
}

TEST_F(DriveUpdaterProviderTest, FmStartFinishingWithoutClone)
{
    auto provider = CreateProvider();

    bosch::bsw::ucm::FuncStartFinishingReq req(1U, 42U);
    provider->fmStartFinishing(req);
    provider->stopUpgradeThread();

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncStartFinishingRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_TRUE(res->success);
}

TEST_F(DriveUpdaterProviderTest, FmStartFinishingWithClone)
{
    auto provider = CreateProvider();
    persistence->enableClone = 1U;
    std::remove(bosch::bsw::ucm::ota_paths::CLONE_ZIP.c_str());

    bosch::bsw::ucm::FuncStartFinishingReq req(1U, 42U);
    provider->fmStartFinishing(req);
    provider->stopUpgradeThread();

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncStartFinishingRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_FALSE(res->success);
}

TEST_F(DriveUpdaterProviderTest, FmRevertNullMessage)
{
    auto provider = CreateProvider();
    bosch::bsw::swupdate::com::Message baseMsg;
    provider->fmRevert(baseMsg);
    EXPECT_TRUE(event->sentEvents.empty());
}

TEST_F(DriveUpdaterProviderTest, FmRevertSetNextBootChainFails)
{
    auto provider = CreateProvider();
    g_driveUpdateCStubState.getPartitionResults = {-1, -1, -1};

    bosch::bsw::ucm::FuncCancelAsRevertReq req(1U, 42U);
    provider->fmRevert(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRevertRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(res->revertResult, bosch::bsw::ucm::FuncCancelAsRevertRes::RevertResultType::kSetNextBootChainError);
}

TEST_F(DriveUpdaterProviderTest, FmRevertSucceedsWithoutRollback)
{
    auto provider = CreateProvider();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};

    bosch::bsw::ucm::FuncCancelAsRevertReq req(1U, 42U);
    provider->fmRevert(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRevertRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(res->revertResult, bosch::bsw::ucm::FuncCancelAsRevertRes::RevertResultType::kSucceed);
}

TEST_F(DriveUpdaterProviderTest, FmRevertRevertFailedFlag)
{
    auto provider = CreateProvider();
    g_driveUpdateCStubState.getPartitionResults = {0, 0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A, +BOOTCHAIN_A};
    persistence->revertFailedForTestFlag = 1U;

    bosch::bsw::ucm::FuncCancelAsRevertReq req(1U, 42U);
    provider->fmRevert(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRevertRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(res->revertResult, bosch::bsw::ucm::FuncCancelAsRevertRes::RevertResultType::kSetNextBootChainError);
}

TEST_F(DriveUpdaterProviderTest, FmRevertWithRollbackRevertSucceeds)
{
    auto provider = CreateProvider();
    persistence->enableRollback = 1U;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    std::remove(bosch::bsw::ucm::ota_paths::CLONE_ZIP.c_str());

    bosch::bsw::ucm::FuncCancelAsRevertReq req(1U, 42U);
    provider->fmRevert(req);
    provider->m_endPercent = true;
    bosch::bsw::swupdate::utl::Thread::join_all_detached();

    ASSERT_GE(event->sentEvents.size(), 1U);
    bosch::bsw::ucm::FuncCancelAsRevertRes* found = nullptr;
    for (auto& e : event->sentEvents) {
        auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRevertRes*>(e.message.get());
        if (res != nullptr) {
            found = res;
            break;
        }
    }
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->revertResult, bosch::bsw::ucm::FuncCancelAsRevertRes::RevertResultType::kCloneError);
}

TEST_F(DriveUpdaterProviderTest, FmRollbackNullMessage)
{
    auto provider = CreateProvider();
    bosch::bsw::swupdate::com::Message baseMsg;
    provider->fmRollback(baseMsg);
    EXPECT_TRUE(event->sentEvents.empty());
}

TEST_F(DriveUpdaterProviderTest, FmRollbackRollbackFailedFlag)
{
    auto provider = CreateProvider();
    persistence->rollbackFailedForTestFlag = 1U;

    bosch::bsw::ucm::FuncCancelAsRollbackReq req(1U, 42U, OtaPersistence::UCM_State::kOther);
    provider->fmRollback(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRollbackRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(res->rollbackResult, bosch::bsw::ucm::FuncCancelAsRollbackRes::RollbackResultType::kSetNextBootChainError);
}

TEST_F(DriveUpdaterProviderTest, FmRollbackWithoutRollbackEnable)
{
    auto provider = CreateProvider();

    bosch::bsw::ucm::FuncCancelAsRollbackReq req(1U, 42U, OtaPersistence::UCM_State::kOther);
    provider->fmRollback(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRollbackRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(res->rollbackResult, bosch::bsw::ucm::FuncCancelAsRollbackRes::RollbackResultType::kSucceed);
}

TEST_F(DriveUpdaterProviderTest, FmRollbackActivateSucceedUsesSetInactive)
{
    auto provider = CreateProvider();
    persistence->enableRollback = 1U;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.setPartitionResults = {0};
    g_driveUpdateCStubState.cloneBackPartResult = 0;

    bosch::bsw::ucm::FuncCancelAsRollbackReq req(1U, 42U, OtaPersistence::UCM_State::kActivateSucceed);
    provider->fmRollback(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRollbackRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(res->rollbackResult, bosch::bsw::ucm::FuncCancelAsRollbackRes::RollbackResultType::kSucceed);
    EXPECT_EQ(g_driveUpdateCStubState.lastSetPartitionValue, BOOTCHAIN_B);
}

TEST_F(DriveUpdaterProviderTest, FmRollbackSetNextBootChainFails)
{
    auto provider = CreateProvider();
    persistence->enableRollback = 1U;
    g_driveUpdateCStubState.getPartitionResults = {-1, -1, -1};

    bosch::bsw::ucm::FuncCancelAsRollbackReq req(1U, 42U, OtaPersistence::UCM_State::kOther);
    provider->fmRollback(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRollbackRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(res->rollbackResult, bosch::bsw::ucm::FuncCancelAsRollbackRes::RollbackResultType::kSetNextBootChainError);
}

TEST_F(DriveUpdaterProviderTest, FmRollbackUpdateNorFlashMainFails)
{
    auto provider = CreateProvider();
    persistence->enableRollback = 1U;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.setPartitionResults = {0};
    g_driveUpdateCStubState.cloneBackPartResult = -1;

    bosch::bsw::ucm::FuncCancelAsRollbackReq req(1U, 42U, OtaPersistence::UCM_State::kActivateSucceed);
    provider->fmRollback(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRollbackRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(res->rollbackResult, bosch::bsw::ucm::FuncCancelAsRollbackRes::RollbackResultType::kRollbackNorFlashError);
}

TEST_F(DriveUpdaterProviderTest, FmRollbackOtherStateUsesSetActive)
{
    auto provider = CreateProvider();
    persistence->enableRollback = 1U;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_B};
    g_driveUpdateCStubState.cloneBackPartResult = 0;

    bosch::bsw::ucm::FuncCancelAsRollbackReq req(1U, 42U, OtaPersistence::UCM_State::kOther);
    provider->fmRollback(req);

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRollbackRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_EQ(res->rollbackResult, bosch::bsw::ucm::FuncCancelAsRollbackRes::RollbackResultType::kSucceed);
}

TEST_F(DriveUpdaterProviderTest, FmProcessSwPackageDeploySucceeds)
{
    auto provider = CreateProvider();
    provider->m_driveUpdate.m_progress = 100;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.setPartitionResults = {0};
    g_driveUpdateCStubState.resultValue = UPGRADE_SUCCESS;

    bosch::bsw::ucm::FuncStartUpdatingReq req(1U, 42U, "/tmp/test.zip");
    provider->fmProcessSwPackage(req);
    provider->stopUpgradeThread();
    bosch::bsw::swupdate::utl::Thread::join_all_detached();

    ASSERT_FALSE(event->sentEvents.empty());
    bosch::bsw::ucm::FuncStartUpdatingRes* res = nullptr;
    for (auto& e : event->sentEvents) {
        res = dynamic_cast<bosch::bsw::ucm::FuncStartUpdatingRes*>(e.message.get());
        if (res != nullptr) { break; }
    }
    ASSERT_NE(res, nullptr);
    EXPECT_TRUE(res->success);
}

TEST_F(DriveUpdaterProviderTest, FmProcessSwPackageDeployFailed)
{
    auto provider = CreateProvider();
    provider->m_driveUpdate.m_progress = 100;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.resultValue = UPGRADE_FAILED;

    bosch::bsw::ucm::FuncStartUpdatingReq req(1U, 42U, "/tmp/test.zip");
    provider->fmProcessSwPackage(req);
    provider->stopUpgradeThread();
    bosch::bsw::swupdate::utl::Thread::join_all_detached();

    ASSERT_FALSE(event->sentEvents.empty());
    bosch::bsw::ucm::FuncStartUpdatingRes* res = nullptr;
    for (auto& e : event->sentEvents) {
        res = dynamic_cast<bosch::bsw::ucm::FuncStartUpdatingRes*>(e.message.get());
        if (res != nullptr) { break; }
    }
    ASSERT_NE(res, nullptr);
    EXPECT_FALSE(res->success);
    EXPECT_EQ(res->errCode, ErrorCode::DeployFailed);
}

TEST_F(DriveUpdaterProviderTest, FmProcessSwPackageDeployFailedForTestFlag)
{
    auto provider = CreateProvider();
    provider->m_driveUpdate.m_progress = 100;
    persistence->deployFailedForTestFlag = 1U;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};

    bosch::bsw::ucm::FuncStartUpdatingReq req(1U, 42U, "/tmp/test.zip");
    provider->fmProcessSwPackage(req);
    provider->stopUpgradeThread();
    bosch::bsw::swupdate::utl::Thread::join_all_detached();

    ASSERT_FALSE(event->sentEvents.empty());
    bosch::bsw::ucm::FuncStartUpdatingRes* res = nullptr;
    for (auto& e : event->sentEvents) {
        res = dynamic_cast<bosch::bsw::ucm::FuncStartUpdatingRes*>(e.message.get());
        if (res != nullptr) { break; }
    }
    ASSERT_NE(res, nullptr);
    EXPECT_FALSE(res->success);
    EXPECT_EQ(res->errCode, ErrorCode::DeployFailed);
}

TEST_F(DriveUpdaterProviderTest, FmProcessSwPackageSetNextBootChainFailed)
{
    auto provider = CreateProvider();
    provider->m_driveUpdate.m_progress = 100;
    g_driveUpdateCStubState.resultValue = UPGRADE_SUCCESS;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    g_driveUpdateCStubState.setPartitionResults = {-1, -1, -1};

    bosch::bsw::ucm::FuncStartUpdatingReq req(1U, 42U, "/tmp/test.zip");
    provider->fmProcessSwPackage(req);
    provider->stopUpgradeThread();
    bosch::bsw::swupdate::utl::Thread::join_all_detached();

    ASSERT_FALSE(event->sentEvents.empty());
    bosch::bsw::ucm::FuncStartUpdatingRes* res = nullptr;
    for (auto& e : event->sentEvents) {
        res = dynamic_cast<bosch::bsw::ucm::FuncStartUpdatingRes*>(e.message.get());
        if (res != nullptr) { break; }
    }
    ASSERT_NE(res, nullptr);
    EXPECT_FALSE(res->success);
    EXPECT_EQ(res->errCode, ErrorCode::SetNextBootChainFailed);
}

TEST_F(DriveUpdaterProviderTest, FmProcessSwPackageSetNextBootChainFailedForTestFlag)
{
    auto provider = CreateProvider();
    provider->m_driveUpdate.m_progress = 100;
    g_driveUpdateCStubState.resultValue = UPGRADE_SUCCESS;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    persistence->setNextBootChainFailedForTestFlag = 1U;

    bosch::bsw::ucm::FuncStartUpdatingReq req(1U, 42U, "/tmp/test.zip");
    provider->fmProcessSwPackage(req);
    provider->stopUpgradeThread();
    bosch::bsw::swupdate::utl::Thread::join_all_detached();

    ASSERT_FALSE(event->sentEvents.empty());
    bosch::bsw::ucm::FuncStartUpdatingRes* res = nullptr;
    for (auto& e : event->sentEvents) {
        res = dynamic_cast<bosch::bsw::ucm::FuncStartUpdatingRes*>(e.message.get());
        if (res != nullptr) { break; }
    }
    ASSERT_NE(res, nullptr);
    EXPECT_FALSE(res->success);
    EXPECT_EQ(res->errCode, ErrorCode::SetNextBootChainFailed);
}

TEST_F(DriveUpdaterProviderTest, CreateInactiveBootChainFileWritesAWhenActiveIsB)
{
    auto provider = CreateProvider();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_B};

    provider->createInactiveBootChainUnavailableFile();

    std::ifstream stream(bosch::bsw::ucm::ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE);
    ASSERT_TRUE(stream.is_open());
    std::string content;
    stream >> content;
    EXPECT_EQ(content, "A");
}

TEST_F(DriveUpdaterProviderTest, CreateInactiveBootChainFileWritesUnknownWhenGetActivateFails)
{
    auto provider = CreateProvider();
    g_driveUpdateCStubState.getPartitionResults = {-1, -1, -1};

    provider->createInactiveBootChainUnavailableFile();

    std::ifstream stream(bosch::bsw::ucm::ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE);
    ASSERT_TRUE(stream.is_open());
    std::string content;
    std::getline(stream, content);
    EXPECT_EQ(content, "unknown bootchain");
}

TEST_F(DriveUpdaterProviderTest, CreateInactiveBootChainFileFailsWhenCreatePathFails)
{
    auto provider = CreateProvider();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};

    bosch::bsw::swupdate::utl::createPathForceFailure() = true;
    provider->createInactiveBootChainUnavailableFile();
    bosch::bsw::swupdate::utl::createPathForceFailure() = false;

    EXPECT_FALSE(bosch::bsw::swupdate::utl::fileExists(
        bosch::bsw::ucm::ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE));
}

TEST_F(DriveUpdaterProviderTest, CreateInactiveBootChainFileFailsWhenOpenFails)
{
    auto provider = CreateProvider();
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};

    const std::string flagPath = bosch::bsw::ucm::ota_paths::INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE;
    std::remove(flagPath.c_str());
    mkdir(flagPath.c_str(), 0777);

    provider->createInactiveBootChainUnavailableFile();

    rmdir(flagPath.c_str());
}

TEST_F(DriveUpdaterProviderTest, FmStartFinishingCloneFails)
{
    auto provider = CreateProvider();
    persistence->enableClone = 1U;
    { std::ofstream ofs(bosch::bsw::ucm::ota_paths::CLONE_ZIP); ofs << "z"; }
    g_driveUpdateCStubState.resultValue = UPGRADE_FAILED;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};

    bosch::bsw::ucm::FuncStartFinishingReq req(1U, 42U);
    provider->fmStartFinishing(req);
    provider->stopUpgradeThread();

    ASSERT_EQ(event->sentEvents.size(), 1U);
    auto* res = dynamic_cast<bosch::bsw::ucm::FuncStartFinishingRes*>(event->sentEvents.front().message.get());
    ASSERT_NE(res, nullptr);
    EXPECT_FALSE(res->success);
    EXPECT_EQ(res->errCode, ErrorCode::CloneFailed);
    std::remove(bosch::bsw::ucm::ota_paths::CLONE_ZIP.c_str());
}

TEST_F(DriveUpdaterProviderTest, FmProcessSwPackageProgressThreadBreaksAt100)
{
    auto provider = CreateProvider();
    provider->m_driveUpdate.m_progress = 100;
    g_driveUpdateCStubState.resultValue = UPGRADE_SUCCESS;
    g_driveUpdateCStubState.getPartitionResults = {0, 0, 0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A, +BOOTCHAIN_A, +BOOTCHAIN_A};
    g_driveUpdateCStubState.setPartitionResults = {0};

    bosch::bsw::ucm::FuncStartUpdatingReq req(1U, 42U, "/tmp/test.zip");
    provider->fmProcessSwPackage(req);
    provider->stopUpgradeThread();
    bosch::bsw::swupdate::utl::Thread::join_all_detached();

    ASSERT_FALSE(event->sentEvents.empty());
    bosch::bsw::ucm::FuncStartUpdatingRes* res = nullptr;
    for (auto& e : event->sentEvents) {
        res = dynamic_cast<bosch::bsw::ucm::FuncStartUpdatingRes*>(e.message.get());
        if (res != nullptr) { break; }
    }
    ASSERT_NE(res, nullptr);
    EXPECT_TRUE(res->success);
}

TEST_F(DriveUpdaterProviderTest, FmRevertWithRollbackRevertFails)
{
    auto provider = CreateProvider();
    persistence->enableRollback = 1U;
    g_driveUpdateCStubState.getPartitionResults = {0};
    g_driveUpdateCStubState.getPartitionValues = {+BOOTCHAIN_A};
    { std::ofstream ofs(bosch::bsw::ucm::ota_paths::CLONE_ZIP); ofs << "z"; }
    g_driveUpdateCStubState.resultValue = UPGRADE_FAILED;

    bosch::bsw::ucm::FuncCancelAsRevertReq req(1U, 42U);
    provider->fmRevert(req);
    provider->m_endPercent = true;
    bosch::bsw::swupdate::utl::Thread::join_all_detached();

    ASSERT_GE(event->sentEvents.size(), 1U);
    bosch::bsw::ucm::FuncCancelAsRevertRes* found = nullptr;
    for (auto& e : event->sentEvents) {
        auto* res = dynamic_cast<bosch::bsw::ucm::FuncCancelAsRevertRes*>(e.message.get());
        if (res != nullptr) {
            found = res;
            break;
        }
    }
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->revertResult, bosch::bsw::ucm::FuncCancelAsRevertRes::RevertResultType::kCloneError);
    std::remove(bosch::bsw::ucm::ota_paths::CLONE_ZIP.c_str());
}

}  // namespace
