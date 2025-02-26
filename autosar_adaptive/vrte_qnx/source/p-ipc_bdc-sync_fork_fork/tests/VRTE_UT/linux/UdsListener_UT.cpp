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
#include "UdsListener.cpp"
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
/// @defgroup UdsListener_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UdsListener_UT
///     :id: TS_UT_UdsListener
///     :status: accepted
///     :tests: SC_PIPC_LINUX
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of UdsListener.
///
///     **Test Design**
///
///         Construct a new UdsListener instance, call its methods, and check the results.
///
///     .. doxygengroup:: UdsListener_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class UdsListener_UT : public ::testing::Test
{
public:
    UdsListener_UT()
    {
        pipc::psx::mock::MockPsx = &psxMock;
    }

    ~UdsListener_UT()
    {
        // When UdsListener object is destructed, SocketBase destructor calls shutdown() and close().
        EXPECT_CALL(psxMock, shutdown(_, _)).WillRepeatedly(Return(0));
        EXPECT_CALL(psxMock, close(_)).WillRepeatedly(Return(0));
    }

    pipc::psx::mock::Mock_Psx psxMock;
    UdsListener udsListener;
};

/// @addtogroup UdsListener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call createSocket().**
///
/// **Test Steps**
///  1. Call createSocket() when m_socketFd already has updated.
///  2. Call createSocket() when socket() fails.
///  3. Call createSocket() when socket path is too long.
///  4. Call createSocket() when bind() fails.
///  5. Call createSocket() when chmod() fails.
///  6. Call createSocket() when listen() fails.
///  7. Call createSocket() when createSocket() is success.
///
/// **Expected Result**
///  1. createSocket() returns false when m_socketFd already has updated.
///  2. createSocket() returns false when socket() fails.
///  3. createSocket() returns false when socket path is too long.
///  4. createSocket() returns false when bind() fails.
///  5. createSocket() returns false when chmod() fails.
///  6. createSocket() returns false when listen() fails.
///  7. createSocket() returns true when createSocket() is success.
///
/// @endverbatim
TEST_F(UdsListener_UT, createSocket)
{
    // m_socketFd already has updated.
    udsListener.m_socketFd = 1;
    EXPECT_CALL(psxMock, socket(_, _, _)).Times(0);
    EXPECT_EQ(udsListener.createSocket(".", 0666U), false);

    // socket() fails.
    udsListener.m_socketFd = -1;
    EXPECT_CALL(psxMock, socket(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(psxMock, unlink(_)).Times(0);
    EXPECT_EQ(udsListener.createSocket(".", 0666U), false);

    // Socket path is too long.
    std::string path;
    path.resize(200, 'a');
    EXPECT_CALL(psxMock, socket(_, _, _)).WillRepeatedly(Return(1));
    EXPECT_CALL(psxMock, unlink(_)).Times(0);
    EXPECT_CALL(psxMock, shutdown(_, _)).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, close(_)).WillRepeatedly(Return(0));
    EXPECT_EQ(udsListener.createSocket(path.c_str(), 0666U), false);

    // bind() fails.
    EXPECT_CALL(psxMock, unlink(_)).WillRepeatedly(Return(1));
    EXPECT_CALL(psxMock, bind(_, _, _)).WillOnce(Return(-1));
    EXPECT_CALL(psxMock, listen(_, _)).Times(0);
    EXPECT_EQ(udsListener.createSocket(".", 0666U), false);

    // chmod() fails.
    EXPECT_CALL(psxMock, bind(_, _, _)).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, listen(_, _)).Times(0);
    EXPECT_EQ(udsListener.createSocket("invalid_path_name", 0666U), false);

    // listen() fails.
    EXPECT_CALL(psxMock, listen(_, _)).WillOnce(Return(-1));
    EXPECT_EQ(udsListener.createSocket(".", 0777U), false);

    // Success.
    EXPECT_CALL(psxMock, listen(_, _)).WillRepeatedly(Return(1));
    EXPECT_EQ(udsListener.createSocket(".", 0777U), true);
    EXPECT_EQ(udsListener.m_socketFd, 1);
}

/// @addtogroup UdsListener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call createSocket().**
///
/// **Test Steps**
///  1. Call acceptClient() when m_socketFd has initial value.
///  2. Call acceptClient() when m_socketFd already has updated.
///
/// **Expected Result**
///  1. acceptClient() returns 0.
///  2. acceptClient() returns the same value as the return value of accept().
///
/// @endverbatim
TEST_F(UdsListener_UT, acceptClient)
{
    // m_socketFd has initial value.
    udsListener.m_socketFd = -1;
    EXPECT_CALL(psxMock, accept(_, _, _)).Times(0);
    EXPECT_EQ(udsListener.acceptClient(), 0);

    // m_socketFd has updated.
    udsListener.m_socketFd = 1;
    EXPECT_CALL(psxMock, accept(_, _, _)).WillOnce(Return(2));
    EXPECT_EQ(udsListener.acceptClient(), 2);
}

} // namespace linux_ut
} // namespace test
