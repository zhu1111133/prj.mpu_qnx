/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// mocks
#include "tests/mocks/mock_config_config.h"
#include "tests/mocks/mock_config_file_storage.h"
#include "tests/mocks/mock_config_key_value_storage.h"
#include "tests/mocks/mock_executionclient_ext.h"
#include "tests/mocks/mock_iversion_persistency.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_persistency_container.h"
#include "tests/mocks/mock_persistency_file_storage.h"
#include "tests/mocks/mock_persistency_keyvalue_storage.h"
#include "tests/mocks/mock_version_checker.h"

// unit under test
#define private public
#define protected public
#include "persistency/persistency.cpp"
#undef private
#undef protected

using ara::core::Result;
using ara::core::String;
using ara::core::Vector;
using ara::per::PerErrc;

using persistency::make_FileStorage;
using persistency::make_KvsStorage;
using persistency::Persistency;
using persistency::PersistencyContainer;
using update_and_install::cleanUpPersistencyStorageInfo;

using utils::make_ExecutionClientExt;

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;

extern "C" void
ara_core_fcinit(ara::core::Set<ara::core::String>* features, ara::core::Result<ara::core::InitializationStatus>* result);

extern "C" void
ara_core_fcdeinit(ara::core::Result<void>* result);

// stub

std::shared_ptr<bosch::vrte::exm::IExecutionClientExt>
utils::make_ExecutionClientExt()
{
    return std::make_shared<bosch::vrte::exm::ExecutionClientExt>();
}

//
// Mocks
// - persistencyKeyValueStorageMap -> no mocking available
//

class PersistencyInitialize_UT : public ::testing::Test
{
public:
    config::FileStorage mockedFileStorage { utils::mocked };
    config::KeyValueStorage mockedKeyValueStorage { utils::mocked };

    const InstanceSpecifier iSpecLongKvs[3] = { InstanceSpecifier("proc/kvs0"),
                                                InstanceSpecifier("proc/kvs1"),
                                                InstanceSpecifier("proc/kvs2") };
    const InstanceSpecifier iSpecLongFs[3] = { InstanceSpecifier("proc/fs0"),
                                               InstanceSpecifier("proc/fs1"),
                                               InstanceSpecifier("proc/fs2") };

protected:
    static void
    SetUpTestCase()
    {
        mockPersistencyFileStoragePtr = new MockPersistencyFileStorage();
        mockPersistencyKvsStoragePtr = new MockPersistencyKvsStorage();
        mockPersistencyContainerPtr = new MockPersistencyContainer();
        mockIVersionPersistencyPtr = new MockIVersionPersistency();
        mockExecutionClientExt = new MockExecutionClientExt();
        mockConfigConfigPtr = std::make_unique<MockConfigConfig>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
    }

    static void
    TearDownTestCase()
    {
        delete mockPersistencyKvsStoragePtr;
        delete mockPersistencyFileStoragePtr;
        delete mockPersistencyContainerPtr;
        delete mockIVersionPersistencyPtr;
        delete mockExecutionClientExt;
        mockConfigConfigPtr.reset();
        mockConfigFileStoragePtr.reset();
        mockConfigKeyValueStoragePtr.reset();
    }

    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyKvsStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyFileStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockIVersionPersistencyPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyContainerPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockExecutionClientExt));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
    }
};

TEST_F(PersistencyInitialize_UT, initializeGetConfigNullopt)
{
    // arrange
    EXPECT_CALL(*mockConfigConfigPtr, getConfig())
        .WillOnce(Return(Result<config::Config>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = Persistency::initialize();

    // assert
    EXPECT_FALSE(result);
}

TEST_F(PersistencyInitialize_UT, initializeInitializedTrue)
{
    // arrange
    Persistency::initialized = true;

    // act
    auto result = Persistency::initialize();

    // assert
    EXPECT_TRUE(result);
}

/// loadConfig
/// ---------------------------------------------------------------------------

/// @brief loadConfig when configLoaded and storagesInstalled have already been set to true
TEST_F(PersistencyInitialize_UT, loadConfigConfigLoadedAndStoragesInstalled)
{
    // arrange
    Persistency::configLoaded = true;
    Persistency::storagesInstalled = true;
    // act
    auto result = Persistency::loadConfig();

    // assert
    ASSERT_TRUE(result);
    EXPECT_FALSE(result.Value());
}

/// @brief loadConfig when configLoaded has already been set to true and installStorages = false
TEST_F(PersistencyInitialize_UT, loadConfigConfigLoadedAndDontInstall)
{
    // arrange
    Persistency::configLoaded = true;
    Persistency::storagesInstalled = false;
    // act
    auto result = Persistency::loadConfig(false);

    // assert
    ASSERT_TRUE(result);
    EXPECT_FALSE(result.Value());
}

/// @brief loadConfig, initPersistency fails
TEST_F(PersistencyInitialize_UT, loadConfigInitPersistencyFails)
{
    // break "make_KvsStorage"
    mockWorks_make_KvsStorage = false;

    // arrange
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initPersistency
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // act
    auto result = Persistency::loadConfig();

    // assert
    EXPECT_FALSE(result);
    EXPECT_FALSE(Persistency::configLoaded);
    EXPECT_FALSE(Persistency::storagesInstalled);

    // cleanup (fix "make_KvsStorage")
    mockWorks_make_KvsStorage = true;
}

/// @brief loadConfig, installPersistency fails
TEST_F(PersistencyInitialize_UT, loadConfigInstallPersistencyFails)
{
    // arrange
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initPersistency
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // arrange - installPersistency
    PersistencyContainer::KvsMapT kvsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update())
        .WillRepeatedly(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = Persistency::loadConfig();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
    EXPECT_FALSE(Persistency::configLoaded);
    EXPECT_FALSE(Persistency::storagesInstalled);
}

/// @brief loadConfig, cleanUpPersistencyStorageInfo fails
TEST_F(PersistencyInitialize_UT, loadConfigCleanupPersistencyStorageInfoFails)
{
    // arrange
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initPersistency
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // arrange - save version details
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = Persistency::loadConfig(false);

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
    EXPECT_FALSE(Persistency::configLoaded);
    EXPECT_FALSE(Persistency::storagesInstalled);
}

/// @brief loadConfig, savePersistencyStorageInfo fails
TEST_F(PersistencyInitialize_UT, loadConfigSavePersistencyStorageInfoFails)
{
    // arrange
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initPersistency
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // arrange - save version details
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = Persistency::loadConfig(false);

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
    EXPECT_FALSE(Persistency::configLoaded);
    EXPECT_FALSE(Persistency::storagesInstalled);
}

/// @brief loadConfig success with installStorages set to false
TEST_F(PersistencyInitialize_UT, loadConfigDontInstallStoragesSuccess)
{
    // arrange
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initPersistency
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages()).WillOnce(Return(Span<const config::KeyValueStorage>()));

    // arrange - save version details
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));

    // act
    auto result = Persistency::loadConfig(false);

    // assert
    ASSERT_TRUE(result);
    EXPECT_TRUE(result.Value());
    EXPECT_TRUE(Persistency::configLoaded);
    EXPECT_FALSE(Persistency::storagesInstalled);
}

/// @brief loadConfig success with installStorages set to default (true)
TEST_F(PersistencyInitialize_UT, loadConfigSuccess)
{
    // arrange
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initPersistency
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages()).WillOnce(Return(Span<const config::KeyValueStorage>()));

    // arrange - installPersistency
    PersistencyContainer::KvsMapT kvsMap;
    PersistencyContainer::FsMapT fsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update()).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update()).WillRepeatedly(Return(Result<void>::FromValue()));

    // arrange

    // arrange - save version details
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));

    // act
    auto result = Persistency::loadConfig();

    // assert
    ASSERT_TRUE(result);
    EXPECT_TRUE(result.Value());
}

/// initPersistency
/// ---------------------------------------------------------------------------

/// @brief initPersistency, KVS creation fails
TEST_F(PersistencyInitialize_UT, initPersistencyKvsCreationFails)
{
    // break "make_KvsStorage"
    mockWorks_make_KvsStorage = false;

    // arrange
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // act
    auto result = Persistency::initPersistency();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);

    // cleanup (fix "make_KvsStorage")
    mockWorks_make_KvsStorage = true;
}

/// @brief initPersistency, FS creation fails
TEST_F(PersistencyInitialize_UT, initPersistencyFsCreationFails)
{
    // break "make_FileStorage"
    mockWorks_make_FileStorage = false;

    // arrange
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages())
        .WillOnce(Return(Span<const config::FileStorage>({ &mockedFileStorage, 1 })));
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return(StringView("testFs")));

    // act
    auto result = Persistency::initPersistency();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);

    // cleanup (fix "make_FileStorage")
    mockWorks_make_FileStorage = true;
}

/// @brief initPersistency success with elements defined in config
TEST_F(PersistencyInitialize_UT, initPersistencySuccess)
{
    // arrange
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages())
        .WillOnce(Return(Span<const config::FileStorage>({ &mockedFileStorage, 1 })));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setFs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return(StringView("testFs")));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // act
    auto result = Persistency::initPersistency();

    // assert
    ASSERT_TRUE(result);
}

/// @brief initPersistency success without any elements defined in config
TEST_F(PersistencyInitialize_UT, initPersistencyNoElementsSuccess)
{
    // arrange
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages()).WillOnce(Return(Span<const config::KeyValueStorage>()));

    // act
    auto result = Persistency::initPersistency();

    // assert
    ASSERT_TRUE(result);
}

/// installPersistency
/// ---------------------------------------------------------------------------

/// @brief installPersistency, update for a KVS fails
TEST_F(PersistencyInitialize_UT, installPersistencyKvsUpdateFails)
{
    // arrange - PersistencyContainer
    PersistencyContainer::KvsMapT kvsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kPhysicalStorageFailure)));

    // act
    auto result = Persistency::installPersistency();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief installPersistency, update for a FS fails
TEST_F(PersistencyInitialize_UT, installPersistencyFsUpdateFails)
{
    // arrange - PersistencyContainer
    PersistencyContainer::KvsMapT kvsMap;
    PersistencyContainer::FsMapT fsMap;
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kPhysicalStorageFailure)));

    // act
    auto result = Persistency::installPersistency();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief installPersistency success
TEST_F(PersistencyInitialize_UT, installPersistencySuccess)
{
    // arrange - PersistencyContainer
    PersistencyContainer::KvsMapT kvsMap;
    PersistencyContainer::FsMapT fsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update()).WillOnce(Return(Result<void>::FromValue()));

    // act
    auto result = Persistency::installPersistency();

    // assert
    EXPECT_TRUE(result);
}

TEST_F(PersistencyInitialize_UT, UnloadConfig)
{
    // arrange
    Persistency::configLoaded = true;
    Persistency::storagesInstalled = true;
    EXPECT_CALL(*mockPersistencyContainerPtr, clear()).WillOnce(Return());

    // act
    Persistency::unloadConfig();

    // assert
    EXPECT_FALSE(Persistency::configLoaded);
    EXPECT_FALSE(Persistency::storagesInstalled);
}

/// @brief getConfig returns non-empty vector
TEST_F(PersistencyInitialize_UT, initializeConfigGetConfigVector)
{
    // arrange - reset
    Persistency::initialized = false;
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initialize()
    EXPECT_CALL(*mockConfigConfigPtr, getConfig()).WillOnce(Return(Result<config::Config>::FromValue()));

    // arrange - initPersistency()
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages())
        .WillOnce(Return(Span<const config::FileStorage>({ &mockedFileStorage, 1 })));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setFs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return(StringView("testFs")));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // arrange - installPersistency()
    PersistencyContainer::KvsMapT kvsMap;
    PersistencyContainer::FsMapT fsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update()).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update()).WillRepeatedly(Return(Result<void>::FromValue()));

    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo());
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo());

    // act
    auto initResult = Persistency::initialize();
    // assert
    EXPECT_TRUE(initResult);
    // act
    auto loadConfigResult = Persistency::loadConfig();
    // assert
    EXPECT_TRUE(loadConfigResult);
}

/// @brief getConfig returns non-empty vector
TEST_F(PersistencyInitialize_UT, initializeConfigGetConfigVectorcleanUpPersistencyStorageInfoFails)
{
    // arrange - reset
    Persistency::initialized = false;
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initialize()
    EXPECT_CALL(*mockConfigConfigPtr, getConfig()).WillOnce(Return(Result<config::Config>::FromValue()));

    // arrange - initPersistency()
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages())
        .WillOnce(Return(Span<const config::FileStorage>({ &mockedFileStorage, 1 })));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setFs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return(StringView("testFs")));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // arrange - installPersistency()
    PersistencyContainer::KvsMapT kvsMap;
    PersistencyContainer::FsMapT fsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update()).WillRepeatedly(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update()).WillRepeatedly(Return(Result<void>::FromValue()));

    auto badValue = ara::core::Result<void>::FromError(ara::core::CoreErrc::kInvalidMetaModelPath);
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo()).WillOnce(Return(badValue));

    // act
    auto initResult = Persistency::initialize();
    // assert
    EXPECT_TRUE(initResult);
    // act
    auto loadConfigResult = Persistency::loadConfig();
    // assert
    EXPECT_FALSE(loadConfigResult);
}

/// @brief getConfig returns non-empty vector, but make_KvsStorage fails internally
TEST_F(PersistencyInitialize_UT, initializeConfigGetConfigVectorMake_KvsStorageFails)
{
    // broke "make_KvsStorage"
    mockWorks_make_KvsStorage = false;

    // arrange - reset
    Persistency::initialized = false;
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initialize()
    EXPECT_CALL(*mockConfigConfigPtr, getConfig()).WillOnce(Return(Result<config::Config>::FromValue()));

    // arrange - initPersistency()
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages())
        .WillOnce(Return(Span<const config::FileStorage>({ &mockedFileStorage, 1 })));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setFs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return(StringView("testFs")));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // act
    auto initResult = Persistency::initialize();
    // assert
    EXPECT_TRUE(initResult);
    // act
    auto loadConfigResult = Persistency::loadConfig();
    // assert
    EXPECT_FALSE(loadConfigResult);
    // make "make_KvsStorage" working as normal
    mockWorks_make_KvsStorage = true;
}

/// @brief getConfig returns non-empty vector, but make_FileStorage fails internally
TEST_F(PersistencyInitialize_UT, initializeConfigGetConfigVectorMake_FileStorageFails)
{
    // broke "make_KvsStorage"
    mockWorks_make_FileStorage = false;

    // arrange - reset
    Persistency::initialized = false;
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initialize()
    EXPECT_CALL(*mockConfigConfigPtr, getConfig()).WillOnce(Return(Result<config::Config>::FromValue()));

    // arrange - initPersistency()
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages())
        .WillOnce(Return(Span<const config::FileStorage>({ &mockedFileStorage, 1 })));
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return(StringView("testFs")));

    // act
    auto initResult = Persistency::initialize();
    // assert
    EXPECT_TRUE(initResult);
    // act
    auto loadConfigResult = Persistency::loadConfig();
    // assert
    EXPECT_FALSE(loadConfigResult);
    // make "make_KvsStorage" working as normal
    mockWorks_make_FileStorage = true;
}

/// @brief getConfig returns non-empty vector, update for KVS fails
TEST_F(PersistencyInitialize_UT, initializeConfigGetConfigVectorKvsUpdateFails)
{
    // arrange - reset
    Persistency::initialized = false;
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initialize()
    EXPECT_CALL(*mockConfigConfigPtr, getConfig()).WillOnce(Return(Result<config::Config>::FromValue()));

    // arrange - initPersistency()
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages())
        .WillOnce(Return(Span<const config::FileStorage>({ &mockedFileStorage, 1 })));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setFs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return(StringView("testFs")));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // arrange - installPersistency()
    PersistencyContainer::KvsMapT kvsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update())
        .WillRepeatedly(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto initResult = Persistency::initialize();
    // assert
    EXPECT_TRUE(initResult);
    // act

    auto loadConfigResult = Persistency::loadConfig();
    // assert
    EXPECT_FALSE(loadConfigResult);
}

/// @brief getConfig returns non-empty vector, update for FS fails
TEST_F(PersistencyInitialize_UT, initializeConfigGetConfigVectorFsUpdateFails)
{
    // arrange - reset
    Persistency::initialized = false;
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;

    // arrange - initialize()
    EXPECT_CALL(*mockConfigConfigPtr, getConfig()).WillOnce(Return(Result<config::Config>::FromValue()));

    // arrange - initPersistency()
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages())
        .WillOnce(Return(Span<const config::FileStorage>({ &mockedFileStorage, 1 })));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setFs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return(StringView("testFs")));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // arrange - installPersistency()
    PersistencyContainer::KvsMapT kvsMap;
    PersistencyContainer::FsMapT fsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update())
        .WillRepeatedly(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update()).WillRepeatedly(Return(Result<void>::FromValue()));

    // act
    auto initResult = Persistency::initialize();
    // assert
    EXPECT_TRUE(initResult);
    // act

    auto loadConfigResult = Persistency::loadConfig();
    // assert
    EXPECT_FALSE(loadConfigResult);
}

/// @brief call ara_core_fcinit with nullptrs as arguments
TEST_F(PersistencyInitialize_UT, ara_core_fcinit_nullptr_all)
{
    ara_core_fcinit(nullptr, nullptr);
}

/// @brief call ara_core_fcinit with first argument with nullptr
TEST_F(PersistencyInitialize_UT, ara_core_fcinit_nullptr_features)
{
    ara::core::Result<ara::core::InitializationStatus> result(ara::core::InitializationStatus::DONE);
    ara_core_fcinit(nullptr, &result);
}

/// @brief call ara_core_fcinit with second argument with nullptr
TEST_F(PersistencyInitialize_UT, ara_core_fcinit_nullptr_result)
{
    ara::core::Set<ara::core::String> features;
    ara_core_fcinit(&features, nullptr);
}

/// @brief call ara_core_fcinit, but dependency is missing
TEST_F(PersistencyInitialize_UT, ara_core_fcinit_DEP_NEEDED)
{
    ara::core::Set<ara::core::String> features;
    ara::core::Result<ara::core::InitializationStatus> result(ara::core::InitializationStatus::DONE);
    ara_core_fcinit(&features, &result);
    EXPECT_EQ(ara::core::InitializationStatus::DEP_NEEDED, result.Value());
}

/// @brief call ara_core_fcinit with success
TEST_F(PersistencyInitialize_UT, ara_core_fcinit_success)
{
    // arrange - reset
    Persistency::initialized = true;
    Persistency::configLoaded = true;
    Persistency::storagesInstalled = true;

    ara::core::Set<ara::core::String> features { "librb-aralog_logging" };
    ara::core::Result<ara::core::InitializationStatus> result(ara::core::InitializationStatus::DONE);
    ara_core_fcinit(&features, &result);
    EXPECT_EQ(ara::core::InitializationStatus::DONE, result.Value());
}

/// @brief call ara_core_fcinit with success
TEST_F(PersistencyInitialize_UT, ara_core_fcinit_failure)
{
    // arrange - reset
    Persistency::initialized = false;
    Persistency::configLoaded = false;
    Persistency::storagesInstalled = false;
    EXPECT_CALL(*mockConfigConfigPtr, getConfig())
        .WillOnce(Return(Result<config::Config>::FromError(PerErrc::kExtInternal)));

    ara::core::Set<ara::core::String> features { "librb-aralog_logging" };
    ara::core::Result<ara::core::InitializationStatus> result(ara::core::InitializationStatus::DONE);
    ara_core_fcinit(&features, &result);
    EXPECT_FALSE(result);
}

/// @brief call ara_core_fcdeinit with nullptr as argument
TEST_F(PersistencyInitialize_UT, ara_core_fcdeinit_nullptr)
{
    ara_core_fcdeinit(nullptr);
}

/// @brief call ara_core_fcdeinit successfully
TEST_F(PersistencyInitialize_UT, ara_core_fcdeinit)
{
    Persistency::initialized = true;
    EXPECT_CALL(*mockPersistencyContainerPtr, clear()).WillOnce(Return());

    ara::core::Result<void> result;
    ara_core_fcdeinit(&result);

    EXPECT_TRUE(result);
    Persistency::initialized = false;
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
