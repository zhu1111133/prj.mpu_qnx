/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// mocks
#include "tests/mocks/ara/per/mock_ara_per_global.h"
#include "tests/mocks/config/mock_config_config.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/persistency/mock_iversion_persistency.h"
#include "tests/mocks/persistency/mock_persistency_container.h"
#include "tests/mocks/persistency/mock_persistency_file_storage.h"
#include "tests/mocks/persistency/mock_persistency_keyvalue_storage.h"
#include "tests/mocks/persistency/mock_version_checker.h"

#include "tests/mocks/mock_logging.h"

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

using persistency::cleanUpPersistencyStorageInfo;
using persistency::make_FileStorage;
using persistency::make_KvsStorage;
using persistency::Persistency;
using persistency::PersistencyContainer;

using ::testing::_;
using ::testing::An;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;

extern "C" void
ara_core_fcinit(ara::core::Vector<ara::core::String>* features,
                ara::core::Result<ara::core::InitializationStatus>* result);

extern "C" void
ara_core_fcdeinit(ara::core::Result<void>* result);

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
    SetUpTestSuite()
    {
        mockPersistencyFileStoragePtr = new MockPersistencyFileStorage();
        mockPersistencyKvsStoragePtr = new MockPersistencyKvsStorage();
        mockPersistencyContainerPtr = new MockPersistencyContainer();
        mockIVersionPersistencyPtr = new MockIVersionPersistency();
        mockConfigConfigPtr = std::make_unique<MockConfigConfig>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
    }

    static void
    TearDownTestSuite()
    {
        delete mockPersistencyKvsStoragePtr;
        delete mockPersistencyFileStoragePtr;
        delete mockPersistencyContainerPtr;
        delete mockIVersionPersistencyPtr;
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
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
    }
};

/// initialize
/// ---------------------------------------------------------------------------

namespace pers_init_ut
{

/// @brief Unit Tests of the Persistency Initialize class implementation
///
/// @page PersInitUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PersInit_UT
///      :id: TS_UT_PERSINIT
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Persistency Initialize Framework implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

/// @brief initialize(), already initialized
TEST_F(PersistencyInitialize_UT, initializeAlreadyInitialized)
{
    // arrange
    Persistency::initialized = true;

    // act
    auto result = Persistency::initialize();

    // assert
    EXPECT_TRUE(result.HasValue());
    EXPECT_TRUE(Persistency::initialized);
}

/// @brief initialize(), getConfig returns an error
TEST_F(PersistencyInitialize_UT, initializeGetConfigError)
{
    // arrange
    Persistency::initialized = false;

    // arrange - initConfig()
    EXPECT_CALL(*mockConfigConfigPtr, getConfig())
        .WillOnce(Return(Result<config::Config>::FromError(PerErrc::kExtConfigUnavailable)));

    // act
    auto result = Persistency::initialize();

    // assert
    ASSERT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), PerErrc::kExtConfigUnavailable);
    EXPECT_FALSE(Persistency::initialized);
}

TEST_F(PersistencyInitialize_UT, initializeSuccess)
{
    // arrange
    Persistency::initialized = false;

    // arrange - initConfig()
    EXPECT_CALL(*mockConfigConfigPtr, getConfig()).WillOnce(Return(Result<config::Config>::FromValue()));

    // act
    auto result = Persistency::initialize();

    // assert
    EXPECT_TRUE(result);
    EXPECT_TRUE(Persistency::initialized);
}

/// loadConfig
/// ---------------------------------------------------------------------------

/// @brief loadConfig when configLoaded has already been set to true
TEST_F(PersistencyInitialize_UT, loadConfigConfigLoaded)
{
    // arrange
    Persistency::configLoaded = true;

    // act
    auto result = Persistency::loadConfig();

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

    // cleanup (fix "make_KvsStorage")
    mockWorks_make_KvsStorage = true;
}

/// @brief loadConfig, cleanUpPersistencyStorageInfo fails
TEST_F(PersistencyInitialize_UT, loadConfigCleanupPersistencyStorageInfoFails)
{
    // arrange
    Persistency::configLoaded = false;

    // arrange - initPersistency
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // arrange - save version details
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = Persistency::loadConfig();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
    EXPECT_FALSE(Persistency::configLoaded);
}

/// @brief loadConfig, savePersistencyStorageInfo fails
TEST_F(PersistencyInitialize_UT, loadConfigSavePersistencyStorageInfoFails)
{
    // arrange
    Persistency::configLoaded = false;

    // arrange - initPersistency
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // arrange - save version details
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = Persistency::loadConfig();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
    EXPECT_FALSE(Persistency::configLoaded);
}

/// @brief loadConfig, success
TEST_F(PersistencyInitialize_UT, loadConfigSuccess)
{
    // arrange
    Persistency::configLoaded = false;

    // arrange - initPersistency
    EXPECT_CALL(*mockConfigConfigPtr, fileStorages()).WillOnce(Return(Span<const config::FileStorage>()));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorages())
        .WillOnce(Return(Span<const config::KeyValueStorage>({ &mockedKeyValueStorage, 1 })));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return(StringView("testKvs")));

    // arrange - save version details
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));

    // act
    auto result = Persistency::loadConfig();

    // assert
    EXPECT_TRUE(result);
    EXPECT_TRUE(Persistency::configLoaded);
}

/// initConfig
/// ---------------------------------------------------------------------------

/// @brief initConfig, getConfig() fails
TEST_F(PersistencyInitialize_UT, initConfigGetConfigFails)
{
    /// arrange
    EXPECT_CALL(*mockConfigConfigPtr, getConfig())
        .WillOnce(Return(Result<config::Config>::FromError(PerErrc::kExtInternal)));

    /// act
    auto result = Persistency::initConfig();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief initConfig success
TEST_F(PersistencyInitialize_UT, initConfigSuccess)
{
    /// arrange
    EXPECT_CALL(*mockConfigConfigPtr, getConfig()).WillOnce(Return(Result<config::Config>::FromValue(config::Config())));

    // act
    auto result = Persistency::initConfig();

    // assert
    EXPECT_TRUE(result);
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
    EXPECT_CALL(*mockPersistencyContainerPtr, setFs(_, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return(StringView("testFs")));
    EXPECT_CALL(*mockPersistencyContainerPtr, setKvs(_, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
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

/// installAllStorages
/// ---------------------------------------------------------------------------

/// @brief installAllStorages, config not loaded
TEST_F(PersistencyInitialize_UT, installAllStoragesConfigNotLoaded)
{
    // arrange
    Persistency::configLoaded = false;

    // act
    auto result = Persistency::installAllStorages();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief installAllStorages, no storages to be installed
TEST_F(PersistencyInitialize_UT, installAllStoragesNoStorages)
{
    // arrange
    Persistency::configLoaded = true;
    PersistencyContainer::FsMapT fsMap;
    PersistencyContainer::KvsMapT kvsMap;

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // act
    auto result = Persistency::installAllStorages();

    // assert
    EXPECT_TRUE(result);
}

/// @brief installAllStorages, update for a KVS fails
TEST_F(PersistencyInitialize_UT, installAllStoragesKvsUpdateFails)
{
    // arrange - PersistencyContainer
    PersistencyContainer::KvsMapT kvsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).WillOnce(Return(false));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kPhysicalStorageFailure)));

    // act
    auto result = Persistency::installAllStorages();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief installAllStorages, update for a FS fails
TEST_F(PersistencyInitialize_UT, installAllStoragesFsUpdateFails)
{
    // arrange - PersistencyContainer
    PersistencyContainer::KvsMapT kvsMap;
    PersistencyContainer::FsMapT fsMap;
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).WillOnce(Return(false));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update(_))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kPhysicalStorageFailure)));

    // act
    auto result = Persistency::installAllStorages();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief installAllStorages, savePersistencyStorageInfo fails
TEST_F(PersistencyInitialize_UT, installAllStoragesSavePersistencyStorageInfoFails)
{
    // arrange - PersistencyContainer
    PersistencyContainer::KvsMapT kvsMap;
    PersistencyContainer::FsMapT fsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).WillOnce(Return(false));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).WillOnce(Return(false));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = Persistency::installAllStorages();

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief installAllStorages, already installed (success)
TEST_F(PersistencyInitialize_UT, installAllStoragesPreInstalled)
{
    // arrange - PersistencyContainer
    PersistencyContainer::KvsMapT kvsMap;
    PersistencyContainer::FsMapT fsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).WillOnce(Return(true));

    // act
    auto result = Persistency::installAllStorages();

    // assert
    EXPECT_TRUE(result);
}

/// @brief installAllStorages, success
TEST_F(PersistencyInitialize_UT, installAllStoragesSuccess)
{
    // arrange - PersistencyContainer
    PersistencyContainer::KvsMapT kvsMap;
    PersistencyContainer::FsMapT fsMap;
    kvsMap[iSpecLongKvs[0].ToString()] = make_KvsStorage(mockedKeyValueStorage);
    fsMap[iSpecLongFs[0].ToString()] = make_FileStorage(mockedFileStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));

    // act
    auto result = Persistency::installAllStorages();

    // assert
    EXPECT_TRUE(result);
}

/// installStorage
/// ---------------------------------------------------------------------------

/// @brief installStorage, config not loaded
TEST_F(PersistencyInitialize_UT, installStorageConfigNotLoaded)
{
    // arrange
    Persistency::configLoaded = false;

    // act
    auto result = Persistency::installStorage(iSpecLongKvs[0], CheckValidity::ENABLE);

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief installStorage, storage not configured
TEST_F(PersistencyInitialize_UT, installStorageNotConfigured)
{
    // arrange
    Persistency::configLoaded = true;

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<const InstanceSpecifier&>()))
        .WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<const InstanceSpecifier&>()))
        .WillRepeatedly(Return(ara::core::nullopt));

    // act
    auto result = Persistency::installStorage(iSpecLongKvs[0], CheckValidity::ENABLE);

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

/// @brief installStorage, already installed
TEST_F(PersistencyInitialize_UT, installStorageAlreadyInstalled)
{
    // arrange
    Persistency::configLoaded = true;
    auto fsPtr = make_FileStorage(mockedFileStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<const InstanceSpecifier&>())).WillOnce(Return(fsPtr));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).WillRepeatedly(Return(true));

    // act
    auto result = Persistency::installStorage(iSpecLongFs[0], CheckValidity::ENABLE);

    // assert
    EXPECT_TRUE(result);
}

/// @brief installStorage, update fails
TEST_F(PersistencyInitialize_UT, installStorageUpdateFails)
{
    // arrange
    Persistency::configLoaded = true;
    auto fsPtr = make_FileStorage(mockedFileStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<const InstanceSpecifier&>())).WillOnce(Return(fsPtr));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = Persistency::installStorage(iSpecLongFs[0], CheckValidity::ENABLE);

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief installStorage, savePersistencyStorageInfo fails
TEST_F(PersistencyInitialize_UT, installStorageSavePersistencyStorageInfoFails)
{
    // arrange
    Persistency::configLoaded = true;
    auto fsPtr = make_FileStorage(mockedFileStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<const InstanceSpecifier&>())).WillRepeatedly(Return(fsPtr));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = Persistency::installStorage(iSpecLongFs[0], CheckValidity::ENABLE);

    // assert
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief installStorage, success (use kvs this time because we used fs for all the other cases)
TEST_F(PersistencyInitialize_UT, installStorageSuccess)
{
    // arrange
    Persistency::configLoaded = true;
    auto kvsPtr = make_KvsStorage(mockedKeyValueStorage);

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<const InstanceSpecifier&>())).WillRepeatedly(Return(kvsPtr));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));

    // act
    auto result = Persistency::installStorage(iSpecLongKvs[0], CheckValidity::ENABLE);

    // assert
    EXPECT_TRUE(result);
}

/// unloadConfig
/// ---------------------------------------------------------------------------

/// @brief unloadConfig success (cannot fail)
TEST_F(PersistencyInitialize_UT, UnloadConfig)
{
    // arrange
    Persistency::configLoaded = true;
    EXPECT_CALL(*mockPersistencyContainerPtr, clear()).WillOnce(Return());

    // act
    Persistency::unloadConfig();

    // assert
    EXPECT_FALSE(Persistency::configLoaded);
}

/// deinitialize
/// ---------------------------------------------------------------------------

/// @brief deinitialize success (cannot fail, not sure why it's got a result return type)
TEST_F(PersistencyInitialize_UT, deinitializeSuccess)
{
    // arrange
    Persistency::initialized = true;

    // arrange
    EXPECT_CALL(*mockPersistencyContainerPtr, clear()).Times(1);

    // act
    auto result = Persistency::deinitialize();

    // assert
    EXPECT_TRUE(result);
    EXPECT_FALSE(Persistency::initialized);
}

/// isInitialized
/// ---------------------------------------------------------------------------

/// @brief isInitialized works
TEST_F(PersistencyInitialize_UT, isInitialized)
{
    // true
    Persistency::initialized = true;
    EXPECT_TRUE(Persistency::isInitialized());
    EXPECT_TRUE(Persistency::initialized);

    // false
    Persistency::initialized = false;
    EXPECT_FALSE(Persistency::isInitialized());
    EXPECT_FALSE(Persistency::initialized);
}

/// ara_core_fcinit
/// ---------------------------------------------------------------------------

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
    ara::core::Vector<ara::core::String> features;
    ara_core_fcinit(&features, nullptr);
}

/// @brief call ara_core_fcinit, but dependency is missing
TEST_F(PersistencyInitialize_UT, ara_core_fcinit_DEP_NEEDED)
{
    ara::core::Vector<ara::core::String> features;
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

    ara::core::Vector<ara::core::String> features { "librb-aralog_logging" };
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
    EXPECT_CALL(*mockConfigConfigPtr, getConfig())
        .WillOnce(Return(Result<config::Config>::FromError(PerErrc::kExtInternal)));

    ara::core::Vector<ara::core::String> features { "librb-aralog_logging" };
    ara::core::Result<ara::core::InitializationStatus> result(ara::core::InitializationStatus::DONE);
    ara_core_fcinit(&features, &result);
    EXPECT_FALSE(result);
}

/// ara_core_fcdeinit
/// ---------------------------------------------------------------------------

/// @brief call ara_core_fcdeinit with nullptr as argument
TEST_F(PersistencyInitialize_UT, ara_core_fcdeinit_nullptr)
{
    ara_core_fcdeinit(nullptr);
}

/// @brief call ara_core_fcdeinit successfully
TEST_F(PersistencyInitialize_UT, ara_core_fcdeinit)
{
    Persistency::initialized = true;
    EXPECT_CALL(*mockPersistencyContainerPtr, clear()).Times(1);

    ara::core::Result<void> result;
    ara_core_fcdeinit(&result);

    EXPECT_TRUE(result);
    Persistency::initialized = false;
}

}  //namespace pers_init_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
