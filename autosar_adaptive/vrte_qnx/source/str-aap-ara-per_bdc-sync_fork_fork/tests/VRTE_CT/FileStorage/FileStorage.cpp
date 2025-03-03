/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/ara/per/mock_read_accessor_impl.h"
#include "tests/mocks/ara/per/mock_read_write_accessor_impl.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/file_storage/mock_file_state_info.h"
#include "tests/mocks/persistency/mock_persistency.h"
#include "tests/mocks/persistency/mock_persistency_helper.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/utils/mock_chrono_measurement.h"
#include "tests/mocks/utils/mock_deserializer.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <dirent.h>

/// @brief replacment struct for "stat"
///
/// must be defined because function "stat" and the struct "stat" are both
/// replaced by macro
struct MockStat
{
    mode_t st_mode;
    struct timespec st_atim;
    struct timespec st_mtim;
    struct timespec st_ctim;
};

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using ara::per::PerErrc;

static bool isMallocFailing = false;

extern "C" void*
mallocStub(size_t size)
{
    if (isMallocFailing)
    {
        return nullptr;
    }
    else
    {
        return malloc(size);
    }
}

/// @brief mock for File IO
///
/// this are not exported into a header because this is only a solution for this UT
class MockFileIO
{
public:
    MOCK_METHOD2(StatCall, int(const char* pathname, struct MockStat* statbuf));
    MOCK_METHOD0(callScandir, int());
};

MockFileIO* mockFileIOPtr = nullptr;

/// @brief Mock replacement for "stat"
/// @param[in] pathname : name of path
/// @param[in] statbuf : replacement structure for buffer
/// @return : 0 == success, != 0 failure
extern "C" int
MockStat(const char* pathname, struct MockStat* statbuf)
{
    return mockFileIOPtr->StatCall(pathname, statbuf);
}

extern "C" int
StubScandir(const char*,
            struct dirent*** namelist,
            int (*)(const struct dirent*),
            int (*)(const struct dirent**, const struct dirent**))
{
    int numberOfFiles = mockFileIOPtr->callScandir();
    if (numberOfFiles >= 0)
    {
        *namelist = (struct dirent**)(malloc(numberOfFiles * sizeof(struct dirent*)));
        for (int i = 0; i < numberOfFiles; ++i)
        {
            (*namelist)[i] = (struct dirent*)(malloc(sizeof(struct dirent)));
            memset((*namelist)[i], 0, sizeof(struct dirent));
        }
        return numberOfFiles;
    }
    else
    {
        return -1;
    }
}

#define private public
#define protected public
#include "file_storage/file_storage_impl.h"
#undef private
#undef protected

#define scandir StubScandir
#define stat MockStat
#define malloc mallocStub
#include "tests/mocks/mock_fstream.h"

#include "file_storage/file_storage_impl.cpp"
#undef fstream
#undef malloc
#undef stat
#undef scandir

class FileStorage_SCT : public ::testing::Test
{
protected:
    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed
    /// mocks.
    ///
    static void
    SetUpTestSuite()
    {
        mockFileIOPtr = new MockFileIO();
        mockDeserializerPtr = new MockDeserializer();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockPersistencyPtr = new MockPersistency();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockReadWriteAccessorImplptr = new MockReadWriteAccessorImpl();
        mockReadAccessorImplptr = new MockReadAccessorImpl();
        mockFStreamPtr = new std::MockFStream();
        mockPersistencyHelper = new MockPersistencyHelper();
        mockFileStateInfoPtr = new MockFileStateInfo();
        mockSizeObserverPtr = new MockSizeObserver();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
    }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestSuite()
    {
        delete mockPersistencyHelper;
        delete mockFileIOPtr;
        delete mockDeserializerPtr;
        delete mockPerElementHelperPtr;
        delete mockPersistencyPtr;
        delete mockFileSystemHelperPtr;
        delete mockReadWriteAccessorImplptr;
        delete mockReadAccessorImplptr;
        delete mockFStreamPtr;
        delete mockFileStateInfoPtr;
        delete mockSizeObserverPtr;
        mockConfigFileStoragePtr.reset();
    }

    ///
    /// @brief Test function setup.
    ///
    /// This method is called before each test function.
    ///
    virtual void
    SetUp() override
    {
        isMallocFailing = false;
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
        Mock::VerifyAndClearExpectations(mockFileIOPtr);
        Mock::VerifyAndClearExpectations(mockDeserializerPtr);
        Mock::VerifyAndClearExpectations(mockPerElementHelperPtr);
        Mock::VerifyAndClearExpectations(mockPersistencyPtr);
        Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr);
        Mock::VerifyAndClearExpectations(mockReadWriteAccessorImplptr);
        Mock::VerifyAndClearExpectations(mockReadAccessorImplptr);
        Mock::VerifyAndClearExpectations(mockFStreamPtr);
        Mock::VerifyAndClearExpectations(mockFileStateInfoPtr);
        Mock::VerifyAndClearExpectations(mockSizeObserverPtr);
        Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get());
    }
};

ara::core::StringView uriPath { "/test/uri" };
ara::core::StringView userDataDirPath { "/test/uri/user_data" };

/// @brief Verify that GetCurrentFileSize() aborts if ara::per is not not initialized
TEST_F(FileStorage_SCT, GetCurrentFileSizeAborts)
{
    config::FileStorage fsConfig { utils::mocked };
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this, fsConfig]() {
        auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
        auto fileStateInfo = std::make_shared<file_storage::FileStateInfo>("", sizeObserver);
        file_storage::FileStorageImpl fileStorageImpl(fsConfig, fileStateInfo, sizeObserver);
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        fileStorageImpl.GetCurrentFileSize("file");
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief call GetCurrentFileSize, file does not exist
TEST_F(FileStorage_SCT, GetCurrentFileSize_FileNotExisting)
{
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&uriPath, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(userDataDirPath.data()));
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    auto fileStateInfo = std::make_shared<file_storage::FileStateInfo>("", sizeObserver);
    file_storage::FileStorageImpl fileStorageImpl(config::FileStorage { utils::mocked }, fileStateInfo, sizeObserver);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(file_storage::FileSystemHelper::FileType::E_NO_EXISTS));

    auto result = fileStorageImpl.GetCurrentFileSize("key");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kFileNotFound, result.Error());
}

/// @brief call GetCurrentFileSize, file does not exist
TEST_F(FileStorage_SCT, GetCurrentFileSize_IntegrityCorrupted)
{
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&uriPath, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(userDataDirPath.data()));
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    auto fileStateInfo = std::make_shared<file_storage::FileStateInfo>("", sizeObserver);
    file_storage::FileStorageImpl fileStorageImpl(config::FileStorage { utils::mocked }, fileStateInfo, sizeObserver);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(file_storage::FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));

    auto result = fileStorageImpl.GetCurrentFileSize("key");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kIntegrityCorrupted, result.Error());
}

/// @brief call GetCurrentFileSize, file does not exist
TEST_F(FileStorage_SCT, GetCurrentFileSize_PhysicalStorageFailure)
{
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&uriPath, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(userDataDirPath.data()));
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    auto fileStateInfo = std::make_shared<file_storage::FileStateInfo>("", sizeObserver);
    file_storage::FileStorageImpl fileStorageImpl(config::FileStorage { utils::mocked }, fileStateInfo, sizeObserver);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(file_storage::FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure)));

    auto result = fileStorageImpl.GetCurrentFileSize("key");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief call GetCurrentFileSize, return filesize
TEST_F(FileStorage_SCT, GetCurrentFileSize_Success)
{
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&uriPath, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(userDataDirPath.data()));
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    auto fileStateInfo = std::make_shared<file_storage::FileStateInfo>("", sizeObserver);
    file_storage::FileStorageImpl fileStorageImpl(config::FileStorage { utils::mocked }, fileStateInfo, sizeObserver);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(file_storage::FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(4711ULL)));

    auto result = fileStorageImpl.GetCurrentFileSize("key");
    ASSERT_TRUE(result);
    EXPECT_EQ(4711ULL, result.Value());
}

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
