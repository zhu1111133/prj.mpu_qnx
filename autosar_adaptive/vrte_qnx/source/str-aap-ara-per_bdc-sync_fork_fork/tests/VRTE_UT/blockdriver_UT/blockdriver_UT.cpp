/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "tests/mocks/utils/mock_posix_filehandler.h"
#include "tests/mocks/utils/mock_work_transaction.h"
#include "utils/global_constants.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/pmr/memory_resource.h"
#include "ara/core/pmr/safe_memory_resource.h"

#include "tests/common/PersistencyElementSetup.h"

#include "tests/mocks/mock_lock_guard.h"
#include "tests/mocks/mock_logging.h"

#include <glob.h>

#include <mutex>

// stub for stoi exception test
std::exception_ptr stoi_exception = nullptr;

namespace std
{
int
mock_stoi(const string& str)
{
    if (stoi_exception != nullptr)
    {
        rethrow_exception(stoi_exception);
    }
    else
    {
        return stoi(str);
    }
}
}  // namespace std

/// @brief replacment struct for "stat"

/// must be defined because function "stat" and the struct "stat" are both
/// replaced by macro
struct MockStat
{
    mode_t st_mode;
};

/// @brief mock for File IO

/// this are not exported into a header because this is only a solution for this UT
class MockFileIO
{
public:
    MOCK_METHOD2(StatCall, int(const char* pathname, struct MockStat* statbuf));
    MOCK_METHOD0(GlobReturns, int());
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

/// possible results for "glob"
const char* globPaths1[1] = { "0" };
const char* globPaths2[2] = { "1", "2" };
const char* globPaths3[1] = { "a" };

/// @brief Mock replacement for "glob"
extern "C" int
MockGlob(const char*, int, int (*)(const char*, int), glob_t* pglob)
{
    memset(pglob, 0, sizeof(glob_t));
    switch (mockFileIOPtr->GlobReturns())
    {
        case 0:
            pglob->gl_pathc = 0;
            pglob->gl_pathv = nullptr;
            return 0;
        case 1:
            pglob->gl_pathc = sizeof(globPaths1) / sizeof(char*);
            pglob->gl_pathv = (char**)(globPaths1);
            return 0;
        case 2:
            pglob->gl_pathc = sizeof(globPaths2) / sizeof(char*);
            pglob->gl_pathv = (char**)(globPaths2);
            return 0;
        case 3:
            pglob->gl_pathc = sizeof(globPaths3) / sizeof(char*);
            pglob->gl_pathv = (char**)(globPaths3);
            return 0;
        default:
            return -1;
    }
}

extern "C" void
MockGlobfree(glob_t*)
{ }

#define private public
#define protected public
#define lock_guard LockGuardOverride
#define stat MockStat
#define glob MockGlob
#define globfree MockGlobfree
#define stoi mock_stoi
#include "pipeline/blockdriver.cpp"
#undef stat
#undef glob
#undef globfree
#undef lock_guard
#undef private
#undef protected
#include "pipeline/idriver.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <chrono>
#include <thread>

using ara::per::OpenMode;
using ara::per::PerErrc;
using ara::per::PerErrorDomain;

using pipeline::CBlockDriver;
using utils::ExtnOpenMode;
using utils::WorkTransaction;

using ::testing::_;
using ::testing::An;
using ::testing::InSequence;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

static int
StatReturnFailure(const char*, struct MockStat* statbuf)
{
    memset(statbuf, 0, sizeof(struct MockStat));
    return -1;
}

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

// supress disk IO

extern "C" void
sync()
{ }

class CBlockDriverTest : public ::testing::Test
{
public:
    ara::core::pmr::polymorphic_allocator<void> allocator;

protected:
    static void
    SetUpTestSuite()
    {
        ara::core::pmr::safe_memory_resource memoryResource { utils::GlobalConstants::PAGE_SIZE * 120U };
        ara::core::pmr::polymorphic_allocator<void> allocator { &memoryResource };
        mockWorkTransactionPtr = new MockWorkTransaction();
        mockPosixFileHandlerPtr = new MockPosixFileHandler();
        mockFileIOPtr = new MockFileIO();
    }

    static void
    TearDownTestSuite()
    {
        delete mockWorkTransactionPtr;
        delete mockPosixFileHandlerPtr;
        delete mockFileIOPtr;
    }

    void
    SetUp() override
    {
        LockGuardFunctionPointer = nullptr;
        LockGuardFunctionArg = nullptr;
    }

    virtual void
    TearDown()
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockWorkTransactionPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPosixFileHandlerPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileIOPtr));
    }
};

namespace block_drive_ut
{

/// @brief Unit tests for BlockDrive

/// @page BlockDriveUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BlockDrive_UT
///      :id: TS_UT_BLOCK_DRIVE
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal:**
///
///  Block Drive implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

/// @brief open not called before but init fails
TEST_F(CBlockDriverTest, openInitFails)
{
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(false));
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    auto check = testobj.open();
    ASSERT_FALSE(check);
    ASSERT_EQ(check.Error().Value(), static_cast<PerErrorDomain::CodeType>(PerErrc::kStorageNotFound));
}

/// @brief open not called before, success
TEST_F(CBlockDriverTest, openSuccess)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    auto check = testobj.open();
    ASSERT_TRUE(check);
}

/// @brief open was called before
TEST_F(CBlockDriverTest, openRunsBefore)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    testobj.m_isOpen = true;
    auto check = testobj.open();
    ASSERT_TRUE(check);
}

/// @brief open was called before
TEST_F(CBlockDriverTest, openRunsWithRaiseCondition)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    testobj.m_isOpen = false;
    LockGuardFunctionPointer = [](void* arg) {
        auto driver = reinterpret_cast<CBlockDriver*>(arg);
        driver->m_isOpen = true;
    };
    LockGuardFunctionArg = reinterpret_cast<void*>(&testobj);
    auto check = testobj.open();
    ASSERT_TRUE(check);
}

/// @brief reopen
TEST_F(CBlockDriverTest, reopen)
{
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(false));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    std::unique_ptr<CBlockDriver> testobj = std::make_unique<CBlockDriver>(pathname, openMode, allocator);
    auto check = testobj->reopen(openMode);
    ASSERT_FALSE(check);
    ASSERT_EQ(check.Error().Value(), static_cast<PerErrorDomain::CodeType>(PerErrc::kStorageNotFound));
}

//// @brief init read only all ok
TEST_F(CBlockDriverTest, initROSuccess)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, RecoverFailed()).WillOnce(Return(true));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    auto check = testobj.init();
    ASSERT_TRUE(check);
}

/// @brief init read only RecoverFailed fails
TEST_F(CBlockDriverTest, initRORecoverFailedFails)
{
    EXPECT_CALL(*mockWorkTransactionPtr, RecoverFailed()).WillOnce(Return(false));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    auto check = testobj.init();
    ASSERT_FALSE(check);
}

/// @brief init all ok
TEST_F(CBlockDriverTest, initSuccess)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnIn | ExtnOpenMode::kExtnOut;
    CBlockDriver testobj(pathname, openMode, allocator);
    auto check = testobj.init();
    ASSERT_TRUE(check);
}

/// @brief init all ok. but "glob" return empty file list
TEST_F(CBlockDriverTest, initSuccessEmptyGlob)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(0));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    auto check = testobj.init();
    ASSERT_TRUE(check);
}

/// @brief init all ok
TEST_F(CBlockDriverTest, initSuccessBadGlob)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(3));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    auto check = testobj.init();
    ASSERT_TRUE(check);
}

/// @brief init can't find "user_data" in file path
TEST_F(CBlockDriverTest, initInvalidFilePathFails)
{
    ara::core::StringView pathname("/invalidPath");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    auto check = testobj.init();
    ASSERT_FALSE(check);
}

/// @brief init transaction start fails
TEST_F(CBlockDriverTest, initTransactionStartFails)
{
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(false));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    auto check = testobj.init();
    ASSERT_FALSE(check);
}

/// @brief init work transaction exists
TEST_F(CBlockDriverTest, initWithWorkTransaction)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(2));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(4).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    testobj.m_transaction = std::make_unique<utils::WorkTransaction>("", "");
    auto check = testobj.init();
    ASSERT_TRUE(check);
}

/// @brief init master file not file "0"
TEST_F(CBlockDriverTest, initSuccessSearchForMaster)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(0)).WillOnce(Return(0));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(2));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    auto check = testobj.init();
    ASSERT_TRUE(check);
}

/// @brief init  master file not file "0", search only wrong
TEST_F(CBlockDriverTest, initSuccessSearchOnlyWrong)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(0)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(0));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(1).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    auto check = testobj.init();
    ASSERT_FALSE(check);
}

/// @brief init  master file not file "0", search fails
TEST_F(CBlockDriverTest, initSuccessSearchForFails)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(0)).WillOnce(Return(0));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(0));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    auto check = testobj.init();
    ASSERT_FALSE(check);
}

/// @brief init file name stoi invalid_argument exception fails
TEST_F(CBlockDriverTest, initStoiInvalidArgumentExceptionFails)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(0)).WillOnce(Return(0));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(2));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    stoi_exception = std::make_exception_ptr(std::invalid_argument("error"));
    auto check = testobj.init();
    stoi_exception = nullptr;
    ASSERT_FALSE(check);
}

/// @brief init file name stoi out_of_range exception fails
TEST_F(CBlockDriverTest, initStoiOutOfRangeExceptionFails)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(0)).WillOnce(Return(0));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(2));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    stoi_exception = std::make_exception_ptr(std::out_of_range("error"));
    auto check = testobj.init();
    stoi_exception = nullptr;
    ASSERT_FALSE(check);
}

/// @brief close Success
TEST_F(CBlockDriverTest, closeSuccess)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    auto check = testobj.close();
    ASSERT_TRUE(check);
}

/// @brief close Commit Fails
TEST_F(CBlockDriverTest, closeCommitFails)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(false));
    auto check = testobj.close();
    ASSERT_TRUE(check);
}

/// @brief close handler close fails
TEST_F(CBlockDriverTest, closeStreamCloseFails)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Close())
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    auto check = testobj.close();
    ASSERT_TRUE(check);
}

/// @brief normal read without failure
TEST_F(CBlockDriverTest, readSuccess)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(utils::IFileHandler::Origin::kBeginning, 0))
        .WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Read(An<ara::core::Span<uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(0U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));
    uint8_t block[256];
    auto check = testobj.read(0, block, 0U);
    ASSERT_TRUE(check);
}

/// @brief read, init fails
TEST_F(CBlockDriverTest, readInitFails)
{
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(false));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);

    uint8_t block[256];
    auto check = testobj.read(0, block, 0U);
    ASSERT_FALSE(check);
}

/// @brief normal read with failed filehandler seek()
TEST_F(CBlockDriverTest, readFailedSeek)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(utils::IFileHandler::Origin::kBeginning, 0))
        .WillOnce(Return(ara::core::Result<std::uint64_t>::FromError(PerErrc::kExtInternal)));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    uint8_t block[256];
    auto check = testobj.read(0, block, 0U);
    ASSERT_FALSE(check);
}

/// @brief normal read with failed call to the filehandler read()
TEST_F(CBlockDriverTest, readFailedRead)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(utils::IFileHandler::Origin::kBeginning, 0))
        .WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Read(An<ara::core::Span<uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromError(PerErrc::kExtInternal)));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    uint8_t block[256];
    auto check = testobj.read(0, block, 0U);
    ASSERT_FALSE(check);
}

/// @brief read with wrong index
TEST_F(CBlockDriverTest, readWrongIndex)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    uint8_t block[256];
    auto check = testobj.read(5, block, 0U);
    ASSERT_FALSE(check);
}

/// @brief normal write without failure
TEST_F(CBlockDriverTest, writeSuccess)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    uint8_t block[256];
    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(utils::IFileHandler::Origin::kBeginning, 0))
        .WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(static_cast<unsigned int>(sizeof(block)))));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto check = testobj.write(0, block, 0U, sizeof(block));
    ASSERT_TRUE(check);
}

/// @brief normal write to block with blockId 1 without failure
TEST_F(CBlockDriverTest, writeSuccessBlockId1)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    uint8_t block[256];
    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(utils::IFileHandler::Origin::kBeginning, 4096))
        .WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue(4096U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(static_cast<unsigned int>(sizeof(block)))));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto check = testobj.write(0, block, 1U, sizeof(block));
    ASSERT_TRUE(check);
}

/// @brief normal write for master file that is not found in file map
TEST_F(CBlockDriverTest, writeSuccessMissingMasterFile)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFailure))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFailure))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(2)).WillOnce(Return(2));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    uint8_t block[256];
    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(utils::IFileHandler::Origin::kBeginning, 0))
        .WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(static_cast<unsigned int>(sizeof(block)))));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(4).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto check = testobj.write(0, block, 0U, sizeof(block));
    ASSERT_TRUE(check);
}

/// @brief normal write for redundant file that is not found in file map
TEST_F(CBlockDriverTest, writeSuccessMissingRedundantFile)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(2)).WillOnce(Return(2));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    uint8_t block[256];
    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(utils::IFileHandler::Origin::kBeginning, 0))
        .WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(static_cast<unsigned int>(sizeof(block)))));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(5).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto check = testobj.write(3, block, 0U, sizeof(block));
    ASSERT_TRUE(check);
}

/// @brief normal write for crc file that is not found in file map
TEST_F(CBlockDriverTest, writeSuccessMissingCrcFile)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFailure))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFailure));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    uint8_t block[256];
    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(utils::IFileHandler::Origin::kBeginning, 0))
        .WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(static_cast<unsigned int>(sizeof(block)))));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto check = testobj.write(-1, block, 0U, sizeof(block));
    ASSERT_TRUE(check);
}

/// @brief write, init fails
TEST_F(CBlockDriverTest, writeInitFails)
{
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(false));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);

    uint8_t block[256];
    auto check = testobj.write(0, block, 0U, sizeof(block));
    ASSERT_FALSE(check);
}

/// @brief write with handler seek failure
TEST_F(CBlockDriverTest, writeFailsSeek)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(_, _))
        .WillOnce(Return(ara::core::Result<std::uint64_t>::FromError(PerErrc::kExtInternal)));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    uint8_t block[256];
    auto check = testobj.write(0, block, 0U, sizeof(block));
    ASSERT_FALSE(check);
}

/// @brief write with handler write failure
TEST_F(CBlockDriverTest, writeFailsWrite)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(_, _)).WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromError(PerErrc::kExtInternal)));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    uint8_t block[256];
    auto check = testobj.write(0, block, 0U, sizeof(block));
    ASSERT_FALSE(check);
}

/// @brief write with handler flush failure
TEST_F(CBlockDriverTest, writeFailsFlush)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(_, _)).WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue(4096U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(4096U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush())
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    uint8_t block[256];
    auto check = testobj.write(0, block, 0U, sizeof(block));
    ASSERT_FALSE(check);
}

/// @brief sync success
TEST_F(CBlockDriverTest, syncSuccess)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mockWorkTransactionPtr, Flush()).WillOnce(Return(true));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto check = testobj.sync();
    ASSERT_TRUE(check);
}

/// @brief sync but transaction has nullptr
TEST_F(CBlockDriverTest, syncTransactionNullptr)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile)).WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.open());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    static_cast<void>(testobj.m_transaction.release());
    auto check = testobj.sync();
    ASSERT_TRUE(check);
}

/// @brief sync, init fails
TEST_F(CBlockDriverTest, syncInitFails)
{
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(false));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);

    auto check = testobj.sync();
    ASSERT_FALSE(check);
}

/// @brief sync, flush fails
TEST_F(CBlockDriverTest, syncFlushFails)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
    CBlockDriver testobj(pathname, openMode, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush())
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*mockWorkTransactionPtr, Flush()).WillOnce(Return(true));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto check = testobj.sync();
    ASSERT_TRUE(check);
}

/// @brief sync transaction flush fails
TEST_F(CBlockDriverTest, syncTransactionFlushFails)
{
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile))
        .WillOnce(Invoke(StatReturnFile));
    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1)).WillOnce(Return(1));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    ASSERT_TRUE(testobj.init());

    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mockWorkTransactionPtr, Flush()).WillOnce(Return(false));

    // Called by close() in destructor
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto check = testobj.sync();
    ASSERT_TRUE(check);
}

/// @brief tell success
TEST_F(CBlockDriverTest, tell)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    auto check = testobj.tell();
    ASSERT_TRUE(check);
    EXPECT_EQ(0U, check.Value());
}

/// @brief seek success
TEST_F(CBlockDriverTest, seek)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    auto check = testobj.seek(0U);
    ASSERT_TRUE(check);
}

/// @brief getFilesInfo 1 element success
TEST_F(CBlockDriverTest, getFilesInfoSuccess)
{
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(1).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    testobj.appendFile(0, "0");
    auto check = testobj.getFilesInfo();
    ASSERT_TRUE(check);
}

/// @brief getFilesInfo 0 element failure
TEST_F(CBlockDriverTest, getFilesInfoFailure)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    auto check = testobj.getFilesInfo();
    ASSERT_FALSE(check);
}

/// @brief getFileName success
TEST_F(CBlockDriverTest, getFileNameSuccess)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    auto check = testobj.getFileName("dir/file");
    EXPECT_EQ("file", check);
}

/// @brief getFileName failure
TEST_F(CBlockDriverTest, getFileNameFailure)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    auto check = testobj.getFileName("");
    EXPECT_EQ("", check);
}

/// @brief fileExists called, "stat" works and returns a file
TEST_F(CBlockDriverTest, fileExistsSuccess)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnFile));
    auto check = testobj.fileExists("file");
    ASSERT_TRUE(check);
}

/// @brief fileExists called, "stat" works but returns a directory
TEST_F(CBlockDriverTest, fileExistsFoundDir)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Invoke(StatReturnDir));
    auto check = testobj.fileExists("file");
    ASSERT_FALSE(check);
}

/// @brief fileExists called, "stat" does not work
TEST_F(CBlockDriverTest, fileExistsNoFileOrDirectory)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);
    EXPECT_CALL(*mockFileIOPtr, StatCall(_, _)).WillOnce(Return(-1));
    auto check = testobj.fileExists("file");
    ASSERT_FALSE(check);
}

/// @brief getFileList call 0, 1, 2 objects and error
TEST_F(CBlockDriverTest, getFileList)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);

    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(0));
    auto check = testobj.getFileList("[0123456789]*");
    EXPECT_EQ(0U, check.size());

    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(1));
    check = testobj.getFileList("[0123456789]*");
    EXPECT_EQ(1U, check.size());

    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(2));
    check = testobj.getFileList("[0123456789]*");
    EXPECT_EQ(2U, check.size());

    EXPECT_CALL(*mockFileIOPtr, GlobReturns()).WillOnce(Return(-1));
    check = testobj.getFileList("[0123456789]*");
    EXPECT_EQ(0U, check.size());
}

/// @brief getPathName called
TEST_F(CBlockDriverTest, getPathName)
{
    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);

    auto check = testobj.getPathName();
    ASSERT_EQ(check, utils::pmr::String("/storage/user_data/testFile"));
}

/// @brief addDummyFile called with crc file index
TEST_F(CBlockDriverTest, addDummyFileCrcFile)
{
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(1).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);

    testobj.addDummyFile(-1);

    ASSERT_NE(testobj.m_fileMap.find(-1), testobj.m_fileMap.end());
}

/// @brief addDummyFile called with master file index
TEST_F(CBlockDriverTest, addDummyFileMasterFile)
{
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(1).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);

    testobj.addDummyFile(0);

    ASSERT_NE(testobj.m_fileMap.find(0), testobj.m_fileMap.end());
}

/// @brief addDummyFile called with redundant file index
TEST_F(CBlockDriverTest, addDummyFileRedundantFile)
{
    EXPECT_CALL(*mockPosixFileHandlerPtr, Close()).Times(1).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    ara::core::StringView pathname("/storage/user_data/testFile");
    CBlockDriver testobj(pathname, ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, allocator);

    testobj.addDummyFile(1);

    ASSERT_NE(testobj.m_fileMap.find(1), testobj.m_fileMap.end());
}

}  // namespace block_drive_ut

/// @brief generic main for tests
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
