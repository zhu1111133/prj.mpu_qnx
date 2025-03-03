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
using ::testing::Invoke;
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
#include "utils/posix_filehandler.cpp"
#include "tests/mocks/unmock_posix.h"
// clang-format on

#include "pipeline/idriver.h"

#include "tests/mocks/mock_logging.h"

using utils::ExtnOpenMode;

using namespace ara::per;

template <bool success>
#if defined(__GLIBC__)
char*
mockStrerror(int errnum, char* buf, size_t buflen)
#else
int
mockStrerror(int errnum, char* buf, size_t buflen)
#endif
{
    (void)errnum;
    (void)buflen;

    if (success)
    {
        strcat(buf, "Dummy error message");
    }
    else
    {
        strcat(buf, "Unknown error ");
        strcat(buf, ara::core::to_string(errno).c_str());
    }

#if defined(__GLIBC__)
    return buf;
#else
    return success ? 0 : EINVAL;
#endif
}

class PosixFileHandler_UT : public ::testing::Test
{
public:
    // Object under test
    utils::PosixFileHandler* m_objectUnderTest;

    static void
    SetUpTestSuite()
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
        // Initialise the POSIX mocker
        mock_posix = new MockPosix();
    }

    static void
    TearDownTestSuite()
    {
        delete mock_posix;
        mock_posix = nullptr;
        GLOBAL_MEM::get().deinitialize();
    }

    void
    SetUp() override
    {
        m_objectUnderTest = new utils::PosixFileHandler();
    }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(mock_posix);
        delete m_objectUnderTest;
    }
};

namespace posx_file_ut
{

/// @brief Unit Tests of the Posix File Handler class implementation
///
/// @page PosxFileUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PosxFile_UT
///      :id: TS_UT_POSXFILE
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Posix File Handler Framework implementation together with its functions are tested.
///
/// @endverbatim
/// @}

/// Constructor ///
TEST_F(PosixFileHandler_UT, parametrizedConstructor)
{
    EXPECT_CALL(*mock_posix, Open(_, _, _)).WillOnce(Return(1));

    utils::PosixFileHandler testObject("/test/path", ExtnOpenMode::kAtTheBeginning);
}

/// Destructor ///

/// @brief Destructor calls close if there's an open file descriptor
TEST_F(PosixFileHandler_UT, destructor)
{
    utils::PosixFileHandler* testObject = new utils::PosixFileHandler();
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
    EXPECT_CALL(*mock_posix, Strerror_r(_, _, _)).WillOnce(Invoke(mockStrerror<false>));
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
    EXPECT_CALL(*mock_posix, Strerror_r(_, _, _)).WillOnce(Invoke(mockStrerror<false>));
    errno = EBADF;

    // Run
    auto result = m_objectUnderTest->Close();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
    EXPECT_EQ(m_objectUnderTest->m_fd, 1);
}

/// Read ///

/// @brief Read succeeds
TEST_F(PosixFileHandler_UT, read_char_success)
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
TEST_F(PosixFileHandler_UT, read_char_failsNoValidFd)
{
    char buf[9];
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Read(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Read fails because the POSIX read() fails
TEST_F(PosixFileHandler_UT, read_char_posixReadFails)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // read() fails, errno set to EIO
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Strerror_r(_, _, _)).WillOnce(Invoke(mockStrerror<false>));
    errno = EIO;

    // Run
    char buf[9];
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Read(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief Read succeeds
TEST_F(PosixFileHandler_UT, read_uint8_success)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(9));

    // Run
    uint8_t buf[9];
    ara::core::Span<uint8_t> s { buf, 9 };
    auto result = m_objectUnderTest->Read(s);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), std::uint32_t(9));
}

/// @brief Read fails because the object has no open file descriptor
TEST_F(PosixFileHandler_UT, read_uint8_failsNoValidFd)
{
    uint8_t buf[9];
    ara::core::Span<uint8_t> s { buf, 9 };
    auto result = m_objectUnderTest->Read(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Read fails because the POSIX read() fails
TEST_F(PosixFileHandler_UT, read_uint8_posixReadFails)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // read() fails, errno set to EIO
    EXPECT_CALL(*mock_posix, Read(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Strerror_r(_, _, _)).WillOnce(Invoke(mockStrerror<false>));
    errno = EIO;

    // Run
    uint8_t buf[9];
    ara::core::Span<uint8_t> s { buf, 9 };
    auto result = m_objectUnderTest->Read(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// Write ///

/// @brief Write succeeds
TEST_F(PosixFileHandler_UT, write_char_success)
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
TEST_F(PosixFileHandler_UT, write_char_failsNoValidFd)
{
    char buf[9] = "mocktext";
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Write(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Write fails because the POSIX write() fails
TEST_F(PosixFileHandler_UT, write_char_posixWriteFails)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // write() fails, errno set to EIO
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Strerror_r(_, _, _)).WillOnce(Invoke(mockStrerror<false>));
    errno = ENOSPC;

    // Run
    char buf[9] = "mocktext";
    ara::core::Span<char> s { buf, 9 };
    auto result = m_objectUnderTest->Write(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kOutOfStorageSpace);
}

/// @brief Write fails because the POSIX write() fails to write the full buffer
TEST_F(PosixFileHandler_UT, write_char_posixWritePartialFail)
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

/// @brief Write succeeds
TEST_F(PosixFileHandler_UT, write_uint8_success)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(9));

    // Run
    char buf[9] = "mocktext";
    ara::core::Span<uint8_t> s { reinterpret_cast<uint8_t*>(buf), 9 };
    auto result = m_objectUnderTest->Write(s);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), std::uint32_t(9));
}

/// @brief Write fails because the object has no open file descriptor
TEST_F(PosixFileHandler_UT, write_uint8_failsNoValidFd)
{
    char buf[9] = "mocktext";
    ara::core::Span<uint8_t> s { reinterpret_cast<uint8_t*>(buf), 9 };
    auto result = m_objectUnderTest->Write(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Write fails because the POSIX write() fails
TEST_F(PosixFileHandler_UT, write_uint8_posixWriteFails)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // write() fails, errno set to EIO
    EXPECT_CALL(*mock_posix, Write(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(*mock_posix, Strerror_r(_, _, _)).WillOnce(Invoke(mockStrerror<false>));
    errno = ENOSPC;

    // Run
    char buf[9] = "mocktext";
    ara::core::Span<uint8_t> s { reinterpret_cast<uint8_t*>(buf), 9 };
    auto result = m_objectUnderTest->Write(s);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kOutOfStorageSpace);
}

/// @brief Write fails because the POSIX write() fails to write the full buffer
TEST_F(PosixFileHandler_UT, write_uint8_posixWritePartialFail)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // write() only writes 4 bytes of a 9 byte buffer
    EXPECT_CALL(*mock_posix, Write(_, _, 9)).WillOnce(Return(4));

    // Run
    char buf[9] = "mocktext";
    ara::core::Span<uint8_t> s { reinterpret_cast<uint8_t*>(buf), 9 };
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
    auto result = m_objectUnderTest->Seek(utils::IFileHandler::Origin::kBeginning, 10);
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
    auto result = m_objectUnderTest->Seek(utils::IFileHandler::Origin::kCurrent, 10);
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
    auto result = m_objectUnderTest->Seek(utils::IFileHandler::Origin::kEnd, -10);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), std::uint64_t(0));
}

/// @brief Seek fails because the object has no open file descriptor
TEST_F(PosixFileHandler_UT, seek_failsNoValidFd)
{
    auto result = m_objectUnderTest->Seek(utils::IFileHandler::Origin::kBeginning, 0);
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
    EXPECT_CALL(*mock_posix, Strerror_r(_, _, _)).WillOnce(Invoke(mockStrerror<false>));
    errno = EBADF;

    // Run
    auto result = m_objectUnderTest->Seek(utils::IFileHandler::Origin::kBeginning, 8);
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
    EXPECT_CALL(*mock_posix, Strerror_r(_, _, _)).WillOnce(Invoke(mockStrerror<false>));
    errno = EBADF;

    // Run
    auto result = m_objectUnderTest->Flush();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Flush succeeds after EINTR
TEST_F(PosixFileHandler_UT, flush_posixFsyncEINTRSuccess)
{
    // Set the object's fd to mimic an already opened file descriptor
    m_objectUnderTest->m_fd = 1;

    // fsync() fails, errno set to EBADF
    EXPECT_CALL(*mock_posix, Fsync(_)).WillOnce(Return(-1)).WillOnce(Return(0));
    errno = EINTR;

    // Run
    auto result = m_objectUnderTest->Flush();
    ASSERT_TRUE(result);

}

/// ConvertErrnoToAraPerError ///

// Use parametrized testing, which requires using a separate test fixture
class PosixFileHandler_UT_P1 : public ::testing::TestWithParam<std::pair<int, ara::core::ErrorCode>>
{
protected:
    utils::PosixFileHandler m_objectUnderTest;
};

TEST_P(PosixFileHandler_UT_P1, ErrorConversion)
{
    std::pair<int, ara::core::ErrorCode> params = GetParam();
    errno = params.first;
    ASSERT_EQ(m_objectUnderTest.ConvertErrnoToAraPerError(), params.second);
}

#ifndef DOXYGEN_SHOULD_SKIP_THIS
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
#endif

/// ConvertToPosixOpenFlags ///

// Use parametrized testing, which requires using a separate test fixture
class PosixFileHandler_UT_P2 : public ::testing::TestWithParam<std::pair<ExtnOpenMode, int>>
{
protected:
    utils::PosixFileHandler m_objectUnderTest;
};

TEST_P(PosixFileHandler_UT_P2, openFlagConversion)
{
    std::pair<ExtnOpenMode, int> params = GetParam();

    ASSERT_EQ(m_objectUnderTest.ConvertToPosixOpenFlags(params.first), params.second);
}

#ifndef DOXYGEN_SHOULD_SKIP_THIS
// ::testing::Values contains ExtnOpenMode - int flag pairs to determine expected results for the conversion
INSTANTIATE_TEST_SUITE_P(
    convertToPosixOpenFlags,
    PosixFileHandler_UT_P2,
    ::testing::Values(std::pair<ExtnOpenMode, int>({ ExtnOpenMode::kExtnIn, O_RDONLY }),
                      std::pair<ExtnOpenMode, int>({ ExtnOpenMode::kExtnOut, O_WRONLY }),
                      std::pair<ExtnOpenMode, int>({ ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn, O_RDWR }),
                      std::pair<ExtnOpenMode, int>({ ExtnOpenMode::kAppend, O_RDONLY | O_APPEND }),
                      std::pair<ExtnOpenMode, int>({ ExtnOpenMode::kTruncate, O_RDONLY | O_TRUNC })));
#endif
/// ErrnoToStr ///

/// @brief ErrnoToStr where strerror_r returns an unknown error
TEST_F(PosixFileHandler_UT, ErrnoToStrUnknownError)
{
    errno = 500;  // set errno to an unknown error number
    EXPECT_CALL(*mock_posix, Strerror_r(500, _, _)).WillOnce(Invoke(mockStrerror<false>));
    auto result = m_objectUnderTest->ErrnoToStr();

    // Check that the resulting error string contains "Unknown error"
    EXPECT_TRUE(result.find("Unknown error") != ara::core::String::npos);
}

/// @brief ErrnoToStr success
TEST_F(PosixFileHandler_UT, ErrnoToStrSuccess)
{
    errno = ENOENT;  // set errno to a known error number
    EXPECT_CALL(*mock_posix, Strerror_r(ENOENT, _, _)).WillOnce(Invoke(mockStrerror<true>));
    auto result = m_objectUnderTest->ErrnoToStr();

    // Check that the resulting error string contains the dummy success message
    EXPECT_TRUE(result.find("Dummy error message") != ara::core::String::npos);
}

}  //namespace posx_file_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
