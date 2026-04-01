#include <cstdio>
#include <fstream>
#include <memory>
#include <string>

#include "stub/driveupdaterprovider.hpp"
#include "stub/driveupdate_c_api_stubs.hpp"
#include "gtest/gtest.h"

namespace {

using bosch::bsw::ucm::BOOTCHAIN_A;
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
    g_driveUpdateCStubState.getPartitionValues = {BOOTCHAIN_A};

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

}  // namespace
