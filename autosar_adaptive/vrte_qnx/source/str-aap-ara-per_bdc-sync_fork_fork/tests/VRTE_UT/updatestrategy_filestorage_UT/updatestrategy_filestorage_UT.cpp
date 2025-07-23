/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

#define private public  // Make everything public to get access to it
#define protected public
#include "update_and_install/updatestrategy_filestorage.h"
#undef protected
#undef private

#include "tests/mocks/config/mock_config_file_element.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_redundancy.h"
#include "tests/mocks/file_storage/mock_file_state_info.h"
#include "tests/mocks/file_storage/mock_file_storage_impl.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/update_and_install/mock_update_strategy_storage.h"
#include "tests/mocks/utils/mock_deserializer.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"

#include "tests/mocks/mock_logging.h"

#define protected public
#define private public
#include "update_and_install/updatestrategy_filestorage.cpp"
#undef private
#undef protected

using file_storage::FileStorageImpl;
using update_and_install::UpdateStrategyFileStorage;

using ::testing::_;
using ::testing::InSequence;
using ::testing::InvokeWithoutArgs;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using utils::FileSystemHelper;

using ara::per::PerErrc;

using namespace std;

class updatestrategy_filestorage_test : public ::testing::Test
{
public:
    StringView dummyUri = "dummyUri";

    static UpdateStrategyFileStorage* m_updateStrategyFileStorage;

    static void
    SetUpTestSuite()
    {
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockFileStoragePtr = new MockFileStorage();
        mockSizeObserverPtr = new MockSizeObserver();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigFileElementPtr = std::make_unique<MockConfigFileElement>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
    }

    static void
    TearDownTestSuite()
    {
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigFileElementPtr.reset();
        mockConfigFileStoragePtr.reset();
        delete mockFileSystemHelperPtr;
        delete mockFileStoragePtr;
        delete mockSizeObserverPtr;
        delete mockPerElementHelperPtr;
    }

protected:
    void
    SetUp() override
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
        config::FileStorage fsConfig { utils::mocked };

        auto sizeObserver = std::make_shared<SizeObserver>(fsConfig);
        ASSERT_TRUE(sizeObserver);

        auto fsInfo = std::make_shared<FileStateInfo>("", sizeObserver);
        ASSERT_TRUE(fsInfo);

        auto fs = std::make_shared<FileStorageImpl>(fsConfig, fsInfo, sizeObserver);
        ASSERT_TRUE(fs);

        m_updateStrategyFileStorage = new UpdateStrategyFileStorage(fsConfig, fs);
    }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockSizeObserverPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileElementPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));

        delete m_updateStrategyFileStorage;

        GLOBAL_MEM::get().deinitialize();
    }
};

UpdateStrategyFileStorage* updatestrategy_filestorage_test::m_updateStrategyFileStorage = nullptr;

namespace updt_file_ut
{

/// @brief Unit Tests of the Update Strategy File Storage class implementation
///
/// @page UpdtFileUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UpdtFile_UT
///      :id: TS_UT_UPDTFILE
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Update Strategy File Storage Framework implementation together with its
///  Functions are tested.
///
/// @endverbatim
/// @}

// @brief The test checks that the file storage returns an unsuccessful result when
//  * the file does not return the size occupied by the file
//  * it fails to make a file in a lower directory (recursively)
//  * the file does not return the second size occupied by the file
//  * it fails to reserve the storage needed
//  * it fails to confirm the storage needed
TEST_F(updatestrategy_filestorage_test, updatePersistentData_filenotexists_getOccupiedSize_fail)
{
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const StringView>({ &dummyUri, 1 }) });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_filenotexists_createRecursive_fail)
{
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }) });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(false));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_filenotexists_second_getOccupiedSize_fail)
{
    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }) });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .Times(2)
        .WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, getSizeObserver())
        .WillOnce(Return(std::make_shared<SizeObserver>(config::FileStorage(utils::mocked))));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_filenotexists_reserveStorage_fail)
{
    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }) });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .Times(2)
        .WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)))
        .WillOnce(Return(Result<uint64_t>::FromValue(8192ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, getSizeObserver())
        .WillOnce(Return(std::make_shared<SizeObserver>(config::FileStorage(utils::mocked))));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_filenotexists_confirmStorage_fail)
{
    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }) });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .Times(2)
        .WillOnce(Return(Result<uint64_t>::FromValue(4096ULL)))
        .WillOnce(Return(Result<uint64_t>::FromValue(8192ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, getSizeObserver())
        .WillOnce(Return(std::make_shared<SizeObserver>(config::FileStorage(utils::mocked))));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(4096ULL))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(static_cast<RsvIdT>(0U))));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
}

// @brief The test checks that the file storage returns an successful result when
//  * it returns an empty vector and fails to confirm the existence of the files
//  * it is not able to successfully return the content uri of an element
//  * it checks the existing storage persists between actions
//  * it checks non existing storage persists between actions
TEST_F(updatestrategy_filestorage_test, updatePersistentData_fileNotExists_updatedone)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .contentUri = Optional<ara::core::StringView>() });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .Times(2)
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kFileNotFound)))
        .WillOnce(Return(Result<uint64_t>::FromValue(8192ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, getSizeObserver())
        .WillOnce(Return(std::make_shared<SizeObserver>(config::FileStorage(utils::mocked))));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(8192ULL))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(static_cast<RsvIdT>(3U))));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(3U)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue(8192ULL)));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>()));

    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_nocontenturi_ignored)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .contentUri = Optional<ara::core::StringView>() });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_ekeepexisting)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_ekeepexisting_fileExists_false)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileStoragePtr, ResetFileImpl(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_ekeepexisting_getAllFileNames_fails)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl())
        .WillOnce(Return(Result<Vector<String>>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_ekeepexisting_resetFile_fails)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileStoragePtr, ResetFileImpl(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_edelete)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::DELETE),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, DeleteFileImpl(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String> { "dummyName" }));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_edelete_fileExists_false)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::DELETE),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_edelete_deleteFile_fails)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::DELETE),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, DeleteFileImpl(_, _)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_eoverwrite)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::OVERWRITE),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, ResetFileImpl(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_eoverwrite_resetFile_fails)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::OVERWRITE),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, ResetFileImpl(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_enullopt_ckeepexisting)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_enullopt_ckeepexisting_fileExists_false)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileStoragePtr, ResetFileImpl(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_enullopt_ckeepexisting_error)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileStoragePtr, ResetFileImpl(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_enullopt_cdelete)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::DELETE,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, DeleteFileImpl(_, _)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_enullopt_cdelete_fileExists_false)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::DELETE,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_enullopt_cdelete_error)
{
    // Objects
    Vector<config::FileElement> fileElems { config::FileElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::DELETE,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>(fileElems) });
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .name = ara::core::StringView("dummyName"),
                                                             .contentUri = Optional<ara::core::StringView>("dummyUr"
                                                                                                           "i") });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, DeleteFileImpl(_, _)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_dynamic_ckeepexisting)
{
    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>() });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>({ "dummyName" })));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(true));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_dynamic_ckeepexisting_fileExists_false)
{
    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>() });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>({ "dummyName" })));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileStoragePtr, ResetFileImpl(_)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_dynamic_ckeepexisting_error)
{
    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>() });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>({ "dummyName" })));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileStoragePtr, ResetFileImpl(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_dynamic_cdelete)
{
    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::DELETE,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>() });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>({ "dummyName" })));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, DeleteFileImpl(_, _)).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_dynamic_cdelete_fileExists_false)
{
    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::DELETE,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>() });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>({ "dummyName" })));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(false));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_TRUE(result);
}

TEST_F(updatestrategy_filestorage_test, updatePersistentData_dynamic_cdelete_error)
{
    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr,
        ExpectationFieldsConfigFileStorage { .updateStrategy = config::StorageUpdateStrategy::DELETE,
                                             .deploymentUris = Span<const ara::core::StringView>({ &dummyUri, 1 }),
                                             .fileElements = Span<const config::FileElement>() });
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileStoragePtr, GetAllFileNamesImpl()).WillOnce(Return(Vector<String>({ "dummyName" })));
    EXPECT_CALL(*mockFileStoragePtr, FileExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStoragePtr, DeleteFileImpl(_, _)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_updateStrategyFileStorage->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(updatestrategy_filestorage_test, makeUpdateStrategy)
{
    config::FileStorage fsConfig { utils::mocked };
    auto sizeObserver = std::make_shared<SizeObserver>(fsConfig);
    ASSERT_TRUE(sizeObserver);

    auto fsInfo = std::make_shared<FileStateInfo>("", sizeObserver);
    ASSERT_TRUE(fsInfo);

    std::shared_ptr<FileStorageImpl> fs = std::make_shared<FileStorageImpl>(fsConfig, fsInfo, sizeObserver);
    auto res = update_and_install::makeUpdateStrategy(fsConfig, fs);
    EXPECT_TRUE(res);
}

}  //namespace updt_file_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
