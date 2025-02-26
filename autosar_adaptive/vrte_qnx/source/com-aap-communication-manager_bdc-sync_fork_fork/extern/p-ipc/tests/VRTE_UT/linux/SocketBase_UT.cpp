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
#include "SocketBase.cpp"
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

/// @defgroup SocketBase_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SocketBase_UT
///     :id: TS_UT_SocketBase
///     :status: accepted
///     :tests: SC_PIPC_LINUX
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of SocketBase.
///
///     **Test Design**
///
///         Construct a new SocketBase instance, call its methods, and check the results.
///
///     .. doxygengroup:: SocketBase_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class SocketBase_UT : public ::testing::Test
{
public:
    SocketBase_UT()
    {
        pipc::psx::mock::MockPsx = &psxMock;
    }

    ~SocketBase_UT()
    {
        // When SocketBase object is closed, SocketBase destructor calls shutdown() and close().
        EXPECT_CALL(psxMock, shutdown(_, _)).WillRepeatedly(Return(0));
        EXPECT_CALL(psxMock, close(_)).WillRepeatedly(Return(0));
    }

    pipc::psx::mock::Mock_Psx psxMock;
    SocketBase socketBase;
};

/// @addtogroup SocketBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get file descriptor by calling getFileDescriptor().**
///
/// **Test Steps**
///  1. Call getFileDescriptor().
///
/// **Expected Result**
///  1. The return value of getFileDescriptor() is correct.
///
/// @endverbatim
TEST_F(SocketBase_UT, getFileDescriptor)
{
    socketBase.m_socketFd = 10;
    EXPECT_EQ(socketBase.getFileDescriptor(), 10);
}

/// @addtogroup SocketBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get data by calling recv().**
///
/// **Test Steps**
///  1. Call recv() when m_socketFd has initial value.
///  2. Call recv() when m_socketFd has updated and recv() returns 4.
///  3. Call recv() when m_socketFd has updated and errno is EINTR and recv() returns -2, -1 and 0.
///  4. Call recv() when m_socketFd has updated and errno is not EINTR and recv() returns -1.
///
/// **Expected Result**
///  1. recv() returns false when m_socketFd has initial value.
///  2. recv() returns true when m_socketFd has updated and recv() returns 4.
///  3. recv() returns false when m_socketFd has updated and errno is EINTR and recv() returns -2, -1 and 0.
///  4. recv() returns false when m_socketFd has updated and errno is not EINTR and recv() returns -1.
///
/// @endverbatim
TEST_F(SocketBase_UT, recv)
{
    uint32_t msg = 0U;

    // m_socketFd has initial value.
    socketBase.m_socketFd = -1;
    EXPECT_CALL(psxMock, recv(_, _, _, _)).Times(0);
    EXPECT_EQ(socketBase.recv(msg), false);

    // m_socketFd has updated and recv() returns 4.
    socketBase.m_socketFd = 10;
    EXPECT_CALL(psxMock, recv(_, _, _, _)).WillOnce(Return(sizeof(uint32_t)));
    EXPECT_EQ(socketBase.recv(msg), true);

    // m_socketFd has updated and errno is EINTR and recv() returns -2, -1 and 0.
    psx::mockin::errno_val = EINTR;
    EXPECT_CALL(psxMock, recv(_, _, _, _)).WillOnce(Return(-2)).WillOnce(Return(-1)).WillOnce(Return(0));;
    EXPECT_EQ(socketBase.recv(msg), false);

    // m_socketFd has updated and errno is not EINTR and recv() returns -1.
    psx::mockin::errno_val = EINTR + 1;
    EXPECT_CALL(psxMock, recv(_, _, _, _)).WillOnce(Return(-1));
    EXPECT_EQ(socketBase.recv(msg), false);
}

/// @addtogroup SocketBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call move constructor.**
///
/// **Test Steps**
///  1. Call move constructor with argument that is not itself.
///  2. Call move constructor with argument that is itself.
///
/// **Expected Result**
///  1. Move constructor with argument that is not itself is complete.
///  2. Move constructor with argument that is itself is complete.
///
/// @endverbatim
TEST_F(SocketBase_UT, move_constructor)
{
    class SocketBaseSub : public SocketBase
    {
    public:
        SocketBaseSub() : SocketBase(std::move(*this))
        {
        }
    };

    // The value of argument of move constructor is not itself.
    SocketBase socketBase1(std::move(socketBase));

    // The value of argument of move constructor is itself.
    SocketBaseSub socketBaseSub;
}

/// @addtogroup SocketBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call move assignment operator.**
///
/// **Test Steps**
///  1. Call move assignment operator with argument that is not itself.
///  2. Call move assignment operator with argument that is itself.
///
/// **Expected Result**
///  1. Move assignment operator with argument that is not itself is complete.
///  2. Move assignment operator with argument that is itself is complete.
///
/// @endverbatim
TEST_F(SocketBase_UT, move_assignment_operator)
{
    SocketBase socketBase1;

    // The value of argument of operator is not itself.
    socketBase1 = std::move(socketBase);

    // The value of argument of operator is itself.
    socketBase1 = std::move(socketBase1);
}

/// @addtogroup SocketBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call close().**
///
/// **Test Steps**
///  1. Call close() when m_socketFd has updated.
///  2. Call close() when m_socketFd has initial value.
///
/// **Expected Result**
///  1. close() calls shutdown() and close().
///  2. close() does not call shutdown() and close().
///
/// @endverbatim
TEST_F(SocketBase_UT, close)
{
    // Close.
    socketBase.m_socketFd = 10;
    EXPECT_CALL(psxMock, shutdown(_, _)).WillOnce(Return(0));
    EXPECT_CALL(psxMock, close(_)).WillOnce(Return(0));
    EXPECT_NO_THROW(socketBase.close());

    // Do nothing.
    socketBase.m_socketFd = -1;
    EXPECT_CALL(psxMock, shutdown(_, _)).Times(0);
    EXPECT_CALL(psxMock, close(_)).Times(0);
    EXPECT_NO_THROW(socketBase.close());
}

} // namespace linux_ut
} // namespace test
