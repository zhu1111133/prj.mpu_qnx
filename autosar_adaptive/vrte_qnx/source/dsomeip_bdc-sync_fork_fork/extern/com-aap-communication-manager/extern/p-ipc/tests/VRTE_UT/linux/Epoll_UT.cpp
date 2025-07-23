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
#include "mockins/pipc/utils/ErrorHandler.hpp"

// Unit Under Test
#define private public
#define protected public
#include "include/pipc/linux/Epoll.hpp"
#undef protected
#undef private

// Other includes
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace pipc;
using namespace lnx;
using namespace ::testing;

namespace test
{
namespace linux_ut
{
/// @defgroup Epoll_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Epoll_UT
///     :id: TS_UT_Epoll
///     :status: accepted
///     :tests: SC_PIPC_LINUX
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Epoll.
///
///     **Test Design**
///
///         Construct a new Epoll instance, call its methods, and check the results.
///
///     .. doxygengroup:: Epoll_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Epoll_UT : public ::testing::Test
{
public:
    Epoll_UT()
    {
        pipc::psx::mock::MockPsx                   = &psxMock;
        pipc::utils::mock::ErrorHandler            = &errorHandlerMock;
        pipc::utils::mock::CallExitInCriticalError = false;
        Mock::AllowLeak(&psxMock);
        Mock::AllowLeak(&errorHandlerMock);
    }

    ~Epoll_UT()
    {
        EXPECT_CALL(psxMock, close(_)).WillRepeatedly(Return(0));
    }

    pipc::psx::mock::Mock_Psx psxMock;
    pipc::utils::mock::Mock_ErrorHandler errorHandlerMock;
    Epoll epoll;
    struct epoll_event events;
};

/// @addtogroup Epoll_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call addFd().**
///
/// **Test Steps**
///  1. Call addFd() to pass through if statement.
///  2. Call addFd() to pass through else statement.
///
/// **Expected Result**
///  1. addFd() does not throw any exception.
///
/// @endverbatim
TEST_F(Epoll_UT, addFd)
{
    EXPECT_CALL(errorHandlerMock, CriticalError(_, _, _));

    EXPECT_CALL(psxMock, epoll_ctl(_, _, _, _)).WillOnce(Return(-1));
    EXPECT_NO_THROW(epoll.addFd(1, 2));
    EXPECT_CALL(psxMock, epoll_ctl(_, _, _, _)).WillOnce(Return(0));
    EXPECT_NO_THROW(epoll.addFd(1, 2));
}

/// @addtogroup Epoll_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call waitForEvents().**
///
/// **Test Steps**
///  1. Call waitForEvents() to pass through if statement.
///  2. Call waitForEvents() to pass through else statement.
///
/// **Expected Result**
///  1. waitForEvents() does not throw any exception.
///
/// @endverbatim
TEST_F(Epoll_UT, waitForEvents)
{
    EXPECT_CALL(errorHandlerMock, CriticalError(_, _, _));

    EXPECT_CALL(psxMock, epoll_wait(_, _, _, _)).WillOnce(Return(-1));
    EXPECT_NO_THROW(epoll.waitForEvents(&events, 3));
    EXPECT_CALL(psxMock, epoll_wait(_, _, _, _)).WillOnce(Return(0));
    EXPECT_NO_THROW(epoll.waitForEvents(&events, 3));
}

} // namespace linux_ut
} // namespace test
