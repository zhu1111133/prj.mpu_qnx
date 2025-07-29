//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// hint: To take coverage, we need to create a stub for std::abort and remove noreturn.
// Because abort is also used by gtest and gmock, it must be compiled separately.
extern void CallPsxAbort();

#undef PIPC_USE_ARA_DEPS

// Unit Under Test
#include "pipc/psx/Psx.hpp"

// Regular includes
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;

namespace test
{
namespace psx_ut
{
/// @defgroup Psx_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Psx_UT
///     :id: TS_UT_Psx
///
///     Tests to check for functionality of posix wrapper functions.
///
///     No functionality to test, "coding for coverage".
///
///     .. doxygengroup:: Psx_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Psx_UT : public ::testing::Test
{
public:
    static constexpr int fd = -1;
};

/// @addtogroup Psx_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the correct behavior of GetOflag-function**
///
/// **Test Steps**
///     #. Correct deduction of oflag.
///
/// **Expected Result**
///     #. The correct rights are returned
///
/// @endverbatim
TEST_F(Psx_UT, GetOflag)
{
    EXPECT_EQ(psx::GetOflag<int>(), O_RDWR);
    EXPECT_EQ(psx::GetOflag<const int>(), O_RDONLY);
}

/** @test Call psx wrapper functions. */
/// @addtogroup Psx_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: This test has the goal to cover the psx-wrapper.**
///
/// **Test Steps**
///     #. Call every wrapped psx function for cover the wrapper functions.
///
/// **Expected Result**
///     #. No check available, only for coverage
///
/// @endverbatim
TEST_F(Psx_UT, Coverage)
{
    CallPsxAbort();
    static_cast<void>(psx::get_errno());
#if defined(__linux__)
    struct sockaddr addr;
    socklen_t addrlen;
    static_cast<void>(psx::socket(0, 0, 0));
    static_cast<void>(psx::connect(0, &addr, addrlen));
    static_cast<void>(psx::getsockopt(0, 0, 0, &addr, &addrlen));
    static_cast<void>(psx::setsockopt(0, 0, 0, &addr, addrlen));
    static_cast<void>(psx::bind(0, &addr, addrlen));
    static_cast<void>(psx::listen(0, 0));
    static_cast<void>(psx::accept(fd, nullptr, nullptr));
    static_cast<void>(psx::recv(fd, nullptr, 0, 0));
    static_cast<void>(psx::send(fd, nullptr, 0, 0));
    static_cast<void>(psx::shutdown(fd, 0));
#endif // __linux__
    static_cast<void>(psx::close(-1));
    static_cast<void>(psx::unlink("foo"));
    static_cast<void>(psx::open("foo", 0, 0));
    static_cast<void>(psx::ftruncate(fd, 0));
    // Real sem_t required to circumvent segfault
    sem_t sem;
    int val;
    static_cast<void>(psx::sem_init(&sem, 0, 0));
    static_cast<void>(psx::sem_post(&sem));
    static_cast<void>(psx::sem_wait(&sem));
    static_cast<void>(psx::sem_post(&sem));
    static_cast<void>(psx::sem_getvalue(&sem, &val));
    timespec time;
    static_cast<void>(psx::sem_timedwait(&sem, &time));
    static_cast<void>(psx::sem_destroy(&sem));
    // Real shm path required to circumvent segfault
    static_cast<void>(psx::shm_open("foo", 0, 0));
    static_cast<void>(psx::mmap(nullptr, 0, 0, 0, fd, 0));
    static_cast<void>(psx::munmap(nullptr, 0));
    static_cast<void>(psx::mlock(nullptr, 0));
    static_cast<void>(psx::shm_unlink("foo"));

    auto oldMask = psx::umask(0777);
    EXPECT_EQ(0777, psx::umask(oldMask));

    static_cast<void>(psx::getpwuid(1000));
    static_cast<void>(psx::getgrgid(1000));

    struct rlimit rlimit;
    EXPECT_EQ(0, psx::getrlimit(RLIMIT_NOFILE, &rlimit));
    EXPECT_EQ(0, psx::setrlimit(RLIMIT_NOFILE, &rlimit));

#if defined(__linux__)
    struct epoll_event event;
    static_cast<void>(psx::epoll_ctl(0, 0, 0, &event));
    static_cast<void>(psx::epoll_wait(0, &event, 0, 0));
#endif // __linux__
}

} // namespace psx_ut
} // namespace test
