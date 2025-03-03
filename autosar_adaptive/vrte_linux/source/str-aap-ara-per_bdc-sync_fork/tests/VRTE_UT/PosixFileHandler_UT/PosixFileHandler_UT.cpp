//// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Mock;
using ::testing::Return;
using ::testing::SetArrayArgument;

// Include before mock_posix to avoid overwriting the idriver interface's function names (close, open, ...)
#include "pipeline/idriver.h"

// mock_posix redefines POSIX APIs to allow us to mock them with mock_posix. We need to include the cpp source file of
// the class under test in order for the changes to apply in the tested class. the overwrites need to then be undefined
// with unmock_posix to only affect the class under test.
#define private public
// clang-format off
#include "tests/mocks/mock_posix.h"
#include "pipeline/posix_filehandler.cpp"
#include "tests/mocks/unmock_posix.h"
// clang-format on

#include "pipeline/idriver.h"

#include "tests/mocks/mock_logging.h"

using pipeline::ExtnOpenMode;

using namespace ara::per;

class PosixFileHandler_UT : public ::testing::Test
{
public:
    // Object under test
    pipeline::PosixFileHandler* m_objectUnderTest;

    static void
    SetUpTestCase()
    {
        // Initialise the POSIX mocker
        mock_posix = new MockPosix();
    }

    static void
    TearDownTestCase()
    {
        delete mock_posix;
        mock_posix = nullptr;
    }

    void
    SetUp() override
    {
        m_objectUnderTest = new pipeline::PosixFileHandler();
    }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(mock_posix);
        delete m_objectUnderTest;
    }
};

/// Constructor ///
TEST_F(PosixFileHandler_UT, parametrizedConstructor)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));

    pipeline::PosixFileHandler testObject("/test/path", ExtnOpenMode::kAtTheBeginning);
}

/// Destructor ///

/// @brief Destructor calls close if there's an open file descriptor
TEST_F(PosixFileHandler_UT, destructor)
{
    pipeline::PosixFileHandler* testObject = new pipeline::PosixFileHandler();
    testObject->m_fd = 1;

    EXPECT_CALL(*mock_posix, Close(_)).WillOnce(Return(0));

    delete testObject;
}

/// Open ///

/// @brief Open succeeds
TEST_F(PosixFileHandler_UT, open_success)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));

    auto result = m_objectUnderTest->Open("/test/path", ExtnOpenMode::kAtTheBeginning);
    ASSERT_TRUE(result);
    EXPECT_EQ(m_objectUnderTest->m_fd, 1);
}

/// @brief Open fails because the object already has an open file
TEST_F(PosixFileHandler_UT, open_failsWithAlreadyOpenFd)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // Run
    auto result = m_objectUnderTest->Open("/test/path", ExtnOpenMode::kAtTheBeginning);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Open, POSIX open() fails
TEST_F(PosixFileHandler_UT, open_posixOpenFails)
{
    // open() fails, errno set to ENOSPC
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(-1));
    errno = ENOSPC;

    // Run
    auto result = m_objectUnderTest->Open("/test/path", ExtnOpenMode::kAtTheBeginning);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kOutOfStorageSpace);
    EXPECT_EQ(m_objectUnderTest->m_fd, -1);
}

/// Close ///

/// @brief Close succeeds
TEST_F(PosixFileHandler_UT, close_success)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    EXPECT_CALL(*mock_posix, Close(_)).WillOnce(Return(0));

    // Run
    auto result = m_objectUnderTest->Close();
    ASSERT_TRUE(result);
    EXPECT_EQ(m_objectUnderTest->m_fd, -1);
}

/// @brief Close fails because the object has no open file descriptor
TEST_F(PosixFileHandler_UT, close_failsNoValidFd)
{
    auto result = m_objectUnderTest->Close();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Close fails because the POSIX close() fails
TEST_F(PosixFileHandler_UT, close_posixCloseFails)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // close() fails, errno set to EBADF
    EXPECT_CALL(*mock_posix, Close(_)).WillOnce(Return(-1));
    errno = EBADF;

    // Run
    auto result = m_objectUnderTest->Close();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
    EXPECT_EQ(m_objectUnderTest->m_fd, 1);
}

/// Read ///

/// @brief Read succeeds
TEST_F(PosixFileHandler_UT, read_success)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(9));

    // Run
    char buf[9];
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Read(s);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), std::uint32_t(9));
}

/// @brief Read fails because the object has no open file descriptor
TEST_F(PosixFileHandler_UT, read_failsNoValidFd)
{
    char buf[9];
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Read(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Read fails because the POSIX read() fails
TEST_F(PosixFileHandler_UT, read_posixReadFails)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // read() fails, errno set to EIO
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(-1));
    errno = EIO;

    // Run
    char buf[9];
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Read(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// Write ///

/// @brief Write succeeds
TEST_F(PosixFileHandler_UT, write_success)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(9));

    // Run
    char buf[9] = "mocktext";
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Write(s);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), std::uint32_t(9));
}

/// @brief Write fails because the object has no open file descriptor
TEST_F(PosixFileHandler_UT, write_failsNoValidFd)
{
    char buf[9] = "mocktext";
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Write(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Write fails because the POSIX write() fails
TEST_F(PosixFileHandler_UT, write_posixWriteFails)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // write() fails, errno set to EIO
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(-1));
    errno = ENOSPC;

    // Run
    char buf[9] = "mocktext";
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Write(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kOutOfStorageSpace);
}

/// @brief Write fails because the POSIX write() fails to write the full buffer
TEST_F(PosixFileHandler_UT, write_posixWritePartialFail)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // write() only writes 4 bytes of a 9 byte buffer
    EXPECT_CALL(*mock_posix, Write(_, _, 9)).WillOnce(Return(4));

    // Run
    char buf[9] = "mocktext";
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Write(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kOutOfStorageSpace);
}

/// Seek ///

/// @brief Seek succeeds with origin kBeginning
TEST_F(PosixFileHandler_UT, seek_successOriginBeginning)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    EXPECT_CALL(*mock_posix, Lseek64(_, _, SEEK_SET)).WillOnce(Return(10));

    // Run
    auto result = m_objectUnderTest->Seek(pipeline::IFileHandler::Origin::kBeginning, 10);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), std::uint64_t(10));
}

/// @brief Seek succeeds with origin kCurrent
TEST_F(PosixFileHandler_UT, seek_successOriginCurrent)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    EXPECT_CALL(*mock_posix, Lseek64(_, _, SEEK_CUR)).WillOnce(Return(10));

    // Run
    auto result = m_objectUnderTest->Seek(pipeline::IFileHandler::Origin::kCurrent, 10);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), std::uint64_t(10));
}

/// @brief Seek succeeds with origin kEnd
TEST_F(PosixFileHandler_UT, seek_successOriginEnd)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    EXPECT_CALL(*mock_posix, Lseek64(_, _, SEEK_END)).WillOnce(Return(0));

    // Run
    auto result = m_objectUnderTest->Seek(pipeline::IFileHandler::Origin::kEnd, -10);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), std::uint64_t(0));
}

/// @brief Seek fails because the object has no open file descriptor
TEST_F(PosixFileHandler_UT, seek_failsNoValidFd)
{
    auto result = m_objectUnderTest->Seek(pipeline::IFileHandler::Origin::kBeginning, 0);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Seek fails because the POSIX seek() fails
TEST_F(PosixFileHandler_UT, seek_posixSeekFails)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // lseek64() fails, errno set to EBADF
    EXPECT_CALL(*mock_posix, Lseek64(_, _, _)).WillOnce(Return(-1));
    errno = EBADF;

    // Run
    auto result = m_objectUnderTest->Seek(pipeline::IFileHandler::Origin::kBeginning, 8);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// Flush ///

/// @brief Flush succeeds
TEST_F(PosixFileHandler_UT, flush_success)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    EXPECT_CALL(*mock_posix, Fsync(_)).WillOnce(Return(0));

    // Run
    auto result = m_objectUnderTest->Flush();
    ASSERT_TRUE(result);
}

/// @brief Flush fails because the object has no open file descriptor
TEST_F(PosixFileHandler_UT, flush_failsNoValidFd)
{
    auto result = m_objectUnderTest->Flush();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Flush fails because the POSIX flush() fails
TEST_F(PosixFileHandler_UT, flush_posixFsyncFails)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // fsync() fails, errno set to EBADF
    EXPECT_CALL(*mock_posix, Fsync(_)).WillOnce(Return(-1));
    errno = EBADF;

    // Run
    auto result = m_objectUnderTest->Flush();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// ConvertErrnoToAraPerError ///

// Use parametrized testing, which requires using a separate test fixture
class PosixFileHandler_UT_P1 : public ::testing::TestWithParam<std::pair<int, ara::core::ErrorCode>>
{
protected:
    pipeline::PosixFileHandler m_objectUnderTest;
};

TEST_P(PosixFileHandler_UT_P1, ErrorConversion)
{
    std::pair<int, ara::core::ErrorCode> params = GetParam();
    errno = params.first;
    ASSERT_EQ(m_objectUnderTest.ConvertErrnoToAraPerError(), params.second);
}

// ::testing::Values contains errno - PerErrc pairs to determine expected results for the conversion
INSTANTIATE_TEST_SUITE_P(
    convertErrnoToAraPerError,
    PosixFileHandler_UT_P1,
    ::testing::Values(std::pair<int, ara::core::ErrorCode>({ EIO, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ EACCES, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ EBUSY, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ EFBIG, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ EOVERFLOW, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ ENFILE, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ ENODEV, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ ENOTDIR, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ EROFS, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ EPERM, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ ETXTBSY, ara::per::PerErrc::kPhysicalStorageFailure }),
                      std::pair<int, ara::core::ErrorCode>({ ENOSPC, ara::per::PerErrc::kOutOfStorageSpace }),
                      std::pair<int, ara::core::ErrorCode>({ EDQUOT, ara::per::PerErrc::kOutOfStorageSpace }),
                      // All other errno values should return kExtInternal, only use one to verify
                      std::pair<int, ara::core::ErrorCode>({ EINVAL, PerErrc::kExtInternal })));

/// ConvertToPosixOpenFlags ///

// Use parametrized testing, which requires using a separate test fixture
class PosixFileHandler_UT_P2 : public ::testing::TestWithParam<std::pair<ExtnOpenMode, int>>
{
protected:
    pipeline::PosixFileHandler m_objectUnderTest;
};

TEST_P(PosixFileHandler_UT_P2, openFlagConversion)
{
    std::pair<ExtnOpenMode, int> params = GetParam();

    ASSERT_EQ(m_objectUnderTest.ConvertToPosixOpenFlags(params.first), params.second);
}

// ::testing::Values contains ExtnOpenMode - int flag pairs to determine expected results for the conversion
INSTANTIATE_TEST_SUITE_P(
    convertToPosixOpenFlags,
    PosixFileHandler_UT_P2,
    ::testing::Values(std::pair<ExtnOpenMode, int>({ ExtnOpenMode::kExtnIn, O_RDONLY }),
                      std::pair<ExtnOpenMode, int>({ ExtnOpenMode::kExtnOut, O_WRONLY }),
                      std::pair<ExtnOpenMode, int>({ ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, O_RDWR }),
                      std::pair<ExtnOpenMode, int>({ ExtnOpenMode::kAppend, O_RDONLY | O_APPEND }),
                      std::pair<ExtnOpenMode, int>({ ExtnOpenMode::kTruncate, O_RDONLY | O_TRUNC })));

/// ErrnoToStr ///

/// @brief Flush fails because the object has no open file descriptor
TEST_F(PosixFileHandler_UT, errnoToStrUnknownError)
{
    errno = INT_MAX;  // set errno to an unknown error number
    auto result = m_objectUnderTest->ErrnoToStr();
    EXPECT_TRUE(result.find("unknown errno") != ara::core::String::npos);
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
