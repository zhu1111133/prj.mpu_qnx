/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#include "pipc/psx/Psx.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;

namespace test
{
namespace psx_ut
{
/**
 * @brief Tests to check for functionality of posix wrapper functions.
 *
 * @remark
 * No functionality to test, "coding for coverage".
 */
class Psx_UT : public ::testing::Test
{
public:
    static constexpr int fd = -1;
};

/**
 * @test Correct deduction of oflag.
 */
TEST_F(Psx_UT, GetOflag)
{
    EXPECT_EQ(psx::GetOflag<int>(), O_RDWR);
    EXPECT_EQ(psx::GetOflag<const int>(), O_RDONLY);
}

/** @test Call psx wrapper functions. */
TEST_F(Psx_UT, Coverage)
{
    static_cast<void>(psx::get_errno());
    static_cast<void>(psx::close(-1));
    static_cast<void>(psx::unlink("foo"));
    static_cast<void>(psx::open("foo", 0, 0));
    static_cast<void>(psx::ftruncate(fd, 0));
    // Real sem_t required to circumvent segfault
    sem_t sem;
    static_cast<void>(psx::sem_init(&sem, 0, 0));
    static_cast<void>(psx::sem_post(&sem));
    static_cast<void>(psx::sem_wait(&sem));
    static_cast<void>(psx::sem_post(&sem));
    timespec time;
    static_cast<void>(psx::sem_timedwait(&sem, &time));
    static_cast<void>(psx::sem_destroy(&sem));
    static_cast<void>(psx::perror(nullptr));
    // Real shm path required to circumvent segfault
    static_cast<void>(psx::shm_open("foo", 0, 0));
    static_cast<void>(psx::mmap(nullptr, 0, 0, 0, fd, 0));
    static_cast<void>(psx::munmap(nullptr, 0));
    static_cast<void>(psx::mlock(nullptr, 0));
    static_cast<void>(psx::shm_unlink("foo"));
}

} // namespace psx_ut
} // namespace test
