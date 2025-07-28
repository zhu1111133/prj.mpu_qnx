/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/ara/per/mock_read_accessor_impl.h"
#include "tests/mocks/ara/per/mock_read_write_accessor_impl.h"
#include "tests/mocks/config/mock_config_file_element.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/file_storage/mock_file_lock.h"
#include "tests/mocks/file_storage/mock_file_state_info.h"
#include "tests/mocks/persistency/mock_persistency.h"
#include "tests/mocks/persistency/mock_persistency_helper.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/utils/mock_deserializer.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest-death-test.h>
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

using namespace ara::core;
using namespace ara::per;
using ara::core::Result;
using ara::per::PerErrc;
using namespace file_storage;
using utils::FileSystemHelper;

static int
StatReturnFile(const char*, struct MockStat* statbuf)
{
    memset(statbuf, 0, sizeof(struct MockStat));
    statbuf->st_mode = S_IFREG;
    return 0;
}

static int
StatReturnDir(const char*, struct MockStat* statbuf)
{
    memset(statbuf, 0, sizeof(struct MockStat));
    statbuf->st_mode = S_IFDIR;
    return 0;
}

struct StubDIR
{
} mockDir;

///
/// @brief mock for File IO
///
/// this are not exported into a header because this is only a solution for this UT
class MockFileIO
{
public:
    MockFileIO()
    {
        dir_entry = reinterpret_cast<struct dirent*>(&(memory_for_dirent[0]));
    };

    MOCK_METHOD2(StatCall, int(const char* pathname, struct MockStat* statbuf));
    MOCK_METHOD0(callOpendir, StubDIR*());
    MOCK_METHOD0(callReaddir, dirent*());
    MOCK_METHOD0(callClosedir, int());

    uint8_t memory_for_dirent[sizeof(struct dirent) + static_cast<uint>(NAME_MAX) + 1U] {};
    dirent* dir_entry { nullptr };
};

MockFileIO* mockFileIOPtr = nullptr;
int stubopendirerrno = 0;
int stubreaddirerrno = 0;

StubDIR*
StubOpendir(const char*)
{
    StubDIR* dir = mockFileIOPtr->callOpendir();
    errno = stubopendirerrno;
    return dir;
}

extern "C" dirent*
StubReaddir(StubDIR*)
{
    struct dirent* dir_entry = mockFileIOPtr->callReaddir();
    errno = stubreaddirerrno;
    return dir_entry;
}

int
StubClosedir(StubDIR*)
{
    int ret = mockFileIOPtr->callClosedir();
    return ret;
}

///
/// @brief Mock replacement for "stat"
/// @param[in] pathname : name of path
/// @param[in] statbuf : replacement structure for buffer
/// @return : 0 == success, != 0 failure
extern "C" int
MockStat(const char* pathname, struct MockStat* statbuf)
{
    return mockFileIOPtr->StatCall(pathname, statbuf);
}

#define private public
#define protected public
#include "file_storage/file_storage_impl.h"
#undef private
#undef protected

#define opendir StubOpendir
#define readdir StubReaddir
#define closedir StubClosedir
#define DIR StubDIR
#define stat MockStat
#include "tests/mocks/mock_fstream.h"

#include "file_storage/file_storage_impl.cpp"
#undef fstream
#undef stat
#undef opendir
#undef readdir
#undef closedir
#undef DIR

///
/// @brief flag to let allocation fail in tests
///
static bool isMallocFailing = false;

///
/// @brief malloc func used in new (std::nothrow) ...
///
void*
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

///
/// @brief overloaded new for testing failing news
///
/// nullptr return is not allowed here (compiler warning), so call "mallocStub" instead.
/// caution : this code must be placed AFTER including "file_storage/file_storage_impl.cpp"

void*
operator new(unsigned long size, const std::nothrow_t&)
{
    return mallocStub(size);
}

class file_storage_impl_UT : public ::testing::Test
{

protected:
    StringView dummyUri { "dummyUri" };

    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed
    /// mocks.
    ///
    static void
    SetUpTestSuite()
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
        mockFileIOPtr = new MockFileIO();
        mockDeserializerPtr = new MockDeserializer();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockPersistencyPtr = new MockPersistency();
        mockFileLockPtr = new MockFileLock();
        mockFileStateInfoPtr = new MockFileStateInfo();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockReadWriteAccessorImplptr = new MockReadWriteAccessorImpl();
        mockReadAccessorImplptr = new MockReadAccessorImpl();
        mockFStreamPtr = new std::MockFStream();
        mockPersistencyHelper = new MockPersistencyHelper();
        mockSizeObserverPtr = new MockSizeObserver();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigFileElementPtr = std::make_unique<MockConfigFileElement>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
        mockConfigRedundancyHandlingMOutOfNPtr = std::make_unique<MockConfigRedundancyHandlingMOutOfN>();
    }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestSuite()
    {
        mockConfigFileElementPtr.reset();
        mockConfigFileStoragePtr.reset();
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigRedundancyHandlingMOutOfNPtr.reset();
        delete mockPersistencyHelper;
        delete mockFileIOPtr;
        delete mockDeserializerPtr;
        delete mockPerElementHelperPtr;
        delete mockPersistencyPtr;
        delete mockFileLockPtr;
        delete mockFileStateInfoPtr;
        delete mockFileSystemHelperPtr;
        delete mockReadWriteAccessorImplptr;
        delete mockReadAccessorImplptr;
        delete mockFStreamPtr;
        delete mockSizeObserverPtr;
        GLOBAL_MEM::get().deinitialize();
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
        makeSizeObserverWorks = true;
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
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileIOPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockDeserializerPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileLockPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileStateInfoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockReadWriteAccessorImplptr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockReadAccessorImplptr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFStreamPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockSizeObserverPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileElementPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingMOutOfNPtr.get()));
    }

    std::unique_ptr<FileStorageImpl>
    ConstructValidTestObject()
    {
        // Expectations
        EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris())
            .WillOnce(Return(Span<const ara::core::StringView>(&dummyUri, 1)));
        EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(utils::pmr::String("dummyPath/user_data")));

        auto sizeObserver = std::make_shared<SizeObserver>(config::FileStorage { utils::mocked });
        return std::make_unique<FileStorageImpl>(
            config::FileStorage { utils::mocked }, std::make_shared<FileStateInfo>("", sizeObserver), sizeObserver);
    };
};

namespace file_storage_impl_ut
{

/// @brief Unit tests for file storage impl
///
/// @page FileStorageImplUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FileStorageImpl_UT
///      :id: TS_UT_FILE_STORAGE_IMPL
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  FileStorageImpl implementation together with its functions are tested.
///
/// @endverbatim
/// @}

/// @brief call constructor with success
TEST_F(file_storage_impl_UT, ConstructorSuccess)
{
    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris())
        .WillOnce(Return(Span<const ara::core::StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(utils::pmr::String("dummyPath/user_data")));

    // Check
    auto sizeObserver = std::make_shared<SizeObserver>(config::FileStorage { utils::mocked });
    FileStorageImpl fsImpl { config::FileStorage { utils::mocked },
                             std::make_shared<FileStateInfo>("", sizeObserver),
                             sizeObserver };
    ASSERT_TRUE(fsImpl.valid());
    ASSERT_TRUE(fsImpl.getSizeObserver());
}

/// @brief call GetAllFileNames, scandir fails with ENOENT
TEST_F(file_storage_impl_UT, GetAllFileNamesOpendirFailsWithENOENT)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    EXPECT_CALL(*mockFileIOPtr, callOpendir()).WillOnce(Return<StubDIR*>(NULL));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    stubopendirerrno = ENOENT;

    // Check
    auto result = fsImpl->GetAllFileNames();
    stubopendirerrno = 0;
    ASSERT_TRUE(result);
    EXPECT_EQ(0U, result.Value().size());
}

/// @brief call GetAllFileNames, scandir fails with generic errno
TEST_F(file_storage_impl_UT, GetAllFileNamesOpendirFailsWithGenericErrno)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, callOpendir()).WillOnce(Return<StubDIR*>(NULL));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    stubopendirerrno = EACCES;

    // Check
    auto result = fsImpl->GetAllFileNames();
    stubopendirerrno = 0;
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief call GetAllFileNames, scandir fails with EBADF
TEST_F(file_storage_impl_UT, GetAllFileNamesReaddirFailsWithEBADF)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, callOpendir()).WillOnce(Return<StubDIR*>(&mockDir));
    EXPECT_CALL(*mockFileIOPtr, callReaddir()).WillOnce(Return<dirent*>(nullptr));
    EXPECT_CALL(*mockFileIOPtr, callClosedir()).WillOnce(Return(0));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    stubreaddirerrno = EBADF;

    // Check
    auto result = fsImpl->GetAllFileNames();
    stubreaddirerrno = 0;
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief call GetAllFileNames, 0 items returned
TEST_F(file_storage_impl_UT, GetAllFileNamesZeroResult)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, callOpendir()).WillOnce(Return<StubDIR*>(&mockDir));
    EXPECT_CALL(*mockFileIOPtr, callReaddir()).WillOnce(Return<dirent*>(nullptr));
    EXPECT_CALL(*mockFileIOPtr, callClosedir()).WillOnce(Return(0));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->GetAllFileNames();
    ASSERT_TRUE(result);
    EXPECT_EQ(0U, result.Value().size());
}

/// @brief call GetAllFileNames, 1 item returned
TEST_F(file_storage_impl_UT, GetAllFileNamesOneResult)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, callOpendir()).WillOnce(Return<StubDIR*>(&mockDir));
    EXPECT_CALL(*mockFileIOPtr, callReaddir())
        .Times(2)
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(nullptr));
    EXPECT_CALL(*mockFileIOPtr, callClosedir()).WillOnce(Return(0));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->GetAllFileNames();
    ASSERT_TRUE(result);
    EXPECT_EQ(1U, result.Value().size());
}

/// @brief call GetAllFileNames, 1 dir item returned -> 0 items
TEST_F(file_storage_impl_UT, GetAllFileNamesDirResult)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, callOpendir()).WillOnce(Return<StubDIR*>(&mockDir));
    EXPECT_CALL(*mockFileIOPtr, callReaddir())
        .Times(2)
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(nullptr));
    EXPECT_CALL(*mockFileIOPtr, callClosedir()).WillOnce(Return(0));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnDir));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->GetAllFileNames();
    ASSERT_TRUE(result);
    EXPECT_EQ(0U, result.Value().size());
}

/// @brief call GetAllFileNames, 1 failed item returned -> 0 items
TEST_F(file_storage_impl_UT, GetAllFileNamesStatFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, callOpendir()).WillOnce(Return<StubDIR*>(&mockDir));
    EXPECT_CALL(*mockFileIOPtr, callReaddir())
        .Times(2)
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(nullptr));
    EXPECT_CALL(*mockFileIOPtr, callClosedir()).WillOnce(Return(0));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->GetAllFileNames();
    ASSERT_TRUE(result);
    EXPECT_EQ(0U, result.Value().size());
}

/// @brief call GetAllFileNames, 10 items returned
TEST_F(file_storage_impl_UT, GetAllFileNamesTenResult)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).Times(10).WillRepeatedly(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, callOpendir()).WillOnce(Return<StubDIR*>(&mockDir));
    EXPECT_CALL(*mockFileIOPtr, callReaddir())
        .Times(11)
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(nullptr));
    EXPECT_CALL(*mockFileIOPtr, callClosedir()).WillOnce(Return(0));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->GetAllFileNames();
    ASSERT_TRUE(result);
    EXPECT_EQ(10U, result.Value().size());
}

/// @brief call DeleteFile, "acquireFileNameLock" fails
TEST_F(file_storage_impl_UT, DeleteFileAcquireFileNameLockFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->DeleteFile("");
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kResourceBusy, result.Error());
}

/// @brief call DeleteFile, "stat" fails
TEST_F(file_storage_impl_UT, DeleteFileStatFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->DeleteFile("");
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kFileNotFound, result.Error());
}

/// @brief call DeleteFile, "calculateFileGroupSize" fails
TEST_F(file_storage_impl_UT, DeleteFileCalculateFileGroupSizeFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));

    // Check
    auto result = fsImpl->DeleteFile("");
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call DeleteFile, "reserveStorage" fails
TEST_F(file_storage_impl_UT, DeleteFileReserveStorageFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kOutOfStorageSpace)));

    // Check
    auto result = fsImpl->DeleteFile("");
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call DeleteFile, "removeRecursive" fails
TEST_F(file_storage_impl_UT, DeleteFileRemoveRecursiveFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));

    // Check
    auto result = fsImpl->DeleteFile("");
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call DeleteFile, it fails because file storage is not writable
TEST_F(file_storage_impl_UT, DeleteFileStorageNotWritable)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(false));

    // Check
    auto result = fsImpl->DeleteFile("");
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kIllegalWriteAccess, result.Error());
}

/// @brief call DeleteFile, "removeRecursive" success
TEST_F(file_storage_impl_UT, DeleteFileSuccess)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, removeFileStateInfo(_)).WillOnce(Return());

    // Check
    auto result = fsImpl->DeleteFile("");
    EXPECT_TRUE(result);
}

/// @brief call FileExists, "stat" fails with ENOENT
TEST_F(file_storage_impl_UT, FileExistsStatFailsENOENT)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    errno = ENOENT;

    // Check
    auto result = fsImpl->FileExists("");
    ASSERT_TRUE(result);
    EXPECT_EQ(false, result.Value());
}

/// @brief call FileExists, "stat" fails with a generic errno
TEST_F(file_storage_impl_UT, FileExistsStatFailsGenericErrno)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    errno = EACCES;

    // Check
    auto result = fsImpl->FileExists("");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief call FileExists, "stat" returns file
TEST_F(file_storage_impl_UT, FileExistsStatReturnsFile)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->FileExists("");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief call FileExists, "stat" returns directory
TEST_F(file_storage_impl_UT, FileExistsStatReturnsDir)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnDir));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->FileExists("");
    ASSERT_TRUE(result);
    EXPECT_EQ(true, result.Value());
}

/// @brief call OpenFileReadOnlyLocal, no memory left
TEST_F(file_storage_impl_UT, OpenFileReadOnlyLocalNoMemory)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    isMallocFailing = true;

    // Check
    auto result = fsImpl->OpenFileReadOnlyLocal("", OpenMode::kAtTheBeginning, CheckValidity::ENABLE, false);
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call OpenFileReadOnlyLocal, init fails
TEST_F(file_storage_impl_UT, OpenFileReadOnlyLocalInitFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = fsImpl->OpenFileReadOnlyLocal("", OpenMode::kAtTheBeginning, CheckValidity::ENABLE, false);
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call OpenFileReadOnlyLocal, success
TEST_F(file_storage_impl_UT, OpenFileReadOnlyLocalSuccess)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = fsImpl->OpenFileReadOnlyLocal("", OpenMode::kAtTheBeginning, CheckValidity::ENABLE, false);
    EXPECT_TRUE(result);
}

/// @brief call OpenFileReadWrite, it fails because the openMode is incorrect
TEST_F(file_storage_impl_UT, OpenFileReadWriteVerifyOpenModeFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->OpenFileReadWrite("", (OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd));
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kInvalidOpenMode, result.Error());
}

/// @brief call OpenFileReadWrite, it fails because file storage is not writable
TEST_F(file_storage_impl_UT, OpenFileReadWriteStorageNotWritable1)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(false));

    // Check
    auto result = fsImpl->OpenFileReadWrite("");
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kIllegalWriteAccess, result.Error());
}

/// @brief call OpenFileReadWrite, verifyFileIntegrity fails
TEST_F(file_storage_impl_UT, OpenFileReadWriteVerifyFileIntegrityFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(-1));
    errno = ENOENT;

    // Check
    auto result = fsImpl->OpenFileReadWrite("");
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kIntegrityCorrupted, result.Error());
}

/// @brief call OpenFileReadWrite, no memory left
TEST_F(file_storage_impl_UT, OpenFileReadWriteNoMemory)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

#if defined(__linux__)
    EXPECT_DEATH(
        isMallocFailing = true;

        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
        EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));
        EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(false));
        fsImpl->OpenFileReadWrite(""),
        ".*alloc.*");
#else
    isMallocFailing = true;

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(false));

    auto result = fsImpl->OpenFileReadWrite("");

    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
#endif
}

/// @brief call OpenFileReadWrite, init fails
TEST_F(file_storage_impl_UT, OpenFileReadWriteInitFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(false));

    // Check
    auto result = fsImpl->OpenFileReadWrite("", OpenMode::kAtTheBeginning);
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call OpenFileReadWrite with OpenMode::kAtTheBeginning, success
TEST_F(file_storage_impl_UT, OpenFileReadWriteSuccessWithAtTheBeginning)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnDir));

    // Check
    auto result = fsImpl->OpenFileReadWrite("", OpenMode::kAtTheBeginning);
    EXPECT_TRUE(result);
}

/// @brief call OpenFileReadWrite with OpenMode::kTruncate, success
TEST_F(file_storage_impl_UT, OpenFileReadWriteSuccessWithTruncate)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(1);
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));

    // Check
    auto result = fsImpl->OpenFileReadWrite("", OpenMode::kTruncate);
    EXPECT_TRUE(result);
}

/// @brief call OpenFileReadWrite with span, it fails because it is not
/// implemented
TEST_F(file_storage_impl_UT, OpenFileReadWriteSpanNotImplemented)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Check
    auto result = fsImpl->OpenFileReadWrite("", OpenMode::kAtTheBeginning, Span<Byte>());
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtNotImplemented, result.Error());
}

/// @brief call OpenFileReadOnly, it fails because the openMode is incorrect
TEST_F(file_storage_impl_UT, OpenFileReadOnlyVerifyOpenModeFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->OpenFileReadOnly("", (OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd));
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kInvalidOpenMode, result.Error());
}

/// @brief call OpenFileReadOnly, verifyFileIntegrity fails with PerErrc::kIntegrityCorrupted
TEST_F(file_storage_impl_UT, OpenFileReadOnlyVerifyFileIntegrityFailsWithIntegrityCorrupted)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(-1));
    errno = ENOENT;

    // Check
    auto result = fsImpl->OpenFileReadOnly("", OpenMode::kAtTheBeginning);
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kIntegrityCorrupted, result.Error());
}

/// @brief call OpenFileReadOnly, verifyFileIntegrity fails with
/// PerErrc::kPhysicalStorageFailure
TEST_F(file_storage_impl_UT, OpenFileReadOnlyVerifyFileIntegrityFailsWithPhysicalStorageFailure)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(-1));
    errno = EACCES;

    // Check
    auto result = fsImpl->OpenFileReadOnly("", OpenMode::kAtTheBeginning);
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief call OpenFileReadOnly, no memory left
TEST_F(file_storage_impl_UT, OpenFileReadOnlyNoMemory)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

#if defined(__linux__)
    EXPECT_DEATH(
        isMallocFailing = true;
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
        fsImpl->OpenFileReadOnly("", OpenMode::kAtTheBeginning),
                 ".*alloc.*");
#else
    isMallocFailing = true;

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    auto result = fsImpl->OpenFileReadOnly("", OpenMode::kAtTheBeginning);

    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
#endif
}

/// @brief call OpenFileReadOnly, init fails
TEST_F(file_storage_impl_UT, OpenFileReadOnlyInitFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->OpenFileReadOnly("", OpenMode::kAtTheBeginning);
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call OpenFileReadOnly, success
TEST_F(file_storage_impl_UT, OpenFileReadOnlySuccess)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->OpenFileReadOnly("", OpenMode::kAtTheBeginning);
    EXPECT_TRUE(result);
}

/// @brief call OpenFileReadOnly overloaded func, success
TEST_F(file_storage_impl_UT, OpenFileReadOnly_overloaded_func_Success)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);

    // Check
    auto result = fsImpl->OpenFileReadOnly("");
    EXPECT_TRUE(result);
}

/// @brief call OpenFileReadOnly with span, fails anytime
TEST_F(file_storage_impl_UT, OpenFileReadOnlySpan)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Check
    auto result = fsImpl->OpenFileReadOnly("", OpenMode::kAtTheBeginning, Span<Byte>());
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtNotImplemented, result.Error());
}

/// @brief call OpenFileWriteOnly, it fails because the openMode is incorrect
TEST_F(file_storage_impl_UT, OpenFileWriteOnlyVerifyOpenModeFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->OpenFileWriteOnly("", (OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd));
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kInvalidOpenMode, result.Error());
}

/// @brief call OpenFileWriteOnly, verifyFileIntegrity fails
TEST_F(file_storage_impl_UT, OpenFileWriteOnlyVerifyFileIntegrityFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(-1));
    errno = ENOENT;

    // Check
    auto result = fsImpl->OpenFileWriteOnly("", OpenMode::kAtTheEnd);
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kIntegrityCorrupted, result.Error());
}

/// @brief call OpenFileWriteOnly, it fails because file storage is not writable
TEST_F(file_storage_impl_UT, OpenFileWriteOnlyStorageNotWritable1)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(false));

    // Check
    auto result = fsImpl->OpenFileWriteOnly("");
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kIllegalWriteAccess, result.Error());
}

/// @brief call OpenFileWriteOnly, no memory left
TEST_F(file_storage_impl_UT, OpenFileWriteOnlyNoMemory)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    isMallocFailing = true;
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));

    // Check
    auto result = fsImpl->OpenFileWriteOnly("");
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call OpenFileWriteOnly, init fails
TEST_F(file_storage_impl_UT, OpenFileWriteOnlyInitFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));

    // Check
    auto result = fsImpl->OpenFileWriteOnly("", OpenMode::kAtTheBeginning);
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call OpenFileWriteOnly, success
TEST_F(file_storage_impl_UT, OpenFileWriteOnlySuccess)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigFileStoragePtr, writable()).WillOnce(Return(true));

    // Check
    auto result = fsImpl->OpenFileWriteOnly("", OpenMode::kAtTheBeginning);
    EXPECT_TRUE(result);
}

/// @brief call OpenFileWriteOnly with span, it fails because it is not
/// implemented
TEST_F(file_storage_impl_UT, OpenFileWriteOnlySpanNotImplemented)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Check
    auto result = fsImpl->OpenFileWriteOnly("", OpenMode::kAtTheBeginning, Span<Byte>());
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtNotImplemented, result.Error());
}

/// @brief call resolveKey
TEST_F(file_storage_impl_UT, resolveKey)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();
    fsImpl->m_userDataDirPath = "dir";

    // Check
    auto result = fsImpl->resolveKey("key");
    EXPECT_EQ(result, utils::pmr::String("dir/key"));
}

/// @brief WriteDataToTempFile check1
TEST_F(file_storage_impl_UT, WriteDataToTempFile_openfail)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = fsImpl->WriteDataToTempFile("source", "dest");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief WriteDataToTempFile check2
TEST_F(file_storage_impl_UT, WriteDataToTempFile_opentempFilefail)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(true));

    // Object
    auto result = fsImpl->WriteDataToTempFile("source", "dest");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief WriteDataToTempFile check3
TEST_F(file_storage_impl_UT, WriteDataToTempFile_recoverDatasuccess)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(false));
    EXPECT_CALL(*mockFStreamPtr, Close()).WillOnce(Return());
    EXPECT_CALL(*mockReadAccessorImplptr, IsEof).WillOnce(Return(true));
    EXPECT_CALL(*mockReadAccessorImplptr, RecoverData)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("tempData")));

    // Check
    auto result = fsImpl->WriteDataToTempFile("source", "dest");
    ASSERT_TRUE(result);
}

/// @brief WriteDataToTempFile recover two data blocks - success
TEST_F(file_storage_impl_UT, WriteDataToTempFile_recoverTwoDataBlocksSuccess)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(false));
    EXPECT_CALL(*mockFStreamPtr, Close()).WillOnce(Return());
    EXPECT_CALL(*mockReadAccessorImplptr, IsEof).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(*mockReadAccessorImplptr, RecoverData)
        .WillRepeatedly(Return(ara::core::Result<ara::core::String>::FromValue("tempData")));

    // Check
    auto result = fsImpl->WriteDataToTempFile("source", "dest");
    ASSERT_TRUE(result);
}

/// @brief WriteDataToTempFile check4
TEST_F(file_storage_impl_UT, WriteDataToTempFile_recoverDataFailed)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(false));
    EXPECT_CALL(*mockFStreamPtr, Close()).WillOnce(Return());
    EXPECT_CALL(*mockReadAccessorImplptr, RecoverData)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(ara::per::PerErrc::kValidationFailed)));

    // Check
    auto result = fsImpl->WriteDataToTempFile("source", "dest");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief ReadDataFromTempFile check1
TEST_F(file_storage_impl_UT, ReadDataFromTempFile_opentempFilefail)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(true));

    // Check
    auto result = fsImpl->ReadDataFromTempFile("source", "dest");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief ReadDataFromTempFile check2
TEST_F(file_storage_impl_UT, ReadDataFromTempFile_openfail)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(false));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFStreamPtr, Close()).WillOnce(Return());

    // Check
    auto result = fsImpl->ReadDataFromTempFile("source", "dest");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief ReadDataFromTempFile check3
TEST_F(file_storage_impl_UT, ReadDataFromTempFile_WriteTextfail)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(false)).WillOnce(Return(false));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Gcount()).WillOnce(Return(0));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, WriteText(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFStreamPtr, Close()).WillOnce(Return());

    // Check
    auto result = fsImpl->ReadDataFromTempFile("source", "dest");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief ReadDataFromTempFile check4
TEST_F(file_storage_impl_UT, ReadDataFromTempFile_streambad)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Gcount()).WillOnce(Return(0)).WillOnce(Return(0));
    EXPECT_CALL(*mockFStreamPtr, Eof()).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Close()).WillOnce(Return());
    EXPECT_CALL(*mockReadWriteAccessorImplptr, WriteText(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    // EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(true));

    // Check
    auto result = fsImpl->ReadDataFromTempFile("source", "dest");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief ReadDataFromTempFile check5
TEST_F(file_storage_impl_UT, ReadDataFromTempFile_streambad2)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(false));
    EXPECT_CALL(*mockFStreamPtr, Close()).WillOnce(Return());

    // Check
    auto result = fsImpl->ReadDataFromTempFile("source", "dest");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief ReadDataFromTempFile check6
TEST_F(file_storage_impl_UT, ReadDataFromTempFile_SyncToFileFailed)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(false)).WillOnce(Return(false));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Gcount()).WillOnce(Return(0));
    EXPECT_CALL(*mockFStreamPtr, Eof()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Close()).WillOnce(Return());
    EXPECT_CALL(*mockReadWriteAccessorImplptr, SyncToFile)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, WriteText(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = fsImpl->ReadDataFromTempFile("source", "dest");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief ReadDataFromTempFile check7
TEST_F(file_storage_impl_UT, ReadDataFromTempFile_success)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFStreamPtr, Bad()).WillOnce(Return(false)).WillOnce(Return(false));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Gcount()).WillOnce(Return(0));
    EXPECT_CALL(*mockFStreamPtr, Eof()).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Close()).WillOnce(Return());
    EXPECT_CALL(*mockReadWriteAccessorImplptr, SyncToFile).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, WriteText(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = fsImpl->ReadDataFromTempFile("source", "dest");
    ASSERT_TRUE(result);
}

/// @brief call RecoverFile, acquireFileNameLockFails
TEST_F(file_storage_impl_UT, RecoverFileacquireFileNameLockFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->RecoverFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kResourceBusy, result.Error());
}

/// @brief call RecoverFile, file not found
TEST_F(file_storage_impl_UT, RecoverFileUnknownFileError)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).WillOnce(Return());

    // Check
    auto result = fsImpl->RecoverFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kFileNotFound, result.Error());
}

/// @brief call RecoverFile, temp file creation failed
TEST_F(file_storage_impl_UT, RecoverFileTempFileCreationFailed)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).WillOnce(Return());

    // Check
    auto result = fsImpl->RecoverFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call RecoverFile, Recovery Success
TEST_F(file_storage_impl_UT, RecoverFileRecoverySuccess)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));

    /// mock calls for WriteDataToTempFile
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockReadAccessorImplptr, IsEof()).WillOnce(Return(true));
    EXPECT_CALL(*mockReadAccessorImplptr, RecoverData)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("tempData")));

    /// mock calls for ReadDataFromTempFile
    EXPECT_CALL(*mockFStreamPtr, Bad()).Times(3).WillOnce(Return(false)).WillOnce(Return(false)).WillOnce(Return(false));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Gcount()).WillOnce(Return(0)).WillOnce(Return(0));
    EXPECT_CALL(*mockFStreamPtr, Eof()).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Close()).Times(2).WillRepeatedly(Return());
    EXPECT_CALL(*mockReadWriteAccessorImplptr, SyncToFile).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, WriteText(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = fsImpl->RecoverFile("name");
    ASSERT_TRUE(result);
}

/// @brief call RecoverFile, Recovery failed , ResetFile Success
TEST_F(file_storage_impl_UT, RecoverFileResetData)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));

    /// mock calls for WriteDataToTempFile
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    /// mock calls for ResetFileLocal
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromValue(1000ULL)))  // Current size - calculateFileGroupSizeFromPath()
        .WillOnce(Return(Result<uint64_t>::FromValue(2000ULL)));  // Future size - calculateFileGroupSizeFromInitialFile()
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2000ULL)));

    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(1U)));
    EXPECT_CALL(*mockPerElementHelperPtr, setupFromInitFile(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(1U)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));

    /// mock calls for RecoverFile
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _))
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = fsImpl->RecoverFile("name");
    ASSERT_TRUE(result);
}

/// @brief call RecoverFile, ResetFile failed with kInitValueNotAvailable
TEST_F(file_storage_impl_UT, RecoverFileResetData_fail1)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>() });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));

    /// mock calls for WriteDataToTempFile
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    /// mock calls for RecoverFile
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));

    /// call to RecoverFile
    auto result = fsImpl->RecoverFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtRecoveryFailed);
}

/// @brief call RecoverFile, ResetFile failed with other errors
TEST_F(file_storage_impl_UT, RecoverFileResetData_fail2)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::DELETE),
                                                             .name = StringView("dummyName") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).Times(1).WillOnce(Return(true));

    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));

    /// mock calls for WriteDataToTempFile
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    /// mock calls for RecoverFile
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileStateInfoPtr, removeFileStateInfo(_)).WillOnce(Return());

    /// call to RecoverFile
    auto result = fsImpl->RecoverFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call RecoverFile, removing tempFile failed
TEST_F(file_storage_impl_UT, RecoverFile_tempFileRemovalFailed)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();
    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>() });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));

    /// mock calls for WriteDataToTempFile
    EXPECT_CALL(*mockReadAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockReadAccessorImplptr, IsEof()).WillOnce(Return(true));
    EXPECT_CALL(*mockReadAccessorImplptr, RecoverData)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("tempData")));

    /// mock calls for ReadDataFromTempFile
    EXPECT_CALL(*mockFStreamPtr, Bad()).Times(3).WillOnce(Return(false)).WillOnce(Return(false)).WillOnce(Return(false));
    EXPECT_CALL(*mockReadWriteAccessorImplptr, Init).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFStreamPtr, Good()).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Gcount()).WillOnce(Return(0)).WillOnce(Return(0));
    EXPECT_CALL(*mockFStreamPtr, Eof()).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(*mockFStreamPtr, Close()).Times(2).WillRepeatedly(Return());
    EXPECT_CALL(*mockReadWriteAccessorImplptr, SyncToFile).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(false));

    /// mock calls for ResetFile
    EXPECT_CALL(*mockReadWriteAccessorImplptr, WriteText(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = fsImpl->RecoverFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtRecoveryFailed);
}

/// @brief call ResetFile, acquireFileNameLock fails
TEST_F(file_storage_impl_UT, ResetFileacquireFileNameLockFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(false));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kResourceBusy, result.Error());
}

/// @brief call ResetFile, no initial content
TEST_F(file_storage_impl_UT, ResetFileNoInitialContent)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>() });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kInitValueNotAvailable, result.Error());
}

/// @brief call ResetFile, Stat fails
TEST_F(file_storage_impl_UT, ResetFileStatFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::DELETE),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).Times(1).WillOnce(Return(-1));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_TRUE(result);
}

/// @brief call ResetFile, calculateFileGroupSize fails
TEST_F(file_storage_impl_UT, ResetFileCalculateFileGroupSizeFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::DELETE),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure)));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call ResetFile, reserveStorage fails
TEST_F(file_storage_impl_UT, ResetFileReserveStorageFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::DELETE),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kOutOfStorageSpace)));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call ResetFile, initial content delete but remove fails
TEST_F(file_storage_impl_UT, ResetFileInitialContentDeleteRemoveFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::DELETE),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).Times(1).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileStateInfoPtr, removeFileStateInfo(_)).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief call ResetFile, initial content delete but remove success
TEST_F(file_storage_impl_UT, ResetFileInitialContentDeleteRemoveSuccess)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::DELETE),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).Times(1).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileStateInfoPtr, removeFileStateInfo(_)).WillOnce(Return());
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_TRUE(result);
}

/// @brief call ResetFile, invalid fileElement in config
TEST_F(file_storage_impl_UT, ResetFileInvalidFileElement)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kInitValueNotAvailable, result.Error());
}

/// @brief call ResetFile, getFileType() fails with kFileNotFound
TEST_F(file_storage_impl_UT, ResetFile_getFileType_fails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    /// mock calls for ResetFileLocal
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(utils::FileSystemHelper::FileType::E_NO_EXISTS));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kFileNotFound);
}

/// @brief call ResetFile, getOccupiedSize in calculateFileGroupSizeFromPath()
/// fails
TEST_F(file_storage_impl_UT, ResetFile_calculateFileGroupSizeFromPath_fails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    /// mock calls for ResetFileLocal
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(utils::FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(
            Result<uint64_t>::FromError(PerErrc::kExtInternal)));  // Current size - calculateFileGroupSizeFromPath()

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call ResetFile, getOccupiedSize in
/// calculateFileGroupSizeFromInitialFile() fails
TEST_F(file_storage_impl_UT, ResetFile_calculateFileGroupSizeFromInitialFile_fails2)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    /// mock calls for ResetFileLocal
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(utils::FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromValue(1000ULL)))  // Current size - calculateFileGroupSizeFromPath()
        .WillOnce(Return(Result<uint64_t>::FromError(
            PerErrc::kExtInternal)));  // Future size - calculateFileGroupSizeFromInitialFile()

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call ResetFile, reserveStorage fails
TEST_F(file_storage_impl_UT, ResetFile_reserveStorage_fails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    /// mock calls for ResetFileLocal
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_IS_FILE))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromValue(1000ULL)))  // Current size - calculateFileGroupSizeFromPath()
        .WillOnce(Return(Result<uint64_t>::FromValue(2000ULL)));  // Future size - calculateFileGroupSizeFromInitialFile()
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2000ULL)));
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call ResetFile, setupFromInitFile fails
TEST_F(file_storage_impl_UT, ResetFile_setupFromInitFile_fails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    /// mock calls for ResetFileLocal
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_IS_FILE))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(3));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromValue(1000ULL)))  // Current size - calculateFileGroupSizeFromPath()
        .WillOnce(Return(Result<uint64_t>::FromValue(2000ULL)));  // Future size - calculateFileGroupSizeFromInitialFile()
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2000ULL)));
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(1U)));
    EXPECT_CALL(*mockPerElementHelperPtr, setupFromInitFile(_, _, _, _)).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(1U)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call ResetFile, setupFromInitFile and cancelStorage fail
TEST_F(file_storage_impl_UT, ResetFile_setupFromInitFileAndCancelStorage_fails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    /// mock calls for ResetFileLocal
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_IS_FILE))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromValue(1000ULL)))  // Current size - calculateFileGroupSizeFromPath()
        .WillOnce(Return(Result<uint64_t>::FromValue(2000ULL)));  // Future size - calculateFileGroupSizeFromInitialFile()
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2000ULL)));
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(1U)));
    EXPECT_CALL(*mockPerElementHelperPtr, setupFromInitFile(_, _, _, _)).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(1U))
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call ResetFile, confirmStorage fails
TEST_F(file_storage_impl_UT, ResetFile_confirmStorage_fails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    /// mock calls for ResetFileLocal
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_IS_FILE))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromValue(1000ULL)))  // Current size - calculateFileGroupSizeFromPath()
        .WillOnce(Return(Result<uint64_t>::FromValue(2000ULL)));  // Future size - calculateFileGroupSizeFromInitialFile()
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2000ULL)));
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(1U)));
    EXPECT_CALL(*mockPerElementHelperPtr, setupFromInitFile(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(1U))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief call ResetFile, success
TEST_F(file_storage_impl_UT, ResetFile_success)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockConfigFileStoragePtr, fileElement(_)).WillOnce(Return(config::FileElement(utils::mocked)));
    SetMockExpectations(*mockConfigFileElementPtr,
                        ExpectationFieldsConfigFileElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .name = StringView("dummyName"),
                                                             .contentUri = Optional<StringView>("dummyUri") });
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    /// mock calls for ResetFileLocal
    EXPECT_CALL(*mockFileStateInfoPtr, hasFileStateInfo(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_IS_FILE))
        .WillOnce(Return(utils::FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(
            Result<uint64_t>::FromError(PerErrc::kFileNotFound)))  // Current size - calculateFileGroupSizeFromPath()
        .WillOnce(Return(Result<uint64_t>::FromValue(2000ULL)));  // Future size - calculateFileGroupSizeFromInitialFile()
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2000ULL)));
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(1U)));
    EXPECT_CALL(*mockPerElementHelperPtr, setupFromInitFile(_, _, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(1U)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = fsImpl->ResetFile("name");
    ASSERT_TRUE(result);
}

/// @brief call GetCurrentFileSize, file does not exist
TEST_F(file_storage_impl_UT, GetCurrentFileSize_FileNotExisting)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(file_storage::FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->GetCurrentFileSize("key");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kFileNotFound, result.Error());
}

/// @brief call GetCurrentFileSize, file does not exist
TEST_F(file_storage_impl_UT, GetCurrentFileSize_IntegrityCorrupted)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(file_storage::FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->GetCurrentFileSize("key");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kIntegrityCorrupted, result.Error());
}

/// @brief call GetCurrentFileSize, file does not exist
TEST_F(file_storage_impl_UT, GetCurrentFileSize_PhysicalStorageFailure)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(file_storage::FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->GetCurrentFileSize("key");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief call GetCurrentFileSize, return filesize
TEST_F(file_storage_impl_UT, GetCurrentFileSize_Success)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(file_storage::FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(4711ULL)));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    // Check
    auto result = fsImpl->GetCurrentFileSize("key");
    ASSERT_TRUE(result);
    EXPECT_EQ(4711ULL, result.Value());
}

/// @brief test for GetFileInfo success
TEST_F(file_storage_impl_UT, GetFileInfoFile_Success)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).Times(2).WillOnce(Invoke(StatReturnDir)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, forceAtimeUpdate(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    file_storage::FileStateInfo::FileStatesInfo fileStateInfo;
    EXPECT_CALL(*mockFileStateInfoPtr, getFileStateInfo(_)).WillOnce(Return(file_storage::FileStateInfo::FileStatesInfo()));

    // Check
    auto result = fsImpl->GetFileInfo("");
    ASSERT_TRUE(result);
}

/// @brief test for GetFileInfo stat fails
TEST_F(file_storage_impl_UT, GetFileInfoFileNotExists)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).Times(1).WillOnce(Return(-1));

    // Check
    auto result = fsImpl->GetFileInfo("");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kFileNotFound, result.Error());
}

/// @brief test for GetFileInfo stat masterFile fails
TEST_F(file_storage_impl_UT, GetFileInfoStatFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).Times(2).WillOnce(Invoke(StatReturnDir)).WillOnce(Return(-1));
    EXPECT_CALL(*mockFileSystemHelperPtr, forceAtimeUpdate(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Check
    auto result = fsImpl->GetFileInfo("");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief test for GetFileInfo forceAtimeUpdate fails
TEST_F(file_storage_impl_UT, GetFileInfoForceAtimeUpdateFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnDir));
    EXPECT_CALL(*mockFileSystemHelperPtr, forceAtimeUpdate(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kPhysicalStorageFailure)));

    // Check
    auto result = fsImpl->GetFileInfo("");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kPhysicalStorageFailure, result.Error());
}

/// @brief test for GetFileInfo getFileStateInfo fails
TEST_F(file_storage_impl_UT, GetFileInfoGetFileStateInfoFails)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).Times(2).WillOnce(Invoke(StatReturnDir)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, forceAtimeUpdate(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, getFileStateInfo(_))
        .WillOnce(Return(ara::core::Result<FileStateInfo::FileStatesInfo>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = fsImpl->GetFileInfo("");
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kIntegrityCorrupted, result.Error());
}

/// @brief test for "GetCurrentFileStorageSize"
TEST_F(file_storage_impl_UT, GetCurrentFileStorageSize)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockSizeObserverPtr, getStorageSize()).WillOnce(Return(4489U));

    // Check
    auto result = fsImpl->GetCurrentFileStorageSize();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 4489U);
}

/// @brief test for reserveStorage reserveStorage fails
TEST_F(file_storage_impl_UT, reserveStorage_reserveStorageFailure)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = fsImpl->reserveStorage(0U);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test for reserveStorage success
TEST_F(file_storage_impl_UT, reserveStorage_reserveStorage_success)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));

    // Check
    auto result = fsImpl->reserveStorage(0U);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 0U);
}

/// @brief test for confirmReservedStorage bool fails
TEST_F(file_storage_impl_UT, confirmReservedStorage_boolFailure)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));

    // Check
    auto result = fsImpl->confirmReservedStorage(0U, false);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test for confirmReservedStorage bool success
TEST_F(file_storage_impl_UT, confirmReservedStorage_bool_success)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));

    // Check
    auto result = fsImpl->confirmReservedStorage(0U, true);
    ASSERT_TRUE(result);
}

/// @brief test for confirmReservedStorage ara fails
TEST_F(file_storage_impl_UT, confirmReservedStorage_araFailure)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));

    // Check
    auto result = fsImpl->confirmReservedStorage(0U, ara::core::Result<void>::FromError(PerErrc::kExtInternal));
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test for confirmReservedStorage ara success
TEST_F(file_storage_impl_UT, confirmReservedStorage_ara_confirmFailure)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = fsImpl->confirmReservedStorage(0U, ara::core::Result<void>::FromValue());
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test for confirmReservedStorage ara success
TEST_F(file_storage_impl_UT, confirmReservedStorage_ara_success)
{
    // Objects
    auto fsImpl = ConstructValidTestObject();

    // Expectations
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));

    // Check
    auto result = fsImpl->confirmReservedStorage(0U, ara::core::Result<void>::FromValue());
    ASSERT_TRUE(result);
}

/// @brief test for calculateFileGroupSizeFromInitialFile ara failed for
/// arithmetic overflow
TEST_F(file_storage_impl_UT, calculateFileGroupSizeFromInitialFileArithmeticOverflow)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(2000ULL)));

    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow)));

    auto result = FileStorageImpl::calculateFileGroupSizeFromInitialFile("test", 1U, true);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief test for calculateFileGroupSizeFromInitialFile ara failed for total
/// size calculate overflow
TEST_F(file_storage_impl_UT, calculateFileGroupSizeFromInitialFileTotalSizeOverflow)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(2000ULL)));

    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(Result<uint64_t>::FromValue(static_cast<uint64_t>(std::numeric_limits<uint64_t>::max()))));

    auto result = FileStorageImpl::calculateFileGroupSizeFromInitialFile("test", 1U, true);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief test verifyOpenMode returns false for invalid combinations
TEST_F(file_storage_impl_UT, verifyOpenMode)
{
    using ara::per::OpenMode;

    // all possible OpenMode combinations
    OpenMode openModes[] { // 1
                           OpenMode::kAtTheBeginning,
                           OpenMode::kAtTheEnd,
                           OpenMode::kTruncate,
                           OpenMode::kAppend,
                           // 2
                           OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd,
                           OpenMode::kAtTheBeginning | OpenMode::kTruncate,
                           OpenMode::kAtTheBeginning | OpenMode::kAppend,
                           OpenMode::kAtTheEnd | OpenMode::kTruncate,
                           OpenMode::kAtTheEnd | OpenMode::kAppend,
                           OpenMode::kTruncate | OpenMode::kAppend,
                           // 3
                           OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd | OpenMode::kTruncate,
                           OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd | OpenMode::kAppend,
                           OpenMode::kAtTheBeginning | OpenMode::kTruncate | OpenMode::kAppend,
                           OpenMode::kAtTheEnd | OpenMode::kTruncate | OpenMode::kAppend,
                           // 4
                           OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd | OpenMode::kTruncate | OpenMode::kAppend
    };

    // check all combinations
    for (OpenMode om : openModes)
    {
        // invalid if combining kAtTheEnd with kAtTheBeginning or kTruncate
        if (static_cast<bool>(om & OpenMode::kAtTheEnd) &&
            (static_cast<bool>(om & OpenMode::kAtTheBeginning) || static_cast<bool>(om & OpenMode::kTruncate)))
        {
            EXPECT_FALSE(FileStorageImpl::verifyOpenMode(om));
        }
        else
        {
            EXPECT_TRUE(FileStorageImpl::verifyOpenMode(om));
        }
    }
}

/// @brief Test fixture to verify that File Storage API aborts if ara::per is
/// not initialized
class FileStorageImpl_Abort_F : public ::testing::Test
{
protected:
    /// @brief Constructor
    FileStorageImpl_Abort_F() noexcept
    {
        mockPersistencyHelper = new MockPersistencyHelper();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockPerElementHelperPtr = new MockPerElementHelper();

        StringView dummyUri { "dummyUri" };
        EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris())
            .WillOnce(Return(Span<const ara::core::StringView>(&dummyUri, 1)));
        EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(utils::pmr::String("dummyPath/user_data")));

        auto sizeObserver = std::shared_ptr<SizeObserver>();
        file_storage_ = std::make_unique<FileStorageImpl>(
            config::FileStorage { utils::mocked }, std::make_shared<FileStateInfo>("", sizeObserver), sizeObserver);
    }

    /// @brief Destructor
    ~FileStorageImpl_Abort_F() noexcept
    {
        delete mockPersistencyHelper;
        mockConfigFileStoragePtr.reset();
        delete mockPerElementHelperPtr;
    }

    FileStorageImpl_Abort_F(const FileStorageImpl_Abort_F&) noexcept = delete;
    FileStorageImpl_Abort_F(FileStorageImpl_Abort_F&&) noexcept = delete;
    FileStorageImpl_Abort_F&
    operator=(const FileStorageImpl_Abort_F&) noexcept = delete;
    FileStorageImpl_Abort_F&
    operator=(FileStorageImpl_Abort_F&&) noexcept = delete;

protected:
    std::unique_ptr<FileStorageImpl> file_storage_;
};

/// @brief  Verify that OpenFileReadWrite() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, OpenFileReadWriteAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->OpenFileReadWrite("file");
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that OpenFileReadOnly() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, OpenFileReadOnlyAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->OpenFileReadOnly("file");
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that OpenFileWriteOnly() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, OpenFileWriteOnlyAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->OpenFileWriteOnly("file");
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that OpenFileReadWrite() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, OpenFileReadWriteWithModeAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->OpenFileReadWrite("file", ara::per::OpenMode::kAtTheBeginning);
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that OpenFileReadOnly() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, OpenFileReadOnlyWithModeAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->OpenFileReadOnly("file", ara::per::OpenMode::kAtTheBeginning);
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that OpenFileWriteOnly() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, OpenFileWriteOnlyWithModeAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->OpenFileWriteOnly("file", ara::per::OpenMode::kAtTheBeginning);
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that RecoverFile() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, RecoverFileAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->RecoverFile("name");
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that GetAllFileNames() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, GetAllFileNamesAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->GetAllFileNames();
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that DeleteFile() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, DeleteFileAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->DeleteFile("file");
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that FileExists() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, FileExistsAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->FileExists("file");
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that ResetFile() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, ResetFileAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->ResetFile("file");
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that GetCurrentFileSize() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, GetCurrentFileSizeAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->GetCurrentFileSize("name");
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that GetFileInfo() aborts if ara::per not initialized
TEST_F(FileStorageImpl_Abort_F, GetFileInfoAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->GetFileInfo("name");
    } };
    EXPECT_DEATH(Operation(), ".*");
}

/// @brief  Verify that GetCurrentFileStorageSize() aborts if ara::per not
/// initialized
TEST_F(FileStorageImpl_Abort_F, GetCurrentFileStorageSizeAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto Operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        file_storage_->GetCurrentFileStorageSize();
    } };
    EXPECT_DEATH(Operation(), ".*");
}

}  // namespace file_storage_impl_ut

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
