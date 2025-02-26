/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "persistency/IVersionPersistency.h"
#include "persistency/VersionChecker.h"
#include "persistency/VersionNumber.h"
#include "persistency/ipersistency_file_storage.h"
#include "persistency/ipersistency_keyvalue_storage.h"
#include "persistency/ipersistency_storage.h"
#include "persistency/persistency_container.h"
#include "persistency/persistency_file_storage.h"
#include "persistency/persistency_keyvalue_storage.h"
#include "persistency/persistency_storage_info.h"

// Include to avoid having to create overly complicated mocks for small utility functions
#include "tests/mocks/ara/per/mock_ara_per_global.h"
#include "tests/mocks/ara/per/mock_persistency_callback.h"
#include "tests/mocks/config/mock_config_config.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/file_storage/mock_file_state_info.h"
#include "tests/mocks/file_storage/mock_file_storage_impl.h"
#include "tests/mocks/key_value_storage/mock_kvs_impl.h"
#include "tests/mocks/pipeline/mock_pipe.h"
#include "tests/mocks/pipeline/mock_pipe_factory.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/update_and_install/mock_backupFileInfo.h"
#include "tests/mocks/update_and_install/mock_update_strategy_interface.h"
#include "tests/mocks/update_and_install/mock_update_strategy_storage.h"
#include "tests/mocks/utils/mock_crc.h"
#include "tests/mocks/utils/mock_crcfactory.h"
#include "tests/mocks/utils/mock_environment.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "tests/mocks/utils/mock_work_transaction.h"
#include "utils/checked_arithmetic.h"

#include "tests/mocks/mock_fstream.h"
#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// Include here so that the ofstream redefinition is applied correctly
#include "persistency/persistency_storage_info.cpp"

using ::testing::_;
using ::testing::ByMove;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using ara::core::StringView;
using file_storage::FileStorageImpl;
using key_value_storage::KvsImpl;
using update_and_install::UpdateStrategyFileStorage;
using update_and_install::UpdateStrategyKvs;

MockCrc* mockCrcPtr = nullptr;
MockCrcFactory* mockCrcFactoryPtr = nullptr;

static bool s_storageHandleInitialised { false };
static StringView m_dummyUri { "dummyUri" };

namespace utils
{

ara::core::Result<std::shared_ptr<CICrc>>
utils::CCrcFactory::create(std::size_t length, CrcAlgo algorithm)
{
    return mockCrcFactoryPtr->create(length, algorithm);
}
}  // namespace utils

class StubCrc : public utils::CICrc
{
public:
    StubCrc() = default;

    ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first) override
    {
        return mockCrcPtr->calc(data, length, init, first);
    }

    ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) override
    {
        ara::core::Vector<uint8_t> buffer(data.length());
        static_cast<void>(memcpy(buffer.data(), data.c_str(), data.length()));

        return mockCrcPtr->calc(buffer.data(), static_cast<uint32_t>(data.length()), init, first);
    }
};

class SctPersistency : public ::testing::Test
{
public:
    InstanceSpecifier m_dummySpecifier = InstanceSpecifier("dummy/specifier");
    config::FileStorage m_mockFsConfig { utils::mocked };
    config::KeyValueStorage m_mockKvsConfig { utils::mocked };

    utils::pmr::String m_userDataPath = "dummy/path/user_data";
    utils::pmr::String m_backupPath = "dummy/path/backup";
    StringView m_dummyShortName = "dummyName";
    StringView m_uriPath = "dummy/path";
    String m_storageVersion = "1.0.0.0";
    String m_testSeparator = ",";
    String m_specifierString { m_dummySpecifier.ToString() };

protected:
    void
    SetUp()
    {
        mockConfigConfigPtr = std::make_unique<MockConfigConfig>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
        mockEnvironmentPtr = std::make_unique<MockEnvironment>();
        mockBackupInfoPtr = new MockBackupInfo();
        mockCrcPtr = new MockCrc();
        mockCrcFactoryPtr = new MockCrcFactory();
        mockFileStoragePtr = new MockFileStorage();
        mockFileStateInfoPtr = new MockFileStateInfo();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockFStreamPtr = new std::MockFStream();
        mockKvsImplPtr = new MockKvsImpl();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockPersistencyCallbackPtr = new MockPersistencyCallback();
        mockPipeFactoryPtr = new MockPipeFactory();
        mockSizeObserverPtr = new MockSizeObserver();
        mockUpdateFsPtr = new MockUpdateStrategy();
        mockUpdateKvsPtr = new MockUpdateStrategy();
        mockUpdateStoragePtr = new MockUpdateStrategyStorage();
        mockWorkTransactionPtr = new MockWorkTransaction();

        if (!s_storageHandleInitialised)
        {
            // getStorageListHandle() has not been called yet, and therefore the singleton is not initialised.
            // To isolate this from the tests, call it here.
            EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("/opt/centralstorage/"));
            EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillOnce(Return("persistency_demo"));
            EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
                .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
            EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
                .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
            EXPECT_CALL(*mockFStreamPtr, Is_open()).WillOnce(Return(false));

            auto storageHandleRes = persistency::PersistencyStorageInfo::getStorageListHandle();
            ASSERT_TRUE(storageHandleRes.HasValue());

            s_storageHandleInitialised = true;
        }
    }

    void
    TearDown() override
    {
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigPtr.get()));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockEnvironmentPtr.get()));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockBackupInfoPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockCrcPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockCrcFactoryPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockFileStoragePtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockFileStateInfoPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockFStreamPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockKvsImplPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyCallbackPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockPipeFactoryPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockSizeObserverPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockUpdateFsPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockUpdateKvsPtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockUpdateStoragePtr));
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockWorkTransactionPtr));

        mockConfigConfigPtr.reset();
        mockConfigFileStoragePtr.reset();
        mockConfigKeyValueStoragePtr.reset();
        mockEnvironmentPtr.reset();
        delete mockBackupInfoPtr;
        delete mockCrcPtr;
        delete mockCrcFactoryPtr;
        delete mockFileStoragePtr;
        delete mockFileStateInfoPtr;
        delete mockFileSystemHelperPtr;
        delete mockFStreamPtr;
        delete mockKvsImplPtr;
        delete mockPerElementHelperPtr;
        delete mockPersistencyCallbackPtr;
        delete mockPipeFactoryPtr;
        delete mockSizeObserverPtr;
        delete mockUpdateFsPtr;
        delete mockUpdateKvsPtr;
        delete mockUpdateStoragePtr;
        delete mockWorkTransactionPtr;
    }

    static void
    SetUpTestSuite()
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
    }

    static void
    ExpectValidPersistencyFileStorageConstruction() noexcept
    {
        EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris())
            .WillRepeatedly(Return(Span<const StringView>(&m_dummyUri, 1)));
        EXPECT_CALL(*mockFileStateInfoPtr, isValid()).WillOnce(Return(true));
        EXPECT_CALL(*mockFileStoragePtr, valid()).WillOnce(Return(Result<void>::FromValue()));
    }

    static void
    ExpectInvalidPersistencyFileStorageConstruction() noexcept
    {
        EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris())
            .WillRepeatedly(Return(Span<const StringView>(&m_dummyUri, 1)));
        EXPECT_CALL(*mockFileStateInfoPtr, isValid()).WillOnce(Return(false));
    }

    static void
    ExpectValidPersistencyKvsStorageConstruction() noexcept
    {
        EXPECT_CALL(*mockPipeFactoryPtr, createKvsPipe(_, _)).WillOnce(Return(ByMove(std::make_unique<MockCIPipe>())));
        EXPECT_CALL(*mockKvsImplPtr, valid()).WillOnce(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockKvsImplPtr, connectPipe(_)).WillOnce(Return(Result<void>::FromValue()));
    }

    static void
    ExpectInvalidPersistencyKvsStorageConstruction() noexcept
    {
        EXPECT_CALL(*mockPipeFactoryPtr, createKvsPipe(_, _)).WillOnce(Return(ByMove(std::make_unique<MockCIPipe>())));
        EXPECT_CALL(*mockKvsImplPtr, valid()).WillOnce(Return(Result<void>::FromError(ara::per::PerErrc::kExtInternal)));
    }

    void
    createValidFileStorage(std::shared_ptr<persistency::IPersistencyFileStorage>& perFs)
    {
        // Expectations
        ExpectValidPersistencyFileStorageConstruction();

        // Create a valid FileStorage
        perFs = persistency::make_FileStorage(config::FileStorage(utils::mocked));
    }

    void
    createValidKvsStorage(std::shared_ptr<persistency::IPersistencyKvsStorage>& perKvs)
    {
        // Expectations
        ExpectValidPersistencyKvsStorageConstruction();

        // Create a valid KeyValueStorage
        perKvs = persistency::make_KvsStorage(config::KeyValueStorage(utils::mocked));
    }
};

// Scenario 1: Verify the 3 level class hierarchy for persistency storages
TEST_F(SctPersistency, S1_Verify3LevelClassHierarchyForPersistencyStorages)
{
    // Verify that the base class of persistency::IPersistencyFileStorage and persistency::IPersistencyKvsStorage is abstract
    ASSERT_TRUE(std::is_abstract<persistency::IPersistencyStorage>());
    ASSERT_TRUE((std::is_base_of<persistency::IPersistencyStorage, persistency::IPersistencyFileStorage>::value));
    ASSERT_TRUE((std::is_base_of<persistency::IPersistencyStorage, persistency::IPersistencyKvsStorage>::value));

    // Verify that the base class of persistency::PersistencyFileStorage is abstract
    ASSERT_TRUE(std::is_abstract<persistency::IPersistencyFileStorage>());
    ASSERT_TRUE((std::is_base_of<persistency::IPersistencyFileStorage, persistency::PersistencyFileStorage>::value));

    // Verify that the base class of persistency::PersistencyKvsStorage is abstract
    ASSERT_TRUE(std::is_abstract<persistency::IPersistencyKvsStorage>());
    ASSERT_TRUE((std::is_base_of<persistency::IPersistencyKvsStorage, persistency::PersistencyKvsStorage>::value));
}

// Scenario 2: Call persistency::make_FileStorage() factory method with a valid configuration to construct a FileStorage
TEST_F(SctPersistency, S2_CreateFileStorage)
{
    // Create a valid FileStorage
    std::shared_ptr<persistency::IPersistencyFileStorage> perFs;
    createValidFileStorage(perFs);

    // Check
    ASSERT_NE(nullptr, perFs);
}

// Scenario 3: Call persistency::make_KvsStorage() factory method with a valid configuration to construct a KeyValueStorage
TEST_F(SctPersistency, S3_CreateKvsStorage)
{
    // Create a valid KeyValueStorage
    std::shared_ptr<persistency::IPersistencyKvsStorage> perKvs;
    createValidKvsStorage(perKvs);

    // Check
    ASSERT_NE(nullptr, perKvs);
}

// Scenario 4: Test the 3 lookup methods for FileStorages using name, specifier, and configuration
TEST_F(SctPersistency, S4_FileStorageLookups)
{
    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillRepeatedly(Return(m_dummyShortName));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(m_dummySpecifier)).WillRepeatedly(Return(m_mockFsConfig));

    // Pre-check
    ASSERT_TRUE(persistency::PersistencyContainer::getFsMap().empty());
    ASSERT_EQ(ara::core::nullopt, persistency::PersistencyContainer::getFs(m_mockFsConfig));
    ASSERT_EQ(ara::core::nullopt, persistency::PersistencyContainer::getFs(m_dummyShortName));
    ASSERT_EQ(ara::core::nullopt, persistency::PersistencyContainer::getFs(m_dummySpecifier));

    // Create and set FileStorage
    std::shared_ptr<persistency::IPersistencyFileStorage> perFs;
    createValidFileStorage(perFs);
    ASSERT_TRUE(persistency::PersistencyContainer::setFs(m_mockFsConfig, perFs).HasValue());

    // Check
    ASSERT_EQ((persistency::PersistencyContainer::FsMapT
        {
                  { m_dummyShortName, perFs }
        }),
        persistency::PersistencyContainer::getFsMap());
    ASSERT_EQ(perFs, persistency::PersistencyContainer::getFs(m_mockFsConfig));
    ASSERT_EQ(perFs, persistency::PersistencyContainer::getFs(m_dummyShortName));
    ASSERT_EQ(perFs, persistency::PersistencyContainer::getFs(m_dummySpecifier));

    // Cleanup
    persistency::PersistencyContainer::clear();
}

// Scenario 5: Test the 3 lookup methods for KeyValueStorages using name, specifier, and configuration
TEST_F(SctPersistency, S5_KvsStorageLookups)
{
    // Expectations
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillRepeatedly(Return(m_dummyShortName));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(m_dummySpecifier)).WillRepeatedly(Return(m_mockKvsConfig));

    // Pre-check
    ASSERT_TRUE(persistency::PersistencyContainer::getKvsMap().empty());
    ASSERT_EQ(ara::core::nullopt, persistency::PersistencyContainer::getKvs(m_mockKvsConfig));
    ASSERT_EQ(ara::core::nullopt, persistency::PersistencyContainer::getKvs(m_dummyShortName));
    ASSERT_EQ(ara::core::nullopt, persistency::PersistencyContainer::getKvs(m_dummySpecifier));

    // Create and set KeyValueStorage
    std::shared_ptr<persistency::IPersistencyKvsStorage> perKvs;
    createValidKvsStorage(perKvs);
    ASSERT_TRUE(persistency::PersistencyContainer::setKvs(m_mockKvsConfig, perKvs).HasValue());

    // Check
    ASSERT_EQ((persistency::PersistencyContainer::KvsMapT
        {
                  { m_dummyShortName, perKvs }
        }),
        persistency::PersistencyContainer::getKvsMap());
    ASSERT_EQ(perKvs, persistency::PersistencyContainer::getKvs(m_mockKvsConfig));
    ASSERT_EQ(perKvs, persistency::PersistencyContainer::getKvs(m_dummyShortName));
    ASSERT_EQ(perKvs, persistency::PersistencyContainer::getKvs(m_dummySpecifier));

    // Cleanup
    persistency::PersistencyContainer::clear();
}

// Scenario 6: Verify if persistency::PersistencyContainer is a singleton
TEST_F(SctPersistency, S6_PersistencyContainerSingleton)
{
    ASSERT_TRUE(std::is_empty<persistency::PersistencyContainer>::value);
}

// Scenario 7: Test the behavior of the PersistencyFileStorage::valid() function returning true
TEST_F(SctPersistency, S7_IsValidPersistencyFileStorageTrue)
{
    // Expectations
    ExpectValidPersistencyFileStorageConstruction();

    // Check the successfulness of the FileStorage construction
    persistency::PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    ASSERT_TRUE(perFs.valid());
}

// Scenario 8: Test the behavior of the PersistencyFileStorage::valid() function returning false
TEST_F(SctPersistency, S8_IsValidPersistencyFileStorageFalse)
{
    // Expectations
    ExpectInvalidPersistencyFileStorageConstruction();

    // Check the successfulness of the FileStorage construction
    persistency::PersistencyFileStorage perFs { config::FileStorage(utils::mocked) };
    ASSERT_FALSE(perFs.valid());
}

// Scenario 9: Test the behavior of the PersistencyKeyValueStorage::valid() function returning true
TEST_F(SctPersistency, S9_IsValidPersistencyKeyValueStorageTrue)
{
    // Expectations
    ExpectValidPersistencyKvsStorageConstruction();

    // Check the successfulness of the KeyValueStorage construction
    persistency::PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    ASSERT_TRUE(perKvs.valid());
}

// Scenario 10: Test the behavior of the PersistencyKeyValueStorage::valid() function returning false
TEST_F(SctPersistency, S10_IsValidPersistencyKeyValueStorageFalse)
{
    // Expectations
    ExpectInvalidPersistencyKvsStorageConstruction();

    // Check the successfulness of the KeyValueStorage construction
    persistency::PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) };
    ASSERT_FALSE(perKvs.valid());
}

// Scenario 11: Test locking on FileStorages, ensuring that no concurrent lock requiring operations are running on the
//              same FileStorage
TEST_F(SctPersistency, S11_LockingFileStorage)
{
    // Create a valid FileStorage
    std::shared_ptr<persistency::IPersistencyFileStorage> perFs;
    createValidFileStorage(perFs);

    // Acquire normal lock
    ASSERT_TRUE(perFs->acquireLock(persistency::PersistencyFileStorage::ELockRequestType::normal));

    // Check if no lock requiring operations can be performed on a locked FileStorage
    auto result = perFs->recover();
    ASSERT_FALSE(result);
    EXPECT_EQ(ara::per::PerErrc::kResourceBusy, result.Error());

    // Release lock
    perFs->releaseLock();

    // Check if lock requiring operations can be performed on an unlocked FileStorage
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillRepeatedly(Return(Span<const StringView>(&m_uriPath, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(m_userDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileStateInfoPtr, getAllInstalledFileNames()).WillOnce(Return(utils::pmr::Vector<utils::pmr::String> { "test" }));
    EXPECT_CALL(*mockFileStoragePtr, RecoverFileImpl(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    ASSERT_TRUE(perFs->recover());
}

// Scenario 12: Test locking on KeyValueStorages, ensuring that no concurrent lock requiring operations are running on
//              the same KeyValueStorage
TEST_F(SctPersistency, S12_LockingKeyValueStorage)
{
    // Create a valid KeyValueStorage
    std::shared_ptr<persistency::IPersistencyKvsStorage> perKvs;
    createValidKvsStorage(perKvs);

    // Acquire normal lock
    ASSERT_TRUE(perKvs->acquireLock(persistency::PersistencyKvsStorage::ELockRequestType::normal));

    // Check if no lock requiring operations can be performed on a locked KeyValueStorage
    auto result = perKvs->recover();
    ASSERT_FALSE(result);
    EXPECT_EQ(ara::per::PerErrc::kResourceBusy, result.Error());

    // Release lock
    perKvs->releaseLock();

    // Check if lock requiring operations can be performed on an unlocked KeyValueStorage
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris())
        .WillRepeatedly(Return(Span<const StringView>(&m_uriPath, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(m_userDataPath));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockKvsImplPtr, RecoverKeyValueStorage).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal).WillOnce(Return(Result<void>::FromValue()));
    ASSERT_TRUE(perKvs->recover());
}

// Scenario 13: Update called with manifest and stored versions being equal, removeBackup() called
TEST_F(SctPersistency, S13_UpdateCallsRemoveBackup)
{
    // Create a valid KeyValueStorage
    std::shared_ptr<persistency::IPersistencyKvsStorage> perKvs;
    createValidKvsStorage(perKvs);

    // Expectations for PersistencyStorageInfo::setStorageInfo()
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris())
        .WillRepeatedly(Return(Span<const StringView>(&m_uriPath, 1)));

    // Add storage list info with the version number 1.0.0-0
    auto storageListHandleRes = persistency::PersistencyStorageInfo::getStorageListHandle();
    ASSERT_TRUE(storageListHandleRes.HasValue());
    storageListHandleRes.Value()->setStorageInfo(m_mockKvsConfig, "1.0.0-0", "1.0.0-0");

    // Set manifest version to 1.0.0-0 so that the version is equal to the stored version and therefore removeBackup() is called
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, version()).WillRepeatedly(Return(StringView("1.0.0-0")));

    // Mocks for update()
    {
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
            .WillRepeatedly(Return(ara::core::nullopt));
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
            .WillRepeatedly(Return(ara::core::nullopt));

        // Mock for comparePersistencyVersion() and updatePersistencyStorageInfo()
        EXPECT_CALL(*mockEnvironmentPtr, executableVersion()).WillRepeatedly(Return("1.0.0-0"));

        EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(m_userDataPath));
        EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
        EXPECT_CALL(*mockKvsImplPtr, ioctl(_, _)).WillOnce(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillRepeatedly(Return(true));

        // Verify that update_and_install::UpdateStrategyStorage::removeBackup() is called
        EXPECT_CALL(*mockUpdateStoragePtr, removeBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    }

    // Call persistency::IPersistencyStorage::update()
    ASSERT_TRUE(perKvs->update(CheckValidity::ENABLE));
}

// Scenario 14: Update called with manifest version higher than the stored version, createBackup() called
TEST_F(SctPersistency, S14_UpdateCallsCreateBackup)
{
    // Create a valid KeyValueStorage
    std::shared_ptr<persistency::IPersistencyKvsStorage> perKvs;
    createValidKvsStorage(perKvs);

    // Expectations for PersistencyStorageInfo::setStorageInfo()
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris())
        .WillRepeatedly(Return(Span<const StringView>(&m_uriPath, 1)));

    // Add storage list info with the version number 1.0.0-0
    auto storageListHandleRes = persistency::PersistencyStorageInfo::getStorageListHandle();
    ASSERT_TRUE(storageListHandleRes.HasValue());
    storageListHandleRes.Value()->setStorageInfo(m_mockKvsConfig, "1.0.0-0", "1.0.0-0");

    // Set manifest version to 1.0.1-0 so that the version is higher than the stored version and therefore createBackup() is called
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, version()).WillRepeatedly(Return(StringView("1.0.1-0")));

    // Mocks for update()
    {
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
            .WillRepeatedly(Return(ara::core::nullopt));
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
            .WillRepeatedly(Return(ara::core::nullopt));

        // Mock for comparePersistencyVersion() and updatePersistencyStorageInfo()
        EXPECT_CALL(*mockEnvironmentPtr, executableVersion()).WillRepeatedly(Return("1.0.0-0"));

        EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(m_userDataPath));
        EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
        EXPECT_CALL(*mockKvsImplPtr, ioctl(_, _)).WillOnce(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillRepeatedly(Return(true));

        // Verify that update_and_install::UpdateStrategyStorage::createBackup() is called
        EXPECT_CALL(*mockUpdateStoragePtr, createBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));

        EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockPersistencyCallbackPtr, CallApplicationDataUpdateCallback(_, _)).WillOnce(Return());
    }

    // Call persistency::IPersistencyStorage::update()
    ASSERT_TRUE(perKvs->update(CheckValidity::ENABLE));
}

// Scenario 15: Update called with manifest version lower than the stored version, restoreBackup() called
TEST_F(SctPersistency, S15_UpdateCallsRestoreBackup)
{
    // Create a valid KeyValueStorage
    std::shared_ptr<persistency::IPersistencyKvsStorage> perKvs;
    createValidKvsStorage(perKvs);

    // Expectations for PersistencyStorageInfo::setStorageInfo()
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris())
        .WillRepeatedly(Return(Span<const StringView>(&m_uriPath, 1)));

    // Add storage list info with the version number 1.0.1-0
    auto storageListHandleRes = persistency::PersistencyStorageInfo::getStorageListHandle();
    ASSERT_TRUE(storageListHandleRes.HasValue());
    storageListHandleRes.Value()->setStorageInfo(m_mockKvsConfig, "1.0.1-0", "1.0.1-0");

    // Set manifest version to 1.0.0-0 so that the version is lower than the stored version and therefore restoreBackup() is called
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, version()).WillRepeatedly(Return(StringView("1.0.0-0")));

    // Mocks for update()
    {
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
            .WillRepeatedly(Return(ara::core::nullopt));
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
            .WillRepeatedly(Return(ara::core::nullopt));

        // Mock for comparePersistencyVersion() and updatePersistencyStorageInfo()
        EXPECT_CALL(*mockEnvironmentPtr, executableVersion()).WillRepeatedly(Return("1.0.1-0"));

        EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(m_userDataPath));
        EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
        EXPECT_CALL(*mockKvsImplPtr, ioctl(_, _)).WillRepeatedly(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockKvsImplPtr, init(_)).WillRepeatedly(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockKvsImplPtr, RemoveAllKeysLocal()).WillOnce(Return(Result<void>::FromValue()));

        // Mock compareBackupVersion()
        EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
            .WillOnce(Return(std::make_shared<update_and_install::BackupInfo>()));
        EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));
        EXPECT_CALL(*mockBackupInfoPtr, getStorageVersion(_))
            .WillOnce(Return(ara::core::Result<utils::pmr::String>::FromValue("1.0.0.0")));

        // Verify that update_and_install::UpdateStrategyStorage::restoreBackup() is called
        EXPECT_CALL(*mockUpdateStoragePtr, restoreBackup(_, _)).WillOnce(Return(Result<void>::FromValue()));
    }

    // Call persistency::IPersistencyStorage::update()
    ASSERT_TRUE(perKvs->update(CheckValidity::ENABLE));
}

// Scenario 16: Update called with no stored version, storage installed
TEST_F(SctPersistency, S16_UpdateInstallStorage)
{
    // Create a valid KeyValueStorage
    std::shared_ptr<persistency::IPersistencyKvsStorage> perKvs;
    createValidKvsStorage(perKvs);

    // Expectations for PersistencyStorageInfo::setStorageInfo()
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(m_dummySpecifier));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris())
        .WillRepeatedly(Return(Span<const StringView>(&m_uriPath, 1)));

    // Ensure that persistency::PersistencyStorageInfo does not have this storage's data installed
    auto storageListHandleRes = persistency::PersistencyStorageInfo::getStorageListHandle();
    ASSERT_TRUE(storageListHandleRes.HasValue());
    storageListHandleRes.Value()->remove(m_dummySpecifier);

    // Set a manifest version for installing
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, version()).WillRepeatedly(Return("1.0.0.0"));

    // Mocks for update()
    {
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
            .WillRepeatedly(Return(ara::core::nullopt));
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
            .WillRepeatedly(Return(ara::core::nullopt));

        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

        // Check that the storage is installed with utils::PerElementHelper::setup
        EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));

        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
        EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
        EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));

        // Mock for comparePersistencyVersion() and updatePersistencyStorageInfo()
        EXPECT_CALL(*mockEnvironmentPtr, executableVersion()).WillRepeatedly(Return("1.0.0-0"));

        EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(m_userDataPath));
        EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
        EXPECT_CALL(*mockKvsImplPtr, ioctl(_, _)).WillOnce(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockKvsImplPtr, init(_)).WillOnce(Return(Result<void>::FromValue()));
        EXPECT_CALL(*mockUpdateKvsPtr, makeUpdateStrategy_KVS()).WillRepeatedly(Return(true));

        EXPECT_CALL(*mockUpdateKvsPtr, updatePersistentData()).WillOnce(Return(Result<void>::FromValue()));
    }

    // Call persistency::IPersistencyStorage::update()
    ASSERT_TRUE(perKvs->update(CheckValidity::ENABLE));
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
