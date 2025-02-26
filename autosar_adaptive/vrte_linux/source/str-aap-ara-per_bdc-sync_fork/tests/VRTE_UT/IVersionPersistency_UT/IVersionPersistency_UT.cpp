/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/mock_backupFileInfo.h"
#include "tests/mocks/mock_config_file_storage.h"
#include "tests/mocks/mock_config_key_value_storage.h"
#include "tests/mocks/mock_executionclient.h"
#include "tests/mocks/mock_file_system_helper.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_persistency_container.h"
#include "tests/mocks/mock_persistency_file_storage.h"
#include "tests/mocks/mock_persistency_keyvalue_storage.h"
#include "tests/mocks/mock_persistency_storage_info.h"
#include "tests/mocks/mock_version_checker.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

int mockGetEnvSize = -1;

extern "C" const char*
mockGetenv(const char*)
{
    switch (mockGetEnvSize)
    {
        case 0:
            return "";
        case 1:
            return "a";
        default:
            return nullptr;
    }
}

#define getenv mockGetenv
#include "update_and_install/IVersionPersistency.cpp"
#undef getenv

using ::testing::_;
using ::testing::An;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using ara::core::String;

using namespace ara::per;

class IVersionPersistencyUT : public ::testing::Test
{
protected:
    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed
    /// mocks.
    ///
    static void
    SetUpTestCase()
    {
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockPersistencyStorageInfoPtr = new MockPersistencyStorageInfo();
        mockVersionCheckerPtr = std::make_shared<MockVersionChecker>();
        utils::make_ExecutionClientExt();
        mockBackupInfoPtr = new MockBackupInfo();
        mockPersistencyContainerPtr = new MockPersistencyContainer();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
    }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestCase()
    {
        mockConfigFileStoragePtr.reset();
        delete mockPersistencyContainerPtr;
        delete mockFileSystemHelperPtr;
        delete mockPersistencyStorageInfoPtr;
        mockVersionCheckerPtr.reset();
        MockExecutionClientExtPtr.reset();
        delete mockBackupInfoPtr;
    }

    ///
    /// @brief Test function setup.
    ///
    /// This method is called before each test function.
    ///
    virtual void
    SetUp() override
    {
        mockGetEnvSize = -1;
    }

    ///
    /// @brief Test function finish method.
    ///
    /// This method is called after each test function.
    ///  It checks if all Mock expectations are triggered.
    ///
    virtual void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyStorageInfoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockVersionCheckerPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(MockExecutionClientExtPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyContainerPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
    }
};

/// @brief call comparePersistencyVersion with a valid result of "update", first compare fits (SoftwareClusterVersion)
TEST_F(IVersionPersistencyUT, comparePersistencyVersionValidResultUpdate1)
{
    // Objects
    StringView swclVersion { "1.0.0.0" };
    auto* storageInfo = new PersistencyStorageInfo("");
    std::shared_ptr<PersistencyStorageInfo> storageInfoPtr(storageInfo);
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(storageInfoPtr);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockVersionCheckerPtr, mock_compareVersions(_, _))
        .WillOnce(Return(IVersionChecker::EComparisonResult::newer))
        .WillOnce(Return(IVersionChecker::EComparisonResult::newer));

    // Check
    auto result = update_and_install::comparePersistencyVersion(config::FileStorage(utils::mocked));
    ASSERT_TRUE(result);
    EXPECT_EQ(update_and_install::EUpdateStrategy::update, result.Value());
}

/// @brief call comparePersistencyVersion with a valid result of "update", second compare fits (ExecutableVersion)
TEST_F(IVersionPersistencyUT, comparePersistencyVersionValidResultUpdate2)
{
    // Objects
    mockGetEnvSize = 0;
    StringView swclVersion { "1.0.0.0" };
    PersistencyStorageInfo* storageInfo = new PersistencyStorageInfo("");
    std::shared_ptr<PersistencyStorageInfo> storageInfoPtr(storageInfo);
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(storageInfoPtr);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockVersionCheckerPtr, mock_compareVersions(_, _))
        .WillOnce(Return(IVersionChecker::EComparisonResult::older))
        .WillOnce(Return(IVersionChecker::EComparisonResult::newer));

    // Check
    auto result = update_and_install::comparePersistencyVersion(config::FileStorage(utils::mocked));
    ASSERT_TRUE(result);
    EXPECT_EQ(update_and_install::EUpdateStrategy::update, result.Value());
}

/// @brief comparePersistencyVersion returns invalid
TEST_F(IVersionPersistencyUT, comparePersistencyVersionInvalidTest)
{
    // Objects
    mockGetEnvSize = 0;
    StringView swclVersion { "-1111" };
    auto* storageInfo = new PersistencyStorageInfo("");
    std::shared_ptr<PersistencyStorageInfo> storageInfoPtr(storageInfo);
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(storageInfoPtr);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockVersionCheckerPtr, mock_compareVersions(_, _))
        .WillOnce(Return(IVersionChecker::EComparisonResult::invalid))
        .WillOnce(Return(IVersionChecker::EComparisonResult::equal));

    // Check
    auto result = update_and_install::comparePersistencyVersion(config::FileStorage(utils::mocked));
    ASSERT_TRUE(result);
    EXPECT_EQ(update_and_install::EUpdateStrategy::invalid, result.Value());
}

/// @brief call comparePersistencyVersion with a valid result of "remove"
TEST_F(IVersionPersistencyUT, comparePersistencyVersionValidResult_remove)
{
    // Objects
    mockGetEnvSize = 1;
    StringView swclVersion { "1.0.0.0" };
    auto* storageInfo = new PersistencyStorageInfo("");
    std::shared_ptr<PersistencyStorageInfo> storageInfoPtr(storageInfo);
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(storageInfoPtr);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockVersionCheckerPtr, mock_compareVersions(_, _))
        .WillOnce(Return(IVersionChecker::EComparisonResult::equal))
        .WillOnce(Return(IVersionChecker::EComparisonResult::equal));

    // Check
    auto result = update_and_install::comparePersistencyVersion(config::FileStorage(utils::mocked));
    ASSERT_TRUE(result);
    EXPECT_EQ(update_and_install::EUpdateStrategy::remove_backup, result.Value());
}

/// @brief call comparePersistencyVersion with a valid result of "restore"
TEST_F(IVersionPersistencyUT, comparePersistencyVersionValidResult_restore)
{
    // Objects
    mockGetEnvSize = 1;
    StringView swclVersion { "1.0.0.0" };
    auto* storageInfo = new PersistencyStorageInfo("");
    std::shared_ptr<PersistencyStorageInfo> storageInfoPtr(storageInfo);
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(storageInfoPtr);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("1.0.1.0")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockVersionCheckerPtr, mock_compareVersions(_, _))
        .WillOnce(Return(IVersionChecker::EComparisonResult::older))
        .WillOnce(Return(IVersionChecker::EComparisonResult::older));

    auto result = update_and_install::comparePersistencyVersion(config::FileStorage(utils::mocked));
    ASSERT_TRUE(result);
    EXPECT_EQ(update_and_install::EUpdateStrategy::restore, result.Value());
}

/// @brief call comparePersistencyVersion with a a error for unkown compare result
TEST_F(IVersionPersistencyUT, comparePersistencyVersionValidResult_unkown_result_fail_test)
{
    mockGetEnvSize = 1;
    StringView swclVersion { "1.0.0.0" };
    auto* storageInfo = new PersistencyStorageInfo("");
    std::shared_ptr<PersistencyStorageInfo> storageInfoPtr(storageInfo);
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(storageInfoPtr);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("1.0.1.0")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockVersionCheckerPtr, mock_compareVersions(_, _))
        .WillOnce(Return(static_cast<IVersionChecker::EComparisonResult>(6)))
        .WillOnce(Return(static_cast<IVersionChecker::EComparisonResult>(6)));

    // Check
    auto result = update_and_install::comparePersistencyVersion(config::FileStorage(utils::mocked));
    ASSERT_FALSE(result);
}

/// @brief call comparePersistencyVersion, "getSwClusterVersion" fails
TEST_F(IVersionPersistencyUT, comparePersistencyVersiongetSwClusterVersionFails)
{
    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr, ExpectationFieldsConfigFileStorage { .version = StringView("") });
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));

    // Check
    auto result = update_and_install::comparePersistencyVersion(config::FileStorage(utils::mocked));
    ASSERT_FALSE(result);
}

/// @brief call comparePersistencyVersion, "hasStorageInfo" fails, result to "install"
TEST_F(IVersionPersistencyUT, comparePersistencyVersionHasStorageInfoFails)
{
    // Objects
    StringView swclVersion { "1.0.0.0" };
    auto* storageInfo = new PersistencyStorageInfo("");
    std::shared_ptr<PersistencyStorageInfo> storageInfoPtr(storageInfo);
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(storageInfoPtr);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));

    // Check
    auto result = update_and_install::comparePersistencyVersion(config::FileStorage(utils::mocked));
    ASSERT_TRUE(result);
    EXPECT_EQ(update_and_install::EUpdateStrategy::install, result.Value());
}

/// @brief call comparePersistencyVersion, "getStorageListHandle" returns invalid pointer
TEST_F(IVersionPersistencyUT, comparePersistencyVersiongetStorageListHandleFails)
{
    // Objects
    StringView swclVersion { "1.0.0.0" };
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromError(PerErrc::kExtInternal);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));

    // Check
    auto result = update_and_install::comparePersistencyVersion(config::FileStorage(utils::mocked));
    ASSERT_FALSE(result);
}

/// @brief call comparePersistencyVersion, "make_sharedVersionChecker" returns nullptr
TEST_F(IVersionPersistencyUT, comparePersistencyVersiongetStorageMake_sharedVersionChecker)
{
    // Objects
    StringView swclVersion { "1.0.0.0" };
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, hasStorageInfo(_))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getSwcVersion(_)).WillOnce(Return(ara::core::Result<String>::FromValue("")));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getExecVersion(_))
        .WillOnce(Return(ara::core::Result<String>::FromValue("")));
    mockVersionCheckerPtr.reset();  // clear result of "make_sharedVersionChecker"

    // Check
    auto result = update_and_install::comparePersistencyVersion(config::FileStorage(utils::mocked));
    ASSERT_FALSE(result);
    mockVersionCheckerPtr = std::make_shared<MockVersionChecker>();
}

/// @brief call updatePersistencyStorageInfo success
TEST_F(IVersionPersistencyUT, updatePersistencyStorageInfoSuccess)
{
    // Objects
    StringView swclVersion { "1.0.0.0" };
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, setStorageInfo(_, _, _)).WillOnce(Return());

    // Check
    auto result = update_and_install::updatePersistencyStorageInfo(config::FileStorage(utils::mocked));
    ASSERT_TRUE(result);
}

/// @brief call updatePersistencyStorageInfo, "getSwClusterVersion" fails
TEST_F(IVersionPersistencyUT, comparePersistencyVersionGetSwClusterVersionFails)
{
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockConfigFileStoragePtr, version()).WillOnce(Return(StringView("")));
    auto result = update_and_install::updatePersistencyStorageInfo(config::FileStorage(utils::mocked));
    ASSERT_FALSE(result);
}

/// @brief call updatePersistencyStorageInfo, "getStorageListHandle" fails
TEST_F(IVersionPersistencyUT, updatePersistencyStorageInfogetStorageListHandleFails)
{
    // Objects
    mockGetEnvSize = 1;
    StringView swclVersion { "1.0.0.0" };
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromError(PerErrc::kExtInternal);

    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = swclVersion });
    EXPECT_CALL(*MockExecutionClientExtPtr, GetExecutableVersion()).WillOnce(Return("test"));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));

    // Check
    auto result = update_and_install::updatePersistencyStorageInfo(config::FileStorage(utils::mocked));
    ASSERT_FALSE(result);
}

/// @brief call savePersistencyStorageInfo success
TEST_F(IVersionPersistencyUT, savePersistencyStorageInfoSuccess)
{
    ara::core::Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult =
        ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, syncListToStorage()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    auto result = update_and_install::savePersistencyStorageInfo();
    ASSERT_TRUE(result);
}

/// @brief call savePersistencyStorageInfo syncListToStorage fails
TEST_F(IVersionPersistencyUT, savePersistencyStorageInfosyncListToStorageFails)
{
    ara::core::Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult =
        ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, syncListToStorage())
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    auto result = update_and_install::savePersistencyStorageInfo();
    ASSERT_FALSE(result);
}

/// @brief call savePersistencyStorageInfo, "getStorageListHandle" fails
TEST_F(IVersionPersistencyUT, savePersistencyStorageInfoStorageListHandleFails)
{
    ara::core::Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult =
        ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromError(PerErrc::kExtInternal);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    auto result = update_and_install::savePersistencyStorageInfo();
    ASSERT_FALSE(result);
}

/// @brief call cleanUpPersistencyStorageInfo, "getStorageListHandle" fails
TEST_F(IVersionPersistencyUT, cleanUpPersistencyStorageInfoStorageListHandleFails)
{
    ara::core::Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult =
        ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromError(PerErrc::kExtInternal);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    auto result = update_and_install::cleanUpPersistencyStorageInfo();
    ASSERT_FALSE(result);
}

/// @brief call cleanUpPersistencyStorageInfo, "getAllListKeys" fails
TEST_F(IVersionPersistencyUT, cleanUpPersistencyStorageInfoGetAllListKeysFails)
{
    ara::core::Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult =
        ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    auto keyListResult = ara::core::Result<ara::core::Vector<ara::core::String>>::FromError(PerErrc::kExtInternal);
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getAllListKeys()).WillOnce(Return(keyListResult));
    auto result = update_and_install::cleanUpPersistencyStorageInfo();
    ASSERT_FALSE(result);
}

/// @brief call cleanUpPersistencyStorageInfo, "getAllListKeys" returns empty list
TEST_F(IVersionPersistencyUT, cleanUpPersistencyStorageInfoGetAllListKeysEmpty)
{
    ara::core::Result<std::shared_ptr<PersistencyStorageInfo>> storageInfoResult =
        ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    ara::core::Vector<ara::core::String> emptyList;
    auto keyListResult = ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(emptyList);
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getAllListKeys()).WillOnce(Return(keyListResult));
    auto result = update_and_install::cleanUpPersistencyStorageInfo();
    ASSERT_TRUE(result);
}

/// @brief call cleanUpPersistencyStorageInfo, "getAllListKeys" returns known element, success
TEST_F(IVersionPersistencyUT, cleanUpPersistencyStorageInfoKnownElemtSuccess)
{
    // Objects
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);
    auto perFs = std::make_shared<PersistencyFileStorage>(config::FileStorage(utils::mocked));

    // Expectations
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getAllListKeys()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<const InstanceSpecifier&>()))
        .WillOnce(Return(std::shared_ptr<IPersistencyFileStorage>(perFs)));

    // Check
    auto result = update_and_install::cleanUpPersistencyStorageInfo();
    ASSERT_TRUE(result);
}

/// @brief call cleanUpPersistencyStorageInfo, "getAllListKeys" returns 2 known element, success
TEST_F(IVersionPersistencyUT, cleanUpPersistencyStorageInfo2KnownElemtSuccess)
{
    // Objects
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);
    auto perFs = std::make_shared<PersistencyFileStorage>(config::FileStorage(utils::mocked));
    auto perKvs = std::make_shared<PersistencyKvsStorage>(config::KeyValueStorage(utils::mocked));

    // Expectations
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getAllListKeys()).WillOnce(Return(Vector<String> { "test1", "test2" }));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(InstanceSpecifier("test1")))
        .WillRepeatedly(Return(std::shared_ptr<IPersistencyFileStorage>(perFs)));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(InstanceSpecifier("test2"))).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(InstanceSpecifier("test1"))).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(InstanceSpecifier("test2")))
        .WillRepeatedly(Return(std::shared_ptr<IPersistencyKvsStorage>(perKvs)));

    // Check
    auto result = update_and_install::cleanUpPersistencyStorageInfo();
    ASSERT_TRUE(result);
}

/// @brief call cleanUpPersistencyStorageInfo, "getAllListKeys" returns unknown element, "getUri" fails
TEST_F(IVersionPersistencyUT, cleanUpPersistencyStorageInfoGetUriFails)
{
    // Objects
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    // Expectations
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getAllListKeys()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(InstanceSpecifier("test"))).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(InstanceSpecifier("test"))).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_))
        .WillOnce(Return(Result<String>::FromError(PerErrc::kExtInternal)));

    auto result = update_and_install::cleanUpPersistencyStorageInfo();
    ASSERT_FALSE(result);
}

/// @brief call cleanUpPersistencyStorageInfo, "getAllListKeys" returns unknown element, "removeRecursive" fails
TEST_F(IVersionPersistencyUT, cleanUpPersistencyStorageInfoRemoveRecursiveFails)
{
    // Objects
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    // Expectations
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getAllListKeys()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(InstanceSpecifier("test"))).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(InstanceSpecifier("test"))).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("")));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(false));

    // Check
    auto result = update_and_install::cleanUpPersistencyStorageInfo();
    ASSERT_FALSE(result);
}

/// @brief call cleanUpPersistencyStorageInfo, "getAllListKeys" returns unknown element, "remove" fails
TEST_F(IVersionPersistencyUT, cleanUpPersistencyStorageInfoRemoveFails)
{
    // Objects
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    // Expectations
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getAllListKeys()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(InstanceSpecifier("test"))).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(InstanceSpecifier("test"))).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("")));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = update_and_install::cleanUpPersistencyStorageInfo();
    ASSERT_FALSE(result);
}

/// @brief call cleanUpPersistencyStorageInfo, "getAllListKeys" returns unknown element, success
TEST_F(IVersionPersistencyUT, cleanUpPersistencyStorageInfoSuccess)
{
    // Objects
    auto storageInfoResult = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>::FromValue(nullptr);

    // Expectations
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getStorageListHandle()).WillOnce(Return(storageInfoResult));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getAllListKeys()).WillOnce(Return(Vector<String> { "test" }));
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(InstanceSpecifier("test"))).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(InstanceSpecifier("test"))).WillRepeatedly(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, getUri(_))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("")));
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockPersistencyStorageInfoPtr, remove(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = update_and_install::cleanUpPersistencyStorageInfo();
    ASSERT_TRUE(result);
}

/// @brief call compareBackupVersion, "getCurrentSWCVersions" returns empty string, error
TEST_F(IVersionPersistencyUT, compareBackupVersion_getCurrentSWCVersions_fail_test)
{
    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr, ExpectationFieldsConfigFileStorage { .version = StringView("") });

    // Check
    auto result = update_and_install::compareBackupVersion(config::FileStorage(utils::mocked));
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call compareBackupVersion, "getBackupHandle" returns error
TEST_F(IVersionPersistencyUT, compareBackupVersion_getBackupHandle_fail_test)
{
    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr, ExpectationFieldsConfigFileStorage { .version = StringView("1.0.0.0") });
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle())
        .WillOnce(Return(Result<std::shared_ptr<BackupInfo>>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = update_and_install::compareBackupVersion(config::FileStorage(utils::mocked));
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call compareBackupVersion, "hasBackupInfo" returns false
TEST_F(IVersionPersistencyUT, compareBackupVersion_hasBackupInfo_false_test)
{
    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = StringView("1.0.0.0") });
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle()).WillOnce(Return(std::make_shared<BackupInfo>()));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(false));

    // Check
    auto result = update_and_install::compareBackupVersion(config::FileStorage(utils::mocked));
    ASSERT_TRUE(result);
    EXPECT_EQ(update_and_install::EUpdateStrategy::install, result.Value());
}

/// @brief call compareBackupVersion, "getSwcVersion" returns empty strings
TEST_F(IVersionPersistencyUT, compareBackupVersion_getSwcVersion_test)
{
    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = StringView("1.0.0.0") });
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle()).WillOnce(Return(std::make_shared<BackupInfo>()));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getSwcVersion(_)).WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("")));

    // Check
    auto result = update_and_install::compareBackupVersion(config::FileStorage(utils::mocked));
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call compareBackupVersion, "make_sharedVersionChecker" returns nullptr
TEST_F(IVersionPersistencyUT, compareBackupVersion_make_sharedVersionChecker_test)
{
    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = StringView("1.0.0.0") });
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle()).WillOnce(Return(std::make_shared<BackupInfo>()));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getSwcVersion(_)).WillOnce(Return(String("1.0.0.0")));

    mockVersionCheckerPtr.reset();  // clear result of "make_sharedVersionChecker"

    // Check
    auto result = update_and_install::compareBackupVersion(config::FileStorage(utils::mocked));
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());

    mockVersionCheckerPtr = std::make_shared<MockVersionChecker>();
}

/// @brief call compareBackupVersion, "compareVersions" returns equal
TEST_F(IVersionPersistencyUT, compareBackupVersion_compareVersions_equal_test)
{
    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = StringView("1.0.0.0") });
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle()).WillOnce(Return(std::make_shared<BackupInfo>()));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getSwcVersion(_)).WillOnce(Return(String("1.0.0.0")));
    EXPECT_CALL(*mockVersionCheckerPtr, mock_compareVersions(_, _))
        .WillOnce(Return(IVersionChecker::EComparisonResult::equal));

    // Check
    auto result = update_and_install::compareBackupVersion(config::FileStorage(utils::mocked));
    ASSERT_TRUE(result);
    EXPECT_EQ(update_and_install::EUpdateStrategy::restore, result.Value());
}

/// @brief call compareBackupVersion, "compareVersions" returns other than equal
TEST_F(IVersionPersistencyUT, compareBackupVersion_compareVersions_not_equal_test)
{
    // Expectations
    SetMockExpectations(*mockConfigFileStoragePtr,
                        ExpectationFieldsConfigFileStorage { .specifier = InstanceSpecifier("dummy/specifier"),
                                                             .version = StringView("1.0.0.0") });
    EXPECT_CALL(*mockBackupInfoPtr, getBackupHandle()).WillOnce(Return(std::make_shared<BackupInfo>()));
    EXPECT_CALL(*mockBackupInfoPtr, hasBackupInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockBackupInfoPtr, getSwcVersion(_)).WillOnce(Return(String("1.0.0.0")));
    EXPECT_CALL(*mockVersionCheckerPtr, mock_compareVersions(_, _))
        .WillOnce(Return(IVersionChecker::EComparisonResult::newer));

    auto result = update_and_install::compareBackupVersion(config::FileStorage(utils::mocked));
    ASSERT_TRUE(result);
    EXPECT_EQ(update_and_install::EUpdateStrategy::install, result.Value());
}

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
