//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// mockins
#include "mockins/pipc/psx/Psx.hpp"

// Unit Under Test
#define private public
#define protected public
#include "UdsConnection.cpp"
#undef protected
#undef private

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace pipc;
using namespace lnx;
using namespace ::testing;

namespace test
{
namespace linux_ut
{
/// @defgroup UdsConnection_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UdsConnection_UT
///     :id: TS_UT_UdsConnection
///     :status: accepted
///     :tests: SC_PIPC_LINUX
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of UdsConnection.
///
///     **Test Design**
///
///         Construct a new UdsConnection instance, call its methods, and check the results.
///
///     .. doxygengroup:: UdsConnection_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class UdsConnection_UT : public ::testing::Test
{
public:
    UdsConnection_UT()
    {
        pipc::psx::mock::MockPsx = &psxMock;
    }

    ~UdsConnection_UT()
    {
        // When UdsConnection object is destructed, SocketBase destructor calls shutdown() and close().
        EXPECT_CALL(psxMock, shutdown(_, _)).WillRepeatedly(Return(0));
        EXPECT_CALL(psxMock, close(_)).WillRepeatedly(Return(0));
    }

    pipc::psx::mock::Mock_Psx psxMock;
    UdsConnection udsConnection;
};

/// @addtogroup UdsConnection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call connect() with socket path.**
///
/// **Test Steps**
///  1. Call connect() when m_socketFd already has updated.
///  2. Call connect() when socket() fails.
///  3. Call connect() when setsockopt() fails.
///  4. Call connect() when socket path is too long.
///  5. Call connect() when connect() fails.
///  6. Call connect() when connect() is success.
///
/// **Expected Result**
///  1. connect() returns kAlreadyInUse when m_socketFd already has updated.
///  2. connect() returns kGeneralError when socket() fails.
///  3. connect() returns kGeneralError when setsockopt() fails.
///  4. connect() returns kGeneralError when socket path is too long.
///  5. connect() returns kGeneralError when connect() fails.
///  6. connect() returns kOk when connect() is success.
///
/// @endverbatim
TEST_F(UdsConnection_UT, connect_with_socket_path)
{
    // m_socketFd already has updated.
    udsConnection.m_socketFd = 10;
    EXPECT_CALL(psxMock, socket(_, _, _)).Times(0);
    EXPECT_EQ(udsConnection.connect("."), ReturnCode::kAlreadyInUse);

    // socket() fails.
    udsConnection.m_socketFd = -1;
    EXPECT_CALL(psxMock, socket(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(psxMock, setsockopt(_, _, _, _, _)).Times(0);
    EXPECT_EQ(udsConnection.connect("."), ReturnCode::kGeneralError);

    // setsockopt() fails.
    EXPECT_CALL(psxMock, socket(_, _, _)).WillRepeatedly(Return(1));
    EXPECT_CALL(psxMock, setsockopt(_, _, _, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(psxMock, shutdown(_, _)).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, close(_)).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, connect(_, _, _)).Times(0);
    EXPECT_EQ(udsConnection.connect("."), ReturnCode::kGeneralError);

    // Socket path is too long.
    std::string path;
    path.resize(200, 'a');
    EXPECT_CALL(psxMock, setsockopt(_, _, _, _, _)).WillRepeatedly(Return(1));
    EXPECT_CALL(psxMock, connect(_, _, _)).Times(0);
    EXPECT_EQ(udsConnection.connect(path.c_str()), ReturnCode::kGeneralError);

    // connect() fails.
    EXPECT_CALL(psxMock, connect(_, _, _)).WillOnce(Return(-1));
    EXPECT_EQ(udsConnection.connect("."), ReturnCode::kGeneralError);

    // Success.
    EXPECT_CALL(psxMock, connect(_, _, _)).WillOnce(Return(0));
    EXPECT_EQ(udsConnection.connect("."), ReturnCode::kOk);
}

/// @addtogroup UdsConnection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call connect() with file descriptor.**
///
/// **Test Steps**
///  1. Call connect() when m_socketFd already has updated.
///  2. Call connect() when file descriptor is wrong.
///  3. Call connect() when connect() is success.
///
/// **Expected Result**
///  1. connect() returns kAlreadyInUse when m_socketFd already has updated.
///  2. connect() returns kInvalidInput when file descriptor is wrong.
///  3. connect() returns kOk when connect() is success.
///
/// @endverbatim
TEST_F(UdsConnection_UT, connect_with_file_descriptor)
{
    // m_socketFd already has updated.
    int fd                   = 10;
    udsConnection.m_socketFd = 10;
    EXPECT_EQ(udsConnection.connect(fd), ReturnCode::kAlreadyInUse);

    // file descriptor is wrong.
    fd                       = -1;
    udsConnection.m_socketFd = -1;
    EXPECT_EQ(udsConnection.connect(fd), ReturnCode::kInvalidInput);

    // Success.
    fd                       = 10;
    udsConnection.m_socketFd = -1;
    EXPECT_EQ(udsConnection.connect(fd), ReturnCode::kOk);
    EXPECT_EQ(udsConnection.m_socketFd, fd);
}

/// @addtogroup UdsConnection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call send().**
///
/// **Test Steps**
///  1. Call send() when m_socketFd has initial value.
///  2. Call send() when send() fails.
///  3. Call send() when the size of sending data is not correct.
///  4. Call send() when send() is success.
///
/// **Expected Result**
///  1. send() returns kNotConnected when m_socketFd has initial value.
///  2. send() returns kGeneralError when send() fails.
///  3. send() returns kGeneralError when the size of sending data is not correct.
///  4. send() returns kOk when send() is success.
///
/// @endverbatim
TEST_F(UdsConnection_UT, send)
{
    uint32_t sendData = 11U;

    // m_socketFd has initial value.
    udsConnection.m_socketFd = -1;
    EXPECT_CALL(psxMock, send(_, _, _, _)).Times(0);
    EXPECT_EQ(udsConnection.send(sendData), ReturnCode::kNotConnected);

    // send() fails.
    udsConnection.m_socketFd = 10;
    EXPECT_CALL(psxMock, send(_, _, _, _)).WillOnce(Return(-1));
    EXPECT_EQ(udsConnection.send(sendData), ReturnCode::kGeneralError);

    // The size of sending data is not correct.
    EXPECT_CALL(psxMock, send(_, _, _, _)).WillOnce(Return(1));
    EXPECT_EQ(udsConnection.send(sendData), ReturnCode::kGeneralError);

    // Success.
    EXPECT_CALL(psxMock, send(_, _, _, _)).WillOnce(Return(sizeof(uint32_t)));
    EXPECT_EQ(udsConnection.send(sendData), ReturnCode::kOk);
}

/// @addtogroup UdsConnection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call getPeerCredentials().**
///
/// **Test Steps**
///  1. Call getPeerCredentials() when m_socketFd has initial value.
///  2. Call getPeerCredentials() when getsockopt() fails.
///  3. Call getPeerCredentials() when getsockopt() is success.
///
/// **Expected Result**
///  1. getPeerCredentials() returns kNotConnected when m_socketFd has initial value.
///  2. getPeerCredentials() returns kGeneralError when getsockopt() fails.
///  3. getPeerCredentials() returns kOk when getsockopt() is success.
///
/// @endverbatim
TEST_F(UdsConnection_UT, getPeerCredentials)
{
    UdsPeerCredentials credentials;

    // m_socketFd has initial value.
    udsConnection.m_socketFd = -1;
    EXPECT_CALL(psxMock, getsockopt(_, _, _, _, _)).Times(0);
    EXPECT_EQ(udsConnection.getPeerCredentials(credentials), ReturnCode::kNotConnected);

    // getsockopt fails.
    udsConnection.m_socketFd = 10;
    EXPECT_CALL(psxMock, getsockopt(_, _, _, _, _)).WillOnce(Return(-1));
    EXPECT_EQ(udsConnection.getPeerCredentials(credentials), ReturnCode::kGeneralError);

    // Success.
    EXPECT_CALL(psxMock, getsockopt(_, _, _, _, _)).WillOnce(Return(1));
    EXPECT_EQ(udsConnection.getPeerCredentials(credentials), ReturnCode::kOk);
}

/// @addtogroup UdsConnection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call getPid().**
///
/// **Test Steps**
///  1. Call getPid().
///
/// **Expected Result**
///  1. getPid() returns correct pid.
///
/// @endverbatim
TEST_F(UdsConnection_UT, getPid)
{
    pid_t pid{10};
    udsConnection.pid_ = pid;
    EXPECT_EQ(udsConnection.getPid(), pid);
}

/// @addtogroup UdsConnection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call ErrnoToReturnCode().**
///
/// **Test Steps**
///  1. Call ErrnoToReturnCode() with EPERM.
///  2. Call ErrnoToReturnCode() with EACCES.
///  3. Call ErrnoToReturnCode() with ECONNREFUSED.
///  4. Call ErrnoToReturnCode() with 0.
///
/// **Expected Result**
///  1. ErrnoToReturnCode() with EPERM returns kPermissionDenied.
///  2. ErrnoToReturnCode() with EACCES returns kPermissionDenied.
///  3. ErrnoToReturnCode() with ECONNREFUSED returns kNotAvailable.
///  4. ErrnoToReturnCode() with 0 returns kGeneralError.
///
/// @endverbatim
TEST_F(UdsConnection_UT, ErrnoToReturnCode)
{
    EXPECT_EQ(udsConnection.ErrnoToReturnCode(EPERM), ReturnCode::kPermissionDenied);
    EXPECT_EQ(udsConnection.ErrnoToReturnCode(EACCES), ReturnCode::kPermissionDenied);
    EXPECT_EQ(udsConnection.ErrnoToReturnCode(ECONNREFUSED), ReturnCode::kNotAvailable);
    EXPECT_EQ(udsConnection.ErrnoToReturnCode(0), ReturnCode::kGeneralError);
}

} // namespace linux_ut
} // namespace test
